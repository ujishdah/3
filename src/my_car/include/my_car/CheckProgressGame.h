#pragma once
#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/condition_node.h>
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include <chrono>
#include <string>
namespace condition
{
class CheckProgressGame : public BT::ConditionNode
{
public:
    CheckProgressGame(const std::string &name) : BT::ConditionNode(name, {}) 
    {
        node_ = rclcpp::Node::make_shared("check_progress_game_node");
        // 创建订阅者
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&CheckProgressGame::topic_callback, this, std::placeholders::_1));
    }
    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        RCLCPP_INFO(rclcpp::get_logger(""), "检查比赛进程");

        if(robot_status_msg.game_process == 4)
        {
            RCLCPP_INFO(rclcpp::get_logger(""), "比赛开始");
            return BT::NodeStatus::SUCCESS;
        }
        else
        {
            RCLCPP_INFO(rclcpp::get_logger(""), "比赛未开始");
            RCLCPP_INFO(rclcpp::get_logger(""),"robot_status_msg.game_process: %d",robot_status_msg.game_process);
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