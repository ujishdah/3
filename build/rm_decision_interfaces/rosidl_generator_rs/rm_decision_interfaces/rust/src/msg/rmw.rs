#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__AllRobotHP() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__AllRobotHP__init(msg: *mut AllRobotHP) -> bool;
    fn rm_decision_interfaces__msg__AllRobotHP__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<AllRobotHP>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__AllRobotHP__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<AllRobotHP>);
    fn rm_decision_interfaces__msg__AllRobotHP__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<AllRobotHP>, out_seq: *mut rosidl_runtime_rs::Sequence<AllRobotHP>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__AllRobotHP
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// v1.6 0x0003 机器人血量数据

#[repr(C)]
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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__AllRobotHP__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__AllRobotHP__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for AllRobotHP {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__AllRobotHP__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__AllRobotHP__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__AllRobotHP__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for AllRobotHP {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for AllRobotHP where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/AllRobotHP";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__AllRobotHP() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Armor() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__Armor__init(msg: *mut Armor) -> bool;
    fn rm_decision_interfaces__msg__Armor__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Armor>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__Armor__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Armor>);
    fn rm_decision_interfaces__msg__Armor__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Armor>, out_seq: *mut rosidl_runtime_rs::Sequence<Armor>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__Armor
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 消息定义文件，用于描述装甲板(Armor)的信息结构

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Armor {

    // This member is not documented.
    #[allow(missing_docs)]
    pub number: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub type_: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub distance_to_image_center: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub pose: geometry_msgs::msg::rmw::Pose,

}



impl Default for Armor {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__Armor__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__Armor__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Armor {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Armor__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Armor__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Armor__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Armor {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Armor where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/Armor";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Armor() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Attitude() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__Attitude__init(msg: *mut Attitude) -> bool;
    fn rm_decision_interfaces__msg__Attitude__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Attitude>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__Attitude__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Attitude>);
    fn rm_decision_interfaces__msg__Attitude__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Attitude>, out_seq: *mut rosidl_runtime_rs::Sequence<Attitude>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__Attitude
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Attitude {

    // This member is not documented.
    #[allow(missing_docs)]
    pub attitude_type: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub attitude_name: rosidl_runtime_rs::String,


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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__Attitude__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__Attitude__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Attitude {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Attitude__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Attitude__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Attitude__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Attitude {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Attitude where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/Attitude";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Attitude() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__FriendLocation() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__FriendLocation__init(msg: *mut FriendLocation) -> bool;
    fn rm_decision_interfaces__msg__FriendLocation__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<FriendLocation>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__FriendLocation__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<FriendLocation>);
    fn rm_decision_interfaces__msg__FriendLocation__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<FriendLocation>, out_seq: *mut rosidl_runtime_rs::Sequence<FriendLocation>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__FriendLocation
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// v1.6 0x020B 地面机器人位置数据

#[repr(C)]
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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__FriendLocation__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__FriendLocation__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for FriendLocation {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__FriendLocation__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__FriendLocation__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__FriendLocation__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for FriendLocation {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for FriendLocation where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/FriendLocation";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__FriendLocation() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__GoalXY() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__GoalXY__init(msg: *mut GoalXY) -> bool;
    fn rm_decision_interfaces__msg__GoalXY__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<GoalXY>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__GoalXY__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<GoalXY>);
    fn rm_decision_interfaces__msg__GoalXY__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<GoalXY>, out_seq: *mut rosidl_runtime_rs::Sequence<GoalXY>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__GoalXY
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 目标点数据

#[repr(C)]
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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__GoalXY__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__GoalXY__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for GoalXY {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__GoalXY__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__GoalXY__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__GoalXY__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for GoalXY {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for GoalXY where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/GoalXY";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__GoalXY() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Mode() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__Mode__init(msg: *mut Mode) -> bool;
    fn rm_decision_interfaces__msg__Mode__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Mode>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__Mode__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Mode>);
    fn rm_decision_interfaces__msg__Mode__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Mode>, out_seq: *mut rosidl_runtime_rs::Sequence<Mode>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__Mode
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Mode {

    // This member is not documented.
    #[allow(missing_docs)]
    pub mode: u8,

}



impl Default for Mode {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__Mode__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__Mode__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Mode {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Mode__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Mode__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Mode__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Mode {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Mode where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/Mode";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Mode() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__RFID() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__RFID__init(msg: *mut RFID) -> bool;
    fn rm_decision_interfaces__msg__RFID__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<RFID>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__RFID__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<RFID>);
    fn rm_decision_interfaces__msg__RFID__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<RFID>, out_seq: *mut rosidl_runtime_rs::Sequence<RFID>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__RFID
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

///  v1.6 0x0209 机器人RFID状态
/// 巡逻区

#[repr(C)]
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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__RFID__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__RFID__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for RFID {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__RFID__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__RFID__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__RFID__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for RFID {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for RFID where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/RFID";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__RFID() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__RobotStatus() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__RobotStatus__init(msg: *mut RobotStatus) -> bool;
    fn rm_decision_interfaces__msg__RobotStatus__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<RobotStatus>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__RobotStatus__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<RobotStatus>);
    fn rm_decision_interfaces__msg__RobotStatus__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<RobotStatus>, out_seq: *mut rosidl_runtime_rs::Sequence<RobotStatus>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__RobotStatus
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// v1.6 0x0201 机器人性能体系数据

#[repr(C)]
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
    pub stamp: builtin_interfaces::msg::rmw::Time,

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
    pub zone_stamp: builtin_interfaces::msg::rmw::Time,

    /// 0x0209 bit0：本机当前检测己方补给区卡，0未检出/1检出/255未知。
    /// 不是离卡延时2秒的激活保持状态，也不代表双方控制区激活。
    pub own_supply_rfid: u8,

}



impl Default for RobotStatus {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__RobotStatus__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__RobotStatus__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for RobotStatus {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__RobotStatus__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__RobotStatus__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__RobotStatus__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for RobotStatus {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for RobotStatus where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/RobotStatus";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__RobotStatus() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__SpeedSolve() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__SpeedSolve__init(msg: *mut SpeedSolve) -> bool;
    fn rm_decision_interfaces__msg__SpeedSolve__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<SpeedSolve>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__SpeedSolve__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<SpeedSolve>);
    fn rm_decision_interfaces__msg__SpeedSolve__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<SpeedSolve>, out_seq: *mut rosidl_runtime_rs::Sequence<SpeedSolve>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__SpeedSolve
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// yaw轴角度

#[repr(C)]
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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__SpeedSolve__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__SpeedSolve__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for SpeedSolve {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__SpeedSolve__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__SpeedSolve__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__SpeedSolve__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for SpeedSolve {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for SpeedSolve where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/SpeedSolve";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__SpeedSolve() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Flag() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__Flag__init(msg: *mut Flag) -> bool;
    fn rm_decision_interfaces__msg__Flag__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Flag>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__Flag__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Flag>);
    fn rm_decision_interfaces__msg__Flag__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Flag>, out_seq: *mut rosidl_runtime_rs::Sequence<Flag>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__Flag
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Flag {

    // This member is not documented.
    #[allow(missing_docs)]
    pub flag: u8,

}



impl Default for Flag {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__Flag__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__Flag__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Flag {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Flag__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Flag__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Flag__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Flag {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Flag where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/Flag";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Flag() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__UdpData() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__UdpData__init(msg: *mut UdpData) -> bool;
    fn rm_decision_interfaces__msg__UdpData__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<UdpData>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__UdpData__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<UdpData>);
    fn rm_decision_interfaces__msg__UdpData__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<UdpData>, out_seq: *mut rosidl_runtime_rs::Sequence<UdpData>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__UdpData
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// float64 aim_x
/// float64 aim_y
/// float64 distance_3d
/// int16   mode

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct UdpData {

    // This member is not documented.
    #[allow(missing_docs)]
    pub structure_needs_at_least_one_member: u8,

}



impl Default for UdpData {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__UdpData__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__UdpData__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for UdpData {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__UdpData__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__UdpData__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__UdpData__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for UdpData {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for UdpData where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/UdpData";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__UdpData() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Yaw() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__Yaw__init(msg: *mut Yaw) -> bool;
    fn rm_decision_interfaces__msg__Yaw__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Yaw>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__Yaw__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Yaw>);
    fn rm_decision_interfaces__msg__Yaw__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Yaw>, out_seq: *mut rosidl_runtime_rs::Sequence<Yaw>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__Yaw
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Yaw {

    // This member is not documented.
    #[allow(missing_docs)]
    pub radar_yaw: f32,

}



impl Default for Yaw {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__Yaw__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__Yaw__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Yaw {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Yaw__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Yaw__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__Yaw__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Yaw {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Yaw where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/Yaw";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__Yaw() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__FireFlag() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__FireFlag__init(msg: *mut FireFlag) -> bool;
    fn rm_decision_interfaces__msg__FireFlag__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<FireFlag>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__FireFlag__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<FireFlag>);
    fn rm_decision_interfaces__msg__FireFlag__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<FireFlag>, out_seq: *mut rosidl_runtime_rs::Sequence<FireFlag>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__FireFlag
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct FireFlag {
    /// 0 = 允许开火，1 = 禁止开火
    pub fire_flag: i32,

    /// 时间戳 (秒)
    pub timestamp: f32,

}



impl Default for FireFlag {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__FireFlag__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__FireFlag__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for FireFlag {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__FireFlag__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__FireFlag__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__FireFlag__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for FireFlag {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for FireFlag where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/FireFlag";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__FireFlag() }
  }
}


#[link(name = "rm_decision_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__EnergyMechanism() -> *const std::ffi::c_void;
}

#[link(name = "rm_decision_interfaces__rosidl_generator_c")]
extern "C" {
    fn rm_decision_interfaces__msg__EnergyMechanism__init(msg: *mut EnergyMechanism) -> bool;
    fn rm_decision_interfaces__msg__EnergyMechanism__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<EnergyMechanism>, size: usize) -> bool;
    fn rm_decision_interfaces__msg__EnergyMechanism__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<EnergyMechanism>);
    fn rm_decision_interfaces__msg__EnergyMechanism__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<EnergyMechanism>, out_seq: *mut rosidl_runtime_rs::Sequence<EnergyMechanism>) -> bool;
}

// Corresponds to rm_decision_interfaces__msg__EnergyMechanism
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct EnergyMechanism {
    /// 0 = 不开符，1 = 去开符
    pub energymechanism: i32,

}



impl Default for EnergyMechanism {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rm_decision_interfaces__msg__EnergyMechanism__init(&mut msg as *mut _) {
        panic!("Call to rm_decision_interfaces__msg__EnergyMechanism__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for EnergyMechanism {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__EnergyMechanism__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__EnergyMechanism__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rm_decision_interfaces__msg__EnergyMechanism__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for EnergyMechanism {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for EnergyMechanism where Self: Sized {
  const TYPE_NAME: &'static str = "rm_decision_interfaces/msg/EnergyMechanism";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rm_decision_interfaces__msg__EnergyMechanism() }
  }
}


