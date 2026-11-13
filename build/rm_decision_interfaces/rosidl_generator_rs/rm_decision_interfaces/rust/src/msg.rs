#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to rm_decision_interfaces__msg__AllRobotHP
/// v1.6 0x0003 机器人血量数据

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct AllRobotHP {

    // This member is not documented.
    #[allow(missing_docs)]
    pub red_1_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub red_2_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub red_3_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub red_4_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub red_5_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub red_7_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub red_outpost_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub red_base_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub blue_1_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub blue_2_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub blue_3_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub blue_4_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub blue_5_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub blue_7_robot_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub blue_outpost_hp: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub blue_base_hp: u16,

}



impl Default for AllRobotHP {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::AllRobotHP::default())
  }
}

impl rosidl_runtime_rs::Message for AllRobotHP {
  type RmwMsg = super::msg::rmw::AllRobotHP;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        red_1_robot_hp: msg.red_1_robot_hp,
        red_2_robot_hp: msg.red_2_robot_hp,
        red_3_robot_hp: msg.red_3_robot_hp,
        red_4_robot_hp: msg.red_4_robot_hp,
        red_5_robot_hp: msg.red_5_robot_hp,
        red_7_robot_hp: msg.red_7_robot_hp,
        red_outpost_hp: msg.red_outpost_hp,
        red_base_hp: msg.red_base_hp,
        blue_1_robot_hp: msg.blue_1_robot_hp,
        blue_2_robot_hp: msg.blue_2_robot_hp,
        blue_3_robot_hp: msg.blue_3_robot_hp,
        blue_4_robot_hp: msg.blue_4_robot_hp,
        blue_5_robot_hp: msg.blue_5_robot_hp,
        blue_7_robot_hp: msg.blue_7_robot_hp,
        blue_outpost_hp: msg.blue_outpost_hp,
        blue_base_hp: msg.blue_base_hp,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      red_1_robot_hp: msg.red_1_robot_hp,
      red_2_robot_hp: msg.red_2_robot_hp,
      red_3_robot_hp: msg.red_3_robot_hp,
      red_4_robot_hp: msg.red_4_robot_hp,
      red_5_robot_hp: msg.red_5_robot_hp,
      red_7_robot_hp: msg.red_7_robot_hp,
      red_outpost_hp: msg.red_outpost_hp,
      red_base_hp: msg.red_base_hp,
      blue_1_robot_hp: msg.blue_1_robot_hp,
      blue_2_robot_hp: msg.blue_2_robot_hp,
      blue_3_robot_hp: msg.blue_3_robot_hp,
      blue_4_robot_hp: msg.blue_4_robot_hp,
      blue_5_robot_hp: msg.blue_5_robot_hp,
      blue_7_robot_hp: msg.blue_7_robot_hp,
      blue_outpost_hp: msg.blue_outpost_hp,
      blue_base_hp: msg.blue_base_hp,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      red_1_robot_hp: msg.red_1_robot_hp,
      red_2_robot_hp: msg.red_2_robot_hp,
      red_3_robot_hp: msg.red_3_robot_hp,
      red_4_robot_hp: msg.red_4_robot_hp,
      red_5_robot_hp: msg.red_5_robot_hp,
      red_7_robot_hp: msg.red_7_robot_hp,
      red_outpost_hp: msg.red_outpost_hp,
      red_base_hp: msg.red_base_hp,
      blue_1_robot_hp: msg.blue_1_robot_hp,
      blue_2_robot_hp: msg.blue_2_robot_hp,
      blue_3_robot_hp: msg.blue_3_robot_hp,
      blue_4_robot_hp: msg.blue_4_robot_hp,
      blue_5_robot_hp: msg.blue_5_robot_hp,
      blue_7_robot_hp: msg.blue_7_robot_hp,
      blue_outpost_hp: msg.blue_outpost_hp,
      blue_base_hp: msg.blue_base_hp,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__Armor
/// 消息定义文件，用于描述装甲板(Armor)的信息结构

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Armor {

    // This member is not documented.
    #[allow(missing_docs)]
    pub number: std::string::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub type_: std::string::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub distance_to_image_center: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub pose: geometry_msgs::msg::Pose,

}



impl Default for Armor {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Armor::default())
  }
}

