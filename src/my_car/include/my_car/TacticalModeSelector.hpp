// TacticalModeSelector.hpp —— 3v3xi 分支仲裁：按“双方控制区数差 + 中央态势 + 血量”选 4 个分支之一
//
// 输出 tactic_mode：1 自保与虚弱恢复 / 2 中央控制区 / 3 激进穿洞 / 4 保守（默认），
// 行为树 ReactiveFallback 的每个分支用 ScriptCondition tactic_mode == N 守门，模式一变，旧分支被 halt
// （导航目标同时取消），新分支接手。切换原因写到 tactic_reason、日志和 /tactical_state（JSON）。
//
// 决策矩阵（阈值默认来自 map/3v3xi_zones.xml，可在下方调参入口覆盖）：
//   中央状态              高地              净控制   模式
//   敌方正在占领(1~4)     任意              任意     2 中央 A：紧急抢点（血量 > hp_engage）
//   双方同踩(争夺)        任意              任意     2 中央：留守/支援，冻结敌方进度
//   敌方已控(5)           -                 -        中央敌人 < heavy_enemy_num 且血量 > hp_charge -> 2 中央 C 强冲；
//                                                    否则（重兵/未知）不送 -> 3 激进穿洞换家（满足激进条件时）
//   中立/我方进度衰减     敌方没控高地      >= 0     2 中央 B：稳步控点，刷满 5 后退回保守
//   我方控制(5)稳定       我方>=1、敌方 0   +1~+2    4 保守消耗
//   任意                  敌方>=2 台在高地   -        3 激进（敌方地面空虚）
//   任意                  -                 < 0      3 激进（净控制亏损）；控制度落后且剩余时间少也算
//   我方控中央+高地       -                 >= 2     3 激进（乘胜追击）
// 优先级：自保 > 中央 > 激进 > 保守。
//   自保：血量 < hp_retreat 或虚弱触发；血量回到 hp_resume 且不虚弱才解除；在自保里 self_timeout_s 还没解除
//         就放弃 self_suppress_s 秒（退保守）。虚弱期间无论如何不进中央、不过洞。
//   激进撤退（硬退出）：血量 <= hp_engage、弹药见底、因高地敌人进来的而高地敌人数下降（回防）、
//         净控制 >= 0 且中央有风险、终局领先（剩余 < endgame_s）、高地数据丢失、导航失败。
//   数据不新鲜/中央未知：只保守，不进中央、不过洞。
// 防抖：中央/激进进入后至少驻留 min_dwell_s；新模式需连续 switch_confirm_s 才切；退出激进后
//   aggressive_cooldown_s 内不再进激进；分支执行失败（行为树写 branch_failed）后该分支冷却 fail_cooldown_s。
//   自保触发、硬退出、数据超时、虚弱不受驻留限制，立即切。
#pragma once
#include <behaviortree_cpp/action_node.h>

#include <array>
#include <chrono>
#include <cstdio>
#include <optional>
#include <sstream>
#include <string>
#include <utility>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

#include "my_car/XiConfig.hpp"

// ================= 比赛调参入口（默认不改变原有行为） =================
// 优先级：下面的显式数值 > config 端口指定 XML 中的同名 Param。
// std::nullopt = 沿用 XML；例如把 hp_engage 的 std::nullopt 改成 240.0。
// 注释中的数值仅是当前默认 XML 的参考，不是另一份生效的默认值。
// 改本区后必须重新编译并重启决策；XML 也只在进程内首次加载，不支持热更新。
// XML 的其他消费者（估计/导航/驻守）仍使用 XML；这里仅覆盖本选择器的决策阈值。
namespace action::tactical_tuning
{
struct Parameter
{
    const char * key;
    std::optional<double> override_value;

