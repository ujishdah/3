#pragma once

#include "behaviortree_cpp/condition_node.h"
#include "behaviortree_cpp/behavior_tree.h"
#include <rclcpp/rclcpp.hpp>
#include <chrono>
#include "rm_decision_interfaces/msg/robot_status.hpp"

namespace condition
{
class CheckBloodVolume : public BT::ConditionNode
{
public:
    CheckBloodVolume(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) 
    {
        // 生成一个唯一的节点名称
        std::string unique_name = "check_blood_volume_node" +
                                  std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);
        // 创建订阅者
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&CheckBloodVolume::topic_callback, this, std::placeholders::_1));
    }

    static BT::PortsList providedPorts()
    {
        return { BT::InputPort<int>("blood") };
    }

    BT::NodeStatus tick() override
    {
        int blood;
        if (!getInput<int>("blood",blood))
        {
            throw BT::RuntimeError("缺少目标值blood");
        }
        RCLCPP_INFO(rclcpp::get_logger(""), "检查哨兵血量");
        rclcpp::spin_some(node_);
        std::string state;
        if (robot_status_msg.current_hp > blood)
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