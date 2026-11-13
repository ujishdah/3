// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice
#include "rm_decision_interfaces/msg/detail/robot_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
// Member `zone_stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"

bool
rm_decision_interfaces__msg__RobotStatus__init(rm_decision_interfaces__msg__RobotStatus * msg)
{
  if (!msg) {
    return false;
  }
  // robot_id
  // current_hp
  // friend_colcor
  // shooter_heat
  // remain_time
  // game_process
  // hit_warning
  // base_virtual_shield
  // resurrection
  // outpost_hp
  // enemy_outpost_hp
  // base_hp
  // enemy_base_hp
  // bullets_fired
  // remaining_energy
  // energy_rune
  // self_aim
  // target_x
  // target_y
  // radar_set
  // radar_x
  // radar_y
  // ext_x
  // ext_y
  // aim_x
  // aim_y
  // mode
  // distance_3d
  // center_ours_progress
  msg->center_ours_progress = -1;
  // center_enemy_progress
  msg->center_enemy_progress = -1;
  // own_highland_ours_progress
  msg->own_highland_ours_progress = -1;
  // own_highland_enemy_progress
  msg->own_highland_enemy_progress = -1;
  // enemy_highland_ours_progress
  msg->enemy_highland_ours_progress = -1;
  // enemy_highland_enemy_progress
  msg->enemy_highland_enemy_progress = -1;
  // center_owner
  msg->center_owner = 255;
  // own_highland_owner
  msg->own_highland_owner = 255;
  // enemy_highland_owner
  msg->enemy_highland_owner = 255;
  // our_control_score
  msg->our_control_score = 65535;
  // enemy_control_score
  msg->enemy_control_score = 65535;
  // tunnel_buff_active
  msg->tunnel_buff_active = 255;
  // tunnel_buff_remaining_s
  msg->tunnel_buff_remaining_s = 0;
  // virtual_state
  msg->virtual_state = 255;
  // enemy_on_highland_num
  msg->enemy_on_highland_num = 255;
  // enemy_in_center_num
  msg->enemy_in_center_num = 255;
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    rm_decision_interfaces__msg__RobotStatus__fini(msg);
    return false;
  }
  // center_activation
  msg->center_activation = 255;
  // own_highland_activation
  msg->own_highland_activation = 255;
  // enemy_highland_activation
  msg->enemy_highland_activation = 255;
  // zone_stamp
  if (!builtin_interfaces__msg__Time__init(&msg->zone_stamp)) {
    rm_decision_interfaces__msg__RobotStatus__fini(msg);
    return false;
  }
  // own_supply_rfid
  msg->own_supply_rfid = 255;
  return true;
}

void
rm_decision_interfaces__msg__RobotStatus__fini(rm_decision_interfaces__msg__RobotStatus * msg)
{
  if (!msg) {
    return;
  }
  // robot_id
  // current_hp
  // friend_colcor
  // shooter_heat
  // remain_time
  // game_process
  // hit_warning
  // base_virtual_shield
  // resurrection
  // outpost_hp
  // enemy_outpost_hp
  // base_hp
  // enemy_base_hp
  // bullets_fired
  // remaining_energy
  // energy_rune
  // self_aim
  // target_x
  // target_y
  // radar_set
  // radar_x
  // radar_y
  // ext_x
  // ext_y
  // aim_x
  // aim_y
  // mode
  // distance_3d
  // center_ours_progress
  // center_enemy_progress
  // own_highland_ours_progress
  // own_highland_enemy_progress
  // enemy_highland_ours_progress
  // enemy_highland_enemy_progress
  // center_owner
  // own_highland_owner
  // enemy_highland_owner
  // our_control_score
  // enemy_control_score
  // tunnel_buff_active
  // tunnel_buff_remaining_s
  // virtual_state
  // enemy_on_highland_num
  // enemy_in_center_num
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // center_activation
  // own_highland_activation
  // enemy_highland_activation
  // zone_stamp
  builtin_interfaces__msg__Time__fini(&msg->zone_stamp);
  // own_supply_rfid
}

