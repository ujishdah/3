// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from rm_decision_interfaces:msg/Attitude.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__TRAITS_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "rm_decision_interfaces/msg/detail/attitude__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace rm_decision_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const Attitude & msg,
  std::ostream & out)
{
  out << "{";
  // member: attitude_type
  {
    out << "attitude_type: ";
    rosidl_generator_traits::value_to_yaml(msg.attitude_type, out);
    out << ", ";
  }

  // member: attitude_name
  {
    out << "attitude_name: ";
    rosidl_generator_traits::value_to_yaml(msg.attitude_name, out);
    out << ", ";
  }

  // member: timestamp
  {
    out << "timestamp: ";
    rosidl_generator_traits::value_to_yaml(msg.timestamp, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Attitude & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: attitude_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "attitude_type: ";
    rosidl_generator_traits::value_to_yaml(msg.attitude_type, out);
    out << "\n";
  }

  // member: attitude_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "attitude_name: ";
    rosidl_generator_traits::value_to_yaml(msg.attitude_name, out);
    out << "\n";
  }

  // member: timestamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "timestamp: ";
    rosidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Attitude & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace rm_decision_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use rm_decision_interfaces::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const rm_decision_interfaces::msg::Attitude & msg,
  std::ostream & out, size_t indentation = 0)
{
  rm_decision_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use rm_decision_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const rm_decision_interfaces::msg::Attitude & msg)
{
  return rm_decision_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<rm_decision_interfaces::msg::Attitude>()
{
  return "rm_decision_interfaces::msg::Attitude";
}

template<>
inline const char * name<rm_decision_interfaces::msg::Attitude>()
{
  return "rm_decision_interfaces/msg/Attitude";
}

template<>
struct has_fixed_size<rm_decision_interfaces::msg::Attitude>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<rm_decision_interfaces::msg::Attitude>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<rm_decision_interfaces::msg::Attitude>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ATTITUDE__TRAITS_HPP_
