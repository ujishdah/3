#pragma once
#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/condition_node.h>
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include <chrono>
#include <string>
namespace condition
{
class CheckBase : public BT::ConditionNode
{
public:
    CheckBase(const std::string &name) : BT::ConditionNode(name, {}) 
    {
        node_ = rclcpp::Node::make_shared("check_enemy_base_node");
        // 创建订阅者
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&CheckBase::topic_callback, this, std::placeholders::_1));
    }
    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        RCLCPP_INFO(rclcpp::get_logger(""), "检查基地血量");
        if(robot_status_msg.base_hp <2000)
        {
            RCLCPP_INFO(rclcpp::get_logger(""), "快守基地！！！");
            return BT::NodeStatus::SUCCESS;
        }
        else
        {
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