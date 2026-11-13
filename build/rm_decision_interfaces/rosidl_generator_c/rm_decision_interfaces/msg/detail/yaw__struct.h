// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/Yaw.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__YAW__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__YAW__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/Yaw in the package rm_decision_interfaces.
typedef struct rm_decision_interfaces__msg__Yaw
{
  float radar_yaw;
} rm_decision_interfaces__msg__Yaw;

// Struct for a sequence of rm_decision_interfaces__msg__Yaw.
typedef struct rm_decision_interfaces__msg__Yaw__Sequence
{
  rm_decision_interfaces__msg__Yaw * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__Yaw__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__YAW__STRUCT_H_
