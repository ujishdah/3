// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/RFID.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__RFID__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__RFID__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/RFID in the package rm_decision_interfaces.
/**
  *  v1.6 0x0209 机器人RFID状态
  * 巡逻区
 */
typedef struct rm_decision_interfaces__msg__RFID
{
  uint8_t rfid_patrol_status;
  /// 基于全局比赛 中心增益点 0：未占领 1：已方占领 2：对方占领 3：双方占领
  uint8_t rfid_center_gain_point;
  /// 基于当前机器人 已方补给点 0：未占领 1：已占领
  uint8_t rfid_supply_point;
} rm_decision_interfaces__msg__RFID;

// Struct for a sequence of rm_decision_interfaces__msg__RFID.
typedef struct rm_decision_interfaces__msg__RFID__Sequence
{
  rm_decision_interfaces__msg__RFID * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__RFID__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__RFID__STRUCT_H_
