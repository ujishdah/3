#pragma once

#include "rclcpp/rclcpp.hpp"
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include "behaviortree_cpp/condition_node.h"
#include "chrono"

namespace condition
{
class IsAim : public BT::ConditionNode
{
public:
    IsAim( const std::string& name, const BT::NodeConfiguration& config )
        : BT::ConditionNode(name, config)
    {
        std::string unique_name = "is_aim_node" + 
                                    std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&IsAim::topic_callback, this, std::placeholders::_1));
    }

    static BT::PortsList providedPorts()
    {
        return {};
    }

    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        // 检查是否检测到敌人（mode不为0表示有敌人）
        if (robot_status_msg.mode != 0)
        {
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
        if (msg)
        {
            robot_status_msg.mode = msg->mode;
        }
    }

    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
    rclcpp::Node::SharedPtr node_;

    struct RobotStatusMsg {
        uint8_t mode = 0;
    } robot_status_msg; 
};
}