impl rosidl_runtime_rs::Message for Armor {
  type RmwMsg = super::msg::rmw::Armor;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        number: msg.number.as_str().into(),
        type_: msg.type_.as_str().into(),
        distance_to_image_center: msg.distance_to_image_center,
        pose: geometry_msgs::msg::Pose::into_rmw_message(std::borrow::Cow::Owned(msg.pose)).into_owned(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        number: msg.number.as_str().into(),
        type_: msg.type_.as_str().into(),
      distance_to_image_center: msg.distance_to_image_center,
        pose: geometry_msgs::msg::Pose::into_rmw_message(std::borrow::Cow::Borrowed(&msg.pose)).into_owned(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      number: msg.number.to_string(),
      type_: msg.type_.to_string(),
      distance_to_image_center: msg.distance_to_image_center,
      pose: geometry_msgs::msg::Pose::from_rmw_message(msg.pose),
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__Attitude

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Attitude {

    // This member is not documented.
    #[allow(missing_docs)]
    pub attitude_type: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub attitude_name: std::string::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub timestamp: f32,

}

impl Attitude {
    /// 常量定义
    pub const ATTACK: u8 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const DEFENSE: u8 = 2;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const MOVE: u8 = 3;

}


impl Default for Attitude {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Attitude::default())
  }
}

impl rosidl_runtime_rs::Message for Attitude {
  type RmwMsg = super::msg::rmw::Attitude;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        attitude_type: msg.attitude_type,
        attitude_name: msg.attitude_name.as_str().into(),
        timestamp: msg.timestamp,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      attitude_type: msg.attitude_type,
        attitude_name: msg.attitude_name.as_str().into(),
      timestamp: msg.timestamp,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      attitude_type: msg.attitude_type,
      attitude_name: msg.attitude_name.to_string(),
      timestamp: msg.timestamp,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__FriendLocation
/// v1.6 0x020B 地面机器人位置数据

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct FriendLocation {

    // This member is not documented.
    #[allow(missing_docs)]
    pub hero_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub hero_y: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub engineer_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub engineer_y: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub standard_3_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub standard_3_y: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub standard_4_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub standard_4_y: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub standard_5_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub standard_5_y: f64,

}



impl Default for FriendLocation {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::FriendLocation::default())
  }
}

impl rosidl_runtime_rs::Message for FriendLocation {
  type RmwMsg = super::msg::rmw::FriendLocation;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        hero_x: msg.hero_x,
        hero_y: msg.hero_y,
        engineer_x: msg.engineer_x,
        engineer_y: msg.engineer_y,
        standard_3_x: msg.standard_3_x,
        standard_3_y: msg.standard_3_y,
        standard_4_x: msg.standard_4_x,
        standard_4_y: msg.standard_4_y,
        standard_5_x: msg.standard_5_x,
        standard_5_y: msg.standard_5_y,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      hero_x: msg.hero_x,
      hero_y: msg.hero_y,
      engineer_x: msg.engineer_x,
      engineer_y: msg.engineer_y,
      standard_3_x: msg.standard_3_x,
      standard_3_y: msg.standard_3_y,
      standard_4_x: msg.standard_4_x,
      standard_4_y: msg.standard_4_y,
      standard_5_x: msg.standard_5_x,
      standard_5_y: msg.standard_5_y,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      hero_x: msg.hero_x,
      hero_y: msg.hero_y,
      engineer_x: msg.engineer_x,
      engineer_y: msg.engineer_y,
      standard_3_x: msg.standard_3_x,
      standard_3_y: msg.standard_3_y,
      standard_4_x: msg.standard_4_x,
      standard_4_y: msg.standard_4_y,
      standard_5_x: msg.standard_5_x,
      standard_5_y: msg.standard_5_y,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__GoalXY
/// 目标点数据

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct GoalXY {

    // This member is not documented.
    #[allow(missing_docs)]
    pub x_goal: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub y_goal: f64,

}



impl Default for GoalXY {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::GoalXY::default())
  }
}

impl rosidl_runtime_rs::Message for GoalXY {
  type RmwMsg = super::msg::rmw::GoalXY;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        x_goal: msg.x_goal,
        y_goal: msg.y_goal,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      x_goal: msg.x_goal,
      y_goal: msg.y_goal,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      x_goal: msg.x_goal,
      y_goal: msg.y_goal,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__Mode

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Mode {

    // This member is not documented.
    #[allow(missing_docs)]
    pub mode: u8,

}



impl Default for Mode {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Mode::default())
  }
}

