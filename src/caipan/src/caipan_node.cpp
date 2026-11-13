#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
#include <vector>
#include <nav_msgs/msg/odometry.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rm_decision_interfaces/msg/robot_status.hpp>
// 虚拟裁判系统（caipan）—— 从 hx_Sentry_2025/src/caipan 移植，2027 赛季补了 3v3 控制区。
// 作用：没有真裁判系统（实车串口）时，10Hz 往 /zhuanfa 发 RobotStatus，
//       再由 zhuanfa 转发到 /sentry/robot_status，供决策行为树订阅。
// 只用于仿真；实车串口 rm_serial_driver 不发控制区数据，新字段在实车上保持 msg 默认值（未知）。
// 字段分两类：
//  1) 旧字段（血量/剩余时间/热量以外的 robot_id/game_process/bullets_fired/视觉...）：直接读参数，
//     跟以前一样，ros2 param set 立即生效。
//  2) 3v3 控制区相关（RMUL 2027 规则手册 3.3.2/3.3.4/3.3.5）：裁判内部有状态，
//     每 100ms 按规则积分；对应参数是“初值/覆盖值”，ros2 param set 时覆盖当前状态，
//     之后继续按规则演化。实时值看 /sentry/robot_status 或本节点 1Hz 日志，
//     不要看 ros2 param get（那是你最后一次设的值）。
//     current_hp/remain_time/shooter_heat 也归这一类：复活/回血、比赛倒计时、死亡热量归零。
//  随时间变化的结算只在 game_process == 4（比赛中）进行；手动触发的事件（trigger_*、*_died）立即生效。
//  auto_sentry_zones=true 时（仿真模板默认开）：用本机位姿（/Odometry，zhuanfa 虚拟底盘里 odom 与 map 重合）
//     自动判定本机踩中央（算我方激活）、当前己方补给卡（回血/解除虚弱）、
//     进敌方补给禁区（>3s 黄牌）。隧道两卡位置未核验，禁止自动推断，仅保留手动 trigger。
//  rmul 默认只按 1Hz 采样发布归属/激活/当前补给卡；stamp 是消息时间，zone_stamp 是区域采样时间。
//  full 是作弊真值调试模式，不代表真实裁判接口。
//
// 带 (Double) 注释的是第二套代码新增的旧字段，默认值都取“不影响决策”的中性值。
// 定义默认参数值（全局作用域）
const uint8_t DEFAULT_ROBOT_ID = 7;  // 机器人ID
const uint16_t DEFAULT_CURRENT_HP = 400;  // 血量
const bool DEFAULT_FRIEND_COLCOR = true;  // 友方机器人颜色（红色为true，蓝色为false）
const int16_t DEFAULT_SELF_AIM = 1;  // 是否识别到目标（1=是，0=否）

const uint16_t DEFAULT_SHOOTER_HEAT = 50;  // 枪口热量
const uint16_t DEFAULT_REMAIN_TIME = 300;  // 剩余时间
const uint8_t DEFAULT_GAME_PROCESS = 1;  // 比赛进程
const uint8_t DEFAULT_HIT_WARNING = 0;  // 受击警告
const uint8_t DEFAULT_BASE_VIRTUAL_SHIELD = 100;  // 基地虚拟护盾
const uint8_t DEFAULT_RESURRECTION = 0;  // 复活状态
const uint16_t DEFAULT_OUTPOST_HP = 100;  // 己方前哨战血量
const uint16_t DEFAULT_ENEMY_OUTPOST_HP = 80;  // 敌方前哨战血量
const uint16_t DEFAULT_BULLETS_FIRED = 750;  // 剩余发弹量

// (Double) 第二套代码 RobotStatus 新增字段
const uint16_t DEFAULT_BASE_HP = 5000;  // (Double) 己方基地血量，CheckBase 用（<2000 才算被推）
const uint16_t DEFAULT_ENEMY_BASE_HP = 5000;  // (Double) 敌方基地血量
const uint16_t DEFAULT_REMAINING_ENERGY = 100;  // (Double) 剩余能量，CheckEnergy 用（==0 算虚弱）
const uint8_t DEFAULT_ENERGY_RUNE = 0;  // (Double) 己方能量机关符状态
const int16_t DEFAULT_MODE = 0;  // (Double) 视觉/自瞄模式，非0表示有敌人（CheckAim/IsAim/zhuiji 用）
const double DEFAULT_DISTANCE_3D = 0.0;  // (Double) 目标距离（米，CheckAim/zhuiji 用）
const uint8_t DEFAULT_RADAR_SET = 0;  // (Double) 雷达标记
const double DEFAULT_RADAR_X = 0.0;  // (Double) 雷达给的敌方X
const double DEFAULT_RADAR_Y = 0.0;  // (Double) 雷达给的敌方Y

//视觉消息
const float_t DEFAULT_VISION_X = 3.0; //目标X坐标
const float_t DEFAULT_VISION_Y = 3.0; //目标Y坐标
// (Double) 云台手标点
const double DEFAULT_EXT_X = 0.0;
const double DEFAULT_EXT_Y = 0.0;

// ---------------- RMUL 2027 3v3 规则数值（规则手册 3.1.3 / 3.3.2 / 3.3.4 / 3.3.5） ----------------
const int64_t DEFAULT_MAX_HP = 400;              // 哨兵上限血量
const double ZONE_PROGRESS_MAX = 5.0;            // 占领进度计满 5 = 控制，减到 0 = 失去控制
const double ZONE_PROGRESS_RATE = 1.0;           // 进度每秒 ±1
const double CONTROL_SCORE_INIT = 600.0;         // 开局控制度
const double CONTROL_LOSS_PER_ZONE = 1.0;        // 对方每控制一处，我方每秒 -1
const double CONTROL_LOSS_PER_DEATH = 10.0;      // 每战亡一台 -10
const double TUNNEL_BUFF_DURATION = 60.0;        // 隧道 1.5 倍冷却持续 60s
const double RESPAWN_BAR_STEP = 5.0;             // 首次战亡读条 5，之后每次 +5，每秒 +1
const double RESPAWN_HP_RATIO = 0.2;             // 复活后血量 = 上限 20%
const double RESPAWN_INVINCIBLE_S = 30.0;        // 复活后无敌 30s
const double HEAL_RATE_NORMAL = 0.25;            // 补给区回血 25% 上限血量/s
const double COMEBACK_DIFF_1 = 200.0;            // 控制度落后 >=200：读条 -33%，回血 33%/s
const double COMEBACK_DIFF_2 = 400.0;            // 控制度落后 >=400：读条 -50%，回血 50%/s
const int64_t GAME_RUNNING = 4;                  // game_process：4 = 比赛中
const int64_t GAME_SETTLE = 5;                   // game_process：5 = 结算

