#pragma once
#include <cstdint>
#include <string>
#include "behaviortree_cpp/action_node.h"
#include "rm_decision_interfaces/msg/mode.hpp"
#include "rclcpp/rclcpp.hpp"
namespace action
{
class SetChassisMode : public BT::SyncActionNode
{
public:
  SetChassisMode(const std::string & name, const BT::NodeConfiguration & config)
  : BT::SyncActionNode(name, config)
  {
    node_ = rclcpp::Node::make_shared("set_chassis_mode_" + name);
    publisher_ = node_->create_publisher<rm_decision_interfaces::msg::Mode>("/mode", 10);
  }
  static BT::PortsList providedPorts()
  {
    return {
      BT::InputPort<int>("mode")
    };
  }
  BT::NodeStatus tick() override
  {
    int mode_value;
    if (!getInput("mode", mode_value) || mode_value < 0 || mode_value > 6) {
      throw BT::RuntimeError("mode must be an integer between 0 and 6");
    }
    rm_decision_interfaces::msg::Mode message;
    message.mode = static_cast<uint8_t>(mode_value);
    publisher_->publish(message);
    RCLCPP_INFO(node_->get_logger(), "Published chassis mode: %d", mode_value);
    return BT::NodeStatus::SUCCESS;
  }
private:
  rclcpp::Node::SharedPtr node_;
  rclcpp::Publisher<rm_decision_interfaces::msg::Mode>::SharedPtr publisher_;
};
}