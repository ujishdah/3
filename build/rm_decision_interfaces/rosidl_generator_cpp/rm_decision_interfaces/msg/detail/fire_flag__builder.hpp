// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rm_decision_interfaces:msg/FireFlag.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__BUILDER_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rm_decision_interfaces/msg/detail/fire_flag__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rm_decision_interfaces
{

namespace msg
{

namespace builder
{

class Init_FireFlag_timestamp
{
public:
  explicit Init_FireFlag_timestamp(::rm_decision_interfaces::msg::FireFlag & msg)
  : msg_(msg)
  {}
  ::rm_decision_interfaces::msg::FireFlag timestamp(::rm_decision_interfaces::msg::FireFlag::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rm_decision_interfaces::msg::FireFlag msg_;
};

class Init_FireFlag_fire_flag
{
public:
  Init_FireFlag_fire_flag()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_FireFlag_timestamp fire_flag(::rm_decision_interfaces::msg::FireFlag::_fire_flag_type arg)
  {
    msg_.fire_flag = std::move(arg);
    return Init_FireFlag_timestamp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::FireFlag msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rm_decision_interfaces::msg::FireFlag>()
{
  return rm_decision_interfaces::msg::builder::Init_FireFlag_fire_flag();
}

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__BUILDER_HPP_