impl rosidl_runtime_rs::Message for Mode {
  type RmwMsg = super::msg::rmw::Mode;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        mode: msg.mode,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      mode: msg.mode,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      mode: msg.mode,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__RFID
///  v1.6 0x0209 机器人RFID状态
/// 巡逻区

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct RFID {

    // This member is not documented.
    #[allow(missing_docs)]
    pub rfid_patrol_status: u8,

    /// 基于全局比赛 中心增益点 0：未占领 1：已方占领 2：对方占领 3：双方占领
    pub rfid_center_gain_point: u8,

    /// 基于当前机器人 已方补给点 0：未占领 1：已占领
    pub rfid_supply_point: u8,

}



impl Default for RFID {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::RFID::default())
  }
}

impl rosidl_runtime_rs::Message for RFID {
  type RmwMsg = super::msg::rmw::RFID;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        rfid_patrol_status: msg.rfid_patrol_status,
        rfid_center_gain_point: msg.rfid_center_gain_point,
        rfid_supply_point: msg.rfid_supply_point,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      rfid_patrol_status: msg.rfid_patrol_status,
      rfid_center_gain_point: msg.rfid_center_gain_point,
      rfid_supply_point: msg.rfid_supply_point,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      rfid_patrol_status: msg.rfid_patrol_status,
      rfid_center_gain_point: msg.rfid_center_gain_point,
      rfid_supply_point: msg.rfid_supply_point,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__RobotStatus
/// v1.6 0x0201 机器人性能体系数据

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct RobotStatus {
    /// 机器人ID （1~7->红，101~107->蓝）
    pub robot_id: u8,

    /// 血量
    pub current_hp: u16,

    /// 友方机器人颜色
    pub friend_colcor: bool,

    /// v1.6 0x0202 实时功率热量数据
    /// 枪口热量
    pub shooter_heat: u16,

    /// 剩余时间
    pub remain_time: u16,

    /// 比赛进程
    pub game_process: u8,

    /// 受击警告
    pub hit_warning: u8,

    /// 基地虚拟护盾
    pub base_virtual_shield: u8,

    /// 复活
    pub resurrection: u8,

    /// 己方前哨战
    pub outpost_hp: u16,

    /// 敌方前哨战
    pub enemy_outpost_hp: u16,

    /// 己方基地
    pub base_hp: u16,

    /// 敌方基地
    pub enemy_base_hp: u16,

    /// 剩余发弹量
    pub bullets_fired: u16,

    /// 剩余能量
    pub remaining_energy: u16,

    /// 己方符
    pub energy_rune: u8,

    /// 视觉消息
    /// 是否识别到 识别到为1
    pub self_aim: u8,

    /// 目标X坐标
    pub target_x: f64,

    /// 目标Y坐标
    pub target_y: f64,

    /// 雷达
    pub radar_set: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub radar_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub radar_y: f64,

    /// 云台手标点
    /// 手标点X坐标
    pub ext_x: f64,

    /// 手标点Y坐标
    pub ext_y: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub aim_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub aim_y: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub mode: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub distance_3d: f64,

    /// ===================== RMUL 2027 观测接口 =====================
    /// 依据2026-10-29协议。这里是ROS内部消息，不是电控自定义0xB6包布局。
    /// 当前实车rm_serial_driver尚未转发控制区/控制度；需电控配套后赋值，不能改包长冒充接入。
    /// 我方/敌方相对robot_id阵营；R/B固定场地区域需在接入层转换为own/enemy_highland。
    /// 默认未知；stamp=0/超时不得当作中立。精确进度等仅供显式full调试或有来源的估计。
    /// 官方0x0101不发送0~5进度。-1未知，0~5仅仿真内部真值调试。
    pub center_ours_progress: i8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub center_enemy_progress: i8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub own_highland_ours_progress: i8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub own_highland_enemy_progress: i8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enemy_highland_ours_progress: i8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enemy_highland_enemy_progress: i8,

    /// 0x0101控制归属：0中立、1我控、2敌控、255未知；不以争夺覆盖既有控制权。
    pub center_owner: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub own_highland_owner: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enemy_highland_owner: u8,

    /// 0x0003双方控制度：初始600；65535未知。与控制区占领进度不是同一量。
    pub our_control_score: u16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enemy_control_score: u16,

    /// 常规串口0x0204无隧道来源/剩余时间；真实观测模式保持未知。
    /// 仅显式full调试或具备来源及有效性的本地估计可填；不可把未知remaining=0当作已到期。
    pub tunnel_buff_active: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub tunnel_buff_remaining_s: u16,

    /// 无官方直接虚弱布尔。0正常/1复活虚弱/255未知；full真值或连续HP+补给卡推断。
    pub virtual_state: u8,

    /// 非裁判直接信息：仅视觉等独立感知/显式full单测可填。255未知。
    pub enemy_on_highland_num: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enemy_in_center_num: u8,

    /// 生成时间，转发原样保留；不能用此10Hz整包时间代替下方1Hz区域采样时间。
    pub stamp: builtin_interfaces::msg::Time,

    /// 0x0101 event_data_2：激活和归属独立；0无/1己/2敌/3双方/255未知。
    /// R高地bit16~17、B高地bit20~21、中央bit24~25；own/enemy需按阵营映射。
    pub center_activation: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub own_highland_activation: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enemy_highland_activation: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub zone_stamp: builtin_interfaces::msg::Time,

    /// 0x0209 bit0：本机当前检测己方补给区卡，0未检出/1检出/255未知。
    /// 不是离卡延时2秒的激活保持状态，也不代表双方控制区激活。
    pub own_supply_rfid: u8,

}



impl Default for RobotStatus {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::RobotStatus::default())
  }
}

