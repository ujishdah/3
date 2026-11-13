#pragma once
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "behaviortree_cpp/condition_node.h"
#include "nlohmann/json.hpp"
#include "chrono"
#include "rm_decision_interfaces/msg/robot_status.hpp"
using json = nlohmann::json;
namespace condition 
{
class CheckAim : public BT::ConditionNode
{
public:
    CheckAim(const std::string& name, const BT::NodeConfig& config) 
        : BT::ConditionNode(name, config)
    {
        std::string unique_name = "check_aim_node" + 
                                    std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10 ,
        std::bind(&CheckAim::robot_status_callback, this, std::placeholders::_1));
    }

    static BT::PortsList providedPorts()
    {
        return {BT::InputPort<float>("min"), BT::InputPort<float>("max")};
    }
    BT::NodeStatus tick() override
    {
        float min,max;
        if (!getInput<float>("min",min) || !getInput<float>("max",max))
        {
            RCLCPP_ERROR(rclcpp::get_logger("check_aim"),"缺少距离上限(max)或下限(min)参数");
            throw BT::RuntimeError("距离上限(max)下限(min)缺失");
        }
        RCLCPP_INFO(rclcpp::get_logger("check_aim"),"检查敌方目标");
        RCLCPP_INFO(rclcpp::get_logger("check_aim"),"敌人在%.2f,%.2f",robot_status_msg.aim_x,robot_status_msg.aim_y);
        rclcpp::spin_some(node_);

        float distance = robot_status_msg.distance_3d; 

        RCLCPP_INFO(node_->get_logger(), "和目标点距离为 %.2f 米", distance);
        RCLCPP_INFO(node_->get_logger(), "参数范围: min=%.2f, max=%.2f", min, max);
        RCLCPP_INFO(node_->get_logger(), "瞄准状态: %d", robot_status_msg.mode);
        
        // 检查各个条件
        bool is_aiming_ok = (robot_status_msg.mode != 0);
        bool distance_ok = (min < distance && distance < max);
        
        RCLCPP_INFO(node_->get_logger(), "瞄准条件: %s", is_aiming_ok ? "满足" : "不满足");
        RCLCPP_INFO(node_->get_logger(), "距离条件: %s (min<dist<max: %.2f<%.2f<%.2f)", 
                   distance_ok ? "满足" : "不满足", min, distance, max);
        
        if (is_aiming_ok && distance_ok)
        {
            RCLCPP_INFO(rclcpp::get_logger("check_aim"),"所有条件满足，已锁头");
            return BT::NodeStatus::SUCCESS;
        }
        else
        {
            RCLCPP_INFO(rclcpp::get_logger("check_aim"),"条件不满足，返回失败");
            if (!is_aiming_ok) {
                RCLCPP_INFO(rclcpp::get_logger("check_aim"),"原因: 未瞄准目标");
            }
            if (!distance_ok) {
                RCLCPP_INFO(rclcpp::get_logger("check_aim"),"原因: 距离超出范围");
            }
            return BT::NodeStatus::FAILURE;
        }
    }
private:
    void robot_status_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
    {
        if (msg)
        {
            robot_status_msg.aim_x = msg->aim_x;
            robot_status_msg.aim_y = msg->aim_y;
            robot_status_msg.distance_3d = msg->distance_3d;
            robot_status_msg.mode = msg->mode;
            RCLCPP_DEBUG(node_->get_logger(), "收到机器人状态数据: aim_x=%.2f, aim_y=%.2f, distance_3d=%.2f, mode=%d",
                        robot_status_msg.aim_x, robot_status_msg.aim_y, robot_status_msg.distance_3d, robot_status_msg.mode);
        }
        else
        {
            RCLCPP_WARN(node_->get_logger(),"未收到有效的robot_status_msg");
        }
    }
    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
    rclcpp::Node::SharedPtr node_;
    
    struct RobotStatusMsg {
        double aim_x = 0.0;
        double aim_y = 0.0;
        double distance_3d = 0.0;
        uint8_t mode = 0;
    } robot_status_msg; 
};
}

//机器人朝向
// #pragma once

// #include "rclcpp/rclcpp.hpp"
// #include "std_msgs/msg/string.hpp"
// #include "behaviortree_cpp/condition_node.h"
// #include "nlohmann/json.hpp"
// #include "chrono"
// #include "rm_decision_interfaces/msg/robot_status.hpp"
// #include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
// #include "tf2/convert.h"
// #include "tf2/LinearMath/Quaternion.h"
// #include <nav_msgs/msg/odometry.hpp>

// using json = nlohmann::json;

// namespace condition 
// {
// class CheckAim : public BT::ConditionNode
// {
// public:
//     CheckAim(const std::string& name, const BT::NodeConfig& config) 
//         : BT::ConditionNode(name, config)
//     {
//         std::string unique_name = "check_aim_node" + 
//                                     std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
//         node_ = rclcpp::Node::make_shared(unique_name);
//         robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
//         "/sentry/robot_status", 10 ,
//         std::bind(&CheckAim::robot_status_callback, this, std::placeholders::_1));
//         // 添加里程订阅者以获取机器人位置和朝向
//         odometry_sub_ = node_ -> create_subscription<nav_msgs::msg::Odometry>(
//             "/Odometry", 1,
//             std::bind(&CheckAim::odom_callback, this, std::placeholders::_1));
//     }

