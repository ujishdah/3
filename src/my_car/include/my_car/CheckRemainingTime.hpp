#pragma once

#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/condition_node.h>
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include <chrono>
#include <string>

namespace condition
{
class CheckRemainingTime : public BT::ConditionNode
{
public:
    CheckRemainingTime(const std::string &name, const BT::NodeConfiguration &config) 
        : BT::ConditionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared("check_remaining_time_node");

        // 从配置中获取阈值参数，默认60秒
        if (!getInput<int>("time_threshold", time_threshold_))
        {
            time_threshold_ =30;
        }

        // 创建订阅者
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
            "/sentry/robot_status", 10,
            std::bind(&CheckRemainingTime::topic_callback, this, std::placeholders::_1));
    }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<int>("time_threshold",30, "剩余时间阈值(秒)")
        };
    }
    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        
        RCLCPP_INFO(rclcpp::get_logger(""), "检查剩余时间: %d 秒, 阈值: %d 秒", 
                    robot_status_msg.remain_time, time_threshold_);

        if (robot_status_msg.remain_time <= time_threshold_)
        {
            RCLCPP_WARN(rclcpp::get_logger(""), "剩余时间不足: %d 秒", robot_status_msg.remain_time);
            return BT::NodeStatus::FAILURE;
        }
        else
        {
            RCLCPP_INFO(rclcpp::get_logger(""), "剩余时间充足: %d 秒", robot_status_msg.remain_time);
            return BT::NodeStatus::SUCCESS;
        }
    }
private:
    void topic_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
    {
        if (msg)
        {
            robot_status_msg = *msg;
        }
        else
        {
            RCLCPP_WARN(rclcpp::get_logger(""), "Not robot_status_msg WARN!!!");
        }
    }

    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
    rclcpp::Node::SharedPtr node_;

    rm_decision_interfaces::msg::RobotStatus robot_status_msg;
    int time_threshold_;
};

}