// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
// Member 'zone_stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in msg/RobotStatus in the package rm_decision_interfaces.
/**
  * v1.6 0x0201 机器人性能体系数据
 */
typedef struct rm_decision_interfaces__msg__RobotStatus
{
  /// 机器人ID （1~7->红，101~107->蓝）
  uint8_t robot_id;
  /// 血量
  uint16_t current_hp;
  /// 友方机器人颜色
  bool friend_colcor;
  /// v1.6 0x0202 实时功率热量数据
  /// 枪口热量
  uint16_t shooter_heat;
  /// 剩余时间
  uint16_t remain_time;
  /// 比赛进程
  uint8_t game_process;
  /// 受击警告
  uint8_t hit_warning;
  /// 基地虚拟护盾
  uint8_t base_virtual_shield;
  /// 复活
  uint8_t resurrection;
  /// 己方前哨战
  uint16_t outpost_hp;
  /// 敌方前哨战
  uint16_t enemy_outpost_hp;
  /// 己方基地
  uint16_t base_hp;
  /// 敌方基地
  uint16_t enemy_base_hp;
  /// 剩余发弹量
  uint16_t bullets_fired;
  /// 剩余能量
  uint16_t remaining_energy;
  /// 己方符
  uint8_t energy_rune;
  /// 视觉消息
  /// 是否识别到 识别到为1
  uint8_t self_aim;
  /// 目标X坐标
  double target_x;
  /// 目标Y坐标
  double target_y;
  /// 雷达
  uint8_t radar_set;
  double radar_x;
  double radar_y;
  /// 云台手标点
  /// 手标点X坐标
  double ext_x;
  /// 手标点Y坐标
  double ext_y;
  double aim_x;
  double aim_y;
  int16_t mode;
  double distance_3d;
  /// ===================== RMUL 2027 观测接口 =====================
  /// 依据2026-10-29协议。这里是ROS内部消息，不是电控自定义0xB6包布局。
  /// 当前实车rm_serial_driver尚未转发控制区/控制度；需电控配套后赋值，不能改包长冒充接入。
  /// 我方/敌方相对robot_id阵营；R/B固定场地区域需在接入层转换为own/enemy_highland。
  /// 默认未知；stamp=0/超时不得当作中立。精确进度等仅供显式full调试或有来源的估计。
  /// 官方0x0101不发送0~5进度。-1未知，0~5仅仿真内部真值调试。
  int8_t center_ours_progress;
  int8_t center_enemy_progress;
  int8_t own_highland_ours_progress;
  int8_t own_highland_enemy_progress;
  int8_t enemy_highland_ours_progress;
  int8_t enemy_highland_enemy_progress;
  /// 0x0101控制归属：0中立、1我控、2敌控、255未知；不以争夺覆盖既有控制权。
  uint8_t center_owner;
  uint8_t own_highland_owner;
  uint8_t enemy_highland_owner;
  /// 0x0003双方控制度：初始600；65535未知。与控制区占领进度不是同一量。
  uint16_t our_control_score;
  uint16_t enemy_control_score;
  /// 常规串口0x0204无隧道来源/剩余时间；真实观测模式保持未知。
  /// 仅显式full调试或具备来源及有效性的本地估计可填；不可把未知remaining=0当作已到期。
  uint8_t tunnel_buff_active;
  uint16_t tunnel_buff_remaining_s;
  /// 无官方直接虚弱布尔。0正常/1复活虚弱/255未知；full真值或连续HP+补给卡推断。
  uint8_t virtual_state;
  /// 非裁判直接信息：仅视觉等独立感知/显式full单测可填。255未知。
  uint8_t enemy_on_highland_num;
  uint8_t enemy_in_center_num;
  /// 生成时间，转发原样保留；不能用此10Hz整包时间代替下方1Hz区域采样时间。
  builtin_interfaces__msg__Time stamp;
  /// 0x0101 event_data_2：激活和归属独立；0无/1己/2敌/3双方/255未知。
  /// R高地bit16~17、B高地bit20~21、中央bit24~25；own/enemy需按阵营映射。
  uint8_t center_activation;
  uint8_t own_highland_activation;
  uint8_t enemy_highland_activation;
  builtin_interfaces__msg__Time zone_stamp;
  /// 0x0209 bit0：本机当前检测己方补给区卡，0未检出/1检出/255未知。
  /// 不是离卡延时2秒的激活保持状态，也不代表双方控制区激活。
  uint8_t own_supply_rfid;
} rm_decision_interfaces__msg__RobotStatus;

// Struct for a sequence of rm_decision_interfaces__msg__RobotStatus.
typedef struct rm_decision_interfaces__msg__RobotStatus__Sequence
{
  rm_decision_interfaces__msg__RobotStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__RobotStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_
