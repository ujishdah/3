#pragma once

#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/condition_node.h>
#include <rm_decision_interfaces/msg/robot_status.hpp>
#include <chrono>

namespace condition
{
class CheckBulletsFired : public BT::ConditionNode
{
public:
    CheckBulletsFired(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config)
    {
        std::string unique_name = "check_bullets_fired_node" +
                                    std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>
        ("/sentry/robot_status", 10,
        std::bind(&CheckBulletsFired::topic_callback, this, std::placeholders::_1));
    }

    static BT::PortsList providedPorts()
    {
        return { BT::InputPort<int>("bullets_fired") };
    }

    BT::NodeStatus tick() override
    {
        int bullets_fired;

        if (!getInput<int>("bullets_fired", bullets_fired))
        {
            throw BT::RuntimeError("xml中缺少bullets_fired传入");
        }

        RCLCPP_INFO(rclcpp::get_logger(""),"检测哨兵允许发弹量");
        rclcpp::spin_some(node_);
        std::string state;
        if (robot_status_msg.bullets_fired > bullets_fired)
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
            robot_status_msg = *msg;
        }
        else
        {
            RCLCPP_WARN(rclcpp::get_logger(""),"Not robot_status_msg");
        }
    }

    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
    rclcpp::Node::SharedPtr node_;

    rm_decision_interfaces::msg::RobotStatus robot_status_msg;
};
}