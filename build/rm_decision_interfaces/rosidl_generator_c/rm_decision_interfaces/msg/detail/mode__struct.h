// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/Mode.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__MODE__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__MODE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/Mode in the package rm_decision_interfaces.
typedef struct rm_decision_interfaces__msg__Mode
{
  uint8_t mode;
} rm_decision_interfaces__msg__Mode;

// Struct for a sequence of rm_decision_interfaces__msg__Mode.
typedef struct rm_decision_interfaces__msg__Mode__Sequence
{
  rm_decision_interfaces__msg__Mode * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__Mode__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__MODE__STRUCT_H_