impl rosidl_runtime_rs::Message for RobotStatus {
  type RmwMsg = super::msg::rmw::RobotStatus;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        robot_id: msg.robot_id,
        current_hp: msg.current_hp,
        friend_colcor: msg.friend_colcor,
        shooter_heat: msg.shooter_heat,
        remain_time: msg.remain_time,
        game_process: msg.game_process,
        hit_warning: msg.hit_warning,
        base_virtual_shield: msg.base_virtual_shield,
        resurrection: msg.resurrection,
        outpost_hp: msg.outpost_hp,
        enemy_outpost_hp: msg.enemy_outpost_hp,
        base_hp: msg.base_hp,
        enemy_base_hp: msg.enemy_base_hp,
        bullets_fired: msg.bullets_fired,
        remaining_energy: msg.remaining_energy,
        energy_rune: msg.energy_rune,
        self_aim: msg.self_aim,
        target_x: msg.target_x,
        target_y: msg.target_y,
        radar_set: msg.radar_set,
        radar_x: msg.radar_x,
        radar_y: msg.radar_y,
        ext_x: msg.ext_x,
        ext_y: msg.ext_y,
        aim_x: msg.aim_x,
        aim_y: msg.aim_y,
        mode: msg.mode,
        distance_3d: msg.distance_3d,
        center_ours_progress: msg.center_ours_progress,
        center_enemy_progress: msg.center_enemy_progress,
        own_highland_ours_progress: msg.own_highland_ours_progress,
        own_highland_enemy_progress: msg.own_highland_enemy_progress,
        enemy_highland_ours_progress: msg.enemy_highland_ours_progress,
        enemy_highland_enemy_progress: msg.enemy_highland_enemy_progress,
        center_owner: msg.center_owner,
        own_highland_owner: msg.own_highland_owner,
        enemy_highland_owner: msg.enemy_highland_owner,
        our_control_score: msg.our_control_score,
        enemy_control_score: msg.enemy_control_score,
        tunnel_buff_active: msg.tunnel_buff_active,
        tunnel_buff_remaining_s: msg.tunnel_buff_remaining_s,
        virtual_state: msg.virtual_state,
        enemy_on_highland_num: msg.enemy_on_highland_num,
        enemy_in_center_num: msg.enemy_in_center_num,
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        center_activation: msg.center_activation,
        own_highland_activation: msg.own_highland_activation,
        enemy_highland_activation: msg.enemy_highland_activation,
        zone_stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.zone_stamp)).into_owned(),
        own_supply_rfid: msg.own_supply_rfid,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      robot_id: msg.robot_id,
      current_hp: msg.current_hp,
      friend_colcor: msg.friend_colcor,
      shooter_heat: msg.shooter_heat,
      remain_time: msg.remain_time,
      game_process: msg.game_process,
      hit_warning: msg.hit_warning,
      base_virtual_shield: msg.base_virtual_shield,
      resurrection: msg.resurrection,
      outpost_hp: msg.outpost_hp,
      enemy_outpost_hp: msg.enemy_outpost_hp,
      base_hp: msg.base_hp,
      enemy_base_hp: msg.enemy_base_hp,
      bullets_fired: msg.bullets_fired,
      remaining_energy: msg.remaining_energy,
      energy_rune: msg.energy_rune,
      self_aim: msg.self_aim,
      target_x: msg.target_x,
      target_y: msg.target_y,
      radar_set: msg.radar_set,
      radar_x: msg.radar_x,
      radar_y: msg.radar_y,
      ext_x: msg.ext_x,
      ext_y: msg.ext_y,
      aim_x: msg.aim_x,
      aim_y: msg.aim_y,
      mode: msg.mode,
      distance_3d: msg.distance_3d,
      center_ours_progress: msg.center_ours_progress,
      center_enemy_progress: msg.center_enemy_progress,
      own_highland_ours_progress: msg.own_highland_ours_progress,
      own_highland_enemy_progress: msg.own_highland_enemy_progress,
      enemy_highland_ours_progress: msg.enemy_highland_ours_progress,
      enemy_highland_enemy_progress: msg.enemy_highland_enemy_progress,
      center_owner: msg.center_owner,
      own_highland_owner: msg.own_highland_owner,
      enemy_highland_owner: msg.enemy_highland_owner,
      our_control_score: msg.our_control_score,
      enemy_control_score: msg.enemy_control_score,
      tunnel_buff_active: msg.tunnel_buff_active,
      tunnel_buff_remaining_s: msg.tunnel_buff_remaining_s,
      virtual_state: msg.virtual_state,
      enemy_on_highland_num: msg.enemy_on_highland_num,
      enemy_in_center_num: msg.enemy_in_center_num,
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
      center_activation: msg.center_activation,
      own_highland_activation: msg.own_highland_activation,
      enemy_highland_activation: msg.enemy_highland_activation,
        zone_stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.zone_stamp)).into_owned(),
      own_supply_rfid: msg.own_supply_rfid,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      robot_id: msg.robot_id,
      current_hp: msg.current_hp,
      friend_colcor: msg.friend_colcor,
      shooter_heat: msg.shooter_heat,
      remain_time: msg.remain_time,
      game_process: msg.game_process,
      hit_warning: msg.hit_warning,
      base_virtual_shield: msg.base_virtual_shield,
      resurrection: msg.resurrection,
      outpost_hp: msg.outpost_hp,
      enemy_outpost_hp: msg.enemy_outpost_hp,
      base_hp: msg.base_hp,
      enemy_base_hp: msg.enemy_base_hp,
      bullets_fired: msg.bullets_fired,
      remaining_energy: msg.remaining_energy,
      energy_rune: msg.energy_rune,
      self_aim: msg.self_aim,
      target_x: msg.target_x,
      target_y: msg.target_y,
      radar_set: msg.radar_set,
      radar_x: msg.radar_x,
      radar_y: msg.radar_y,
      ext_x: msg.ext_x,
      ext_y: msg.ext_y,
      aim_x: msg.aim_x,
      aim_y: msg.aim_y,
      mode: msg.mode,
      distance_3d: msg.distance_3d,
      center_ours_progress: msg.center_ours_progress,
      center_enemy_progress: msg.center_enemy_progress,
      own_highland_ours_progress: msg.own_highland_ours_progress,
      own_highland_enemy_progress: msg.own_highland_enemy_progress,
      enemy_highland_ours_progress: msg.enemy_highland_ours_progress,
      enemy_highland_enemy_progress: msg.enemy_highland_enemy_progress,
      center_owner: msg.center_owner,
      own_highland_owner: msg.own_highland_owner,
      enemy_highland_owner: msg.enemy_highland_owner,
      our_control_score: msg.our_control_score,
      enemy_control_score: msg.enemy_control_score,
      tunnel_buff_active: msg.tunnel_buff_active,
      tunnel_buff_remaining_s: msg.tunnel_buff_remaining_s,
      virtual_state: msg.virtual_state,
      enemy_on_highland_num: msg.enemy_on_highland_num,
      enemy_in_center_num: msg.enemy_in_center_num,
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      center_activation: msg.center_activation,
      own_highland_activation: msg.own_highland_activation,
      enemy_highland_activation: msg.enemy_highland_activation,
      zone_stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.zone_stamp),
      own_supply_rfid: msg.own_supply_rfid,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__SpeedSolve
