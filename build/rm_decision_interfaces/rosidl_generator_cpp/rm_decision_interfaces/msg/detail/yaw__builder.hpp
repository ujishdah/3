// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rm_decision_interfaces:msg/Yaw.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__YAW__BUILDER_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__YAW__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rm_decision_interfaces/msg/detail/yaw__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rm_decision_interfaces
{

namespace msg
{

namespace builder
{

class Init_Yaw_radar_yaw
{
public:
  Init_Yaw_radar_yaw()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::rm_decision_interfaces::msg::Yaw radar_yaw(::rm_decision_interfaces::msg::Yaw::_radar_yaw_type arg)
  {
    msg_.radar_yaw = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rm_decision_interfaces::msg::Yaw msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rm_decision_interfaces::msg::Yaw>()
{
  return rm_decision_interfaces::msg::builder::Init_Yaw_radar_yaw();
}

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__YAW__BUILDER_HPP_
