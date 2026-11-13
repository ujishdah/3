// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/FireFlag.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/FireFlag in the package rm_decision_interfaces.
typedef struct rm_decision_interfaces__msg__FireFlag
{
  /// 0 = 允许开火，1 = 禁止开火
  int32_t fire_flag;
  /// 时间戳 (秒)
  float timestamp;
} rm_decision_interfaces__msg__FireFlag;

// Struct for a sequence of rm_decision_interfaces__msg__FireFlag.
typedef struct rm_decision_interfaces__msg__FireFlag__Sequence
{
  rm_decision_interfaces__msg__FireFlag * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__FireFlag__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__STRUCT_H_