/// yaw轴角度

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct SpeedSolve {

    // This member is not documented.
    #[allow(missing_docs)]
    pub yaw_angle: f64,

    /// 各个方向速度
    pub speed_linear_x: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub speed_linear_y: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub speed_angular_z: f64,

}



impl Default for SpeedSolve {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::SpeedSolve::default())
  }
}

impl rosidl_runtime_rs::Message for SpeedSolve {
  type RmwMsg = super::msg::rmw::SpeedSolve;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        yaw_angle: msg.yaw_angle,
        speed_linear_x: msg.speed_linear_x,
        speed_linear_y: msg.speed_linear_y,
        speed_angular_z: msg.speed_angular_z,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      yaw_angle: msg.yaw_angle,
      speed_linear_x: msg.speed_linear_x,
      speed_linear_y: msg.speed_linear_y,
      speed_angular_z: msg.speed_angular_z,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      yaw_angle: msg.yaw_angle,
      speed_linear_x: msg.speed_linear_x,
      speed_linear_y: msg.speed_linear_y,
      speed_angular_z: msg.speed_angular_z,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__Flag

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Flag {

    // This member is not documented.
    #[allow(missing_docs)]
    pub flag: u8,

}



impl Default for Flag {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Flag::default())
  }
}

impl rosidl_runtime_rs::Message for Flag {
  type RmwMsg = super::msg::rmw::Flag;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        flag: msg.flag,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      flag: msg.flag,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      flag: msg.flag,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__UdpData
/// float64 aim_x
/// float64 aim_y
/// float64 distance_3d
/// int16   mode

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct UdpData {

    // This member is not documented.
    #[allow(missing_docs)]
    pub structure_needs_at_least_one_member: u8,

}



impl Default for UdpData {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::UdpData::default())
  }
}

