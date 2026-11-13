// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rm_decision_interfaces:msg/SpeedSolve.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__BUILDER_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rm_decision_interfaces/msg/detail/speed_solve__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rm_decision_interfaces
{

namespace msg
{

namespace builder
{

class Init_SpeedSolve_speed_angular_z
{
public:
  explicit Init_SpeedSolve_speed_angular_z(::rm_decision_interfaces::msg::SpeedSolve & msg)
  : msg_(msg)
  {}
  ::rm_decision_interfaces::msg::SpeedSolve speed_angular_z(::rm_decision_interfaces::msg::SpeedSolve::_speed_angular_z_type arg)
  {
    msg_.speed_angular_z = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rm_decision_interfaces::msg::SpeedSolve msg_;
};

class Init_SpeedSolve_speed_linear_y
{
public:
  explicit Init_SpeedSolve_speed_linear_y(::rm_decision_interfaces::msg::SpeedSolve & msg)
  : msg_(msg)
  {}
  Init_SpeedSolve_speed_angular_z speed_linear_y(::rm_decision_interfaces::msg::SpeedSolve::_speed_linear_y_type arg)
  {
    msg_.speed_linear_y = std::move(arg);
    return Init_SpeedSolve_speed_angular_z(msg_);
  }

private:
  ::rm_decision_interfaces::msg::SpeedSolve msg_;
};

class Init_SpeedSolve_speed_linear_x
{
public:
  explicit Init_SpeedSolve_speed_linear_x(::rm_decision_interfaces::msg::SpeedSolve & msg)
  : msg_(msg)
  {}
  Init_SpeedSolve_speed_linear_y speed_linear_x(::rm_decision_interfaces::msg::SpeedSolve::_speed_linear_x_type arg)
  {
    msg_.speed_linear_x = std::move(arg);
    return Init_SpeedSolve_speed_linear_y(msg_);
  }

private:
  ::rm_decision_interfaces::msg::SpeedSolve msg_;
};

class Init_SpeedSolve_yaw_angle
{
public:
  Init_SpeedSolve_yaw_angle()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_SpeedSolve_speed_linear_x yaw_angle(::rm_decision_interfaces::msg::SpeedSolve::_yaw_angle_type arg)
  {
    msg_.yaw_angle = std::move(arg);
    return Init_SpeedSolve_speed_linear_x(msg_);
  }

private:
  ::rm_decision_interfaces::msg::SpeedSolve msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rm_decision_interfaces::msg::SpeedSolve>()
{
  return rm_decision_interfaces::msg::builder::Init_SpeedSolve_yaw_angle();
}

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__SPEED_SOLVE__BUILDER_HPP_
