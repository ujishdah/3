#pragma once
#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/condition_node.h>
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include <chrono>
#include <string>
namespace condition
{
class CheckEnemyOutpost : public BT::ConditionNode
{
public:
    CheckEnemyOutpost(const std::string &name) : BT::ConditionNode(name, {}) 
    {
        node_ = rclcpp::Node::make_shared("check_emeny_outpsot_node");
        // 创建订阅者
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&CheckEnemyOutpost::topic_callback, this, std::placeholders::_1));
    }
    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        RCLCPP_INFO(rclcpp::get_logger(""), "检查敌方前哨战血量");
        if(robot_status_msg.enemy_outpost_hp <=100)
        {
            RCLCPP_INFO(rclcpp::get_logger(""), "敌方前哨战掉了");
            return BT::NodeStatus::FAILURE;
        }
        else
        {
            RCLCPP_INFO(rclcpp::get_logger(""), "打敌方前哨战");
            return BT::NodeStatus::SUCCESS;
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