bool
rm_decision_interfaces__msg__RobotStatus__are_equal(const rm_decision_interfaces__msg__RobotStatus * lhs, const rm_decision_interfaces__msg__RobotStatus * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // robot_id
  if (lhs->robot_id != rhs->robot_id) {
    return false;
  }
  // current_hp
  if (lhs->current_hp != rhs->current_hp) {
    return false;
  }
  // friend_colcor
  if (lhs->friend_colcor != rhs->friend_colcor) {
    return false;
  }
  // shooter_heat
  if (lhs->shooter_heat != rhs->shooter_heat) {
    return false;
  }
  // remain_time
  if (lhs->remain_time != rhs->remain_time) {
    return false;
  }
  // game_process
  if (lhs->game_process != rhs->game_process) {
    return false;
  }
  // hit_warning
  if (lhs->hit_warning != rhs->hit_warning) {
    return false;
  }
  // base_virtual_shield
  if (lhs->base_virtual_shield != rhs->base_virtual_shield) {
    return false;
  }
  // resurrection
  if (lhs->resurrection != rhs->resurrection) {
    return false;
  }
  // outpost_hp
  if (lhs->outpost_hp != rhs->outpost_hp) {
    return false;
  }
  // enemy_outpost_hp
  if (lhs->enemy_outpost_hp != rhs->enemy_outpost_hp) {
    return false;
  }
  // base_hp
  if (lhs->base_hp != rhs->base_hp) {
    return false;
  }
  // enemy_base_hp
  if (lhs->enemy_base_hp != rhs->enemy_base_hp) {
    return false;
  }
  // bullets_fired
  if (lhs->bullets_fired != rhs->bullets_fired) {
    return false;
  }
  // remaining_energy
  if (lhs->remaining_energy != rhs->remaining_energy) {
    return false;
  }
  // energy_rune
  if (lhs->energy_rune != rhs->energy_rune) {
    return false;
  }
  // self_aim
  if (lhs->self_aim != rhs->self_aim) {
    return false;
  }
  // target_x
  if (lhs->target_x != rhs->target_x) {
    return false;
  }
  // target_y
  if (lhs->target_y != rhs->target_y) {
    return false;
  }
  // radar_set
  if (lhs->radar_set != rhs->radar_set) {
    return false;
  }
  // radar_x
  if (lhs->radar_x != rhs->radar_x) {
    return false;
  }
  // radar_y
  if (lhs->radar_y != rhs->radar_y) {
    return false;
  }
  // ext_x
  if (lhs->ext_x != rhs->ext_x) {
    return false;
  }
  // ext_y
  if (lhs->ext_y != rhs->ext_y) {
    return false;
  }
  // aim_x
  if (lhs->aim_x != rhs->aim_x) {
    return false;
  }
  // aim_y
  if (lhs->aim_y != rhs->aim_y) {
    return false;
  }
  // mode
  if (lhs->mode != rhs->mode) {
    return false;
  }
  // distance_3d
  if (lhs->distance_3d != rhs->distance_3d) {
    return false;
  }
  // center_ours_progress
  if (lhs->center_ours_progress != rhs->center_ours_progress) {
    return false;
  }
  // center_enemy_progress
  if (lhs->center_enemy_progress != rhs->center_enemy_progress) {
    return false;
  }
  // own_highland_ours_progress
  if (lhs->own_highland_ours_progress != rhs->own_highland_ours_progress) {
    return false;
  }
  // own_highland_enemy_progress
  if (lhs->own_highland_enemy_progress != rhs->own_highland_enemy_progress) {
    return false;
  }
  // enemy_highland_ours_progress
  if (lhs->enemy_highland_ours_progress != rhs->enemy_highland_ours_progress) {
    return false;
  }
  // enemy_highland_enemy_progress
  if (lhs->enemy_highland_enemy_progress != rhs->enemy_highland_enemy_progress) {
    return false;
  }
  // center_owner
  if (lhs->center_owner != rhs->center_owner) {
    return false;
  }
  // own_highland_owner
  if (lhs->own_highland_owner != rhs->own_highland_owner) {
    return false;
  }
  // enemy_highland_owner
  if (lhs->enemy_highland_owner != rhs->enemy_highland_owner) {
    return false;
  }
  // our_control_score
  if (lhs->our_control_score != rhs->our_control_score) {
    return false;
  }
  // enemy_control_score
  if (lhs->enemy_control_score != rhs->enemy_control_score) {
    return false;
  }
  // tunnel_buff_active
  if (lhs->tunnel_buff_active != rhs->tunnel_buff_active) {
    return false;
  }
  // tunnel_buff_remaining_s
  if (lhs->tunnel_buff_remaining_s != rhs->tunnel_buff_remaining_s) {
    return false;
  }
  // virtual_state
  if (lhs->virtual_state != rhs->virtual_state) {
    return false;
  }
  // enemy_on_highland_num
  if (lhs->enemy_on_highland_num != rhs->enemy_on_highland_num) {
    return false;
  }
  // enemy_in_center_num
  if (lhs->enemy_in_center_num != rhs->enemy_in_center_num) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__are_equal(
      &(lhs->stamp), &(rhs->stamp)))
  {
    return false;
  }
  // center_activation
  if (lhs->center_activation != rhs->center_activation) {
    return false;
  }
  // own_highland_activation
  if (lhs->own_highland_activation != rhs->own_highland_activation) {
    return false;
  }
  // enemy_highland_activation
  if (lhs->enemy_highland_activation != rhs->enemy_highland_activation) {
    return false;
  }
  // zone_stamp
  if (!builtin_interfaces__msg__Time__are_equal(
      &(lhs->zone_stamp), &(rhs->zone_stamp)))
  {
    return false;
  }
  // own_supply_rfid
  if (lhs->own_supply_rfid != rhs->own_supply_rfid) {
    return false;
  }
  return true;
}

