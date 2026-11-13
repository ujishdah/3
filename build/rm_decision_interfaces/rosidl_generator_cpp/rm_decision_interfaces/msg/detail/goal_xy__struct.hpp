// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rm_decision_interfaces:msg/GoalXY.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__STRUCT_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__rm_decision_interfaces__msg__GoalXY __attribute__((deprecated))
#else
# define DEPRECATED__rm_decision_interfaces__msg__GoalXY __declspec(deprecated)
#endif

namespace rm_decision_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct GoalXY_
{
  using Type = GoalXY_<ContainerAllocator>;

  explicit GoalXY_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->x_goal = 0.0;
      this->y_goal = 0.0;
    }
  }

  explicit GoalXY_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->x_goal = 0.0;
      this->y_goal = 0.0;
    }
  }

  // field types and members
  using _x_goal_type =
    double;
  _x_goal_type x_goal;
  using _y_goal_type =
    double;
  _y_goal_type y_goal;

  // setters for named parameter idiom
  Type & set__x_goal(
    const double & _arg)
  {
    this->x_goal = _arg;
    return *this;
  }
  Type & set__y_goal(
    const double & _arg)
  {
    this->y_goal = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rm_decision_interfaces::msg::GoalXY_<ContainerAllocator> *;
  using ConstRawPtr =
    const rm_decision_interfaces::msg::GoalXY_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::GoalXY_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::GoalXY_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::GoalXY_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::GoalXY_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::GoalXY_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::GoalXY_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::GoalXY_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::GoalXY_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rm_decision_interfaces__msg__GoalXY
    std::shared_ptr<rm_decision_interfaces::msg::GoalXY_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rm_decision_interfaces__msg__GoalXY
    std::shared_ptr<rm_decision_interfaces::msg::GoalXY_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GoalXY_ & other) const
  {
    if (this->x_goal != other.x_goal) {
      return false;
    }
    if (this->y_goal != other.y_goal) {
      return false;
    }
    return true;
  }
  bool operator!=(const GoalXY_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GoalXY_

// alias to use template instance with default allocator
using GoalXY =
  rm_decision_interfaces::msg::GoalXY_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__GOAL_XY__STRUCT_HPP_
