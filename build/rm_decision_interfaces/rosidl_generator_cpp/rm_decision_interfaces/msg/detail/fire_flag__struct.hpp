// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rm_decision_interfaces:msg/FireFlag.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__STRUCT_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__rm_decision_interfaces__msg__FireFlag __attribute__((deprecated))
#else
# define DEPRECATED__rm_decision_interfaces__msg__FireFlag __declspec(deprecated)
#endif

namespace rm_decision_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct FireFlag_
{
  using Type = FireFlag_<ContainerAllocator>;

  explicit FireFlag_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->fire_flag = 0l;
      this->timestamp = 0.0f;
    }
  }

  explicit FireFlag_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->fire_flag = 0l;
      this->timestamp = 0.0f;
    }
  }

  // field types and members
  using _fire_flag_type =
    int32_t;
  _fire_flag_type fire_flag;
  using _timestamp_type =
    float;
  _timestamp_type timestamp;

  // setters for named parameter idiom
  Type & set__fire_flag(
    const int32_t & _arg)
  {
    this->fire_flag = _arg;
    return *this;
  }
  Type & set__timestamp(
    const float & _arg)
  {
    this->timestamp = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rm_decision_interfaces::msg::FireFlag_<ContainerAllocator> *;
  using ConstRawPtr =
    const rm_decision_interfaces::msg::FireFlag_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::FireFlag_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::FireFlag_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::FireFlag_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::FireFlag_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::FireFlag_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::FireFlag_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::FireFlag_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::FireFlag_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rm_decision_interfaces__msg__FireFlag
    std::shared_ptr<rm_decision_interfaces::msg::FireFlag_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rm_decision_interfaces__msg__FireFlag
    std::shared_ptr<rm_decision_interfaces::msg::FireFlag_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const FireFlag_ & other) const
  {
    if (this->fire_flag != other.fire_flag) {
      return false;
    }
    if (this->timestamp != other.timestamp) {
      return false;
    }
    return true;
  }
  bool operator!=(const FireFlag_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct FireFlag_

// alias to use template instance with default allocator
using FireFlag =
  rm_decision_interfaces::msg::FireFlag_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__FIRE_FLAG__STRUCT_HPP_
