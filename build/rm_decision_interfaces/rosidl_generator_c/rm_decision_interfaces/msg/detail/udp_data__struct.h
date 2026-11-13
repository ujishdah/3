// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/UdpData.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__UDP_DATA__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__UDP_DATA__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/UdpData in the package rm_decision_interfaces.
/**
  * float64 aim_x
  * float64 aim_y
  * float64 distance_3d
  * int16   mode
 */
typedef struct rm_decision_interfaces__msg__UdpData
{
  uint8_t structure_needs_at_least_one_member;
} rm_decision_interfaces__msg__UdpData;

// Struct for a sequence of rm_decision_interfaces__msg__UdpData.
typedef struct rm_decision_interfaces__msg__UdpData__Sequence
{
  rm_decision_interfaces__msg__UdpData * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__UdpData__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__UDP_DATA__STRUCT_H_
