#ifndef POINT_ONE_H
#define POINT_ONE_H

#include  "behaviortree_cpp/condition_node.h"
#include  "rclcpp/rclcpp.hpp"
#include  "geometry_msgs/msg/pose_stamped.hpp"
#include  <iostream>
#include  <string>
#include  <memory>

class PointOne : public BT::SyncActionNode
{
private:
    std::shared_ptr<rclcpp::Node> node_;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr goal_publisher_;

public:  
    PointOne(const std::string& name, const BT::NodeConfig& config, 
                    std::shared_ptr<rclcpp::Node> node)
        : BT::SyncActionNode(name, config), node_(node)
   {
        // 正确的初始化：创建目标点发布者
        goal_publisher_ = node_->create_publisher<geometry_msgs::msg::PoseStamped>(
            "/goal_pose", 10);
        RCLCPP_INFO(node_->get_logger(), "PointOne initialized");
    }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<double>("x", 0.0, "X coordinate of home point"),
            BT::InputPort<double>("y", 0.0, "Y coordinate of home point"),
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

        double x, y;
        getInput("x", x);
        getInput("y", y);

        auto goal_pose = geometry_msgs::msg::PoseStamped();
        goal_pose.header.frame_id = "map";
        goal_pose.header.stamp = node_->now();
        goal_pose.pose.position.x = x;
        goal_pose.pose.position.y = y;
        goal_pose.pose.position.z = 0.0;

        // 添加方向信息
        goal_pose.pose.orientation.x = 0.0;
        goal_pose.pose.orientation.y = 0.0;
        goal_pose.pose.orientation.z = 0.0;
        goal_pose.pose.orientation.w = 1.0;

        goal_publisher_->publish(goal_pose);
        std::cout << "发布目标点: (" << x << ", " << y << ")" << std::endl;

        return BT::NodeStatus::SUCCESS;
    }  
};
#endif 