bool
rm_decision_interfaces__msg__RobotStatus__copy(
  const rm_decision_interfaces__msg__RobotStatus * input,
  rm_decision_interfaces__msg__RobotStatus * output)
{
  if (!input || !output) {
    return false;
  }
  // robot_id
  output->robot_id = input->robot_id;
  // current_hp
  output->current_hp = input->current_hp;
  // friend_colcor
  output->friend_colcor = input->friend_colcor;
  // shooter_heat
  output->shooter_heat = input->shooter_heat;
  // remain_time
  output->remain_time = input->remain_time;
  // game_process
  output->game_process = input->game_process;
  // hit_warning
  output->hit_warning = input->hit_warning;
  // base_virtual_shield
  output->base_virtual_shield = input->base_virtual_shield;
  // resurrection
  output->resurrection = input->resurrection;
  // outpost_hp
  output->outpost_hp = input->outpost_hp;
  // enemy_outpost_hp
  output->enemy_outpost_hp = input->enemy_outpost_hp;
  // base_hp
  output->base_hp = input->base_hp;
  // enemy_base_hp
  output->enemy_base_hp = input->enemy_base_hp;
  // bullets_fired
  output->bullets_fired = input->bullets_fired;
  // remaining_energy
  output->remaining_energy = input->remaining_energy;
  // energy_rune
  output->energy_rune = input->energy_rune;
  // self_aim
  output->self_aim = input->self_aim;
  // target_x
  output->target_x = input->target_x;
  // target_y
  output->target_y = input->target_y;
  // radar_set
  output->radar_set = input->radar_set;
  // radar_x
  output->radar_x = input->radar_x;
  // radar_y
  output->radar_y = input->radar_y;
  // ext_x
  output->ext_x = input->ext_x;
  // ext_y
  output->ext_y = input->ext_y;
  // aim_x
  output->aim_x = input->aim_x;
  // aim_y
  output->aim_y = input->aim_y;
  // mode
  output->mode = input->mode;
  // distance_3d
  output->distance_3d = input->distance_3d;
  // center_ours_progress
  output->center_ours_progress = input->center_ours_progress;
  // center_enemy_progress
  output->center_enemy_progress = input->center_enemy_progress;
  // own_highland_ours_progress
  output->own_highland_ours_progress = input->own_highland_ours_progress;
  // own_highland_enemy_progress
  output->own_highland_enemy_progress = input->own_highland_enemy_progress;
  // enemy_highland_ours_progress
  output->enemy_highland_ours_progress = input->enemy_highland_ours_progress;
  // enemy_highland_enemy_progress
  output->enemy_highland_enemy_progress = input->enemy_highland_enemy_progress;
  // center_owner
  output->center_owner = input->center_owner;
  // own_highland_owner
  output->own_highland_owner = input->own_highland_owner;
  // enemy_highland_owner
  output->enemy_highland_owner = input->enemy_highland_owner;
  // our_control_score
  output->our_control_score = input->our_control_score;
  // enemy_control_score
  output->enemy_control_score = input->enemy_control_score;
  // tunnel_buff_active
  output->tunnel_buff_active = input->tunnel_buff_active;
  // tunnel_buff_remaining_s
  output->tunnel_buff_remaining_s = input->tunnel_buff_remaining_s;
  // virtual_state
  output->virtual_state = input->virtual_state;
  // enemy_on_highland_num
  output->enemy_on_highland_num = input->enemy_on_highland_num;
  // enemy_in_center_num
  output->enemy_in_center_num = input->enemy_in_center_num;
  // stamp
  if (!builtin_interfaces__msg__Time__copy(
      &(input->stamp), &(output->stamp)))
  {
    return false;
  }
  // center_activation
  output->center_activation = input->center_activation;
  // own_highland_activation
  output->own_highland_activation = input->own_highland_activation;
  // enemy_highland_activation
  output->enemy_highland_activation = input->enemy_highland_activation;
  // zone_stamp
  if (!builtin_interfaces__msg__Time__copy(
      &(input->zone_stamp), &(output->zone_stamp)))
  {
    return false;
  }
  // own_supply_rfid
  output->own_supply_rfid = input->own_supply_rfid;
  return true;
}