    double operator()(const xi::ZoneConfig & config) const
    {
        const double configured = config.param(key);  // 保留原来的缺项检查
        return override_value.value_or(configured);
    }
};

inline constexpr Parameter hp_retreat{"hp_retreat", std::nullopt};  // XML 140；HP < 此值触发自保
inline constexpr Parameter hp_resume{"hp_resume", std::nullopt};  // XML 300；HP >= 此值且非虚弱才解除自保
inline constexpr Parameter self_timeout_s{"self_timeout_s", std::nullopt};  // XML 30 秒；自保超时后暂退保守
inline constexpr Parameter self_suppress_s{"self_suppress_s", std::nullopt};  // XML 15 秒；自保超时后的抑制期
inline constexpr Parameter hp_engage{"hp_engage", std::nullopt};  // XML 200；HP > 此值才进中央/激进
inline constexpr Parameter hp_charge{"hp_charge", std::nullopt};  // XML 300；HP > 此值才强冲敌控中央
inline constexpr Parameter ammo_low{"ammo_low", std::nullopt};  // XML 30 发；余弹 > 此值才进激进或中央 C 强冲
inline constexpr Parameter heavy_enemy_num{"heavy_enemy_num", std::nullopt};  // XML 2 台；中央敌人数 < 此值才视为可强冲
inline constexpr Parameter time_pressure_s{"time_pressure_s", std::nullopt};  // XML 90 秒；落后且剩余时间 < 此值触发时间压力
inline constexpr Parameter endgame_s{"endgame_s", std::nullopt};  // XML 20 秒；剩余时间 < 此值且控制度不落后时保护
inline constexpr Parameter min_dwell_s{"min_dwell_s", std::nullopt};  // XML 5 秒；中央/激进普通切换的最短驻留
inline constexpr Parameter switch_confirm_s{"switch_confirm_s", std::nullopt};  // XML 0.5 秒；候选模式连续确认时间
inline constexpr Parameter aggressive_cooldown_s{"aggressive_cooldown_s", std::nullopt};  // XML 5 秒；退出激进后的再次进入冷却
inline constexpr Parameter fail_cooldown_s{"fail_cooldown_s", std::nullopt};  // XML 5 秒；执行失败分支的冷却
inline constexpr Parameter buff_skip_tunnel_s{"buff_skip_tunnel_s", std::nullopt};  // XML 30 秒；Buff 剩余 > 此值选择 aggr_direct 路线名
inline constexpr Parameter buff_refresh_s{"buff_refresh_s", std::nullopt};  // XML 10 秒；Buff 剩余 < 此值或未激活时请求保守补 Buff

// 原先写在 if 里的战术阈值。它们是战术选择，不是裁判规则/协议编码。
inline constexpr int highland_enemy_min = 2;        // r1：高地敌人数 >= 此值
inline constexpr int deficit_net_below = 0;         // r2：净控制 < 此值
inline constexpr int pursuit_net_min = 2;           // r3：净控制 >= 此值
inline constexpr int pursuit_our_highland_min = 1;  // r3：我方控制高地数 >= 此值
inline constexpr int center_b_enemy_highland_count = 0; // B：敌控高地数 == 此值
inline constexpr int center_b_net_min = 0;          // B：净控制 >= 此值
inline constexpr int retreat_center_risk_net_min = 0; // 激进中：中央有风险且净控制 >= 此值则撤
// 不把进度满值 5、虚弱编码 1、归属编码 1/2、模式编号变为战术参数。
}  // namespace action::tactical_tuning

namespace action
{
class TacticalModeSelector : public BT::SyncActionNode
{
public:
    using Clock = std::chrono::steady_clock;

