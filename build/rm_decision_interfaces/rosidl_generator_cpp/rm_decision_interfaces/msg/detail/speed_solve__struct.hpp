// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rm_decision_interfaces:msg/SpeedSolve.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__STRUCT_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__rm_decision_interfaces__msg__SpeedSolve __attribute__((deprecated))
#else
# define DEPRECATED__rm_decision_interfaces__msg__SpeedSolve __declspec(deprecated)
#endif

namespace rm_decision_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct SpeedSolve_
{
  using Type = SpeedSolve_<ContainerAllocator>;

  explicit SpeedSolve_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->yaw_angle = 0.0;
      this->speed_linear_x = 0.0;
      this->speed_linear_y = 0.0;
      this->speed_angular_z = 0.0;
    }
  }

  explicit SpeedSolve_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->yaw_angle = 0.0;
      this->speed_linear_x = 0.0;
      this->speed_linear_y = 0.0;
      this->speed_angular_z = 0.0;
    }
  }

  // field types and members
  using _yaw_angle_type =
    double;
  _yaw_angle_type yaw_angle;
  using _speed_linear_x_type =
    double;
  _speed_linear_x_type speed_linear_x;
  using _speed_linear_y_type =
    double;
  _speed_linear_y_type speed_linear_y;
  using _speed_angular_z_type =
    double;
  _speed_angular_z_type speed_angular_z;

  // setters for named parameter idiom
  Type & set__yaw_angle(
    const double & _arg)
  {
    this->yaw_angle = _arg;
    return *this;
  }
  Type & set__speed_linear_x(
    const double & _arg)
  {
    this->speed_linear_x = _arg;
    return *this;
  }
  Type & set__speed_linear_y(
    const double & _arg)
  {
    this->speed_linear_y = _arg;
    return *this;
  }
  Type & set__speed_angular_z(
    const double & _arg)
  {
    this->speed_angular_z = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator> *;
  using ConstRawPtr =
    const rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rm_decision_interfaces__msg__SpeedSolve
    std::shared_ptr<rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rm_decision_interfaces__msg__SpeedSolve
    std::shared_ptr<rm_decision_interfaces::msg::SpeedSolve_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SpeedSolve_ & other) const
  {
    if (this->yaw_angle != other.yaw_angle) {
      return false;
    }
    if (this->speed_linear_x != other.speed_linear_x) {
      return false;
    }
    if (this->speed_linear_y != other.speed_linear_y) {
      return false;
    }
    if (this->speed_angular_z != other.speed_angular_z) {
      return false;
    }
    return true;
  }
  bool operator!=(const SpeedSolve_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SpeedSolve_

// alias to use template instance with default allocator
using SpeedSolve =
  rm_decision_interfaces::msg::SpeedSolve_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__STRUCT_HPP_