const double EPS = 1e-6;
// 归属编码与 RobotStatus.msg 一致
const uint8_t OWNER_NEUTRAL = 0;
const uint8_t OWNER_OURS = 1;
const uint8_t OWNER_ENEMY = 2;
const uint8_t OWNER_CONTESTED = 3;

class VirtualReferee : public rclcpp::Node
{
public:
  // 注意：节点名沿用 2025 版（原版就是这样写的），不要当成 zhuanfa 的转发节点
  VirtualReferee()
  : rclcpp::Node("zhuanfa_node")
  {
    declareLegacyParameters();
    declareZoneParameters();

    // 发布话题可配置：默认 /zhuanfa（配 zhuanfa 转发给行为树，2025 版就是这样）；
    // 直接喂行为树（例如 Gazebo 仿真、或者实车没接真裁判时）设成 /sentry/robot_status，
    // 就不用起 zhuanfa 了 —— 仿真里那个 zhuanfa 已经是"虚拟机器人"，
    // 会发 /map /tf /Odometry，在实车/Gazebo 里会和真定位抢话题，别乱起。
    const std::string output_topic = declare_parameter("output_topic", std::string("/zhuanfa"));
    publisher_ = create_publisher<rm_decision_interfaces::msg::RobotStatus>(output_topic, 10);

    loadInitialState();

    pose_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      get_parameter("pose_topic").as_string(), 10,
      [this](const nav_msgs::msg::Odometry::SharedPtr msg) {
        pose_x_ = msg->pose.pose.position.x;
        pose_y_ = msg->pose.pose.position.y;
        pose_time_ = std::chrono::steady_clock::now();
        have_pose_ = true;
      });

    // 参数全部声明完再挂回调，否则 declare 时也会进回调
    param_cb_ = add_on_set_parameters_callback(
      std::bind(&VirtualReferee::onSetParameters, this, std::placeholders::_1));

    last_tick_ = std::chrono::steady_clock::now();
    timer_ = create_wall_timer(std::chrono::milliseconds(100), [this]() {onTimer();});
    RCLCPP_INFO(get_logger(), "虚拟裁判已启动，输出话题 %s；控制区结算只在 game_process=4 时进行",
      output_topic.c_str());
  }

