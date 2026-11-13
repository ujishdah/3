// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rm_decision_interfaces:msg/EnergyMechanism.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ENERGY_MECHANISM__BUILDER_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ENERGY_MECHANISM__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rm_decision_interfaces/msg/detail/energy_mechanism__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rm_decision_interfaces
{

namespace msg
{

namespace builder
{

class Init_EnergyMechanism_energymechanism
{
public:
  Init_EnergyMechanism_energymechanism()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::rm_decision_interfaces::msg::EnergyMechanism energymechanism(::rm_decision_interfaces::msg::EnergyMechanism::_energymechanism_type arg)
  {
    msg_.energymechanism = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rm_decision_interfaces::msg::EnergyMechanism msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rm_decision_interfaces::msg::EnergyMechanism>()
{
  return rm_decision_interfaces::msg::builder::Init_EnergyMechanism_energymechanism();
}

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ENERGY_MECHANISM__BUILDER_HPP_