//     static BT::PortsList providedPorts()
//     {
//         return {BT::InputPort<float>("min"), BT::InputPort<float>("max")};
//     }

//     // ... existing code ...
//     BT::NodeStatus tick() override
//     {
//         float min,max;
//         if (!getInput<float>("min",min) || !getInput<float>("max",max))
//         {
//             RCLCPP_ERROR(rclcpp::get_logger("check_aim"),"缺少上限(max)或下限(min)参数");
//             throw BT::RuntimeError("上限(max)下限(min)缺失");
//         }

//         // 检查是否已更新位置
//         if (!position_updated_)
//         {
//             RCLCPP_WARN(node_->get_logger(), "No odometry data received yet, returning FAILURE");
//             return BT::NodeStatus::FAILURE;
//         }

//         // 获取机器人的朝向信息，用于坐标转换
//         tf2::Quaternion quat;
//         tf2::fromMsg(current_orientation_, quat);
//         double robot_yaw = tf2::get_yaw(quat);  // 获取四元数对应的偏航角(yaw)

//         // 计算敌人在地图上的坐标，考虑机器人朝向
//         float enemy_x = current_position_.x + robot_status_msg.aim_x * cos(robot_yaw) - robot_status_msg.aim_y * sin(robot_yaw);
//         float enemy_y = current_position_.y + robot_status_msg.aim_x * sin(robot_yaw) + robot_status_msg.aim_y * cos(robot_yaw);

//         RCLCPP_INFO(rclcpp::get_logger("check_aim"),"检查敌方目标");
//         RCLCPP_INFO(rclcpp::get_logger("check_aim"),"敌人在地图坐标(%.2f,%.2f)", enemy_x, enemy_y);
//         rclcpp::spin_some(node_);

//         float distance = robot_status_msg.distance_3d; 

//         RCLCPP_INFO(node_->get_logger(), "和目标点距离为 %.2f 米", distance);
//         RCLCPP_INFO(node_->get_logger(), "参数范围: min=%.2f, max=%.2f", min, max);
//         RCLCPP_INFO(node_->get_logger(), "瞄准状态: %d", robot_status_msg.mode);
        
//         // 检查各个条件
//         bool is_aiming_ok = (robot_status_msg.mode != 0);
//         bool distance_ok = (min < distance && distance < max);
        
//         RCLCPP_INFO(node_->get_logger(), "瞄准条件: %s", is_aiming_ok ? "满足" : "不满足");
//         RCLCPP_INFO(node_->get_logger(), "距离条件: %s (min<dist<max: %.2f<%.2f<%.2f)", 
//                    distance_ok ? "满足" : "不满足", min, distance, max);
        
//         if (is_aiming_ok && distance_ok)
//         {
//             RCLCPP_INFO(rclcpp::get_logger("check_aim"),"所有条件满足，已锁头");
//             return BT::NodeStatus::SUCCESS;
//         }
//         else
//         {
//             RCLCPP_INFO(rclcpp::get_logger("check_aim"),"条件不满足，返回失败");
//             if (!is_aiming_ok) {
//                 RCLCPP_INFO(rclcpp::get_logger("check_aim"),"原因: 未瞄准目标");
//             }
//             if (!distance_ok) {
//                 RCLCPP_INFO(rclcpp::get_logger("check_aim"),"原因: 距离超出范围");
//             }
//             return BT::NodeStatus::FAILURE;
//         }
//     }

// private:
//     void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
//     {
//         current_position_.x = msg->pose.pose.position.x;
//         current_position_.y = msg->pose.pose.position.y;
//         current_orientation_ = msg->pose.pose.orientation;

//         position_updated_ = true;
//     }

//     void robot_status_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
//     {
//         if (msg)
//         {
//             robot_status_msg.aim_x = msg->aim_x;
//             robot_status_msg.aim_y = msg->aim_y;
//             robot_status_msg.distance_3d = msg->distance_3d;
//             robot_status_msg.mode = msg->mode;
//             RCLCPP_DEBUG(node_->get_logger(), "收到机器人状态数据: aim_x=%.2f, aim_y=%.2f, distance_3d=%.2f, mode=%d",
//                         robot_status_msg.aim_x, robot_status_msg.aim_y, robot_status_msg.distance_3d, robot_status_msg.mode);
//         }
//         else
//         {
//             RCLCPP_WARN(node_->get_logger(),"未收到有效的robot_status_msg");
//         }
//     }
//     rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
//     rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odometry_sub_;
//     rclcpp::Node::SharedPtr node_;
    
//     struct RobotStatusMsg {
//         double aim_x = 0.0;
//         double aim_y = 0.0;
//         double distance_3d = 0.0;
//         uint8_t mode = 0;
//     } robot_status_msg; 
    
//     struct Position
//     {
//         double x = 0.0;
//         double y = 0.0;
//     }current_position_;
    
//     bool position_updated_ = false;
    
//     // 添加机器人的方向信息
//     geometry_msgs::msg::Quaternion current_orientation_; 
// };
// }