// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'stamp'
// Member 'zone_stamp'
#include "builtin_interfaces/msg/detail/time__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__rm_decision_interfaces__msg__RobotStatus __attribute__((deprecated))
#else
# define DEPRECATED__rm_decision_interfaces__msg__RobotStatus __declspec(deprecated)
#endif

namespace rm_decision_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct RobotStatus_
{
  using Type = RobotStatus_<ContainerAllocator>;

  explicit RobotStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init),
    zone_stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::DEFAULTS_ONLY == _init)
    {
      this->center_ours_progress = -1;
      this->center_enemy_progress = -1;
      this->own_highland_ours_progress = -1;
      this->own_highland_enemy_progress = -1;
      this->enemy_highland_ours_progress = -1;
      this->enemy_highland_enemy_progress = -1;
      this->center_owner = 255;
      this->own_highland_owner = 255;
      this->enemy_highland_owner = 255;
      this->our_control_score = 65535;
      this->enemy_control_score = 65535;
      this->tunnel_buff_active = 255;
      this->tunnel_buff_remaining_s = 0;
      this->virtual_state = 255;
      this->enemy_on_highland_num = 255;
      this->enemy_in_center_num = 255;
      this->center_activation = 255;
      this->own_highland_activation = 255;
      this->enemy_highland_activation = 255;
      this->own_supply_rfid = 255;
    } else if (rosidl_runtime_cpp::MessageInitialization::ZERO == _init) {
      this->robot_id = 0;
      this->current_hp = 0;
      this->friend_colcor = false;
      this->shooter_heat = 0;
      this->remain_time = 0;
      this->game_process = 0;
      this->hit_warning = 0;
      this->base_virtual_shield = 0;
      this->resurrection = 0;
      this->outpost_hp = 0;
      this->enemy_outpost_hp = 0;
      this->base_hp = 0;
      this->enemy_base_hp = 0;
      this->bullets_fired = 0;
      this->remaining_energy = 0;
      this->energy_rune = 0;
      this->self_aim = 0;
      this->target_x = 0.0;
      this->target_y = 0.0;
      this->radar_set = 0;
      this->radar_x = 0.0;
      this->radar_y = 0.0;
      this->ext_x = 0.0;
      this->ext_y = 0.0;
      this->aim_x = 0.0;
      this->aim_y = 0.0;
      this->mode = 0;
      this->distance_3d = 0.0;
      this->center_ours_progress = 0;
      this->center_enemy_progress = 0;
      this->own_highland_ours_progress = 0;
      this->own_highland_enemy_progress = 0;
      this->enemy_highland_ours_progress = 0;
      this->enemy_highland_enemy_progress = 0;
      this->center_owner = 0;
      this->own_highland_owner = 0;
      this->enemy_highland_owner = 0;
      this->our_control_score = 0;
      this->enemy_control_score = 0;
      this->tunnel_buff_active = 0;
      this->tunnel_buff_remaining_s = 0;
      this->virtual_state = 0;
      this->enemy_on_highland_num = 0;
      this->enemy_in_center_num = 0;
      this->center_activation = 0;
      this->own_highland_activation = 0;
      this->enemy_highland_activation = 0;
      this->own_supply_rfid = 0;
    }
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->robot_id = 0;
      this->current_hp = 0;
      this->friend_colcor = false;
      this->shooter_heat = 0;
      this->remain_time = 0;
      this->game_process = 0;
      this->hit_warning = 0;
      this->base_virtual_shield = 0;
      this->resurrection = 0;
      this->outpost_hp = 0;
      this->enemy_outpost_hp = 0;
      this->base_hp = 0;
      this->enemy_base_hp = 0;
      this->bullets_fired = 0;
      this->remaining_energy = 0;
      this->energy_rune = 0;
      this->self_aim = 0;
      this->target_x = 0.0;
      this->target_y = 0.0;
      this->radar_set = 0;
      this->radar_x = 0.0;
      this->radar_y = 0.0;
      this->ext_x = 0.0;
      this->ext_y = 0.0;
      this->aim_x = 0.0;
      this->aim_y = 0.0;
      this->mode = 0;
      this->distance_3d = 0.0;
    }
  }

  explicit RobotStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init),
    zone_stamp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::DEFAULTS_ONLY == _init)
    {
      this->center_ours_progress = -1;
      this->center_enemy_progress = -1;
      this->own_highland_ours_progress = -1;
      this->own_highland_enemy_progress = -1;
      this->enemy_highland_ours_progress = -1;
      this->enemy_highland_enemy_progress = -1;
      this->center_owner = 255;
      this->own_highland_owner = 255;
      this->enemy_highland_owner = 255;
      this->our_control_score = 65535;
      this->enemy_control_score = 65535;
      this->tunnel_buff_active = 255;
      this->tunnel_buff_remaining_s = 0;
      this->virtual_state = 255;
      this->enemy_on_highland_num = 255;
      this->enemy_in_center_num = 255;
      this->center_activation = 255;
      this->own_highland_activation = 255;
      this->enemy_highland_activation = 255;
      this->own_supply_rfid = 255;
    } else if (rosidl_runtime_cpp::MessageInitialization::ZERO == _init) {
      this->robot_id = 0;
      this->current_hp = 0;
      this->friend_colcor = false;
      this->shooter_heat = 0;
      this->remain_time = 0;
      this->game_process = 0;
      this->hit_warning = 0;
      this->base_virtual_shield = 0;
      this->resurrection = 0;
      this->outpost_hp = 0;
      this->enemy_outpost_hp = 0;
      this->base_hp = 0;
      this->enemy_base_hp = 0;
      this->bullets_fired = 0;
      this->remaining_energy = 0;
      this->energy_rune = 0;
      this->self_aim = 0;
      this->target_x = 0.0;
      this->target_y = 0.0;
      this->radar_set = 0;
      this->radar_x = 0.0;
      this->radar_y = 0.0;
      this->ext_x = 0.0;
      this->ext_y = 0.0;
      this->aim_x = 0.0;
      this->aim_y = 0.0;
      this->mode = 0;
      this->distance_3d = 0.0;
      this->center_ours_progress = 0;
      this->center_enemy_progress = 0;
      this->own_highland_ours_progress = 0;
      this->own_highland_enemy_progress = 0;
      this->enemy_highland_ours_progress = 0;
      this->enemy_highland_enemy_progress = 0;
      this->center_owner = 0;
      this->own_highland_owner = 0;
      this->enemy_highland_owner = 0;
      this->our_control_score = 0;
      this->enemy_control_score = 0;
      this->tunnel_buff_active = 0;
      this->tunnel_buff_remaining_s = 0;
      this->virtual_state = 0;
      this->enemy_on_highland_num = 0;
      this->enemy_in_center_num = 0;
      this->center_activation = 0;
      this->own_highland_activation = 0;
      this->enemy_highland_activation = 0;
      this->own_supply_rfid = 0;
    }
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->robot_id = 0;
      this->current_hp = 0;
      this->friend_colcor = false;
      this->shooter_heat = 0;
      this->remain_time = 0;
      this->game_process = 0;
      this->hit_warning = 0;
      this->base_virtual_shield = 0;
      this->resurrection = 0;
      this->outpost_hp = 0;
      this->enemy_outpost_hp = 0;
      this->base_hp = 0;
      this->enemy_base_hp = 0;
      this->bullets_fired = 0;
      this->remaining_energy = 0;
      this->energy_rune = 0;
      this->self_aim = 0;
      this->target_x = 0.0;
      this->target_y = 0.0;
      this->radar_set = 0;
      this->radar_x = 0.0;
      this->radar_y = 0.0;
      this->ext_x = 0.0;
      this->ext_y = 0.0;
      this->aim_x = 0.0;
      this->aim_y = 0.0;
      this->mode = 0;
      this->distance_3d = 0.0;
    }
  }

  // field types and members
  using _robot_id_type =
    uint8_t;
  _robot_id_type robot_id;
  using _current_hp_type =
    uint16_t;
  _current_hp_type current_hp;
  using _friend_colcor_type =
    bool;
  _friend_colcor_type friend_colcor;
  using _shooter_heat_type =
    uint16_t;
  _shooter_heat_type shooter_heat;
  using _remain_time_type =
    uint16_t;
  _remain_time_type remain_time;
  using _game_process_type =
    uint8_t;
  _game_process_type game_process;
  using _hit_warning_type =
    uint8_t;
  _hit_warning_type hit_warning;
  using _base_virtual_shield_type =
    uint8_t;
  _base_virtual_shield_type base_virtual_shield;
  using _resurrection_type =
    uint8_t;
  _resurrection_type resurrection;
  using _outpost_hp_type =
    uint16_t;
  _outpost_hp_type outpost_hp;
  using _enemy_outpost_hp_type =
    uint16_t;
  _enemy_outpost_hp_type enemy_outpost_hp;
  using _base_hp_type =
    uint16_t;
  _base_hp_type base_hp;
  using _enemy_base_hp_type =
    uint16_t;
  _enemy_base_hp_type enemy_base_hp;
  using _bullets_fired_type =
    uint16_t;
  _bullets_fired_type bullets_fired;
  using _remaining_energy_type =
    uint16_t;
  _remaining_energy_type remaining_energy;
  using _energy_rune_type =
    uint8_t;
  _energy_rune_type energy_rune;
  using _self_aim_type =
    uint8_t;
  _self_aim_type self_aim;
  using _target_x_type =
    double;
  _target_x_type target_x;
  using _target_y_type =
    double;
  _target_y_type target_y;
  using _radar_set_type =
    uint8_t;
  _radar_set_type radar_set;
  using _radar_x_type =
    double;
  _radar_x_type radar_x;
  using _radar_y_type =
    double;
  _radar_y_type radar_y;
  using _ext_x_type =
    double;
  _ext_x_type ext_x;
  using _ext_y_type =
    double;
  _ext_y_type ext_y;
  using _aim_x_type =
    double;
  _aim_x_type aim_x;
  using _aim_y_type =
    double;
  _aim_y_type aim_y;
  using _mode_type =
    int16_t;
  _mode_type mode;
  using _distance_3d_type =
    double;
  _distance_3d_type distance_3d;
  using _center_ours_progress_type =
    int8_t;
  _center_ours_progress_type center_ours_progress;
  using _center_enemy_progress_type =
    int8_t;
  _center_enemy_progress_type center_enemy_progress;
  using _own_highland_ours_progress_type =
    int8_t;
  _own_highland_ours_progress_type own_highland_ours_progress;
  using _own_highland_enemy_progress_type =
    int8_t;
  _own_highland_enemy_progress_type own_highland_enemy_progress;
  using _enemy_highland_ours_progress_type =
    int8_t;
  _enemy_highland_ours_progress_type enemy_highland_ours_progress;
  using _enemy_highland_enemy_progress_type =
    int8_t;
  _enemy_highland_enemy_progress_type enemy_highland_enemy_progress;
  using _center_owner_type =
    uint8_t;
  _center_owner_type center_owner;
  using _own_highland_owner_type =
    uint8_t;
  _own_highland_owner_type own_highland_owner;
  using _enemy_highland_owner_type =
    uint8_t;
  _enemy_highland_owner_type enemy_highland_owner;
  using _our_control_score_type =
    uint16_t;
  _our_control_score_type our_control_score;
  using _enemy_control_score_type =
    uint16_t;
  _enemy_control_score_type enemy_control_score;
  using _tunnel_buff_active_type =
    uint8_t;
  _tunnel_buff_active_type tunnel_buff_active;
  using _tunnel_buff_remaining_s_type =
    uint16_t;
  _tunnel_buff_remaining_s_type tunnel_buff_remaining_s;
  using _virtual_state_type =
    uint8_t;
  _virtual_state_type virtual_state;
  using _enemy_on_highland_num_type =
    uint8_t;
  _enemy_on_highland_num_type enemy_on_highland_num;
  using _enemy_in_center_num_type =
    uint8_t;
  _enemy_in_center_num_type enemy_in_center_num;
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _center_activation_type =
    uint8_t;
  _center_activation_type center_activation;
  using _own_highland_activation_type =
    uint8_t;
  _own_highland_activation_type own_highland_activation;
  using _enemy_highland_activation_type =
    uint8_t;
  _enemy_highland_activation_type enemy_highland_activation;
  using _zone_stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _zone_stamp_type zone_stamp;
  using _own_supply_rfid_type =
    uint8_t;
  _own_supply_rfid_type own_supply_rfid;

  // setters for named parameter idiom
  Type & set__robot_id(
    const uint8_t & _arg)
  {
    this->robot_id = _arg;
    return *this;
  }
  Type & set__current_hp(
    const uint16_t & _arg)
  {
    this->current_hp = _arg;
    return *this;
  }
  Type & set__friend_colcor(
    const bool & _arg)
  {
    this->friend_colcor = _arg;
    return *this;
  }
  Type & set__shooter_heat(
    const uint16_t & _arg)
  {
    this->shooter_heat = _arg;
    return *this;
  }
  Type & set__remain_time(
    const uint16_t & _arg)
  {
    this->remain_time = _arg;
    return *this;
  }
  Type & set__game_process(
    const uint8_t & _arg)
  {
    this->game_process = _arg;
    return *this;
  }
  Type & set__hit_warning(
    const uint8_t & _arg)
  {
    this->hit_warning = _arg;
    return *this;
  }
  Type & set__base_virtual_shield(
    const uint8_t & _arg)
  {
    this->base_virtual_shield = _arg;
    return *this;
  }
  Type & set__resurrection(
    const uint8_t & _arg)
  {
    this->resurrection = _arg;
    return *this;
  }
  Type & set__outpost_hp(
    const uint16_t & _arg)
  {
    this->outpost_hp = _arg;
    return *this;
  }
  Type & set__enemy_outpost_hp(
    const uint16_t & _arg)
  {
    this->enemy_outpost_hp = _arg;
    return *this;
  }
  Type & set__base_hp(
    const uint16_t & _arg)
  {
    this->base_hp = _arg;
    return *this;
  }
  Type & set__enemy_base_hp(
    const uint16_t & _arg)
  {
    this->enemy_base_hp = _arg;
    return *this;
  }
  Type & set__bullets_fired(
    const uint16_t & _arg)
  {
    this->bullets_fired = _arg;
    return *this;
  }
  Type & set__remaining_energy(
    const uint16_t & _arg)
  {
    this->remaining_energy = _arg;
    return *this;
  }
  Type & set__energy_rune(
    const uint8_t & _arg)
  {
    this->energy_rune = _arg;
    return *this;
  }
  Type & set__self_aim(
    const uint8_t & _arg)
  {
    this->self_aim = _arg;
    return *this;
  }
  Type & set__target_x(
    const double & _arg)
  {
    this->target_x = _arg;
    return *this;
  }
  Type & set__target_y(
    const double & _arg)
  {
    this->target_y = _arg;
    return *this;
  }
  Type & set__radar_set(
    const uint8_t & _arg)
  {
    this->radar_set = _arg;
    return *this;
  }
  Type & set__radar_x(
    const double & _arg)
  {
    this->radar_x = _arg;
    return *this;
  }
  Type & set__radar_y(
    const double & _arg)
  {
    this->radar_y = _arg;
    return *this;
  }
  Type & set__ext_x(
    const double & _arg)
  {
    this->ext_x = _arg;
    return *this;
  }
  Type & set__ext_y(
    const double & _arg)
  {
    this->ext_y = _arg;
    return *this;
  }
  Type & set__aim_x(
    const double & _arg)
  {
    this->aim_x = _arg;
    return *this;
  }
  Type & set__aim_y(
    const double & _arg)
  {
    this->aim_y = _arg;
    return *this;
  }
  Type & set__mode(
    const int16_t & _arg)
  {
    this->mode = _arg;
    return *this;
  }
  Type & set__distance_3d(
    const double & _arg)
  {
    this->distance_3d = _arg;
    return *this;
  }
  Type & set__center_ours_progress(
    const int8_t & _arg)
  {
    this->center_ours_progress = _arg;
    return *this;
  }
  Type & set__center_enemy_progress(
    const int8_t & _arg)
  {
    this->center_enemy_progress = _arg;
    return *this;
  }
  Type & set__own_highland_ours_progress(
    const int8_t & _arg)
  {
    this->own_highland_ours_progress = _arg;
    return *this;
  }
  Type & set__own_highland_enemy_progress(
    const int8_t & _arg)
  {
    this->own_highland_enemy_progress = _arg;
    return *this;
  }
  Type & set__enemy_highland_ours_progress(
    const int8_t & _arg)
  {
    this->enemy_highland_ours_progress = _arg;
    return *this;
  }
  Type & set__enemy_highland_enemy_progress(
    const int8_t & _arg)
  {
    this->enemy_highland_enemy_progress = _arg;
    return *this;
  }
  Type & set__center_owner(
    const uint8_t & _arg)
  {
    this->center_owner = _arg;
    return *this;
  }
  Type & set__own_highland_owner(
    const uint8_t & _arg)
  {
    this->own_highland_owner = _arg;
    return *this;
  }
  Type & set__enemy_highland_owner(
    const uint8_t & _arg)
  {
    this->enemy_highland_owner = _arg;
    return *this;
  }
  Type & set__our_control_score(
    const uint16_t & _arg)
  {
    this->our_control_score = _arg;
    return *this;
  }
  Type & set__enemy_control_score(
    const uint16_t & _arg)
  {
    this->enemy_control_score = _arg;
    return *this;
  }
  Type & set__tunnel_buff_active(
    const uint8_t & _arg)
  {
    this->tunnel_buff_active = _arg;
    return *this;
  }
  Type & set__tunnel_buff_remaining_s(
    const uint16_t & _arg)
  {
    this->tunnel_buff_remaining_s = _arg;
    return *this;
  }
  Type & set__virtual_state(
    const uint8_t & _arg)
  {
    this->virtual_state = _arg;
    return *this;
  }
  Type & set__enemy_on_highland_num(
    const uint8_t & _arg)
  {
    this->enemy_on_highland_num = _arg;
    return *this;
  }
  Type & set__enemy_in_center_num(
    const uint8_t & _arg)
  {
    this->enemy_in_center_num = _arg;
    return *this;
  }
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__center_activation(
    const uint8_t & _arg)
  {
    this->center_activation = _arg;
    return *this;
  }
  Type & set__own_highland_activation(
    const uint8_t & _arg)
  {
    this->own_highland_activation = _arg;
    return *this;
  }
  Type & set__enemy_highland_activation(
    const uint8_t & _arg)
  {
    this->enemy_highland_activation = _arg;
    return *this;
  }
  Type & set__zone_stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->zone_stamp = _arg;
    return *this;
  }
  Type & set__own_supply_rfid(
    const uint8_t & _arg)
  {
    this->own_supply_rfid = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rm_decision_interfaces__msg__RobotStatus
    std::shared_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rm_decision_interfaces__msg__RobotStatus
    std::shared_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const RobotStatus_ & other) const
  {
    if (this->robot_id != other.robot_id) {
      return false;
    }
    if (this->current_hp != other.current_hp) {
      return false;
    }
    if (this->friend_colcor != other.friend_colcor) {
      return false;
    }
    if (this->shooter_heat != other.shooter_heat) {
      return false;
    }
    if (this->remain_time != other.remain_time) {
      return false;
    }
    if (this->game_process != other.game_process) {
      return false;
    }
    if (this->hit_warning != other.hit_warning) {
      return false;
    }
    if (this->base_virtual_shield != other.base_virtual_shield) {
      return false;
    }
    if (this->resurrection != other.resurrection) {
      return false;
    }
    if (this->outpost_hp != other.outpost_hp) {
      return false;
    }
    if (this->enemy_outpost_hp != other.enemy_outpost_hp) {
      return false;
    }
    if (this->base_hp != other.base_hp) {
      return false;
    }
    if (this->enemy_base_hp != other.enemy_base_hp) {
      return false;
    }
    if (this->bullets_fired != other.bullets_fired) {
      return false;
    }
    if (this->remaining_energy != other.remaining_energy) {
      return false;
    }
    if (this->energy_rune != other.energy_rune) {
      return false;
    }
    if (this->self_aim != other.self_aim) {
      return false;
    }
    if (this->target_x != other.target_x) {
      return false;
    }
    if (this->target_y != other.target_y) {
      return false;
    }
    if (this->radar_set != other.radar_set) {
      return false;
    }
    if (this->radar_x != other.radar_x) {
      return false;
    }
    if (this->radar_y != other.radar_y) {
      return false;
    }
    if (this->ext_x != other.ext_x) {
      return false;
    }
    if (this->ext_y != other.ext_y) {
      return false;
    }
    if (this->aim_x != other.aim_x) {
      return false;
    }
    if (this->aim_y != other.aim_y) {
      return false;
    }
    if (this->mode != other.mode) {
      return false;
    }
    if (this->distance_3d != other.distance_3d) {
      return false;
    }
    if (this->center_ours_progress != other.center_ours_progress) {
      return false;
    }
    if (this->center_enemy_progress != other.center_enemy_progress) {
      return false;
    }
    if (this->own_highland_ours_progress != other.own_highland_ours_progress) {
      return false;
    }
    if (this->own_highland_enemy_progress != other.own_highland_enemy_progress) {
      return false;
    }
    if (this->enemy_highland_ours_progress != other.enemy_highland_ours_progress) {
      return false;
    }
    if (this->enemy_highland_enemy_progress != other.enemy_highland_enemy_progress) {
      return false;
    }
    if (this->center_owner != other.center_owner) {
      return false;
    }
    if (this->own_highland_owner != other.own_highland_owner) {
      return false;
    }
    if (this->enemy_highland_owner != other.enemy_highland_owner) {
      return false;
    }
    if (this->our_control_score != other.our_control_score) {
      return false;
    }
    if (this->enemy_control_score != other.enemy_control_score) {
      return false;
    }
    if (this->tunnel_buff_active != other.tunnel_buff_active) {
      return false;
    }
    if (this->tunnel_buff_remaining_s != other.tunnel_buff_remaining_s) {
      return false;
    }
    if (this->virtual_state != other.virtual_state) {
      return false;
    }
    if (this->enemy_on_highland_num != other.enemy_on_highland_num) {
      return false;
    }
    if (this->enemy_in_center_num != other.enemy_in_center_num) {
      return false;
    }
    if (this->stamp != other.stamp) {
      return false;
    }
    if (this->center_activation != other.center_activation) {
      return false;
    }
    if (this->own_highland_activation != other.own_highland_activation) {
      return false;
    }
    if (this->enemy_highland_activation != other.enemy_highland_activation) {
      return false;
    }
    if (this->zone_stamp != other.zone_stamp) {
      return false;
    }
    if (this->own_supply_rfid != other.own_supply_rfid) {
      return false;
    }
    return true;
  }
  bool operator!=(const RobotStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct RobotStatus_

// alias to use template instance with default allocator
using RobotStatus =
  rm_decision_interfaces::msg::RobotStatus_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_HPP_
