#pragma once
#include "rclcpp/rclcpp.hpp"
#include "behaviortree_cpp/action_node.h"
#include <geometry_msgs/msg/pose_stamped.hpp>
#include "rm_decision_interfaces/msg/flag.hpp"
#include <chrono>
#include <cmath>
#include <limits>
namespace action
{
class SendStop : public BT::StatefulActionNode
{
public:
    SendStop(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config)
    {
        std::string unique_name = "send_stop_node_" +
                                std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);
        publisher_ = node_-> create_publisher<rm_decision_interfaces::msg::Flag>("/cmd_flag",1);
    }
    static BT::PortsList providedPorts()
    {
        return {};
    }

    BT::NodeStatus onStart() override
    {
        // rclcpp::spin_some(node_);
        rm_decision_interfaces::msg::Flag flag;
        flag.flag = 1;  // 停止标志位
        publisher_->publish(flag);
        RCLCPP_INFO(node_->get_logger(), "%d", flag.flag);
        RCLCPP_INFO(node_->get_logger(), "停下来！！！");
                   
        return BT::NodeStatus::RUNNING;
    }
    BT::NodeStatus onRunning() override
    {
        return BT::NodeStatus::RUNNING;
    }
                                    
    void  onHalted() override  
    {
      rm_decision_interfaces::msg::Flag flag;
      flag.flag = 0; 
      publisher_->publish(flag);
      RCLCPP_INFO(node_->get_logger(), "继续前进！！！");  
    }

private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<rm_decision_interfaces::msg::Flag>::SharedPtr publisher_;
};
}