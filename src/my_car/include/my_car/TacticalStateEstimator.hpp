// TacticalStateEstimator.hpp —— 3v3xi 态势估计（每 tick 读最新裁判数据，算好写到黑板）
// 输入：/sentry/robot_status（RobotStatus，含 3v3 控制区字段）；可选 /rfid（RFID.rfid_center_gain_point）
// 输出端口（修改提示词要求的）：net_control_rate / mid_zone_state / enemy_on_highland_num / data_fresh 
//                                净控制率    /   中区状态       /    高地上的敌人数量     / 最新数据              
//   tunnel_buff_active / tunnel_buff_remaining_s / virtual_state / our_control_score / enemy_control_score
//    隧道缓冲区活动状态   / 隧道缓冲区剩余秒数         / 虚拟状态       / 我方控制得分        / 敌方控制得分
//   另外 current_hp / remain_time / tactical_state（完整结构体，给 TacticalModeSelector 用）。
//          当前血量  /剩余时间         /战术状态
// 中央数据来源（按优先级）：
//   progress        RobotStatus 里有 0~5 进度（虚拟裁判 caipan 就是这种）
//   rfid_integrated 没有进度，但 /rfid 给了“谁在踩中央”(0 无/1 我/2 敌/3 双方)：按规则手册 3.3.4.1
//                   用实际 dt 积分出进度（只有中央；高地标未知，不猜）
//   official_activation_owner  正式协议的独立激活/归属；不伪造 0~5 进度
//   unknown         都没有（例如当前实车串口）：data_fresh=false，决策自动退保守
// 数据新鲜：stamp 为 0 或超过 stale_timeout_s 没更新 -> data_fresh=false（zhuanfa 会重复转发最后一条，所以只看“收到没收到”不够，必须看 stamp）。
// 高地敌人数：裁判给了显式字段就直接用；否则按规则推断，每块高地满足任一条就算“至少 1 台敌人在上面”：
//   双方同时激活(归属 3) / 敌方进度在涨 / 我方进度在掉且这块不是我方控制（非我方控制时我方进度只会被敌人拆）/
//   敌方控制且进度没掉（没人踩的控制区会每秒 -1，稳在 5 说明有人站着）。
//   我方控制的区我方进度在掉不算证据（可能只是没人踩的自然衰减）。窗口 + 去抖后输出，两块都有 -> 2。
#pragma once
#include <behaviortree_cpp/action_node.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>
#include <rclcpp/rclcpp.hpp>
#include "my_car/XiConfig.hpp"
#include "rm_decision_interfaces/msg/rfid.hpp"
#include "rm_decision_interfaces/msg/robot_status.hpp"
namespace action
{
class TacticalStateEstimator : public BT::SyncActionNode
{
public:
    using Clock = std::chrono::steady_clock;
    using RobotStatus = rm_decision_interfaces::msg::RobotStatus;
    using RFID = rm_decision_interfaces::msg::RFID;

