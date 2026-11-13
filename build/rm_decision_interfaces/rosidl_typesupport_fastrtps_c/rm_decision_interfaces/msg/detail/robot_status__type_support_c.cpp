// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice
#include "rm_decision_interfaces/msg/detail/robot_status__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "rm_decision_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "rm_decision_interfaces/msg/detail/robot_status__struct.h"
#include "rm_decision_interfaces/msg/detail/robot_status__functions.h"
#include "fastcdr/Cdr.h"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif

#include "builtin_interfaces/msg/detail/time__functions.h"  // stamp, zone_stamp

// forward declare type support functions
ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_rm_decision_interfaces
size_t get_serialized_size_builtin_interfaces__msg__Time(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_rm_decision_interfaces
size_t max_serialized_size_builtin_interfaces__msg__Time(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_rm_decision_interfaces
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, builtin_interfaces, msg, Time)();


using _RobotStatus__ros_msg_type = rm_decision_interfaces__msg__RobotStatus;

static bool _RobotStatus__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _RobotStatus__ros_msg_type * ros_message = static_cast<const _RobotStatus__ros_msg_type *>(untyped_ros_message);
  // Field name: robot_id
  {
    cdr << ros_message->robot_id;
  }

  // Field name: current_hp
  {
    cdr << ros_message->current_hp;
  }

  // Field name: friend_colcor
  {
    cdr << (ros_message->friend_colcor ? true : false);
  }

  // Field name: shooter_heat
  {
    cdr << ros_message->shooter_heat;
  }

  // Field name: remain_time
  {
    cdr << ros_message->remain_time;
  }

  // Field name: game_process
  {
    cdr << ros_message->game_process;
  }

  // Field name: hit_warning
  {
    cdr << ros_message->hit_warning;
  }

  // Field name: base_virtual_shield
  {
    cdr << ros_message->base_virtual_shield;
  }

  // Field name: resurrection
  {
    cdr << ros_message->resurrection;
  }

  // Field name: outpost_hp
  {
    cdr << ros_message->outpost_hp;
  }

  // Field name: enemy_outpost_hp
  {
    cdr << ros_message->enemy_outpost_hp;
  }

  // Field name: base_hp
  {
    cdr << ros_message->base_hp;
  }

  // Field name: enemy_base_hp
  {
    cdr << ros_message->enemy_base_hp;
  }

  // Field name: bullets_fired
  {
    cdr << ros_message->bullets_fired;
  }

  // Field name: remaining_energy
  {
    cdr << ros_message->remaining_energy;
  }

  // Field name: energy_rune
  {
    cdr << ros_message->energy_rune;
  }

  // Field name: self_aim
  {
    cdr << ros_message->self_aim;
  }

  // Field name: target_x
  {
    cdr << ros_message->target_x;
  }

  // Field name: target_y
  {
    cdr << ros_message->target_y;
  }

  // Field name: radar_set
  {
    cdr << ros_message->radar_set;
  }

  // Field name: radar_x
  {
    cdr << ros_message->radar_x;
  }

  // Field name: radar_y
  {
    cdr << ros_message->radar_y;
  }

  // Field name: ext_x
  {
    cdr << ros_message->ext_x;
  }

  // Field name: ext_y
  {
    cdr << ros_message->ext_y;
  }

  // Field name: aim_x
  {
    cdr << ros_message->aim_x;
  }

  // Field name: aim_y
  {
    cdr << ros_message->aim_y;
  }

  // Field name: mode
  {
    cdr << ros_message->mode;
  }

  // Field name: distance_3d
  {
    cdr << ros_message->distance_3d;
  }

  // Field name: center_ours_progress
  {
    cdr << ros_message->center_ours_progress;
  }

  // Field name: center_enemy_progress
  {
    cdr << ros_message->center_enemy_progress;
  }

  // Field name: own_highland_ours_progress
  {
    cdr << ros_message->own_highland_ours_progress;
  }

  // Field name: own_highland_enemy_progress
  {
    cdr << ros_message->own_highland_enemy_progress;
  }

  // Field name: enemy_highland_ours_progress
  {
    cdr << ros_message->enemy_highland_ours_progress;
  }

  // Field name: enemy_highland_enemy_progress
  {
    cdr << ros_message->enemy_highland_enemy_progress;
  }

  // Field name: center_owner
  {
    cdr << ros_message->center_owner;
  }

  // Field name: own_highland_owner
  {
    cdr << ros_message->own_highland_owner;
  }

  // Field name: enemy_highland_owner
  {
    cdr << ros_message->enemy_highland_owner;
  }

  // Field name: our_control_score
  {
    cdr << ros_message->our_control_score;
  }

  // Field name: enemy_control_score
  {
    cdr << ros_message->enemy_control_score;
  }

  // Field name: tunnel_buff_active
  {
    cdr << ros_message->tunnel_buff_active;
  }

  // Field name: tunnel_buff_remaining_s
  {
    cdr << ros_message->tunnel_buff_remaining_s;
  }

  // Field name: virtual_state
  {
    cdr << ros_message->virtual_state;
  }

  // Field name: enemy_on_highland_num
  {
    cdr << ros_message->enemy_on_highland_num;
  }

  // Field name: enemy_in_center_num
  {
    cdr << ros_message->enemy_in_center_num;
  }

  // Field name: stamp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, builtin_interfaces, msg, Time
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->stamp, cdr))
    {
      return false;
    }
  }

  // Field name: center_activation
  {
    cdr << ros_message->center_activation;
  }

  // Field name: own_highland_activation
  {
    cdr << ros_message->own_highland_activation;
  }

  // Field name: enemy_highland_activation
  {
    cdr << ros_message->enemy_highland_activation;
  }

  // Field name: zone_stamp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, builtin_interfaces, msg, Time
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->zone_stamp, cdr))
    {
      return false;
    }
  }

  // Field name: own_supply_rfid
  {
    cdr << ros_message->own_supply_rfid;
  }

  return true;
}

