// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rm_decision_interfaces:msg/Attitude.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__BUILDER_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rm_decision_interfaces/msg/detail/attitude__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rm_decision_interfaces
{

namespace msg
{

namespace builder
{

class Init_Attitude_timestamp
{
public:
  explicit Init_Attitude_timestamp(::rm_decision_interfaces::msg::Attitude & msg)
  : msg_(msg)
  {}
  ::rm_decision_interfaces::msg::Attitude timestamp(::rm_decision_interfaces::msg::Attitude::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rm_decision_interfaces::msg::Attitude msg_;
};

class Init_Attitude_attitude_name
{
public:
  explicit Init_Attitude_attitude_name(::rm_decision_interfaces::msg::Attitude & msg)
  : msg_(msg)
  {}
  Init_Attitude_timestamp attitude_name(::rm_decision_interfaces::msg::Attitude::_attitude_name_type arg)
  {
    msg_.attitude_name = std::move(arg);
    return Init_Attitude_timestamp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::Attitude msg_;
};

class Init_Attitude_attitude_type
{
public:
  Init_Attitude_attitude_type()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Attitude_attitude_name attitude_type(::rm_decision_interfaces::msg::Attitude::_attitude_type_type arg)
  {
    msg_.attitude_type = std::move(arg);
    return Init_Attitude_attitude_name(msg_);
  }

private:
  ::rm_decision_interfaces::msg::Attitude msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rm_decision_interfaces::msg::Attitude>()
{
  return rm_decision_interfaces::msg::builder::Init_Attitude_attitude_type();
}

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__BUILDER_HPP_
