// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rm_decision_interfaces:msg/GoalXY.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__BUILDER_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rm_decision_interfaces/msg/detail/goal_xy__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rm_decision_interfaces
{

namespace msg
{

namespace builder
{

class Init_GoalXY_y_goal
{
public:
  explicit Init_GoalXY_y_goal(::rm_decision_interfaces::msg::GoalXY & msg)
  : msg_(msg)
  {}
  ::rm_decision_interfaces::msg::GoalXY y_goal(::rm_decision_interfaces::msg::GoalXY::_y_goal_type arg)
  {
    msg_.y_goal = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rm_decision_interfaces::msg::GoalXY msg_;
};

class Init_GoalXY_x_goal
{
public:
  Init_GoalXY_x_goal()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_GoalXY_y_goal x_goal(::rm_decision_interfaces::msg::GoalXY::_x_goal_type arg)
  {
    msg_.x_goal = std::move(arg);
    return Init_GoalXY_y_goal(msg_);
  }

private:
  ::rm_decision_interfaces::msg::GoalXY msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rm_decision_interfaces::msg::GoalXY>()
{
  return rm_decision_interfaces::msg::builder::Init_GoalXY_x_goal();
}

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__BUILDER_HPP_