impl rosidl_runtime_rs::Message for UdpData {
  type RmwMsg = super::msg::rmw::UdpData;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        structure_needs_at_least_one_member: msg.structure_needs_at_least_one_member,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      structure_needs_at_least_one_member: msg.structure_needs_at_least_one_member,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      structure_needs_at_least_one_member: msg.structure_needs_at_least_one_member,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__Yaw

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Yaw {

    // This member is not documented.
    #[allow(missing_docs)]
    pub radar_yaw: f32,

}



impl Default for Yaw {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Yaw::default())
  }
}

impl rosidl_runtime_rs::Message for Yaw {
  type RmwMsg = super::msg::rmw::Yaw;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        radar_yaw: msg.radar_yaw,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      radar_yaw: msg.radar_yaw,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      radar_yaw: msg.radar_yaw,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__FireFlag

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct FireFlag {
    /// 0 = 允许开火，1 = 禁止开火
    pub fire_flag: i32,

    /// 时间戳 (秒)
    pub timestamp: f32,

}



impl Default for FireFlag {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::FireFlag::default())
  }
}

impl rosidl_runtime_rs::Message for FireFlag {
  type RmwMsg = super::msg::rmw::FireFlag;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        fire_flag: msg.fire_flag,
        timestamp: msg.timestamp,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      fire_flag: msg.fire_flag,
      timestamp: msg.timestamp,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      fire_flag: msg.fire_flag,
      timestamp: msg.timestamp,
    }
  }
}


// Corresponds to rm_decision_interfaces__msg__EnergyMechanism

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct EnergyMechanism {
    /// 0 = 不开符，1 = 去开符
    pub energymechanism: i32,

}



impl Default for EnergyMechanism {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::EnergyMechanism::default())
  }
}

impl rosidl_runtime_rs::Message for EnergyMechanism {
  type RmwMsg = super::msg::rmw::EnergyMechanism;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        energymechanism: msg.energymechanism,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      energymechanism: msg.energymechanism,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      energymechanism: msg.energymechanism,
    }
  }
}


