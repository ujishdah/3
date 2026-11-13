// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/Attitude.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'ATTACK'.
/**
  * 常量定义
 */
enum
{
  rm_decision_interfaces__msg__Attitude__ATTACK = 1
};

/// Constant 'DEFENSE'.
enum
{
  rm_decision_interfaces__msg__Attitude__DEFENSE = 2
};

/// Constant 'MOVE'.
enum
{
  rm_decision_interfaces__msg__Attitude__MOVE = 3
};

// Include directives for member types
// Member 'attitude_name'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/Attitude in the package rm_decision_interfaces.
typedef struct rm_decision_interfaces__msg__Attitude
{
  uint8_t attitude_type;
  rosidl_runtime_c__String attitude_name;
  float timestamp;
} rm_decision_interfaces__msg__Attitude;

// Struct for a sequence of rm_decision_interfaces__msg__Attitude.
typedef struct rm_decision_interfaces__msg__Attitude__Sequence
{
  rm_decision_interfaces__msg__Attitude * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__Attitude__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__STRUCT_H_
