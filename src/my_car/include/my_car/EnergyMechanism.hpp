#pragma once

#include "rclcpp/rclcpp.hpp"
#include "behaviortree_cpp/condition_node.h"
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include "rm_decision_interfaces/msg/energy_mechanism.hpp"
#include <chrono>

namespace control
{
class EnergyMechanism : public BT::ConditionNode
{
public:
    EnergyMechanism(const std::string& name, const BT::NodeConfiguration& config)
    : BT::ConditionNode(name, config)
    {
        std::string unique_name = "energy_mechanism_" + 
                                std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);

        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
            "/sentry/robot_status", 10,
            std::bind(&EnergyMechanism::robotStatusCallback, this, std::placeholders::_1));

        energy_mechanism_pub_ = node_->create_publisher<rm_decision_interfaces::msg::EnergyMechanism>(
            "/sentry/energy_mechanism_cmd", 10);

        RCLCPP_INFO(node_->get_logger(), "EnergyMechanism initialized.");
    }

    static BT::PortsList providedPorts()
    {
        return {};
    }

    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        
        rm_decision_interfaces::msg::EnergyMechanism cmd_msg;
        if (last_energy_rune_ == 1) {
            cmd_msg.energymechanism = 1;
            energy_mechanism_pub_->publish(cmd_msg);
            return BT::NodeStatus::SUCCESS;
        } else {
            cmd_msg.energymechanism = 2;
            energy_mechanism_pub_->publish(cmd_msg);
            return BT::NodeStatus::FAILURE;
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
    rclcpp::Publisher<rm_decision_interfaces::msg::EnergyMechanism>::SharedPtr energy_mechanism_pub_;

    uint8_t last_energy_rune_ = 0;
};
}