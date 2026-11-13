#ifndef MOVE_TO_HOME_H
#define MOVE_TO_HOME_H
#include "behaviortree_cpp/action_node.h"
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include <iostream>
#include <string>
#include <memory>
class MoveToHome : public BT::SyncActionNode
{
private:
    std::shared_ptr<rclcpp::Node> node_;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr goal_publisher_;
public:  
    MoveToHome(const std::string& name, const BT::NodeConfig& config, 
                    std::shared_ptr<rclcpp::Node> node)
        : BT::SyncActionNode(name, config), node_(node)
    {
        goal_publisher_ = node_->create_publisher<geometry_msgs::msg::PoseStamped>(
            "/goal_pose", 10);
        RCLCPP_INFO(node_->get_logger(), "MoveToHomeAction initialized");
    }

//    // MoveToHomeAction(const std::string& name, const BT::NodeConfig& config)
//         : BT::SyncActionNode(name, config)
//     {
//         if (!rclcpp::ok()) {
//             rclcpp::init(0, nullptr);
//         }
//         node_ = std::make_shared<rclcpp::Node>("move_to_home_node");
//         goal_publisher_ = node_->create_publisher<geometry_msgs::msg::PoseStamped>(
//             "/navigation_goal", 10);
//     }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<double>("x", 0.0, "X coordinate of home point"),
            BT::InputPort<double>("y", 0.0, "Y coordinate of home point"),
            BT::InputPort<double>("z", 0.0, "Z coordinate of home point"),
            BT::InputPort<double>("yaw", 0.0, "Yaw angle at home point (radians)")
        };
    }
    BT::NodeStatus tick() override {
        if (!rclcpp::ok()) {
            std::cout << "ROS2已关闭,无法发布目标点" << std::endl;
            return BT::NodeStatus::FAILURE;
        }
        
        if (!goal_publisher_) {
            return BT::NodeStatus::FAILURE;
        }

        double x, y, z, yaw;
        getInput("x", x);
        getInput("y", y);
        getInput("z", z);
        getInput("yaw", yaw);

        auto goal_pose = geometry_msgs::msg::PoseStamped();
        goal_pose.header.frame_id = "map";
        goal_pose.header.stamp = node_->now();
        goal_pose.pose.position.x = x;
        goal_pose.pose.position.y = y;
        goal_pose.pose.position.z = z;
        goal_pose.pose.orientation.x = 0.0;
        goal_pose.pose.orientation.y = 0.0;
        goal_pose.pose.orientation.z = sin(yaw / 2.0);
        goal_pose.pose.orientation.w = cos(yaw / 2.0);

        goal_publisher_->publish(goal_pose);
        std::cout << "发布回家点目标: (" << x << ", " << y << ")" << std::endl;
        return BT::NodeStatus::SUCCESS;
    }  
};
#endif