private:
  struct Zone
  {
    std::string key;     // 参数前缀：center / own_highland / enemy_highland
    const char * label;  // 日志里的中文名
    double ours = 0.0;   // 我方占领进度 0~5
    double enemy = 0.0;  // 敌方占领进度 0~5
    uint8_t controller = OWNER_NEUTRAL;  // 当前控制方（带回滞：到 5 才控制，到 0 才失去）
    bool ours_on = false;   // 本 tick 我方是否激活
    bool enemy_on = false;  // 本 tick 敌方是否激活
  };

  // ---------------- 参数声明 ----------------
  void declareLegacyParameters()
  {
    declare_parameter("robot_id", DEFAULT_ROBOT_ID);
    declare_parameter("current_hp", DEFAULT_CURRENT_HP);
    declare_parameter("friend_colcor", DEFAULT_FRIEND_COLCOR);
    declare_parameter("self_aim", DEFAULT_SELF_AIM);

    declare_parameter("shooter_heat", DEFAULT_SHOOTER_HEAT);
    declare_parameter("remain_time", DEFAULT_REMAIN_TIME);
    declare_parameter("game_process", DEFAULT_GAME_PROCESS);
    declare_parameter("hit_warning", DEFAULT_HIT_WARNING);
    declare_parameter("base_virtual_shield", DEFAULT_BASE_VIRTUAL_SHIELD);
    declare_parameter("resurrection", DEFAULT_RESURRECTION);
    declare_parameter("outpost_hp", DEFAULT_OUTPOST_HP);
    declare_parameter("enemy_outpost_hp", DEFAULT_ENEMY_OUTPOST_HP);
    declare_parameter("bullets_fired", DEFAULT_BULLETS_FIRED);

    // (Double) 第二套代码新增字段
    declare_parameter("base_hp", DEFAULT_BASE_HP);
    declare_parameter("enemy_base_hp", DEFAULT_ENEMY_BASE_HP);
    declare_parameter("remaining_energy", DEFAULT_REMAINING_ENERGY);
    declare_parameter("energy_rune", DEFAULT_ENERGY_RUNE);
    declare_parameter("mode", DEFAULT_MODE);
    declare_parameter("distance_3d", DEFAULT_DISTANCE_3D);
    declare_parameter("radar_set", DEFAULT_RADAR_SET);
    declare_parameter("radar_x", DEFAULT_RADAR_X);
    declare_parameter("radar_y", DEFAULT_RADAR_Y);

    // 目标X坐标
    declare_parameter("target_x", DEFAULT_VISION_X);
    // 目标Y坐标
    declare_parameter("target_y", DEFAULT_VISION_Y);
    // (Double) 云台手标点
    declare_parameter("ext_x", DEFAULT_EXT_X);
    declare_parameter("ext_y", DEFAULT_EXT_Y);
  }

  void declareZoneParameters()
  {
    // 三块控制区：ours/own/我方 与 enemy/敌方 都相对本机阵营，与红蓝无关
    zones_ = {
      Zone{"center", "中央"},
      Zone{"own_highland", "我方高地"},
      Zone{"enemy_highland", "敌方高地"}};
    for (const auto & z : zones_) {
      // 激活开关：该方是否有（非虚弱的）存活机器人踩在这块区的交互卡上
      declare_parameter(z.key + "_ours_on", false);
      declare_parameter(z.key + "_enemy_on", false);
      // 进度初值/覆盖值 0~5
      declare_parameter(z.key + "_ours_progress", 0);
      declare_parameter(z.key + "_enemy_progress", 0);
    }
    // 控制度初值/覆盖值 0~600
    declare_parameter("our_control_score", static_cast<int64_t>(CONTROL_SCORE_INIT));
    declare_parameter("enemy_control_score", static_cast<int64_t>(CONTROL_SCORE_INIT));
    // 控制度到 0 时自动把 game_process 置 5（结算），行为树会随之停下
    declare_parameter("end_game_on_zero_score", true);

    // 隧道增益：active=true 时剩余时间从 remaining_s（为 0 则 60）开始倒数，到 0 自动关
    declare_parameter("tunnel_buff_active", false);
    declare_parameter("tunnel_buff_remaining_s", 0);

    // 本机血量/复活
    declare_parameter("max_hp", DEFAULT_MAX_HP);
    declare_parameter("virtual_state", 0);         // 0 正常 / 1 虚弱
    declare_parameter("simulate_respawn", true);   // current_hp 在比赛中掉到 0 时按规则读条复活
    declare_parameter("on_own_supply", false);     // 本机正踩在己方补给区卡上：解除虚弱/无敌 + 回血

    // 裁判显式给出的高地敌人数（0~3）；255 = 裁判不给，让决策自己推断
    declare_parameter("enemy_on_highland_num", 255);
    // 中央控制区里的敌方机器人数（0~3）；255 = 未知（决策按重兵处理）
    declare_parameter("enemy_in_center_num", 255);

    // ---- 本机位姿自动判定（只在仿真用；实车 /Odometry 不在 map 系，别开）----
    declare_parameter("auto_sentry_zones", false);
    declare_parameter("pose_topic", std::string("/Odometry"));
    // 矩形 [xmin, xmax, ymin, ymax]，map 坐标系（rm_nav_bringup/map/map1：场地坐标 + 0.3），红方视角
    declare_parameter("own_supply_rect", std::vector<double>{0.3, 2.8, 6.3, 8.3});
    declare_parameter("center_rect", std::vector<double>{4.8, 7.8, 2.8, 5.8});
    declare_parameter("own_tunnel_card_rect", std::vector<double>{3.95, 4.8, 7.35, 8.3});
    declare_parameter("enemy_supply_rect", std::vector<double>{9.8, 12.3, 0.3, 2.3});
    declare_parameter("activation_hold_s", 2.0);   // 离开交互卡后激活还保持 2s（规则手册 3.3.5 提示）
    declare_parameter("tunnel_window_s", 3.0);     // 兼容保留；自动隧道推断禁用

    // 控制度在所有模式独立发布；未允许的字段保持 msg 未知默认值。
    //   rmul       1Hz 采样保持三块归属/激活及本机当前补给卡，无进度/人数/虚弱/隧道真值
    //   full       10Hz 作弊真值模式：含进度/人数/虚弱/隧道倒计时，仅内部调试
    //   owner_only 仅中央归属的降级调试；none 不发区域观测
    declare_parameter("zone_report_mode", std::string("rmul"));
    // true = 暂停发布（zhuanfa 会继续转发最后一条，stamp 不再更新），用来测“数据停更”
    declare_parameter("pause_publish", false);

    // 一次性触发器：ros2 param set 成 true 即执行一次，随后自动复位为 false
    declare_parameter("trigger_tunnel_buff", false);  // 立即获得 60s 隧道增益
    declare_parameter("clear_weak", false);           // 立即解除虚弱和无敌
    declare_parameter("enemy_robot_died", false);     // 击杀一台敌方：敌方控制度 -10
    declare_parameter("ally_robot_died", false);      // 我方队友（非本机）战亡：我方控制度 -10
    declare_parameter("reset_zones", false);          // 进度/归属清零、控制度回 600、战亡次数清零
  }

  int64_t getInt(const std::string & name) const {return get_parameter(name).as_int();}
  bool getBool(const std::string & name) const {return get_parameter(name).as_bool();}

  void loadInitialState()
  {
    for (auto & z : zones_) {
      z.ours = static_cast<double>(getInt(z.key + "_ours_progress"));
      z.enemy = static_cast<double>(getInt(z.key + "_enemy_progress"));
      updateController(z);
    }
    our_score_ = static_cast<double>(getInt("our_control_score"));
    enemy_score_ = static_cast<double>(getInt("enemy_control_score"));
    max_hp_ = static_cast<double>(getInt("max_hp"));
    hp_ = static_cast<double>(getInt("current_hp"));
    remain_time_s_ = static_cast<double>(getInt("remain_time"));
    shooter_heat_ = static_cast<uint16_t>(getInt("shooter_heat"));
    alive_ = hp_ > 0.0;
    weak_ = getInt("virtual_state") == 1;
    setBuffFromParams(getBool("tunnel_buff_active"), getInt("tunnel_buff_remaining_s"));
  }

  // ---------------- 参数回调：只做校验和登记，真正生效放到定时器里（回调里不能再 set 参数） ----------------
  rcl_interfaces::msg::SetParametersResult onSetParameters(
    const std::vector<rclcpp::Parameter> & params)
  {
    rcl_interfaces::msg::SetParametersResult result;
    result.successful = true;
    for (const auto & p : params) {
      const std::string reason = validate(p);
      if (!reason.empty()) {
        result.successful = false;
        result.reason = p.get_name() + ": " + reason;
        return result;
      }
    }
    if (!self_setting_) {
      for (const auto & p : params) {
        pending_.push_back(p);
      }
    }
    return result;
  }

  static bool endsWith(const std::string & s, const std::string & suffix)
  {
    return s.size() >= suffix.size() && s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
  }

  std::string validate(const rclcpp::Parameter & p) const
  {
    const auto & n = p.get_name();
    const auto in_range = [&p](int64_t lo, int64_t hi) {
        return p.get_type() != rclcpp::ParameterType::PARAMETER_INTEGER ||
               (p.as_int() >= lo && p.as_int() <= hi);
      };
    if (endsWith(n, "_progress") && !in_range(0, 5)) {return "进度范围 0~5";}
    if (endsWith(n, "_control_score") && !in_range(0, 600)) {return "控制度范围 0~600";}
    if (n == "tunnel_buff_remaining_s" && !in_range(0, 60)) {return "隧道增益剩余 0~60 秒";}
    if (n == "virtual_state" && !in_range(0, 1)) {return "0 正常 / 1 虚弱";}
    if (n == "max_hp" && !in_range(1, 65535)) {return "上限血量需 >0";}
    if (n == "current_hp" && !in_range(0, 65535)) {return "血量需 >=0";}
    if ((n == "remain_time" || n == "shooter_heat") && !in_range(0, 65535)) {return "范围 0~65535";}
    if ((n == "enemy_on_highland_num" || n == "enemy_in_center_num") &&
      !(in_range(0, 3) || in_range(255, 255)))
    {
      return "0~3，或 255 表示未知";
    }
    if (endsWith(n, "_rect") &&
      (p.get_type() != rclcpp::ParameterType::PARAMETER_DOUBLE_ARRAY || p.as_double_array().size() != 4))
    {
      return "需要 4 个小数 [xmin, xmax, ymin, ymax]";
    }
    if (n == "zone_report_mode") {
      const auto m = p.as_string();
      if (m != "rmul" && m != "full" && m != "owner_only" && m != "none") {
        return "只能是 rmul / full / owner_only / none";
      }
    }
    return "";
  }

  Zone * findZone(const std::string & name)
  {
    for (auto & z : zones_) {
      if (name.rfind(z.key + "_", 0) == 0) {return &z;}
    }
    return nullptr;
  }

  void applyPendingOverrides()
  {
    const auto pending = std::move(pending_);
    pending_.clear();
    for (const auto & p : pending) {
      const auto & n = p.get_name();
      const bool trigger_on = p.get_type() == rclcpp::ParameterType::PARAMETER_BOOL && p.as_bool();

      if (endsWith(n, "_progress")) {
        Zone * z = findZone(n);
        if (z == nullptr) {continue;}
        (endsWith(n, "_ours_progress") ? z->ours : z->enemy) = static_cast<double>(p.as_int());
        updateController(*z);
        RCLCPP_INFO(get_logger(), "[覆盖] %s = %ld", n.c_str(), p.as_int());
      } else if (n == "our_control_score") {
        our_score_ = static_cast<double>(p.as_int());
      } else if (n == "enemy_control_score") {
        enemy_score_ = static_cast<double>(p.as_int());
      } else if (n == "tunnel_buff_active") {
        setBuffFromParams(p.as_bool(), getInt("tunnel_buff_remaining_s"));
      } else if (n == "tunnel_buff_remaining_s") {
        setBuffFromParams(p.as_int() > 0, p.as_int());
      } else if (n == "max_hp") {
        max_hp_ = static_cast<double>(p.as_int());
        hp_ = std::min(hp_, max_hp_);
      } else if (n == "current_hp") {
        hp_ = static_cast<double>(p.as_int());
        if (hp_ > 0.0 && !alive_) {
          alive_ = true;
          RCLCPP_INFO(get_logger(), "[复活] 手动设置血量 %.0f，跳过读条", hp_);
        }
      } else if (n == "remain_time") {
        remain_time_s_ = static_cast<double>(p.as_int());
      } else if (n == "shooter_heat") {
        shooter_heat_ = static_cast<uint16_t>(p.as_int());
      } else if (n == "virtual_state") {
        weak_ = p.as_int() == 1;
        if (!weak_) {invincible_s_ = 0.0;}
      } else if (n == "trigger_tunnel_buff" && trigger_on) {
        buff_remaining_s_ = TUNNEL_BUFF_DURATION;
        RCLCPP_INFO(get_logger(), "[隧道] 触发 1.5 倍冷却增益，持续 %.0fs", TUNNEL_BUFF_DURATION);
        resets_.insert(n);
      } else if (n == "clear_weak" && trigger_on) {
        clearWeak("手动 clear_weak");
        resets_.insert(n);
      } else if (n == "enemy_robot_died" && trigger_on) {
        enemy_score_ = std::max(0.0, enemy_score_ - CONTROL_LOSS_PER_DEATH);
        RCLCPP_INFO(get_logger(), "[战亡] 敌方一台战亡，敌方控制度 -%.0f -> %.0f",
          CONTROL_LOSS_PER_DEATH, enemy_score_);
        resets_.insert(n);
      } else if (n == "ally_robot_died" && trigger_on) {
        our_score_ = std::max(0.0, our_score_ - CONTROL_LOSS_PER_DEATH);
        RCLCPP_INFO(get_logger(), "[战亡] 我方队友战亡，我方控制度 -%.0f -> %.0f",
          CONTROL_LOSS_PER_DEATH, our_score_);
        resets_.insert(n);
      } else if (n == "reset_zones" && trigger_on) {
        for (auto & z : zones_) {
          z.ours = z.enemy = 0.0;
          z.controller = OWNER_NEUTRAL;
        }
        our_score_ = enemy_score_ = CONTROL_SCORE_INIT;
        deaths_ = 0;
        RCLCPP_INFO(get_logger(), "[重置] 控制区全部中立，双方控制度 %.0f", CONTROL_SCORE_INIT);
        resets_.insert(n);
      }
    }
  }

  // 一次性触发器执行完复位成 false，方便下次再 set true
  void resetTriggers()
  {
    if (resets_.empty()) {return;}
    self_setting_ = true;
    for (const auto & n : resets_) {
      set_parameter(rclcpp::Parameter(n, false));
    }
    self_setting_ = false;
    resets_.clear();
  }

  void setBuffFromParams(bool active, int64_t remaining_s)
  {
    if (!active) {
      buff_remaining_s_ = 0.0;
    } else {
      buff_remaining_s_ = remaining_s > 0 ?
        std::min(static_cast<double>(remaining_s), TUNNEL_BUFF_DURATION) : TUNNEL_BUFF_DURATION;
    }
  }

  // ---------------- 规则结算 ----------------

  // 控制方切换（带回滞）：进度计满 5 获得控制，减到 0 失去控制
  void updateController(Zone & z)
  {
    const uint8_t before = z.controller;
    if (z.controller == OWNER_OURS && z.ours <= EPS) {z.controller = OWNER_NEUTRAL;}
    if (z.controller == OWNER_ENEMY && z.enemy <= EPS) {z.controller = OWNER_NEUTRAL;}
    if (z.controller == OWNER_NEUTRAL) {
      if (z.ours >= ZONE_PROGRESS_MAX - EPS) {
        z.controller = OWNER_OURS;
      } else if (z.enemy >= ZONE_PROGRESS_MAX - EPS) {
        z.controller = OWNER_ENEMY;
      }
    }
    if (before != z.controller) {
      RCLCPP_INFO(get_logger(), "[控制区] %s：%s -> %s", z.label, ownerName(before),
        ownerName(z.controller));
    }
  }

  // 规则手册 3.3.4.1：
  //  - 仅一方激活、另一方进度为 0：该方进度 +1/s
  //  - 仅一方激活、另一方进度不为 0：先把另一方进度 -1/s（要先“拆掉”对方进度才能涨自己的）
  //  - 双方都激活：进度冻结
  //  - 双方都不激活且非中立（有人控制）：双方进度都 -1/s；中立区无人时进度保持
  void updateZone(Zone & z, double dt)
  {
    const double step = ZONE_PROGRESS_RATE * dt;
    if (z.ours_on && !z.enemy_on) {
      if (z.enemy > EPS) {z.enemy -= step;} else {z.ours += step;}
    } else if (z.enemy_on && !z.ours_on) {
      if (z.ours > EPS) {z.ours -= step;} else {z.enemy += step;}
    } else if (!z.ours_on && !z.enemy_on && z.controller != OWNER_NEUTRAL) {
      z.ours -= step;
      z.enemy -= step;
    }
    for (double * v : {&z.ours, &z.enemy}) {
      if (*v < EPS) {*v = 0.0;}
      if (*v > ZONE_PROGRESS_MAX - EPS) {*v = ZONE_PROGRESS_MAX;}
    }
    updateController(z);
  }

  int controlledBy(uint8_t side) const
  {
    return static_cast<int>(std::count_if(zones_.begin(), zones_.end(),
             [side](const Zone & z) {return z.controller == side;}));
  }

  // 控制度落后多少就给多少翻盘补偿（规则手册 3.3.4.2）；返回 0 / 1 / 2 档
  int comebackLevel() const
  {
    const double behind = enemy_score_ - our_score_;
    if (behind >= COMEBACK_DIFF_2) {return 2;}
    if (behind >= COMEBACK_DIFF_1) {return 1;}
    return 0;
  }

  void updateScores(double dt)
  {
    our_score_ -= CONTROL_LOSS_PER_ZONE * controlledBy(OWNER_ENEMY) * dt;
    enemy_score_ -= CONTROL_LOSS_PER_ZONE * controlledBy(OWNER_OURS) * dt;
    our_score_ = std::clamp(our_score_, 0.0, CONTROL_SCORE_INIT);
    enemy_score_ = std::clamp(enemy_score_, 0.0, CONTROL_SCORE_INIT);
  }

  void clearWeak(const char * why)
  {
    if (weak_ || invincible_s_ > 0.0) {
      RCLCPP_INFO(get_logger(), "[复活] 虚弱/无敌解除（%s）", why);
    }
    weak_ = false;
    invincible_s_ = 0.0;
  }

  // 先处理死亡边沿，再计算本机区域激活/补给，避免死亡当帧仍激活。
  void handleDeath()
  {
    if (alive_ && hp_ <= EPS) {
      alive_ = false;
      ++deaths_;
      respawn_progress_ = 0.0;
      weak_ = false;
      invincible_s_ = 0.0;
      shooter_heat_ = 0;
      our_score_ = std::max(0.0, our_score_ - CONTROL_LOSS_PER_DEATH);
      RCLCPP_WARN(get_logger(), "[战亡] 本机第 %d 次战亡，我方控制度 -%.0f -> %.0f%s", deaths_,
        CONTROL_LOSS_PER_DEATH, our_score_, getBool("simulate_respawn") ? "，开始读条" : "");
    }

  }

  // 本机战亡 -> 读条复活 -> 20% 血 + 30s 无敌 + 虚弱 -> 当前补给卡解除
  void updateLife(double dt)
  {
    if (!alive_) {
      if (!getBool("simulate_respawn")) {return;}
      respawn_progress_ += dt;
      if (respawn_progress_ >= respawnNeeded() - EPS) {
        alive_ = true;
        hp_ = std::round(max_hp_ * RESPAWN_HP_RATIO);
        weak_ = true;
        invincible_s_ = RESPAWN_INVINCIBLE_S;
        RCLCPP_WARN(get_logger(), "[复活] 读条完成，血量 %.0f，无敌 %.0fs，进入虚弱（需回己方补给区刷卡）",
          hp_, RESPAWN_INVINCIBLE_S);
      }
      return;
    }

    invincible_s_ = std::max(0.0, invincible_s_ - dt);
    if (getBool("on_own_supply") || sentry_supply_current_) {
      clearWeak("己方补给区刷卡");
      const double rates[] = {HEAL_RATE_NORMAL, 0.33, 0.50};
      if (hp_ < max_hp_) {
        hp_ = std::min(max_hp_, hp_ + rates[comebackLevel()] * max_hp_ * dt);
      }
    }
  }

  double respawnNeeded() const
  {
    const double cut[] = {0.0, 0.33, 0.50};
    // 开赛前血量就是 0 的话 deaths_ 还没计数，按首次战亡算
    return RESPAWN_BAR_STEP * std::max(deaths_, 1) * (1.0 - cut[comebackLevel()]);
  }

  static bool inRect(const std::vector<double> & r, double x, double y)
  {
    return r.size() == 4 && x >= r[0] && x <= r[1] && y >= r[2] && y <= r[3];
  }

  // 本机位姿 -> 当前补给卡/中央；没有历史轨迹，不声称可重建卡顿期间刷卡历史。
  void updateSentryZones(std::chrono::steady_clock::time_point now)
  {
    const bool pose_ok = getBool("auto_sentry_zones") && have_pose_ &&
      std::chrono::duration<double>(now - pose_time_).count() < 1.0;
    const double hold = get_parameter("activation_hold_s").as_double();
    const auto in = [&](const char * rect) {
        return pose_ok && inRect(get_parameter(rect).as_double_array(), pose_x_, pose_y_);
      };
    const bool in_supply = in("own_supply_rect");
    const bool in_center = in("center_rect");
    sentry_supply_current_ = in_supply;
    // 手动模式的 on_own_supply 是显式当前卡输入；自动模式位姿过期则未知。
    supply_rfid_ = getBool("on_own_supply") ? 1 :
      (!getBool("auto_sentry_zones") ? 0 : (pose_ok ? (in_supply ? 1 : 0) : 255));
    in_enemy_supply_ = in("enemy_supply_rect");

    // 交互卡离开后激活保持 hold 秒
    const auto held = [&](bool inside, std::chrono::steady_clock::time_point & last) {
        if (inside) {last = now;}
        return inside || (pose_ok && std::chrono::duration<double>(now - last).count() <= hold &&
               last != std::chrono::steady_clock::time_point{});
      };
    const bool supply_active = in_supply;  // 补给只看当前卡，不使用离卡保持
    const bool center_active = held(in_center, last_in_center_);
    if (supply_active != sentry_supply_active_ || center_active != sentry_center_active_) {
      RCLCPP_INFO(get_logger(), "[自动] 本机位置 (%.2f, %.2f)：补给区=%s 中央=%s", pose_x_, pose_y_,
        supply_active ? "是" : "否", center_active ? "是" : "否");
    }
    sentry_supply_active_ = supply_active;
    sentry_center_active_ = center_active;

    // 禁用自动隧道触发：补给卡并非已核验的第一张隧道卡，现有配置仅有一张隧道卡。
    // 不猜测两卡坐标/身份；own_tunnel_card_rect、tunnel_window_s 暂留作兼容参数。
    // 内部规则试验请显式 trigger_tunnel_buff，不把此真值当成 RMUL 可观测数据。
  }

  // 敌方补给禁区（规则手册 R45）：停留 >3s 黄牌，之后每 10s 一张；黄牌扣当前上限血量 15%
  void updateForbiddenZone(std::chrono::steady_clock::time_point now, double dt)
  {
    if (!in_enemy_supply_ || !alive_) {
      forbidden_s_ = 0.0;
      next_card_at_s_ = 3.0;
      return;
    }
    forbidden_s_ += dt;
    if (forbidden_s_ > next_card_at_s_) {
      const double cut = max_hp_ * 0.15;
      hp_ = hp_ > cut ? hp_ - cut : 1.0;
      next_card_at_s_ += 10.0;
      RCLCPP_WARN(get_logger(), "[判罚] 本机在敌方补给禁区停留 %.1fs，黄牌：扣 %.0f 血 -> %.0f",
        forbidden_s_, cut, hp_);
    }
    (void)now;
  }

  void checkGameOver()
  {
    const bool zero_score = getBool("end_game_on_zero_score") &&
      (our_score_ <= EPS || enemy_score_ <= EPS);
    if (remain_time_s_ > EPS && !zero_score) {return;}
    // 仅宣布结算：同分需要其他裁判条件，不伪造赢家。
    RCLCPP_WARN(get_logger(), "[结算] %s；控制度我方 %.1f / 敌方 %.1f，未推断同分胜者",
      remain_time_s_ <= EPS ? "比赛倒计时归零" : "控制度归零", our_score_, enemy_score_);
    running_ = false;
    self_setting_ = true;
    set_parameter(rclcpp::Parameter("game_process", GAME_SETTLE));
    self_setting_ = false;
  }

  // ---------------- 定时器 ----------------
  void onTimer()
  {
    const auto tick_now = std::chrono::steady_clock::now();
    double remaining_dt = std::max(0.0,
      std::chrono::duration<double>(tick_now - last_tick_).count());
    last_tick_ = tick_now;

    applyPendingOverrides();
    running_ = getInt("game_process") == GAME_RUNNING;
    if (running_) {handleDeath();}
    updateSentryZones(tick_now);
    if (running_) {checkGameOver();}
    // 不再截断丢弃 dt；最多 0.1s 小步积分。这里只能用最新输入作零阶保持估计，
    // 无法重建阻塞期间真实的参数/位姿/刷卡历史；倒计时仍消耗实际经过时间。
    while (running_ && remaining_dt > EPS) {
      const double dt = std::min({remaining_dt, 0.1, remain_time_s_});
      for (auto & z : zones_) {
        z.ours_on = getBool(z.key + "_ours_on");
        z.enemy_on = getBool(z.key + "_enemy_on");
      }
      zones_[0].ours_on = zones_[0].ours_on || (sentry_center_active_ && alive_ && !weak_);
      for (auto & z : zones_) {updateZone(z, dt);}
      updateScores(dt);
      buff_remaining_s_ = std::max(0.0, buff_remaining_s_ - dt);
      updateLife(dt);
      updateForbiddenZone(tick_now, dt);
      remain_time_s_ = std::max(0.0, remain_time_s_ - dt);
      remaining_dt -= dt;
      checkGameOver();
    }
    // 发布当前激活，避免复活/解除虚弱发生在最后小步时仍残留旧状态。
    for (auto & z : zones_) {
      z.ours_on = getBool(z.key + "_ours_on");
      z.enemy_on = getBool(z.key + "_enemy_on");
    }
    zones_[0].ours_on = zones_[0].ours_on || (sentry_center_active_ && alive_ && !weak_);
    resetTriggers();

    if (!getBool("pause_publish")) {
      publisher_->publish(buildMessage());
    }
    logSummary();
  }

  static uint8_t ownerOf(const Zone & z)
  {
    return z.controller;  // 激活双方争夺不覆盖回滞控制方，归属仅 0/1/2
  }

  static uint8_t activationOf(const Zone & z)
  {
    return static_cast<uint8_t>((z.ours_on ? 1 : 0) | (z.enemy_on ? 2 : 0));
  }

  static int8_t progressOut(double v) {return static_cast<int8_t>(std::floor(v + EPS));}

  rm_decision_interfaces::msg::RobotStatus buildMessage()
  {
    auto message = rm_decision_interfaces::msg::RobotStatus();
    message.robot_id = static_cast<uint8_t>(getInt("robot_id"));
    message.current_hp = static_cast<uint16_t>(std::lround(hp_));
    message.friend_colcor = getBool("friend_colcor");
    message.self_aim = static_cast<uint8_t>(getInt("self_aim"));

    message.shooter_heat = shooter_heat_;
    message.remain_time = static_cast<uint16_t>(std::ceil(std::max(0.0, remain_time_s_ - EPS)));
    message.game_process = static_cast<uint8_t>(getInt("game_process"));
    message.hit_warning = static_cast<uint8_t>(getInt("hit_warning"));
    message.base_virtual_shield = static_cast<uint8_t>(getInt("base_virtual_shield"));
    message.resurrection = static_cast<uint8_t>(getInt("resurrection"));
    message.outpost_hp = static_cast<uint16_t>(getInt("outpost_hp"));
    message.enemy_outpost_hp = static_cast<uint16_t>(getInt("enemy_outpost_hp"));
    message.bullets_fired = static_cast<uint16_t>(getInt("bullets_fired"));

    // (Double) 第二套代码行为树要用到的视觉/基地/能量字段
    message.base_hp = static_cast<uint16_t>(getInt("base_hp"));
    message.enemy_base_hp = static_cast<uint16_t>(getInt("enemy_base_hp"));
    message.remaining_energy = static_cast<uint16_t>(getInt("remaining_energy"));
    message.energy_rune = static_cast<uint8_t>(getInt("energy_rune"));
    message.mode = static_cast<int16_t>(getInt("mode"));
    message.distance_3d = get_parameter("distance_3d").as_double();
    message.radar_set = static_cast<uint8_t>(getInt("radar_set"));
    message.radar_x = get_parameter("radar_x").as_double();
    message.radar_y = get_parameter("radar_y").as_double();
    message.ext_x = get_parameter("ext_x").as_double();
    message.ext_y = get_parameter("ext_y").as_double();

    const auto target_x = static_cast<float_t>(get_parameter("target_x").as_double());
    const auto target_y = static_cast<float_t>(get_parameter("target_y").as_double());
    message.target_x = target_x;
    message.target_y = target_y;
    // 2025 版就是把 target_x/target_y 写进 aim_x/aim_y，第二套代码行为树读的也是 aim_x/aim_y
    message.aim_x = target_x;
    message.aim_y = target_y;

    // ---- 3v3 控制区（msg 默认值就是“未知”，没填的字段保持未知）----
    const std::string mode = get_parameter("zone_report_mode").as_string();
    const Zone & center = zones_[0];
    const Zone & own_hl = zones_[1];
    const Zone & enemy_hl = zones_[2];
    message.stamp = now();
    message.our_control_score = static_cast<uint16_t>(std::lround(our_score_));
    message.enemy_control_score = static_cast<uint16_t>(std::lround(enemy_score_));
    if (mode == "rmul") {
      // RMUC 遗留量未映射到 RMUL：0 仅表示不适用/未映射，绝非已观测零值。
      message.base_hp = message.enemy_base_hp = 0;
      message.outpost_hp = message.enemy_outpost_hp = 0;
      message.base_virtual_shield = 0;
      message.energy_rune = 0;
      message.remaining_energy = 0;
      message.resurrection = 0;
      message.radar_set = 0;
      message.radar_x = message.radar_y = 0.0;
      message.ext_x = message.ext_y = 0.0;
      // self_aim/mode/aim/target/distance_3d 属于独立视觉仿真，不是裁判观测。
      const auto sample_now = std::chrono::steady_clock::now();
      if (!have_zone_sample_ ||
        std::chrono::duration<double>(sample_now - last_zone_sample_).count() >= 1.0)
      {
        sampled_zones_ = zones_;
        // 官方本机 RFID 为 3Hz；此模拟器保守降采样至 1Hz，与 zone_stamp 一致。
        sampled_supply_rfid_ = supply_rfid_;
        zone_stamp_ = message.stamp;
        last_zone_sample_ = sample_now;
        have_zone_sample_ = true;
      }
      message.center_owner = ownerOf(sampled_zones_[0]);
      message.own_highland_owner = ownerOf(sampled_zones_[1]);
      message.enemy_highland_owner = ownerOf(sampled_zones_[2]);
      message.center_activation = activationOf(sampled_zones_[0]);
      message.own_highland_activation = activationOf(sampled_zones_[1]);
      message.enemy_highland_activation = activationOf(sampled_zones_[2]);
      message.own_supply_rfid = sampled_supply_rfid_;
      message.zone_stamp = zone_stamp_;
    }
    if (mode == "full") {
      message.center_ours_progress = progressOut(center.ours);
      message.center_enemy_progress = progressOut(center.enemy);
      message.own_highland_ours_progress = progressOut(own_hl.ours);
      message.own_highland_enemy_progress = progressOut(own_hl.enemy);
      message.enemy_highland_ours_progress = progressOut(enemy_hl.ours);
      message.enemy_highland_enemy_progress = progressOut(enemy_hl.enemy);
      message.own_highland_owner = ownerOf(own_hl);
      message.enemy_highland_owner = ownerOf(enemy_hl);
    }
    if (mode == "full" || mode == "owner_only") {
      message.center_owner = ownerOf(center);
      message.zone_stamp = message.stamp;
    }
    if (mode == "full") {
      message.center_activation = activationOf(center);
      message.own_highland_activation = activationOf(own_hl);
      message.enemy_highland_activation = activationOf(enemy_hl);
      message.own_supply_rfid = supply_rfid_;
      message.tunnel_buff_active = buff_remaining_s_ > EPS ? 1 : 0;
      message.tunnel_buff_remaining_s = static_cast<uint16_t>(std::ceil(buff_remaining_s_ - EPS));
      message.virtual_state = weak_ ? 1 : 0;
      message.enemy_on_highland_num = static_cast<uint8_t>(getInt("enemy_on_highland_num"));
      message.enemy_in_center_num = static_cast<uint8_t>(getInt("enemy_in_center_num"));
    }
    return message;
  }

  std::string poseText() const
  {
    if (!get_parameter("auto_sentry_zones").as_bool()) {return "";}
    if (!have_pose_) {return " | 位置未知";}
    char buf[96];
    std::snprintf(buf, sizeof(buf), " | 位置(%.2f,%.2f)%s%s%s", pose_x_, pose_y_,
      sentry_supply_active_ ? "[补给区]" : "", sentry_center_active_ ? "[中央]" : "",
      in_enemy_supply_ ? "[敌方补给禁区!]" : "");
    return buf;
  }

  static const char * ownerName(uint8_t owner)
  {
    switch (owner) {
      case OWNER_NEUTRAL: return "中立";
      case OWNER_OURS: return "我方";
      case OWNER_ENEMY: return "敌方";
      case OWNER_CONTESTED: return "争夺";
      default: return "未知";
    }
  }

  void logSummary()
  {
    char zones_text[512];
    int len = 0;
    for (const auto & z : zones_) {
      len += std::snprintf(zones_text + len, sizeof(zones_text) - len,
        "%s 我%.1f%s/敌%.1f%s[%s] ", z.label, z.ours, z.ours_on ? "*" : "", z.enemy,
        z.enemy_on ? "*" : "", ownerName(ownerOf(z)));
    }
    const int ours = controlledBy(OWNER_OURS);
    const int enemy = controlledBy(OWNER_ENEMY);
    const char * life = !alive_ ? "战亡读条" : (weak_ ? "虚弱" : "正常");
    RCLCPP_INFO_THROTTLE(get_logger(), *get_clock(), 1000,
      "%s| 净控制 %+d（我方-%d/s 敌方-%d/s）| 控制度 我%.0f 敌%.0f | 隧道Buff %.0fs | "
      "本机 %s HP %.0f/%.0f 无敌%.0fs%s%s%s",
      zones_text, ours - enemy, enemy, ours, our_score_, enemy_score_, buff_remaining_s_,
      life, hp_, max_hp_, invincible_s_, poseText().c_str(),
      running_ ? "" : " | 比赛未开始(game_process!=4)，不结算",
      getBool("pause_publish") ? " | 已暂停发布" : "");
  }

  rclcpp::Publisher<rm_decision_interfaces::msg::RobotStatus>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  OnSetParametersCallbackHandle::SharedPtr param_cb_;
  std::chrono::steady_clock::time_point last_tick_;

  std::vector<rclcpp::Parameter> pending_;  // 待生效的参数覆盖
  std::set<std::string> resets_;            // 待复位的一次性触发器
  bool self_setting_ = false;               // 自己 set 参数时不当成外部覆盖

  std::vector<Zone> zones_;
  double our_score_ = CONTROL_SCORE_INIT;
  double enemy_score_ = CONTROL_SCORE_INIT;
  double buff_remaining_s_ = 0.0;
  double max_hp_ = static_cast<double>(DEFAULT_MAX_HP);
  double hp_ = 0.0;
  double remain_time_s_ = DEFAULT_REMAIN_TIME;
  uint16_t shooter_heat_ = DEFAULT_SHOOTER_HEAT;
  std::vector<Zone> sampled_zones_;
  bool have_zone_sample_ = false;
  std::chrono::steady_clock::time_point last_zone_sample_{};
  builtin_interfaces::msg::Time zone_stamp_{};
  uint8_t supply_rfid_ = 255;
  uint8_t sampled_supply_rfid_ = 255;
  bool alive_ = true;
  bool weak_ = false;
  double invincible_s_ = 0.0;
  int deaths_ = 0;
  double respawn_progress_ = 0.0;
  bool running_ = false;

  // 本机位姿自动判定
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr pose_sub_;
  bool have_pose_ = false;
  double pose_x_ = 0.0;
  double pose_y_ = 0.0;
  std::chrono::steady_clock::time_point pose_time_{};
  std::chrono::steady_clock::time_point last_in_center_{};
  bool sentry_supply_active_ = false;
  bool sentry_supply_current_ = false;
  bool sentry_center_active_ = false;
  bool in_enemy_supply_ = false;
  double forbidden_s_ = 0.0;
  double next_card_at_s_ = 3.0;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<VirtualReferee>());
  rclcpp::shutdown();
  return 0;
}

