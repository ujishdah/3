// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/SpeedSolve.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/SpeedSolve in the package rm_decision_interfaces.
/**
  * yaw轴角度
 */
typedef struct rm_decision_interfaces__msg__SpeedSolve
{
  double yaw_angle;
  /// 各个方向速度
  double speed_linear_x;
  double speed_linear_y;
  double speed_angular_z;
} rm_decision_interfaces__msg__SpeedSolve;

// Struct for a sequence of rm_decision_interfaces__msg__SpeedSolve.
typedef struct rm_decision_interfaces__msg__SpeedSolve__Sequence
{
  rm_decision_interfaces__msg__SpeedSolve * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__SpeedSolve__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__STRUCT_H_
