#pragma once
#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/condition_node.h>
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include <chrono>
#include <string>
namespace condition
{
class CheckEnergy : public BT::ConditionNode
{
public:
    CheckEnergy(const std::string &name) : BT::ConditionNode(name, {}) 
    {
        node_ = rclcpp::Node::make_shared("check_energy_node");
        // 创建订阅者
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&CheckEnergy::topic_callback, this, std::placeholders::_1));
    }
    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        // 判断剩余电量是否为0
        if(robot_status_msg.remaining_energy == 0)
        {
            RCLCPP_INFO(rclcpp::get_logger(""), "虚了");
            return BT::NodeStatus::SUCCESS;
        }
        else
        {
            RCLCPP_INFO(rclcpp::get_logger(""), "还支梭着");
            return BT::NodeStatus::FAILURE;
        }        
    }
private:
    void topic_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
    {
        // 获取robot_status_msg用于后续处理
        if (msg)
        {
            robot_status_msg = *msg;
        }
        else
        {
            RCLCPP_WARN(rclcpp::get_logger(""), "Not robot_status_msg WARN!!!");
        }
    }
    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_; // 消息订阅方
    rclcpp::Node::SharedPtr node_;
    
    rm_decision_interfaces::msg::RobotStatus robot_status_msg; 
};
}