// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rm_decision_interfaces/msg/detail/robot_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rm_decision_interfaces
{

namespace msg
{

namespace builder
{

class Init_RobotStatus_own_supply_rfid
{
public:
  explicit Init_RobotStatus_own_supply_rfid(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  ::rm_decision_interfaces::msg::RobotStatus own_supply_rfid(::rm_decision_interfaces::msg::RobotStatus::_own_supply_rfid_type arg)
  {
    msg_.own_supply_rfid = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_zone_stamp
{
public:
  explicit Init_RobotStatus_zone_stamp(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_own_supply_rfid zone_stamp(::rm_decision_interfaces::msg::RobotStatus::_zone_stamp_type arg)
  {
    msg_.zone_stamp = std::move(arg);
    return Init_RobotStatus_own_supply_rfid(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_highland_activation
{
public:
  explicit Init_RobotStatus_enemy_highland_activation(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_zone_stamp enemy_highland_activation(::rm_decision_interfaces::msg::RobotStatus::_enemy_highland_activation_type arg)
  {
    msg_.enemy_highland_activation = std::move(arg);
    return Init_RobotStatus_zone_stamp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_own_highland_activation
{
public:
  explicit Init_RobotStatus_own_highland_activation(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_highland_activation own_highland_activation(::rm_decision_interfaces::msg::RobotStatus::_own_highland_activation_type arg)
  {
    msg_.own_highland_activation = std::move(arg);
    return Init_RobotStatus_enemy_highland_activation(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_center_activation
{
public:
  explicit Init_RobotStatus_center_activation(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_own_highland_activation center_activation(::rm_decision_interfaces::msg::RobotStatus::_center_activation_type arg)
  {
    msg_.center_activation = std::move(arg);
    return Init_RobotStatus_own_highland_activation(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_stamp
{
public:
  explicit Init_RobotStatus_stamp(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_center_activation stamp(::rm_decision_interfaces::msg::RobotStatus::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_RobotStatus_center_activation(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_in_center_num
{
public:
  explicit Init_RobotStatus_enemy_in_center_num(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_stamp enemy_in_center_num(::rm_decision_interfaces::msg::RobotStatus::_enemy_in_center_num_type arg)
  {
    msg_.enemy_in_center_num = std::move(arg);
    return Init_RobotStatus_stamp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_on_highland_num
{
public:
  explicit Init_RobotStatus_enemy_on_highland_num(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_in_center_num enemy_on_highland_num(::rm_decision_interfaces::msg::RobotStatus::_enemy_on_highland_num_type arg)
  {
    msg_.enemy_on_highland_num = std::move(arg);
    return Init_RobotStatus_enemy_in_center_num(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_virtual_state
{
public:
  explicit Init_RobotStatus_virtual_state(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_on_highland_num virtual_state(::rm_decision_interfaces::msg::RobotStatus::_virtual_state_type arg)
  {
    msg_.virtual_state = std::move(arg);
    return Init_RobotStatus_enemy_on_highland_num(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_tunnel_buff_remaining_s
{
public:
  explicit Init_RobotStatus_tunnel_buff_remaining_s(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_virtual_state tunnel_buff_remaining_s(::rm_decision_interfaces::msg::RobotStatus::_tunnel_buff_remaining_s_type arg)
  {
    msg_.tunnel_buff_remaining_s = std::move(arg);
    return Init_RobotStatus_virtual_state(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_tunnel_buff_active
{
public:
  explicit Init_RobotStatus_tunnel_buff_active(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_tunnel_buff_remaining_s tunnel_buff_active(::rm_decision_interfaces::msg::RobotStatus::_tunnel_buff_active_type arg)
  {
    msg_.tunnel_buff_active = std::move(arg);
    return Init_RobotStatus_tunnel_buff_remaining_s(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_control_score
{
public:
  explicit Init_RobotStatus_enemy_control_score(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_tunnel_buff_active enemy_control_score(::rm_decision_interfaces::msg::RobotStatus::_enemy_control_score_type arg)
  {
    msg_.enemy_control_score = std::move(arg);
    return Init_RobotStatus_tunnel_buff_active(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_our_control_score
{
public:
  explicit Init_RobotStatus_our_control_score(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_control_score our_control_score(::rm_decision_interfaces::msg::RobotStatus::_our_control_score_type arg)
  {
    msg_.our_control_score = std::move(arg);
    return Init_RobotStatus_enemy_control_score(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_highland_owner
{
public:
  explicit Init_RobotStatus_enemy_highland_owner(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_our_control_score enemy_highland_owner(::rm_decision_interfaces::msg::RobotStatus::_enemy_highland_owner_type arg)
  {
    msg_.enemy_highland_owner = std::move(arg);
    return Init_RobotStatus_our_control_score(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_own_highland_owner
{
public:
  explicit Init_RobotStatus_own_highland_owner(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_highland_owner own_highland_owner(::rm_decision_interfaces::msg::RobotStatus::_own_highland_owner_type arg)
  {
    msg_.own_highland_owner = std::move(arg);
    return Init_RobotStatus_enemy_highland_owner(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_center_owner
{
public:
  explicit Init_RobotStatus_center_owner(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_own_highland_owner center_owner(::rm_decision_interfaces::msg::RobotStatus::_center_owner_type arg)
  {
    msg_.center_owner = std::move(arg);
    return Init_RobotStatus_own_highland_owner(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_highland_enemy_progress
{
public:
  explicit Init_RobotStatus_enemy_highland_enemy_progress(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_center_owner enemy_highland_enemy_progress(::rm_decision_interfaces::msg::RobotStatus::_enemy_highland_enemy_progress_type arg)
  {
    msg_.enemy_highland_enemy_progress = std::move(arg);
    return Init_RobotStatus_center_owner(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_highland_ours_progress
{
public:
  explicit Init_RobotStatus_enemy_highland_ours_progress(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_highland_enemy_progress enemy_highland_ours_progress(::rm_decision_interfaces::msg::RobotStatus::_enemy_highland_ours_progress_type arg)
  {
    msg_.enemy_highland_ours_progress = std::move(arg);
    return Init_RobotStatus_enemy_highland_enemy_progress(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_own_highland_enemy_progress
{
public:
  explicit Init_RobotStatus_own_highland_enemy_progress(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_highland_ours_progress own_highland_enemy_progress(::rm_decision_interfaces::msg::RobotStatus::_own_highland_enemy_progress_type arg)
  {
    msg_.own_highland_enemy_progress = std::move(arg);
    return Init_RobotStatus_enemy_highland_ours_progress(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_own_highland_ours_progress
{
public:
  explicit Init_RobotStatus_own_highland_ours_progress(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_own_highland_enemy_progress own_highland_ours_progress(::rm_decision_interfaces::msg::RobotStatus::_own_highland_ours_progress_type arg)
  {
    msg_.own_highland_ours_progress = std::move(arg);
    return Init_RobotStatus_own_highland_enemy_progress(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_center_enemy_progress
{
public:
  explicit Init_RobotStatus_center_enemy_progress(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_own_highland_ours_progress center_enemy_progress(::rm_decision_interfaces::msg::RobotStatus::_center_enemy_progress_type arg)
  {
    msg_.center_enemy_progress = std::move(arg);
    return Init_RobotStatus_own_highland_ours_progress(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_center_ours_progress
{
public:
  explicit Init_RobotStatus_center_ours_progress(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_center_enemy_progress center_ours_progress(::rm_decision_interfaces::msg::RobotStatus::_center_ours_progress_type arg)
  {
    msg_.center_ours_progress = std::move(arg);
    return Init_RobotStatus_center_enemy_progress(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_distance_3d
{
public:
  explicit Init_RobotStatus_distance_3d(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_center_ours_progress distance_3d(::rm_decision_interfaces::msg::RobotStatus::_distance_3d_type arg)
  {
    msg_.distance_3d = std::move(arg);
    return Init_RobotStatus_center_ours_progress(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_mode
{
public:
  explicit Init_RobotStatus_mode(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_distance_3d mode(::rm_decision_interfaces::msg::RobotStatus::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_RobotStatus_distance_3d(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_aim_y
{
public:
  explicit Init_RobotStatus_aim_y(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_mode aim_y(::rm_decision_interfaces::msg::RobotStatus::_aim_y_type arg)
  {
    msg_.aim_y = std::move(arg);
    return Init_RobotStatus_mode(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_aim_x
{
public:
  explicit Init_RobotStatus_aim_x(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_aim_y aim_x(::rm_decision_interfaces::msg::RobotStatus::_aim_x_type arg)
  {
    msg_.aim_x = std::move(arg);
    return Init_RobotStatus_aim_y(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_ext_y
{
public:
  explicit Init_RobotStatus_ext_y(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_aim_x ext_y(::rm_decision_interfaces::msg::RobotStatus::_ext_y_type arg)
  {
    msg_.ext_y = std::move(arg);
    return Init_RobotStatus_aim_x(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_ext_x
{
public:
  explicit Init_RobotStatus_ext_x(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_ext_y ext_x(::rm_decision_interfaces::msg::RobotStatus::_ext_x_type arg)
  {
    msg_.ext_x = std::move(arg);
    return Init_RobotStatus_ext_y(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_radar_y
{
public:
  explicit Init_RobotStatus_radar_y(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_ext_x radar_y(::rm_decision_interfaces::msg::RobotStatus::_radar_y_type arg)
  {
    msg_.radar_y = std::move(arg);
    return Init_RobotStatus_ext_x(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_radar_x
{
public:
  explicit Init_RobotStatus_radar_x(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_radar_y radar_x(::rm_decision_interfaces::msg::RobotStatus::_radar_x_type arg)
  {
    msg_.radar_x = std::move(arg);
    return Init_RobotStatus_radar_y(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_radar_set
{
public:
  explicit Init_RobotStatus_radar_set(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_radar_x radar_set(::rm_decision_interfaces::msg::RobotStatus::_radar_set_type arg)
  {
    msg_.radar_set = std::move(arg);
    return Init_RobotStatus_radar_x(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_target_y
{
public:
  explicit Init_RobotStatus_target_y(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_radar_set target_y(::rm_decision_interfaces::msg::RobotStatus::_target_y_type arg)
  {
    msg_.target_y = std::move(arg);
    return Init_RobotStatus_radar_set(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_target_x
{
public:
  explicit Init_RobotStatus_target_x(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_target_y target_x(::rm_decision_interfaces::msg::RobotStatus::_target_x_type arg)
  {
    msg_.target_x = std::move(arg);
    return Init_RobotStatus_target_y(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_self_aim
{
public:
  explicit Init_RobotStatus_self_aim(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_target_x self_aim(::rm_decision_interfaces::msg::RobotStatus::_self_aim_type arg)
  {
    msg_.self_aim = std::move(arg);
    return Init_RobotStatus_target_x(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_energy_rune
{
public:
  explicit Init_RobotStatus_energy_rune(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_self_aim energy_rune(::rm_decision_interfaces::msg::RobotStatus::_energy_rune_type arg)
  {
    msg_.energy_rune = std::move(arg);
    return Init_RobotStatus_self_aim(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_remaining_energy
{
public:
  explicit Init_RobotStatus_remaining_energy(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_energy_rune remaining_energy(::rm_decision_interfaces::msg::RobotStatus::_remaining_energy_type arg)
  {
    msg_.remaining_energy = std::move(arg);
    return Init_RobotStatus_energy_rune(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_bullets_fired
{
public:
  explicit Init_RobotStatus_bullets_fired(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_remaining_energy bullets_fired(::rm_decision_interfaces::msg::RobotStatus::_bullets_fired_type arg)
  {
    msg_.bullets_fired = std::move(arg);
    return Init_RobotStatus_remaining_energy(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_base_hp
{
public:
  explicit Init_RobotStatus_enemy_base_hp(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_bullets_fired enemy_base_hp(::rm_decision_interfaces::msg::RobotStatus::_enemy_base_hp_type arg)
  {
    msg_.enemy_base_hp = std::move(arg);
    return Init_RobotStatus_bullets_fired(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_base_hp
{
public:
  explicit Init_RobotStatus_base_hp(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_base_hp base_hp(::rm_decision_interfaces::msg::RobotStatus::_base_hp_type arg)
  {
    msg_.base_hp = std::move(arg);
    return Init_RobotStatus_enemy_base_hp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_enemy_outpost_hp
{
public:
  explicit Init_RobotStatus_enemy_outpost_hp(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_base_hp enemy_outpost_hp(::rm_decision_interfaces::msg::RobotStatus::_enemy_outpost_hp_type arg)
  {
    msg_.enemy_outpost_hp = std::move(arg);
    return Init_RobotStatus_base_hp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_outpost_hp
{
public:
  explicit Init_RobotStatus_outpost_hp(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_enemy_outpost_hp outpost_hp(::rm_decision_interfaces::msg::RobotStatus::_outpost_hp_type arg)
  {
    msg_.outpost_hp = std::move(arg);
    return Init_RobotStatus_enemy_outpost_hp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_resurrection
{
public:
  explicit Init_RobotStatus_resurrection(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_outpost_hp resurrection(::rm_decision_interfaces::msg::RobotStatus::_resurrection_type arg)
  {
    msg_.resurrection = std::move(arg);
    return Init_RobotStatus_outpost_hp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_base_virtual_shield
{
public:
  explicit Init_RobotStatus_base_virtual_shield(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_resurrection base_virtual_shield(::rm_decision_interfaces::msg::RobotStatus::_base_virtual_shield_type arg)
  {
    msg_.base_virtual_shield = std::move(arg);
    return Init_RobotStatus_resurrection(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_hit_warning
{
public:
  explicit Init_RobotStatus_hit_warning(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_base_virtual_shield hit_warning(::rm_decision_interfaces::msg::RobotStatus::_hit_warning_type arg)
  {
    msg_.hit_warning = std::move(arg);
    return Init_RobotStatus_base_virtual_shield(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_game_process
{
public:
  explicit Init_RobotStatus_game_process(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_hit_warning game_process(::rm_decision_interfaces::msg::RobotStatus::_game_process_type arg)
  {
    msg_.game_process = std::move(arg);
    return Init_RobotStatus_hit_warning(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_remain_time
{
public:
  explicit Init_RobotStatus_remain_time(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_game_process remain_time(::rm_decision_interfaces::msg::RobotStatus::_remain_time_type arg)
  {
    msg_.remain_time = std::move(arg);
    return Init_RobotStatus_game_process(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_shooter_heat
{
public:
  explicit Init_RobotStatus_shooter_heat(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_remain_time shooter_heat(::rm_decision_interfaces::msg::RobotStatus::_shooter_heat_type arg)
  {
    msg_.shooter_heat = std::move(arg);
    return Init_RobotStatus_remain_time(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_friend_colcor
{
public:
  explicit Init_RobotStatus_friend_colcor(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_shooter_heat friend_colcor(::rm_decision_interfaces::msg::RobotStatus::_friend_colcor_type arg)
  {
    msg_.friend_colcor = std::move(arg);
    return Init_RobotStatus_shooter_heat(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_current_hp
{
public:
  explicit Init_RobotStatus_current_hp(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_friend_colcor current_hp(::rm_decision_interfaces::msg::RobotStatus::_current_hp_type arg)
  {
    msg_.current_hp = std::move(arg);
    return Init_RobotStatus_friend_colcor(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_robot_id
{
public:
  Init_RobotStatus_robot_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RobotStatus_current_hp robot_id(::rm_decision_interfaces::msg::RobotStatus::_robot_id_type arg)
  {
    msg_.robot_id = std::move(arg);
    return Init_RobotStatus_current_hp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rm_decision_interfaces::msg::RobotStatus>()
{
  return rm_decision_interfaces::msg::builder::Init_RobotStatus_robot_id();
}

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_