rm_decision_interfaces__msg__RobotStatus *
rm_decision_interfaces__msg__RobotStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__RobotStatus * msg = (rm_decision_interfaces__msg__RobotStatus *)allocator.allocate(sizeof(rm_decision_interfaces__msg__RobotStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rm_decision_interfaces__msg__RobotStatus));
  bool success = rm_decision_interfaces__msg__RobotStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rm_decision_interfaces__msg__RobotStatus__destroy(rm_decision_interfaces__msg__RobotStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rm_decision_interfaces__msg__RobotStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rm_decision_interfaces__msg__RobotStatus__Sequence__init(rm_decision_interfaces__msg__RobotStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__RobotStatus * data = NULL;

  if (size) {
    data = (rm_decision_interfaces__msg__RobotStatus *)allocator.zero_allocate(size, sizeof(rm_decision_interfaces__msg__RobotStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rm_decision_interfaces__msg__RobotStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rm_decision_interfaces__msg__RobotStatus__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
rm_decision_interfaces__msg__RobotStatus__Sequence__fini(rm_decision_interfaces__msg__RobotStatus__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      rm_decision_interfaces__msg__RobotStatus__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

rm_decision_interfaces__msg__RobotStatus__Sequence *
rm_decision_interfaces__msg__RobotStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__RobotStatus__Sequence * array = (rm_decision_interfaces__msg__RobotStatus__Sequence *)allocator.allocate(sizeof(rm_decision_interfaces__msg__RobotStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rm_decision_interfaces__msg__RobotStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rm_decision_interfaces__msg__RobotStatus__Sequence__destroy(rm_decision_interfaces__msg__RobotStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rm_decision_interfaces__msg__RobotStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rm_decision_interfaces__msg__RobotStatus__Sequence__are_equal(const rm_decision_interfaces__msg__RobotStatus__Sequence * lhs, const rm_decision_interfaces__msg__RobotStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rm_decision_interfaces__msg__RobotStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rm_decision_interfaces__msg__RobotStatus__Sequence__copy(
  const rm_decision_interfaces__msg__RobotStatus__Sequence * input,
  rm_decision_interfaces__msg__RobotStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(rm_decision_interfaces__msg__RobotStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rm_decision_interfaces__msg__RobotStatus * data =
      (rm_decision_interfaces__msg__RobotStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rm_decision_interfaces__msg__RobotStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rm_decision_interfaces__msg__RobotStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rm_decision_interfaces__msg__RobotStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