    TacticalStateEstimator(const std::string & name, const BT::NodeConfiguration & config)
    : BT::SyncActionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared(
            "tactical_state_estimator_" + std::to_string(Clock::now().time_since_epoch().count()));
        status_sub_ = node_->create_subscription<RobotStatus>(
            "/sentry/robot_status", 10, [this](const RobotStatus::SharedPtr msg) {
                status_ = *msg;
                have_status_ = true;
                status_rx_ = Clock::now();
            });
        rfid_sub_ = node_->create_subscription<RFID>(
            "/rfid", 10, [this](const RFID::SharedPtr msg) {
                rfid_ = *msg;
                have_rfid_ = true;
                rfid_rx_ = Clock::now();
            });
        last_tick_ = Clock::now();
    }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<std::string>("config", xi::kDefaultConfig, "区域/阈值配置文件"),
            BT::OutputPort<int>("net_control_rate", "己方已控制区数 - 敌方已控制区数 [-3,3]，未知为 0"),
            BT::OutputPort<int>("mid_zone_state", "0未知 1我方控制 2敌方占领中 3争夺 4中立/衰减"),
            BT::OutputPort<int>("enemy_on_highland_num", "高地上的敌人数 0~2，-1 未知"),
            BT::OutputPort<bool>("data_fresh", "裁判数据新鲜且中央数据已知"),
            BT::OutputPort<bool>("tunnel_buff_active"),
            BT::OutputPort<int>("tunnel_buff_remaining_s"),
            BT::OutputPort<int>("virtual_state", "0 正常 1 虚弱 255 未知"),
            BT::OutputPort<int>("our_control_score", "-1 未知"),
            BT::OutputPort<int>("enemy_control_score", "-1 未知"),
            BT::OutputPort<int>("current_hp"),
            BT::OutputPort<int>("remain_time"),
            BT::OutputPort<xi::TacticalState>("tactical_state", "完整态势，给 TacticalModeSelector"),
        };
    }

    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        std::string cfg_path = xi::kDefaultConfig;
        getInput("config", cfg_path);
        const auto cfg = xi::loadZoneConfig(cfg_path);
        const double stale = cfg->param("stale_timeout_s");
        const double trend_win = cfg->param("trend_window_s");
        const double hl_win = cfg->param("highland_window_s");
        const double hl_debounce = cfg->param("highland_debounce_s");

        const auto now = Clock::now();
        const double dt = std::clamp(secs(now - last_tick_), 0.0, 0.5);
        last_tick_ = now;

        xi::TacticalState s;
        s.received = have_status_;
        if (have_status_) {
            const auto & m = status_;
            const double stamp_s = m.stamp.sec + m.stamp.nanosec * 1e-9;
            s.stamp_age_s = stamp_s > 0.0 ? node_->now().seconds() - stamp_s : 1e9;
            s.stream_fresh = s.stamp_age_s >= 0.0 && s.stamp_age_s <= stale && secs(now - status_rx_) <= stale;
            const double zone_stamp_s = m.zone_stamp.sec + m.zone_stamp.nanosec * 1e-9;
            s.zone_age_s = zone_stamp_s > 0.0 ? node_->now().seconds() - zone_stamp_s : 1e9;
            s.zone_fresh = s.stream_fresh && s.zone_age_s >= 0.0 &&
                s.zone_age_s <= cfg->param("zone_stale_timeout_s");
            s.game_process = m.game_process;
            s.hp = m.current_hp;
            s.remain_time = m.remain_time;
            s.ammo = m.bullets_fired;
            s.virtual_state = m.virtual_state;
            s.our_score = m.our_control_score == 65535 ? -1 : m.our_control_score;
            s.enemy_score = m.enemy_control_score == 65535 ? -1 : m.enemy_control_score;
            s.buff_known = m.tunnel_buff_active != 255;
            s.buff_active = m.tunnel_buff_active == 1;
            s.buff_remaining_s = s.buff_active ? m.tunnel_buff_remaining_s : 0;
            s.enemy_in_center_num = m.enemy_in_center_num == 255 ? -1 : m.enemy_in_center_num;
            s.center_activation = m.center_activation;
            s.own_hl_activation = m.own_highland_activation;
            s.enemy_hl_activation = m.enemy_highland_activation;
            fillCenter(s, dt, now, stale);
            s.own_hl_ours = m.own_highland_ours_progress;
            s.own_hl_enemy = m.own_highland_enemy_progress;
            s.own_hl_owner = m.own_highland_owner;
            s.enemy_hl_ours = m.enemy_highland_ours_progress;
            s.enemy_hl_enemy = m.enemy_highland_enemy_progress;
            s.enemy_hl_owner = m.enemy_highland_owner;
            s.highland_known = s.zone_fresh && s.own_hl_owner <= 2 && s.enemy_hl_owner <= 2;
        }
        s.data_fresh = s.stream_fresh && s.zone_fresh && s.center_known;

        // ---- 趋势（进度上升/下降）----
        center_ours_tr_.update(s.center_ours, now);
        center_enemy_tr_.update(s.center_enemy, now);
        s.center_ours_trend = center_ours_tr_.get(now, trend_win);
        s.center_enemy_trend = center_enemy_tr_.get(now, trend_win);
        own_hl_ours_tr_.update(s.own_hl_ours, now);
        own_hl_enemy_tr_.update(s.own_hl_enemy, now);
        enemy_hl_ours_tr_.update(s.enemy_hl_ours, now);
        enemy_hl_enemy_tr_.update(s.enemy_hl_enemy, now);

        // ---- 控制区归属计数 / 净控制速率 ----
        const int c_center = controlledBy(s.center_ours, s.center_enemy, s.center_owner);
        const int c_own_hl = controlledBy(s.own_hl_ours, s.own_hl_enemy, s.own_hl_owner);
        const int c_enemy_hl = controlledBy(s.enemy_hl_ours, s.enemy_hl_enemy, s.enemy_hl_owner);
        s.our_hl_controlled = (c_own_hl == 1) + (c_enemy_hl == 1);
        s.enemy_hl_controlled = (c_own_hl == 2) + (c_enemy_hl == 2);
        const bool all_known = s.zone_fresh && c_center >= 0 && c_own_hl >= 0 && c_enemy_hl >= 0;
        s.control_known = all_known;
        if (s.data_fresh && all_known) {
            s.ours_controlled = (c_center == 1) + s.our_hl_controlled;
            s.enemy_controlled = (c_center == 2) + s.enemy_hl_controlled;
            s.net_control_rate = s.ours_controlled - s.enemy_controlled;
        }

        // ---- 中央状态 ----
        computeMidZone(s);

        // ---- 高地敌人数 ----
        if (have_status_ && s.stream_fresh && status_.enemy_on_highland_num != 255) {
            s.enemy_on_highland_num = status_.enemy_on_highland_num;
            s.enemy_on_highland_explicit = true;
        } else if (s.highland_known && s.stream_fresh) {
            const int raw =
                highlandEvidence(s.own_hl_enemy, s.own_hl_owner, own_hl_ours_tr_,
                                 own_hl_enemy_tr_, now, hl_win) +
                highlandEvidence(s.enemy_hl_enemy, s.enemy_hl_owner, enemy_hl_ours_tr_,
                                 enemy_hl_enemy_tr_, now, hl_win);
            if (hl_out_ < 0) {
                hl_out_ = raw;
            } else if (raw != hl_out_) {
                if (raw != hl_pending_) {
                    hl_pending_ = raw;
                    hl_pending_since_ = now;
                } else if (secs(now - hl_pending_since_) >= hl_debounce) {
                    hl_out_ = raw;
                }
            } else {
                hl_pending_ = raw;
            }
            s.enemy_on_highland_num = hl_out_;
        } else {
            hl_out_ = -1;
            s.enemy_on_highland_num = -1;
        }

        // ---- 写黑板 ----
        setOutput("net_control_rate", s.net_control_rate);
        setOutput("mid_zone_state", s.mid_zone_state);
        setOutput("enemy_on_highland_num", s.enemy_on_highland_num);
        setOutput("data_fresh", s.data_fresh);
        setOutput("tunnel_buff_active", s.buff_active);
        setOutput("tunnel_buff_remaining_s", s.buff_remaining_s);
        setOutput("virtual_state", s.virtual_state);
        setOutput("our_control_score", s.our_score);
        setOutput("enemy_control_score", s.enemy_score);
        setOutput("current_hp", s.hp);
        setOutput("remain_time", s.remain_time);
        setOutput("tactical_state", s);

        RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
            "[态势] 数据%s(%s,%.2fs) 中央 我%d/敌%d 归属%d -> %s | 高地 我方(我%d/敌%d,%d) 敌方(我%d/敌%d,%d) "
            "高地敌人%d%s | 净控制%+d | 控制度 %d:%d | Buff %s%ds | 虚弱%d | HP %d 弹 %d 剩余 %ds",
            s.data_fresh ? "新鲜" : "不新鲜", s.source.c_str(), std::min(s.stamp_age_s, 99.0),
            s.center_ours, s.center_enemy, s.center_owner, xi::midZoneName(s.mid_zone_state),
            s.own_hl_ours, s.own_hl_enemy, s.own_hl_owner, s.enemy_hl_ours, s.enemy_hl_enemy,
            s.enemy_hl_owner, s.enemy_on_highland_num, s.enemy_on_highland_explicit ? "(裁判给)" : "(推断)",
            s.net_control_rate, s.our_score, s.enemy_score, s.buff_active ? "有" : "无",
            s.buff_remaining_s, s.virtual_state, s.hp, s.ammo, s.remain_time);
        return BT::NodeStatus::SUCCESS;
    }