    TacticalModeSelector(const std::string & name, const BT::NodeConfiguration & config)
    : BT::SyncActionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared(
            "tactical_mode_selector_" + std::to_string(Clock::now().time_since_epoch().count()));
        debug_pub_ = node_->create_publisher<std_msgs::msg::String>("/tactical_state", 10);
        mode_since_ = Clock::now();
        fail_until_.fill(Clock::time_point{});
    }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<std::string>("config", xi::kDefaultConfig, "区域/阈值配置文件"),
            BT::InputPort<xi::TacticalState>("tactical_state", "TacticalStateEstimator 的输出"),
            BT::BidirectionalPort<int>("branch_failed", "分支失败时行为树写入分支号(1~4)，读后清 0"),
            BT::OutputPort<int>("tactic_mode", "1 自保 2 中央 3 激进 4 保守"),
            BT::OutputPort<std::string>("tactic_reason"),
            BT::OutputPort<std::string>("center_case", "A / B / C / 争夺"),
            BT::OutputPort<std::string>("aggr_route", "激进路线名：aggr_tunnel / aggr_direct"),
            BT::OutputPort<int>("cons_trip", "1 = 保守分支该穿隧道刷 Buff"),
            BT::OutputPort<int>("cons_trip_allowed", "1 = 数据新鲜，保守分支允许过己方隧道"),
        };
    }

    BT::NodeStatus tick() override
    {
        std::string cfg_path = xi::kDefaultConfig;
        getInput("config", cfg_path);
        const auto cfg = xi::loadZoneConfig(cfg_path);
        xi::TacticalState s;
        getInput("tactical_state", s);
        const auto now = Clock::now();

        int failed = 0;
        if (getInput("branch_failed", failed) && failed >= xi::MODE_SELF && failed <= xi::MODE_CONSERVATIVE) {
            fail_until_[failed] = now + seconds(tactical_tuning::fail_cooldown_s(*cfg));
            setOutput("branch_failed", 0);
            RCLCPP_WARN(node_->get_logger(), "[决策] 分支 %s 执行失败（导航失败/超时/被拒），%.0fs 内不再进入",
                xi::modeName(failed), tactical_tuning::fail_cooldown_s(*cfg));
        }

        const Want want = decide(*cfg, s, now);
        applySwitch(*cfg, s, want, now);

        const bool trip_allowed = s.data_fresh && s.virtual_state == 0 &&
            cfg->param("tunnel_route_verified") >= 1.0 && now >= cons_trip_cooldown_until_;
        const int cons_trip = trip_allowed && s.buff_known &&
            (!s.buff_active || s.buff_remaining_s < tactical_tuning::buff_refresh_s(*cfg)) ? 1 : 0;
        setOutput("tactic_mode", current_);
        setOutput("tactic_reason", reason_);
        setOutput("center_case", center_case_);
        setOutput("aggr_route", aggr_route_);
        setOutput("cons_trip", cons_trip);
        setOutput("cons_trip_allowed", trip_allowed ? 1 : 0);
        publishDebug(s, now, cons_trip);

        RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
            "[决策] 当前 %s（%s）已 %.1fs%s", xi::modeName(current_), reason_.c_str(),
            secs(now - mode_since_), note_.c_str());
        return BT::NodeStatus::SUCCESS;
    }