static bool _RobotStatus__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _RobotStatus__ros_msg_type * ros_message = static_cast<_RobotStatus__ros_msg_type *>(untyped_ros_message);
  // Field name: robot_id
  {
    cdr >> ros_message->robot_id;
  }

  // Field name: current_hp
  {
    cdr >> ros_message->current_hp;
  }

  // Field name: friend_colcor
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->friend_colcor = tmp ? true : false;
  }

  // Field name: shooter_heat
  {
    cdr >> ros_message->shooter_heat;
  }

  // Field name: remain_time
  {
    cdr >> ros_message->remain_time;
  }

  // Field name: game_process
  {
    cdr >> ros_message->game_process;
  }

  // Field name: hit_warning
  {
    cdr >> ros_message->hit_warning;
  }

  // Field name: base_virtual_shield
  {
    cdr >> ros_message->base_virtual_shield;
  }

  // Field name: resurrection
  {
    cdr >> ros_message->resurrection;
  }

  // Field name: outpost_hp
  {
    cdr >> ros_message->outpost_hp;
  }

  // Field name: enemy_outpost_hp
  {
    cdr >> ros_message->enemy_outpost_hp;
  }

  // Field name: base_hp
  {
    cdr >> ros_message->base_hp;
  }

  // Field name: enemy_base_hp
  {
    cdr >> ros_message->enemy_base_hp;
  }

  // Field name: bullets_fired
  {
    cdr >> ros_message->bullets_fired;
  }

  // Field name: remaining_energy
  {
    cdr >> ros_message->remaining_energy;
  }

  // Field name: energy_rune
  {
    cdr >> ros_message->energy_rune;
  }

  // Field name: self_aim
  {
    cdr >> ros_message->self_aim;
  }

  // Field name: target_x
  {
    cdr >> ros_message->target_x;
  }

  // Field name: target_y
  {
    cdr >> ros_message->target_y;
  }

  // Field name: radar_set
  {
    cdr >> ros_message->radar_set;
  }

  // Field name: radar_x
  {
    cdr >> ros_message->radar_x;
  }

  // Field name: radar_y
  {
    cdr >> ros_message->radar_y;
  }

  // Field name: ext_x
  {
    cdr >> ros_message->ext_x;
  }

  // Field name: ext_y
  {
    cdr >> ros_message->ext_y;
  }

  // Field name: aim_x
  {
    cdr >> ros_message->aim_x;
  }

  // Field name: aim_y
  {
    cdr >> ros_message->aim_y;
  }

  // Field name: mode
  {
    cdr >> ros_message->mode;
  }

  // Field name: distance_3d
  {
    cdr >> ros_message->distance_3d;
  }

  // Field name: center_ours_progress
  {
    cdr >> ros_message->center_ours_progress;
  }

  // Field name: center_enemy_progress
  {
    cdr >> ros_message->center_enemy_progress;
  }

  // Field name: own_highland_ours_progress
  {
    cdr >> ros_message->own_highland_ours_progress;
  }

  // Field name: own_highland_enemy_progress
  {
    cdr >> ros_message->own_highland_enemy_progress;
  }

  // Field name: enemy_highland_ours_progress
  {
    cdr >> ros_message->enemy_highland_ours_progress;
  }

  // Field name: enemy_highland_enemy_progress
  {
    cdr >> ros_message->enemy_highland_enemy_progress;
  }

  // Field name: center_owner
  {
    cdr >> ros_message->center_owner;
  }

  // Field name: own_highland_owner
  {
    cdr >> ros_message->own_highland_owner;
  }

  // Field name: enemy_highland_owner
  {
    cdr >> ros_message->enemy_highland_owner;
  }

  // Field name: our_control_score
  {
    cdr >> ros_message->our_control_score;
  }

  // Field name: enemy_control_score
  {
    cdr >> ros_message->enemy_control_score;
  }

  // Field name: tunnel_buff_active
  {
    cdr >> ros_message->tunnel_buff_active;
  }

  // Field name: tunnel_buff_remaining_s
  {
    cdr >> ros_message->tunnel_buff_remaining_s;
  }

  // Field name: virtual_state
  {
    cdr >> ros_message->virtual_state;
  }

  // Field name: enemy_on_highland_num
  {
    cdr >> ros_message->enemy_on_highland_num;
  }

  // Field name: enemy_in_center_num
  {
    cdr >> ros_message->enemy_in_center_num;
  }

  // Field name: stamp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, builtin_interfaces, msg, Time
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->stamp))
    {
      return false;
    }
  }

  // Field name: center_activation
  {
    cdr >> ros_message->center_activation;
  }

  // Field name: own_highland_activation
  {
    cdr >> ros_message->own_highland_activation;
  }

  // Field name: enemy_highland_activation
  {
    cdr >> ros_message->enemy_highland_activation;
  }

  // Field name: zone_stamp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, builtin_interfaces, msg, Time
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->zone_stamp))
    {
      return false;
    }
  }

  // Field name: own_supply_rfid
  {
    cdr >> ros_message->own_supply_rfid;
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rm_decision_interfaces
size_t get_serialized_size_rm_decision_interfaces__msg__RobotStatus(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _RobotStatus__ros_msg_type * ros_message = static_cast<const _RobotStatus__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name robot_id
  {
    size_t item_size = sizeof(ros_message->robot_id);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name current_hp
  {
    size_t item_size = sizeof(ros_message->current_hp);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name friend_colcor
  {
    size_t item_size = sizeof(ros_message->friend_colcor);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name shooter_heat
  {
    size_t item_size = sizeof(ros_message->shooter_heat);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name remain_time
  {
    size_t item_size = sizeof(ros_message->remain_time);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name game_process
  {
    size_t item_size = sizeof(ros_message->game_process);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name hit_warning
  {
    size_t item_size = sizeof(ros_message->hit_warning);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name base_virtual_shield
  {
    size_t item_size = sizeof(ros_message->base_virtual_shield);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name resurrection
  {
    size_t item_size = sizeof(ros_message->resurrection);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name outpost_hp
  {
    size_t item_size = sizeof(ros_message->outpost_hp);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_outpost_hp
  {
    size_t item_size = sizeof(ros_message->enemy_outpost_hp);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name base_hp
  {
    size_t item_size = sizeof(ros_message->base_hp);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_base_hp
  {
    size_t item_size = sizeof(ros_message->enemy_base_hp);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name bullets_fired
  {
    size_t item_size = sizeof(ros_message->bullets_fired);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name remaining_energy
  {
    size_t item_size = sizeof(ros_message->remaining_energy);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name energy_rune
  {
    size_t item_size = sizeof(ros_message->energy_rune);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name self_aim
  {
    size_t item_size = sizeof(ros_message->self_aim);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name target_x
  {
    size_t item_size = sizeof(ros_message->target_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name target_y
  {
    size_t item_size = sizeof(ros_message->target_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name radar_set
  {
    size_t item_size = sizeof(ros_message->radar_set);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name radar_x
  {
    size_t item_size = sizeof(ros_message->radar_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name radar_y
  {
    size_t item_size = sizeof(ros_message->radar_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name ext_x
  {
    size_t item_size = sizeof(ros_message->ext_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name ext_y
  {
    size_t item_size = sizeof(ros_message->ext_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name aim_x
  {
    size_t item_size = sizeof(ros_message->aim_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name aim_y
  {
    size_t item_size = sizeof(ros_message->aim_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name mode
  {
    size_t item_size = sizeof(ros_message->mode);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name distance_3d
  {
    size_t item_size = sizeof(ros_message->distance_3d);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name center_ours_progress
  {
    size_t item_size = sizeof(ros_message->center_ours_progress);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name center_enemy_progress
  {
    size_t item_size = sizeof(ros_message->center_enemy_progress);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name own_highland_ours_progress
  {
    size_t item_size = sizeof(ros_message->own_highland_ours_progress);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name own_highland_enemy_progress
  {
    size_t item_size = sizeof(ros_message->own_highland_enemy_progress);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_highland_ours_progress
  {
    size_t item_size = sizeof(ros_message->enemy_highland_ours_progress);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_highland_enemy_progress
  {
    size_t item_size = sizeof(ros_message->enemy_highland_enemy_progress);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name center_owner
  {
    size_t item_size = sizeof(ros_message->center_owner);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name own_highland_owner
  {
    size_t item_size = sizeof(ros_message->own_highland_owner);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_highland_owner
  {
    size_t item_size = sizeof(ros_message->enemy_highland_owner);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name our_control_score
  {
    size_t item_size = sizeof(ros_message->our_control_score);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_control_score
  {
    size_t item_size = sizeof(ros_message->enemy_control_score);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name tunnel_buff_active
  {
    size_t item_size = sizeof(ros_message->tunnel_buff_active);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name tunnel_buff_remaining_s
  {
    size_t item_size = sizeof(ros_message->tunnel_buff_remaining_s);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name virtual_state
  {
    size_t item_size = sizeof(ros_message->virtual_state);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_on_highland_num
  {
    size_t item_size = sizeof(ros_message->enemy_on_highland_num);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_in_center_num
  {
    size_t item_size = sizeof(ros_message->enemy_in_center_num);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name stamp

  current_alignment += get_serialized_size_builtin_interfaces__msg__Time(
    &(ros_message->stamp), current_alignment);
  // field.name center_activation
  {
    size_t item_size = sizeof(ros_message->center_activation);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name own_highland_activation
  {
    size_t item_size = sizeof(ros_message->own_highland_activation);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name enemy_highland_activation
  {
    size_t item_size = sizeof(ros_message->enemy_highland_activation);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name zone_stamp

  current_alignment += get_serialized_size_builtin_interfaces__msg__Time(
    &(ros_message->zone_stamp), current_alignment);
  // field.name own_supply_rfid
  {
    size_t item_size = sizeof(ros_message->own_supply_rfid);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

static uint32_t _RobotStatus__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_rm_decision_interfaces__msg__RobotStatus(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rm_decision_interfaces
size_t max_serialized_size_rm_decision_interfaces__msg__RobotStatus(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // member: robot_id
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: current_hp
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: friend_colcor
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: shooter_heat
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: remain_time
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: game_process
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: hit_warning
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: base_virtual_shield
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: resurrection
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: outpost_hp
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: enemy_outpost_hp
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: base_hp
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: enemy_base_hp
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: bullets_fired
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: remaining_energy
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: energy_rune
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: self_aim
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: target_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: target_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: radar_set
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: radar_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: radar_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: ext_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: ext_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: aim_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: aim_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: mode
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: distance_3d
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: center_ours_progress
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: center_enemy_progress
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: own_highland_ours_progress
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: own_highland_enemy_progress
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: enemy_highland_ours_progress
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: enemy_highland_enemy_progress
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: center_owner
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: own_highland_owner
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: enemy_highland_owner
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: our_control_score
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: enemy_control_score
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: tunnel_buff_active
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: tunnel_buff_remaining_s
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint16_t);
    current_alignment += array_size * sizeof(uint16_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint16_t));
  }
  // member: virtual_state
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: enemy_on_highland_num
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: enemy_in_center_num
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: stamp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_builtin_interfaces__msg__Time(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: center_activation
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: own_highland_activation
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: enemy_highland_activation
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: zone_stamp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_builtin_interfaces__msg__Time(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: own_supply_rfid
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = rm_decision_interfaces__msg__RobotStatus;
    is_plain =
      (
      offsetof(DataType, own_supply_rfid) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _RobotStatus__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_rm_decision_interfaces__msg__RobotStatus(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_RobotStatus = {
  "rm_decision_interfaces::msg",
  "RobotStatus",
  _RobotStatus__cdr_serialize,
  _RobotStatus__cdr_deserialize,
  _RobotStatus__get_serialized_size,
  _RobotStatus__max_serialized_size
};

static rosidl_message_type_support_t _RobotStatus__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_RobotStatus,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, rm_decision_interfaces, msg, RobotStatus)() {
  return &_RobotStatus__type_support;
}

#if defined(__cplusplus)
}
#endif
