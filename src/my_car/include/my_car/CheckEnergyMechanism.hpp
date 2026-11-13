#pragma once

#include "rclcpp/rclcpp.hpp"
#include "behaviortree_cpp/condition_node.h"
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include <chrono>

namespace condition
{
class CheckEnergyMechanism : public BT::ConditionNode
{
public:
    CheckEnergyMechanism(const std::string& name, const BT::NodeConfiguration& config)
    : BT::ConditionNode(name, config)
    {
        // 创建唯一的节点名称以避免冲突
        std::string unique_name = "check_energy_mechanism_" + 
                                std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);

        // 订阅机器人状态话题
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
            "/sentry/robot_status", 10,
            std::bind(&CheckEnergyMechanism::robotStatusCallback, this, std::placeholders::_1));
        RCLCPP_INFO(node_->get_logger(), "CheckEnergyMechanism initialized.");
    }

    static BT::PortsList providedPorts()
    {
        return {};
    }

    BT::NodeStatus tick() override
    {
        // 处理回调，获取最新数据
        rclcpp::spin_some(node_);
        // 逻辑判断：
        // 0 (未激活) -> SUCCESS
        // 2 (未激活/其他状态) -> SUCCESS
        // 1 (已激活) -> FAILURE
        if (last_energy_rune_ == 1) {
            RCLCPP_DEBUG(node_->get_logger(), "Energy Mechanism is ACTIVE (1). Returning FAILURE.");
            return BT::NodeStatus::FAILURE;
        } else {
            RCLCPP_DEBUG(node_->get_logger(), "Energy Mechanism is INACTIVE (%d). Returning SUCCESS.", last_energy_rune_);
            return BT::NodeStatus::SUCCESS;
        }
    }

private:
    void robotStatusCallback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
    {
        if (msg) {
            last_energy_rune_ = msg->energy_rune;
        }
    }

    rclcpp::Node::SharedPtr node_;
    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;

    uint8_t last_energy_rune_ = 0; // 默认初始化为 0 (未激活)
};
}