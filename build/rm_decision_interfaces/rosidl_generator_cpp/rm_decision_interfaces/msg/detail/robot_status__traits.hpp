// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "rm_decision_interfaces/msg/detail/robot_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'stamp'
// Member 'zone_stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace rm_decision_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const RobotStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: robot_id
  {
    out << "robot_id: ";
    rosidl_generator_traits::value_to_yaml(msg.robot_id, out);
    out << ", ";
  }

  // member: current_hp
  {
    out << "current_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.current_hp, out);
    out << ", ";
  }

  // member: friend_colcor
  {
    out << "friend_colcor: ";
    rosidl_generator_traits::value_to_yaml(msg.friend_colcor, out);
    out << ", ";
  }

  // member: shooter_heat
  {
    out << "shooter_heat: ";
    rosidl_generator_traits::value_to_yaml(msg.shooter_heat, out);
    out << ", ";
  }

  // member: remain_time
  {
    out << "remain_time: ";
    rosidl_generator_traits::value_to_yaml(msg.remain_time, out);
    out << ", ";
  }

  // member: game_process
  {
    out << "game_process: ";
    rosidl_generator_traits::value_to_yaml(msg.game_process, out);
    out << ", ";
  }

  // member: hit_warning
  {
    out << "hit_warning: ";
    rosidl_generator_traits::value_to_yaml(msg.hit_warning, out);
    out << ", ";
  }

  // member: base_virtual_shield
  {
    out << "base_virtual_shield: ";
    rosidl_generator_traits::value_to_yaml(msg.base_virtual_shield, out);
    out << ", ";
  }

  // member: resurrection
  {
    out << "resurrection: ";
    rosidl_generator_traits::value_to_yaml(msg.resurrection, out);
    out << ", ";
  }

  // member: outpost_hp
  {
    out << "outpost_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.outpost_hp, out);
    out << ", ";
  }

  // member: enemy_outpost_hp
  {
    out << "enemy_outpost_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_outpost_hp, out);
    out << ", ";
  }

  // member: base_hp
  {
    out << "base_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.base_hp, out);
    out << ", ";
  }

  // member: enemy_base_hp
  {
    out << "enemy_base_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_base_hp, out);
    out << ", ";
  }

  // member: bullets_fired
  {
    out << "bullets_fired: ";
    rosidl_generator_traits::value_to_yaml(msg.bullets_fired, out);
    out << ", ";
  }

  // member: remaining_energy
  {
    out << "remaining_energy: ";
    rosidl_generator_traits::value_to_yaml(msg.remaining_energy, out);
    out << ", ";
  }

  // member: energy_rune
  {
    out << "energy_rune: ";
    rosidl_generator_traits::value_to_yaml(msg.energy_rune, out);
    out << ", ";
  }

  // member: self_aim
  {
    out << "self_aim: ";
    rosidl_generator_traits::value_to_yaml(msg.self_aim, out);
    out << ", ";
  }

  // member: target_x
  {
    out << "target_x: ";
    rosidl_generator_traits::value_to_yaml(msg.target_x, out);
    out << ", ";
  }

  // member: target_y
  {
    out << "target_y: ";
    rosidl_generator_traits::value_to_yaml(msg.target_y, out);
    out << ", ";
  }

  // member: radar_set
  {
    out << "radar_set: ";
    rosidl_generator_traits::value_to_yaml(msg.radar_set, out);
    out << ", ";
  }

  // member: radar_x
  {
    out << "radar_x: ";
    rosidl_generator_traits::value_to_yaml(msg.radar_x, out);
    out << ", ";
  }

  // member: radar_y
  {
    out << "radar_y: ";
    rosidl_generator_traits::value_to_yaml(msg.radar_y, out);
    out << ", ";
  }

  // member: ext_x
  {
    out << "ext_x: ";
    rosidl_generator_traits::value_to_yaml(msg.ext_x, out);
    out << ", ";
  }

  // member: ext_y
  {
    out << "ext_y: ";
    rosidl_generator_traits::value_to_yaml(msg.ext_y, out);
    out << ", ";
  }

  // member: aim_x
  {
    out << "aim_x: ";
    rosidl_generator_traits::value_to_yaml(msg.aim_x, out);
    out << ", ";
  }

  // member: aim_y
  {
    out << "aim_y: ";
    rosidl_generator_traits::value_to_yaml(msg.aim_y, out);
    out << ", ";
  }

  // member: mode
  {
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << ", ";
  }

  // member: distance_3d
  {
    out << "distance_3d: ";
    rosidl_generator_traits::value_to_yaml(msg.distance_3d, out);
    out << ", ";
  }

  // member: center_ours_progress
  {
    out << "center_ours_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.center_ours_progress, out);
    out << ", ";
  }

  // member: center_enemy_progress
  {
    out << "center_enemy_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.center_enemy_progress, out);
    out << ", ";
  }

  // member: own_highland_ours_progress
  {
    out << "own_highland_ours_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.own_highland_ours_progress, out);
    out << ", ";
  }

  // member: own_highland_enemy_progress
  {
    out << "own_highland_enemy_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.own_highland_enemy_progress, out);
    out << ", ";
  }

  // member: enemy_highland_ours_progress
  {
    out << "enemy_highland_ours_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_highland_ours_progress, out);
    out << ", ";
  }

  // member: enemy_highland_enemy_progress
  {
    out << "enemy_highland_enemy_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_highland_enemy_progress, out);
    out << ", ";
  }

  // member: center_owner
  {
    out << "center_owner: ";
    rosidl_generator_traits::value_to_yaml(msg.center_owner, out);
    out << ", ";
  }

  // member: own_highland_owner
  {
    out << "own_highland_owner: ";
    rosidl_generator_traits::value_to_yaml(msg.own_highland_owner, out);
    out << ", ";
  }

  // member: enemy_highland_owner
  {
    out << "enemy_highland_owner: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_highland_owner, out);
    out << ", ";
  }

  // member: our_control_score
  {
    out << "our_control_score: ";
    rosidl_generator_traits::value_to_yaml(msg.our_control_score, out);
    out << ", ";
  }

  // member: enemy_control_score
  {
    out << "enemy_control_score: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_control_score, out);
    out << ", ";
  }

  // member: tunnel_buff_active
  {
    out << "tunnel_buff_active: ";
    rosidl_generator_traits::value_to_yaml(msg.tunnel_buff_active, out);
    out << ", ";
  }

  // member: tunnel_buff_remaining_s
  {
    out << "tunnel_buff_remaining_s: ";
    rosidl_generator_traits::value_to_yaml(msg.tunnel_buff_remaining_s, out);
    out << ", ";
  }

  // member: virtual_state
  {
    out << "virtual_state: ";
    rosidl_generator_traits::value_to_yaml(msg.virtual_state, out);
    out << ", ";
  }

  // member: enemy_on_highland_num
  {
    out << "enemy_on_highland_num: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_on_highland_num, out);
    out << ", ";
  }

  // member: enemy_in_center_num
  {
    out << "enemy_in_center_num: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_in_center_num, out);
    out << ", ";
  }

  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
    out << ", ";
  }

  // member: center_activation
  {
    out << "center_activation: ";
    rosidl_generator_traits::value_to_yaml(msg.center_activation, out);
    out << ", ";
  }

  // member: own_highland_activation
  {
    out << "own_highland_activation: ";
    rosidl_generator_traits::value_to_yaml(msg.own_highland_activation, out);
    out << ", ";
  }

  // member: enemy_highland_activation
  {
    out << "enemy_highland_activation: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_highland_activation, out);
    out << ", ";
  }

  // member: zone_stamp
  {
    out << "zone_stamp: ";
    to_flow_style_yaml(msg.zone_stamp, out);
    out << ", ";
  }

  // member: own_supply_rfid
  {
    out << "own_supply_rfid: ";
    rosidl_generator_traits::value_to_yaml(msg.own_supply_rfid, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const RobotStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: robot_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "robot_id: ";
    rosidl_generator_traits::value_to_yaml(msg.robot_id, out);
    out << "\n";
  }

  // member: current_hp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "current_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.current_hp, out);
    out << "\n";
  }

  // member: friend_colcor
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "friend_colcor: ";
    rosidl_generator_traits::value_to_yaml(msg.friend_colcor, out);
    out << "\n";
  }

  // member: shooter_heat
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "shooter_heat: ";
    rosidl_generator_traits::value_to_yaml(msg.shooter_heat, out);
    out << "\n";
  }

  // member: remain_time
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "remain_time: ";
    rosidl_generator_traits::value_to_yaml(msg.remain_time, out);
    out << "\n";
  }

  // member: game_process
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "game_process: ";
    rosidl_generator_traits::value_to_yaml(msg.game_process, out);
    out << "\n";
  }

  // member: hit_warning
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "hit_warning: ";
    rosidl_generator_traits::value_to_yaml(msg.hit_warning, out);
    out << "\n";
  }

  // member: base_virtual_shield
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "base_virtual_shield: ";
    rosidl_generator_traits::value_to_yaml(msg.base_virtual_shield, out);
    out << "\n";
  }

  // member: resurrection
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "resurrection: ";
    rosidl_generator_traits::value_to_yaml(msg.resurrection, out);
    out << "\n";
  }

  // member: outpost_hp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "outpost_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.outpost_hp, out);
    out << "\n";
  }

  // member: enemy_outpost_hp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_outpost_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_outpost_hp, out);
    out << "\n";
  }

  // member: base_hp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "base_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.base_hp, out);
    out << "\n";
  }

  // member: enemy_base_hp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_base_hp: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_base_hp, out);
    out << "\n";
  }

  // member: bullets_fired
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "bullets_fired: ";
    rosidl_generator_traits::value_to_yaml(msg.bullets_fired, out);
    out << "\n";
  }

  // member: remaining_energy
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "remaining_energy: ";
    rosidl_generator_traits::value_to_yaml(msg.remaining_energy, out);
    out << "\n";
  }

  // member: energy_rune
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "energy_rune: ";
    rosidl_generator_traits::value_to_yaml(msg.energy_rune, out);
    out << "\n";
  }

  // member: self_aim
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "self_aim: ";
    rosidl_generator_traits::value_to_yaml(msg.self_aim, out);
    out << "\n";
  }

  // member: target_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "target_x: ";
    rosidl_generator_traits::value_to_yaml(msg.target_x, out);
    out << "\n";
  }

  // member: target_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "target_y: ";
    rosidl_generator_traits::value_to_yaml(msg.target_y, out);
    out << "\n";
  }

  // member: radar_set
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "radar_set: ";
    rosidl_generator_traits::value_to_yaml(msg.radar_set, out);
    out << "\n";
  }

  // member: radar_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "radar_x: ";
    rosidl_generator_traits::value_to_yaml(msg.radar_x, out);
    out << "\n";
  }

  // member: radar_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "radar_y: ";
    rosidl_generator_traits::value_to_yaml(msg.radar_y, out);
    out << "\n";
  }

  // member: ext_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ext_x: ";
    rosidl_generator_traits::value_to_yaml(msg.ext_x, out);
    out << "\n";
  }

  // member: ext_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ext_y: ";
    rosidl_generator_traits::value_to_yaml(msg.ext_y, out);
    out << "\n";
  }

  // member: aim_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "aim_x: ";
    rosidl_generator_traits::value_to_yaml(msg.aim_x, out);
    out << "\n";
  }

  // member: aim_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "aim_y: ";
    rosidl_generator_traits::value_to_yaml(msg.aim_y, out);
    out << "\n";
  }

  // member: mode
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << "\n";
  }

  // member: distance_3d
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "distance_3d: ";
    rosidl_generator_traits::value_to_yaml(msg.distance_3d, out);
    out << "\n";
  }

  // member: center_ours_progress
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "center_ours_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.center_ours_progress, out);
    out << "\n";
  }

  // member: center_enemy_progress
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "center_enemy_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.center_enemy_progress, out);
    out << "\n";
  }

  // member: own_highland_ours_progress
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "own_highland_ours_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.own_highland_ours_progress, out);
    out << "\n";
  }

  // member: own_highland_enemy_progress
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "own_highland_enemy_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.own_highland_enemy_progress, out);
    out << "\n";
  }

  // member: enemy_highland_ours_progress
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_highland_ours_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_highland_ours_progress, out);
    out << "\n";
  }

  // member: enemy_highland_enemy_progress
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_highland_enemy_progress: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_highland_enemy_progress, out);
    out << "\n";
  }

  // member: center_owner
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "center_owner: ";
    rosidl_generator_traits::value_to_yaml(msg.center_owner, out);
    out << "\n";
  }

  // member: own_highland_owner
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "own_highland_owner: ";
    rosidl_generator_traits::value_to_yaml(msg.own_highland_owner, out);
    out << "\n";
  }

  // member: enemy_highland_owner
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_highland_owner: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_highland_owner, out);
    out << "\n";
  }

  // member: our_control_score
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "our_control_score: ";
    rosidl_generator_traits::value_to_yaml(msg.our_control_score, out);
    out << "\n";
  }

  // member: enemy_control_score
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_control_score: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_control_score, out);
    out << "\n";
  }

  // member: tunnel_buff_active
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "tunnel_buff_active: ";
    rosidl_generator_traits::value_to_yaml(msg.tunnel_buff_active, out);
    out << "\n";
  }

  // member: tunnel_buff_remaining_s
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "tunnel_buff_remaining_s: ";
    rosidl_generator_traits::value_to_yaml(msg.tunnel_buff_remaining_s, out);
    out << "\n";
  }

  // member: virtual_state
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "virtual_state: ";
    rosidl_generator_traits::value_to_yaml(msg.virtual_state, out);
    out << "\n";
  }

  // member: enemy_on_highland_num
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_on_highland_num: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_on_highland_num, out);
    out << "\n";
  }

  // member: enemy_in_center_num
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_in_center_num: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_in_center_num, out);
    out << "\n";
  }

  // member: stamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "stamp:\n";
    to_block_style_yaml(msg.stamp, out, indentation + 2);
  }

  // member: center_activation
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "center_activation: ";
    rosidl_generator_traits::value_to_yaml(msg.center_activation, out);
    out << "\n";
  }

  // member: own_highland_activation
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "own_highland_activation: ";
    rosidl_generator_traits::value_to_yaml(msg.own_highland_activation, out);
    out << "\n";
  }

  // member: enemy_highland_activation
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enemy_highland_activation: ";
    rosidl_generator_traits::value_to_yaml(msg.enemy_highland_activation, out);
    out << "\n";
  }

  // member: zone_stamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "zone_stamp:\n";
    to_block_style_yaml(msg.zone_stamp, out, indentation + 2);
  }

  // member: own_supply_rfid
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "own_supply_rfid: ";
    rosidl_generator_traits::value_to_yaml(msg.own_supply_rfid, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const RobotStatus & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace rm_decision_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use rm_decision_interfaces::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const rm_decision_interfaces::msg::RobotStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  rm_decision_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use rm_decision_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const rm_decision_interfaces::msg::RobotStatus & msg)
{
  return rm_decision_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<rm_decision_interfaces::msg::RobotStatus>()
{
  return "rm_decision_interfaces::msg::RobotStatus";
}

template<>
inline const char * name<rm_decision_interfaces::msg::RobotStatus>()
{
  return "rm_decision_interfaces/msg/RobotStatus";
}

template<>
struct has_fixed_size<rm_decision_interfaces::msg::RobotStatus>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<rm_decision_interfaces::msg::RobotStatus>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<rm_decision_interfaces::msg::RobotStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_
