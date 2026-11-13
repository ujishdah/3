// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/GoalXY.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/GoalXY in the package rm_decision_interfaces.
/**
  * 目标点数据
 */
typedef struct rm_decision_interfaces__msg__GoalXY
{
  double x_goal;
  double y_goal;
} rm_decision_interfaces__msg__GoalXY;

// Struct for a sequence of rm_decision_interfaces__msg__GoalXY.
typedef struct rm_decision_interfaces__msg__GoalXY__Sequence
{
  rm_decision_interfaces__msg__GoalXY * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__GoalXY__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__STRUCT_H_