private:
    struct Want
    {
        Want(int m, std::string r, bool h = false, std::string cc = "", bool hl = false)
        : mode(m), reason(std::move(r)), hard(h), center_case(std::move(cc)), aggr_by_highland(hl) {}
        int mode;
        std::string reason;
        bool hard;                    // 立即切，不受最短驻留/确认时间限制
        std::string center_case;
        bool aggr_by_highland;        // 只因“敌人锚定高地”进的激进（敌人下高地就撤）
    };

    static double secs(Clock::duration d) {return std::chrono::duration<double>(d).count();}
    static Clock::duration seconds(double s)
    {
        return std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(s));
    }
    template<typename ... Args>
    static std::string fmt(const char * f, Args ... args)
    {
        char buf[256];
        std::snprintf(buf, sizeof(buf), f, args ...);
        return buf;
    }

    Want decide(const xi::ZoneConfig & c, const xi::TacticalState & s, Clock::time_point now)
    {
        using namespace xi;
        if (!s.received) {
            return {MODE_CONSERVATIVE, "还没收到裁判数据", true};
        }
        const bool weak = s.virtual_state == 1;
        const bool weak_or_unknown = s.virtual_state != 0;

        // ---------- 1 自保（锁存）----------
        if (!self_latched_) {
            if (s.hp < tactical_tuning::hp_retreat(c)) {
                self_latched_ = true;
                self_reason_ = fmt("血量 %d < %.0f，回补给区", s.hp, tactical_tuning::hp_retreat(c));
            } else if (weak) {
                self_latched_ = true;
                self_reason_ = "复活后虚弱（发射锁定、不能激活控制区），回补给区刷卡解除";
            }
        } else if (s.hp >= tactical_tuning::hp_resume(c) && !weak) {
            self_latched_ = false;
            RCLCPP_INFO(node_->get_logger(), "[决策] 自保解除：血量 %d >= %.0f，虚弱已解除",
                s.hp, tactical_tuning::hp_resume(c));
        }
        if (self_latched_ && current_ == MODE_SELF && now >= self_suppress_until_ &&
            secs(now - mode_since_) > tactical_tuning::self_timeout_s(c))
        {
            self_suppress_until_ = now + seconds(tactical_tuning::self_suppress_s(c));
            RCLCPP_WARN(node_->get_logger(),
                "[决策] 自保 %.0fs 仍未解除（血量 %d，虚弱 %d），放弃 %.0fs，退保守",
                tactical_tuning::self_timeout_s(c), s.hp, s.virtual_state, tactical_tuning::self_suppress_s(c));
        }
        if (self_latched_ && now >= self_suppress_until_ && now >= fail_until_[MODE_SELF]) {
            return {MODE_SELF, self_reason_, true};
        }

        // ---------- 闸门：虚弱 / 数据不新鲜 -> 只保守 ----------
        if (weak_or_unknown) {
            return {MODE_CONSERVATIVE, weak ?
                "虚弱期间禁止进中央/过洞（自保已放弃，保守待机）" :
                "虚弱状态未知，禁止进中央/过洞，等待可靠观测", true};
        }
        if (!s.data_fresh) {
            return {MODE_CONSERVATIVE,
                s.stream_fresh ? "中央控制区数据未知，只做保守" :
                fmt("裁判数据停更/超时（%.1fs），降级保守", std::min(s.stamp_age_s, 99.0)), true};
        }

        const bool hp_engage = s.hp > tactical_tuning::hp_engage(c);
        const bool ammo_ok = s.ammo > tactical_tuning::ammo_low(c);
        const int heavy = static_cast<int>(tactical_tuning::heavy_enemy_num(c));
        const bool scores_known = s.our_score >= 0 && s.enemy_score >= 0;
        const double predicted_margin = scores_known ?
            static_cast<double>(s.our_score - s.enemy_score) +
            static_cast<double>(s.net_control_rate) * s.remain_time : -1e9;
        const bool endgame_protect = scores_known && s.remain_time < tactical_tuning::endgame_s(c) &&
            predicted_margin >= c.param("endgame_margin");

        // 当前在激进：先看要不要撤（硬退出）
        std::string aggr_exit;
        if (current_ == MODE_AGGRESSIVE) {
            if (!hp_engage) {
                aggr_exit = fmt("血量 %d <= %.0f，撤退", s.hp, tactical_tuning::hp_engage(c));
            } else if (!ammo_ok) {
                aggr_exit = fmt("剩余发弹 %d <= %.0f，撤退", s.ammo, tactical_tuning::ammo_low(c));
            } else if (aggr_by_highland_ && s.enemy_on_highland_num >= 0 &&
                s.enemy_on_highland_num < aggr_entry_ehl_)
            {
                aggr_exit = fmt("敌人下高地回防（%d -> %d），撤退", aggr_entry_ehl_, s.enemy_on_highland_num);
            } else if (s.net_control_rate >= tactical_tuning::retreat_center_risk_net_min && (s.center_enemy_capturing || s.center_contested)) {
                aggr_exit = fmt("净控制 >= %d 且中央有风险，撤回", tactical_tuning::retreat_center_risk_net_min);
            } else if (endgame_protect) {
                aggr_exit = fmt("终局领先（剩余 %ds，控制度 %d:%d），撤回保分", s.remain_time, s.our_score,
                    s.enemy_score);
            } else if (now < fail_until_[MODE_AGGRESSIVE]) {
                aggr_exit = "激进路线导航失败（被堵/超时），撤回";
            }
        }
        const bool center_hard_exit = current_ == MODE_CENTER &&
            (!hp_engage || now < fail_until_[MODE_CENTER]);

        // ---------- 2 中央 ----------
        if (hp_engage && now >= fail_until_[MODE_CENTER]) {
            const bool leave_aggr = !aggr_exit.empty();
            if (current_ == MODE_CENTER && s.center_owner == 1 &&
                !s.center_replacement_confirmed && !leave_aggr) {
                return {MODE_CENTER, "我方已控制中央且未确认接替，继续留守防止控制度衰减", false, "留守"};
            }
            if (s.center_contested) {
                return {MODE_CENTER, "争夺：双方同踩中央，进度冻结，留守/支援", leave_aggr, "争夺"};
            }
            if (s.center_enemy_capturing) {
                return {MODE_CENTER, fmt("A 紧急打断：敌方中央进度 %d/5（我方 %d），去己方侧边缘踩卡",
                    s.center_enemy, s.center_ours), leave_aggr, "A"};
            }
            if (s.center_enemy_controlled) {
                const bool few = s.enemy_in_center_num >= 0 && s.enemy_in_center_num < heavy;
                if (few && s.hp > tactical_tuning::hp_charge(c) && ammo_ok) {
                    return {MODE_CENTER, fmt("C 敌方已控中央，中央只有 %d 台敌人，强冲踩点止损",
                        s.enemy_in_center_num), leave_aggr, "C"};
                }
                if (current_ == MODE_CENTER && s.center_enemy_trend < 0) {
                    return {MODE_CENTER, fmt("C 正在拆敌方中央进度（%d/5）", s.center_enemy), leave_aggr, "C"};
                }
                // 重兵/未知：不送，交给下面的激进分支
            }
            if (s.mid_zone_state == MID_NEUTRAL_DECAY && s.enemy_hl_controlled == tactical_tuning::center_b_enemy_highland_count &&
                s.net_control_rate >= tactical_tuning::center_b_net_min)
            {
                return {MODE_CENTER, s.center_ours_decaying ?
                    fmt("B 续点：我方中央进度 %d 在掉，没人踩", s.center_ours) :
                    fmt("B 稳步控点：中央中立（我 %d / 敌 %d）", s.center_ours, s.center_enemy),
                    leave_aggr, "B"};
            }
            if (current_ == MODE_CENTER && center_case_ == "B" && s.center_ours < 5) {
                return {MODE_CENTER, fmt("B 刷满 5 中（我方 %d/5）", s.center_ours), leave_aggr, "B"};
            }
        }

        // ---------- 3 激进 ----------
        const bool r1 = s.enemy_on_highland_num >= tactical_tuning::highland_enemy_min;
        const bool r2 = s.net_control_rate < tactical_tuning::deficit_net_below;
        const bool r2b = scores_known && s.our_score < s.enemy_score &&
            s.remain_time < tactical_tuning::time_pressure_s(c);
        const bool r3 = s.net_control_rate >= tactical_tuning::pursuit_net_min && s.center_owner == 1 &&
            s.our_hl_controlled >= tactical_tuning::pursuit_our_highland_min;
        std::string why;
        if (r1) {why += fmt("敌方 %d 台锚定在高地，地面空虚；", s.enemy_on_highland_num);}
        if (r2) {why += fmt("净控制 %+d 亏损；", s.net_control_rate);}
        if (r2b) {why += fmt("控制度落后 %d:%d 且只剩 %ds；", s.our_score, s.enemy_score, s.remain_time);}
        if (r3) {why += fmt("净控制 %+d 且控中央+高地，乘胜追击；", s.net_control_rate);}
        const bool any = r1 || r2 || r2b || r3;

        if (current_ == MODE_AGGRESSIVE && aggr_exit.empty() && any) {
            return {MODE_AGGRESSIVE, "继续压迫：" + why, false, "", aggr_by_highland_};
        }
        if (current_ != MODE_AGGRESSIVE && any && s.control_known && hp_engage && ammo_ok &&
            !endgame_protect && now >= aggr_cooldown_until_ && now >= fail_until_[MODE_AGGRESSIVE])
        {
            return {MODE_AGGRESSIVE, why, center_hard_exit, "", r1 && !r2 && !r2b && !r3};
        }

        // ---------- 4 保守 ----------
        std::string reason;
        if (!aggr_exit.empty()) {
            reason = aggr_exit;
        } else if (current_ == MODE_AGGRESSIVE) {
            reason = "激进条件消失，回己方半场";
        } else if (center_hard_exit) {
            reason = hp_engage ? "中央分支导航失败，退保守" :
                fmt("血量 %d <= %.0f，退出中央", s.hp, tactical_tuning::hp_engage(c));
        } else if (!s.highland_known) {
            reason = fmt("高地数据未知（只打中央），中央%s，保守", midZoneName(s.mid_zone_state));
        } else {
            reason = fmt("默认保守：中央%s，净控制 %+d", midZoneName(s.mid_zone_state), s.net_control_rate);
        }
        return {MODE_CONSERVATIVE, reason, !aggr_exit.empty() || center_hard_exit};
    }

    void applySwitch(const xi::ZoneConfig & c, const xi::TacticalState & s, const Want & w, Clock::time_point now)
    {
        using namespace xi;
        note_.clear();
        if (w.mode == current_) {
            pending_ = MODE_NONE;
            reason_ = w.reason;
            center_case_ = w.center_case;
            return;
        }
        const bool immediate = w.hard || current_ == MODE_NONE || current_ == MODE_SELF;
        if (!immediate) {
            if ((current_ == MODE_CENTER || current_ == MODE_AGGRESSIVE) &&
                secs(now - mode_since_) < tactical_tuning::min_dwell_s(c))
            {
                note_ = fmt("（想切 %s：%s，最短驻留中）", modeName(w.mode), w.reason.c_str());
                return;
            }
            if (pending_ != w.mode) {
                pending_ = w.mode;
                pending_since_ = now;
                note_ = fmt("（待确认切 %s）", modeName(w.mode));
                return;
            }
            if (secs(now - pending_since_) < tactical_tuning::switch_confirm_s(c)) {
                note_ = fmt("（待确认切 %s）", modeName(w.mode));
                return;
            }
        }
        RCLCPP_INFO(node_->get_logger(), "[决策切换] %s -> %s：%s", modeName(current_), modeName(w.mode),
            w.reason.c_str());
        if (current_ == MODE_AGGRESSIVE) {
            aggr_cooldown_until_ = now + seconds(tactical_tuning::aggressive_cooldown_s(c));
        }
        if (w.mode == MODE_AGGRESSIVE) {
            aggr_by_highland_ = w.aggr_by_highland;
            aggr_entry_ehl_ = s.enemy_on_highland_num;
            // Buff 还剩很多就直插，否则走己方隧道顺路刷 Buff
            aggr_route_ = (s.buff_known && s.buff_active &&
                s.buff_remaining_s > tactical_tuning::buff_skip_tunnel_s(c)) ?
                "aggr_direct" : "aggr_tunnel";
            RCLCPP_INFO(node_->get_logger(), "[决策] 激进路线 %s（Buff %s %ds）", aggr_route_.c_str(),
                s.buff_active ? "有" : "无", s.buff_remaining_s);
        }
        current_ = w.mode;
        mode_since_ = now;
        if (w.mode == MODE_CONSERVATIVE && s.buff_known &&
            (!s.buff_active || s.buff_remaining_s < tactical_tuning::buff_refresh_s(c))) {
            cons_trip_cooldown_until_ = now + seconds(c.param("cons_trip_cooldown_s"));
        }
        pending_ = MODE_NONE;
        reason_ = w.reason;
        center_case_ = w.center_case;
    }

    static std::string esc(const std::string & in)
    {
        std::string out;
        for (const char ch : in) {
            if (ch == '"' || ch == '\\') {out += '\\';}
            out += ch;
        }
        return out;
    }

    void publishDebug(const xi::TacticalState & s, Clock::time_point now, int cons_trip)
    {
        std::ostringstream os;
        os << "{\"mode\":" << current_ << ",\"mode_name\":\"" << xi::modeName(current_) << "\""
           << ",\"reason\":\"" << esc(reason_) << "\",\"center_case\":\"" << esc(center_case_) << "\""
           << ",\"dwell_s\":" << secs(now - mode_since_) << ",\"pending\":" << pending_
           << ",\"note\":\"" << esc(note_) << "\""
           << ",\"data_fresh\":" << (s.data_fresh ? "true" : "false")
           << ",\"source\":\"" << s.source << "\",\"stamp_age_s\":" << std::min(s.stamp_age_s, 999.0)
           << ",\"hp\":" << s.hp << ",\"virtual_state\":" << s.virtual_state << ",\"ammo\":" << s.ammo
           << ",\"remain_time\":" << s.remain_time
           << ",\"mid_zone_state\":" << s.mid_zone_state << ",\"mid_zone_name\":\""
           << xi::midZoneName(s.mid_zone_state) << "\""
           << ",\"center_ours\":" << s.center_ours << ",\"center_enemy\":" << s.center_enemy
           << ",\"center_owner\":" << s.center_owner
           << ",\"own_hl_owner\":" << s.own_hl_owner << ",\"enemy_hl_owner\":" << s.enemy_hl_owner
           << ",\"net_control_rate\":" << s.net_control_rate
           << ",\"enemy_on_highland_num\":" << s.enemy_on_highland_num
           << ",\"enemy_in_center_num\":" << s.enemy_in_center_num
           << ",\"our_score\":" << s.our_score << ",\"enemy_score\":" << s.enemy_score
           << ",\"buff_active\":" << (s.buff_active ? "true" : "false")
           << ",\"buff_remaining_s\":" << s.buff_remaining_s
           << ",\"aggr_route\":\"" << aggr_route_ << "\",\"cons_trip\":" << cons_trip << "}";
        std_msgs::msg::String msg;
        msg.data = os.str();
        debug_pub_->publish(msg);
    }

    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr debug_pub_;
    int current_ = xi::MODE_NONE;
    Clock::time_point mode_since_{};
    int pending_ = xi::MODE_NONE;
    Clock::time_point pending_since_{};
    std::string reason_ = "初始化";
    std::string center_case_;
    std::string note_;
    std::string aggr_route_ = "aggr_tunnel";
    bool self_latched_ = false;
    std::string self_reason_;
    Clock::time_point self_suppress_until_{};
    Clock::time_point aggr_cooldown_until_{};
    Clock::time_point cons_trip_cooldown_until_{};
    bool aggr_by_highland_ = false;
    int aggr_entry_ehl_ = -1;
    std::array<Clock::time_point, 5> fail_until_{};
};
}  // namespace action