private:
    static double secs(Clock::duration d) {return std::chrono::duration<double>(d).count();}

    // 整数进度的变化方向，窗口内有变化才算
    struct Trend
    {
        int last = -1;
        int dir = 0;
        Clock::time_point t{};
        void update(int v, Clock::time_point now)
        {
            if (v < 0 || last < 0) {
                last = v;
                dir = 0;
                return;
            }
            if (v != last) {
                dir = v > last ? 1 : -1;
                t = now;
            }
            last = v;
        }
        int get(Clock::time_point now, double window) const
        {
            return (dir != 0 && secs(now - t) <= window) ? dir : 0;
        }
    };

    // 1 我方控制 / 2 敌方控制 / 0 都没控制 / -1 未知
    static int controlledBy(int ours, int enemy, int owner)
    {
        if (owner == 1 || owner == 2) {return owner;}
        if (ours >= 5) {return 1;}
        if (enemy >= 5) {return 2;}
        if (owner == 0 || owner == 3) {return 0;}
        if (ours >= 0 && enemy >= 0) {return 0;}
        return -1;
    }

    // 中央数据：进度 > RFID 积分 > 只有归属 > 未知
    void fillCenter(xi::TacticalState & s, double dt, Clock::time_point now, double stale)
    {
        const auto & m = status_;
        if (m.center_ours_progress >= 0 && m.center_enemy_progress >= 0) {
            s.source = "progress";
            s.center_ours = m.center_ours_progress;
            s.center_enemy = m.center_enemy_progress;
            s.center_owner = m.center_owner;
            s.center_known = true;
            integ_ = {};
            return;
        }
        if (m.center_owner <= 2 && m.center_activation <= 3 && s.zone_fresh) {
            s.source = "official_activation_owner";
            s.center_owner = m.center_owner;
            s.center_known = true;
            return;
        }
        if (have_rfid_ && secs(now - rfid_rx_) <= stale) {
            const int act = rfid_.rfid_center_gain_point;  // 0 无 / 1 我 / 2 敌 / 3 双方
            integ_.step(act == 1 || act == 3, act == 2 || act == 3, dt);
            s.source = "rfid_integrated";
            s.center_ours = static_cast<int>(std::floor(integ_.ours + 1e-6));
            s.center_enemy = static_cast<int>(std::floor(integ_.enemy + 1e-6));
            s.center_owner = act == 3 ? 3 : integ_.controller;
            s.center_known = true;
            return;
        }
        integ_ = {};  // 数据断了就当未知，不留旧积分
        s.source = "unknown";
    }

    // 规则手册 3.3.4.1 的占领进度积分（与 caipan 同一套规则）
    struct Integrator
    {
        double ours = 0.0;
        double enemy = 0.0;
        int controller = 0;
        void step(bool a, bool b, double dt)
        {
            if (a && !b) {
                if (enemy > 1e-6) {enemy -= dt;} else {ours += dt;}
            } else if (b && !a) {
                if (ours > 1e-6) {ours -= dt;} else {enemy += dt;}
            } else if (!a && !b && controller != 0) {
                ours -= dt;
                enemy -= dt;
            }
            ours = std::clamp(ours, 0.0, 5.0);
            enemy = std::clamp(enemy, 0.0, 5.0);
            if (controller == 1 && ours <= 1e-6) {controller = 0;}
            if (controller == 2 && enemy <= 1e-6) {controller = 0;}
            if (controller == 0) {
                if (ours >= 5.0 - 1e-6) {controller = 1;} else if (enemy >= 5.0 - 1e-6) {controller = 2;}
            }
        }
    };

    static void computeMidZone(xi::TacticalState & s)
    {
        if (!s.center_known) {
            s.mid_zone_state = xi::MID_UNKNOWN;
            return;
        }
        const int ours = s.center_ours, enemy = s.center_enemy, owner = s.center_owner;
        s.center_contested = s.center_activation == 3 || owner == 3;
        s.center_enemy_controlled = owner == 2 || enemy >= 5;
        const bool our_ctrl = owner == 1 || ours >= 5;
        // 敌方正在涨进度；或中立区我方残留进度在掉（中立区没人踩不衰减，只能是敌人在拆）
        s.center_enemy_capturing = !s.center_enemy_controlled &&
            (s.center_activation == 2 || enemy >= 1 || (!our_ctrl && ours > 0 && s.center_ours_trend < 0));
        s.center_ours_decaying = our_ctrl && s.center_activation == 0 &&
            ((ours >= 0 && ours < 5 && s.center_ours_trend < 0) || ours < 0);

        if (s.center_contested) {
            s.mid_zone_state = xi::MID_CONTESTED;
        } else if (s.center_enemy_controlled || s.center_enemy_capturing) {
            s.mid_zone_state = xi::MID_ENEMY_CAPTURING;
        } else if (s.center_ours_decaying) {
            s.mid_zone_state = xi::MID_NEUTRAL_DECAY;
        } else if (our_ctrl || (ours >= 1 && s.center_ours_trend > 0)) {
            s.mid_zone_state = xi::MID_OUR_CONTROL;
        } else {
            s.mid_zone_state = xi::MID_NEUTRAL_DECAY;
        }
    }

    static int highlandEvidence(int enemy, int owner, const Trend & ours_tr, const Trend & enemy_tr,
                                Clock::time_point now, double window)
    {
        const int ot = ours_tr.get(now, window);
        const int et = enemy_tr.get(now, window);
        const bool enemy_ctrl = owner == 2 || enemy >= 5;
        return (owner == 3 || et > 0 || (ot < 0 && owner != 1) || (enemy_ctrl && enemy >= 5 && et >= 0)) ? 1 : 0;
    }

    rclcpp::Node::SharedPtr node_;
    rclcpp::Subscription<RobotStatus>::SharedPtr status_sub_;
    rclcpp::Subscription<RFID>::SharedPtr rfid_sub_;
    RobotStatus status_;
    RFID rfid_;
    bool have_status_ = false;
    bool have_rfid_ = false;
    Clock::time_point status_rx_{};
    Clock::time_point rfid_rx_{};
    Clock::time_point last_tick_{};
    Integrator integ_;
    Trend center_ours_tr_, center_enemy_tr_;
    Trend own_hl_ours_tr_, own_hl_enemy_tr_, enemy_hl_ours_tr_, enemy_hl_enemy_tr_;
    int hl_out_ = -1;
    int hl_pending_ = -1;
    Clock::time_point hl_pending_since_{};
};
}  // namespace action