/*
启动命令：传入参数；
ros2 run caipan caipan_node \
  --ros-args \
  -p robot_id:=7 \
  -p current_hp:=400 \
  -p friend_colcor:=true \
  -p self_aim:=0 \
  -p shooter_heat:=50 \
  -p remain_time:=200 \
  -p game_process:=4 \
  -p hit_warning:=0 \
  -p base_virtual_shield:=100 \
  -p resurrection:=0 \
  -p outpost_hp:=100 \
  -p enemy_outpost_hp:=80 \
  -p bullets_fired:=700 \
  -p target_x:=3.0 \
  -p target_y:=3.0

第二套代码行为树额外会读到的字段（想模拟“看到敌人”就带上 mode / distance_3d / aim_*）：
  -p mode:=1 -p distance_3d:=2.0 -p target_x:=1.5 -p target_y:=0.5
  -p base_hp:=1500 -p remaining_energy:=0

运行中修改状态（节点默认名为 /zhuanfa_node）：
ros2 param set /zhuanfa_node game_process 4
ros2 param set /zhuanfa_node current_hp 400
ros2 param set /zhuanfa_node bullets_fired 100

3v3 控制区（只在 game_process=4 时结算；参数模板见 caipan/config/caipan_3v3.yaml）：
ros2 param set /zhuanfa_node center_enemy_on true          # 敌方踩中央
ros2 param set /zhuanfa_node center_ours_on true           # 我方也踩 -> 争夺、进度冻结
ros2 param set /zhuanfa_node center_enemy_progress 2       # 直接把敌方中央进度改成 2
ros2 param set /zhuanfa_node own_highland_enemy_on true    # 敌方上我方高地
ros2 param set /zhuanfa_node trigger_tunnel_buff true      # 立刻拿 60s 隧道增益
ros2 param set /zhuanfa_node current_hp 0                  # 本机战亡 -> 读条 -> 复活后虚弱
ros2 param set /zhuanfa_node on_own_supply true            # 到己方补给区：解除虚弱 + 回血
ros2 param set /zhuanfa_node enemy_robot_died true         # 击杀一台敌方，敌方控制度 -10
ros2 param set /zhuanfa_node pause_publish true            # 模拟裁判数据停更
ros2 param set /zhuanfa_node zone_report_mode owner_only   # 模拟裁判只给中央归属
ros2 param set /zhuanfa_node reset_zones true              # 场景之间重置
ros2 param set /zhuanfa_node enemy_in_center_num 1         # 中央只有 1 台敌人（决策才会强冲敌控中央）
ros2 param set /zhuanfa_node auto_sentry_zones false       # 关掉本机位姿自动判定，全部手动
查看：ros2 topic echo /sentry/robot_status（完整链路）或本节点 1Hz 日志（带 * 的是正在激活的一方）

直接喂行为树（不起 zhuanfa，实车没接真裁判 / Gazebo 仿真都用这个）。
不要在完整仿真链路中直接发布到 /sentry/robot_status，否则会和 zhuanfa 转发器冲突：
ros2 run caipan caipan_node \
  --ros-args -p output_topic:=/sentry/robot_status \
  -p game_process:=4 -p current_hp:=400 -p bullets_fired:=100
*/