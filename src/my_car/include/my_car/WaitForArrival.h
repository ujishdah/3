#ifndef WAIT_FOR_ARRIVAL_H
#define WAIT_FOR_ARRIVAL_H

#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/action_node.h"
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include <cmath>
#include <memory>
#include <iostream>
#include <mutex>

class WaitForArrival : public BT::StatefulActionNode
{
private:
    std::shared_ptr<rclcpp::Node> node_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_subscription_;
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr goal_subscription_;
    
    geometry_msgs::msg::Point current_position_;
    geometry_msgs::msg::Point target_position_;
    bool has_position_;
    bool has_target_;
    bool target_reached_;
    std::mutex mutex_;
    double tolerance_;

public:
    WaitForArrival(const std::string& name, const BT::NodeConfig& config,
                   std::shared_ptr<rclcpp::Node> node)
        : BT::StatefulActionNode(name, config), node_(node), 
          has_position_(false), has_target_(false), target_reached_(false), 
          tolerance_(0.5)
    {
        // 订阅小车当前位置
        odom_subscription_ = node_->create_subscription<nav_msgs::msg::Odometry>(
            "/Odometry", 10,
            std::bind(&WaitForArrival::odom_callback, this, std::placeholders::_1));
        
        // 订阅目标点话题
        goal_subscription_ = node_->create_subscription<geometry_msgs::msg::PoseStamped>(
            "/goal_pose", 10,  
            std::bind(&WaitForArrival::goal_callback, this, std::placeholders::_1));

        RCLCPP_INFO(node_->get_logger(), "WaitForArrival 初始化完成，容差: %.1f米", tolerance_);
    }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<double>("tolerance", 0.5, "到达容差距离(米)")
        };
    }

    // 当节点第一次执行时调用 
    BT::NodeStatus onStart() override
    {
        std::lock_guard<std::mutex> lock(mutex_);
        target_reached_ = false;
        
        // 获取容差参数
        if (auto tolerance = getInput<double>("tolerance")) {
            tolerance_ = tolerance.value();
        }
        
        RCLCPP_INFO(node_->get_logger(), "开始等待到达目标点，容差: %.1f米", tolerance_);
        
        return BT::NodeStatus::RUNNING;
    }

    // 当节点正在运行时调用// 在 WaitForArrival.h 的 onRunning 方法中添加坐标变换处理
BT::NodeStatus onRunning() override
{
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (!has_position_ || !has_target_) {
        if (!has_position_) {
            RCLCPP_DEBUG(node_->get_logger(), "等待位置数据...");
        }
        if (!has_target_) {
            RCLCPP_DEBUG(node_->get_logger(), "等待目标数据...");
        }
        return BT::NodeStatus::RUNNING;
    }

    // 计算与目标点的距离
    double dx = current_position_.x - target_position_.x;
    double dy = current_position_.y - target_position_.y;
    double distance = std::sqrt(dx * dx + dy * dy);
    
    RCLCPP_INFO(node_->get_logger(), 
                "当前位置: (%.2f, %.2f), 目标: (%.2f, %.2f), 距离: %.2f米", 
                current_position_.x, current_position_.y, 
                target_position_.x, target_position_.y, 
                distance);
    
    if (distance <= tolerance_) {
        RCLCPP_INFO(node_->get_logger(), 
                   "已到达目标点! 实际距离: %.2f米", 
                   distance);
        target_reached_ = true;
        
        // 重置状态，准备下一个目标点
        has_target_ = false;
        return BT::NodeStatus::SUCCESS;
    }
    
    return BT::NodeStatus::RUNNING;
}
    // 当节点被中断时调用
    void onHalted() override
    {
        RCLCPP_INFO(node_->get_logger(), "WaitForArrival 被中断");
    }

private:
    void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        current_position_ = msg->pose.pose.position;
        has_position_ = true;
    }

    void goal_callback(const geometry_msgs::msg::PoseStamped::SharedPtr msg)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        target_position_.x = msg->pose.position.x;
        target_position_.y = msg->pose.position.y;
        target_position_.z = msg->pose.position.z;
        has_target_ = true;
        target_reached_ = false;

        RCLCPP_INFO(node_->get_logger(), "收到新目标点: (%.2f, %.2f, %.2f)", 
                   target_position_.x, target_position_.y, target_position_.z);
    }
};
#endif