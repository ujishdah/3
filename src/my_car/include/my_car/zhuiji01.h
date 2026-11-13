#pragma once
#include "rclcpp/rclcpp.hpp"
#include "behaviortree_cpp/action_node.h"
#include <geometry_msgs/msg/pose_stamped.hpp>
#include "std_msgs/msg/string.hpp"
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include <nav_msgs/msg/odometry.hpp>
#include <chrono>
#include <cmath>
#include <vector>

using json = nlohmann::json;

namespace action
{
class SendEnemy : public BT::SyncActionNode
{
public:

    SendEnemy(const std::string& name, const BT::NodeConfiguration& config)
    : BT::SyncActionNode(name, config)
    {
        std::string unique_name = "timed_chase_enemy_node_" +
                                std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);
        //创建目标点发布者
        publisher_ = node_ -> create_publisher<geometry_msgs::msg::PoseStamped>("/goal_pose",10);
        // 自身位置
        odometry_sub_ = node_ -> create_subscription<nav_msgs::msg::Odometry>(
            "/Odometry", 1,
            std::bind(&SendEnemy::odom_callback, this, std::placeholders::_1));
        // 机器人状态消息（包含视觉数据）
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&SendEnemy::robot_status_callback, this, std::placeholders::_1));

        // 初始化追击计时器
        chase_start_time_ = std::chrono::steady_clock::now();
        last_valid_target_time_ = std::chrono::steady_clock::now();
    }

    static BT::PortsList providedPorts()
    {
        return { 
            BT::InputPort<double>("max_chase_time", 15.0, "Maximum time to chase before giving up"),
            BT::InputPort<double>("max_target_lost_time", 3.0, "Maximum time to continue when target is lost")
        };
    }

    BT::NodeStatus tick() override
    {
        // 获取参数
        double max_chase_time, max_target_lost_time;
        if (!getInput<double>("max_chase_time", max_chase_time)) {
            max_chase_time = 5.0; 
        }
        if (!getInput<double>("max_target_lost_time", max_target_lost_time)) {
            max_target_lost_time = 3.0; 
        }

        // 计算敌人在地图上的坐标
        float enemy_x = current_position_.x + robot_status_msg.aim_x;
        float enemy_y = current_position_.y + robot_status_msg.aim_y;

        // 计算当前机器人到敌人的距离
        float distance_to_enemy = robot_status_msg.distance_3d;

        rclcpp::spin_some(node_);

        // 检查是否已更新位置
        if (!position_updated_)
        {
            RCLCPP_WARN(node_->get_logger(), "No odometry data received yet, returning FAILURE");
            return BT::NodeStatus::FAILURE;
        } 

        auto current_time = std::chrono::steady_clock::now();
        auto total_elapsed_time = std::chrono::duration_cast<std::chrono::duration<double>>(current_time - chase_start_time_).count();
        auto target_lost_time = std::chrono::duration_cast<std::chrono::duration<double>>(current_time - last_valid_target_time_).count();
        
        // 检查追击时间是否超过限制
        if (total_elapsed_time > max_chase_time) {
            RCLCPP_INFO(node_->get_logger(), "追击时间超时 (%.2f秒 > %.2f秒)，切换策略", total_elapsed_time, max_chase_time);
            // 重置计时器
            chase_start_time_ = std::chrono::steady_clock::now();
            last_valid_target_time_ = std::chrono::steady_clock::now();
            return BT::NodeStatus::FAILURE; // 返回FAILURE以切换到其他行为
        }

        // 检查是否丢失目标过长时间
        if (target_lost_time > max_target_lost_time) {
            RCLCPP_INFO(node_->get_logger(), "目标丢失时间过长 (%.2f秒 > %.2f秒)，切换策略", target_lost_time, max_target_lost_time);
            // 重置计时器
            chase_start_time_ = std::chrono::steady_clock::now();
            last_valid_target_time_ = std::chrono::steady_clock::now();
            return BT::NodeStatus::FAILURE;
        }

        // 检查是否有有效的敌人数据
        if (distance_to_enemy <= 0.01 || distance_to_enemy > 10.0) { // 假设大于10米为无效数据
            RCLCPP_WARN(node_->get_logger(), "未检测到有效敌人或敌人距离过远: %.2fm", distance_to_enemy);
            // 不返回FAILURE，而是继续等待目标重新出现
            RCLCPP_INFO(node_->get_logger(), "等待目标中... 已等待 %.2f 秒", target_lost_time);
            return BT::NodeStatus::FAILURE;
        }
        
        // 检查是否识别到目标
        if (robot_status_msg.mode == 0) {
            RCLCPP_WARN(node_->get_logger(), "未识别到目标，模式值为: %d", robot_status_msg.mode);
            return BT::NodeStatus::FAILURE;
        }
        
        // 更新最后有效目标时间
        last_valid_target_time_ = current_time;

        geometry_msgs::msg::PoseStamped goal;
        goal.header.frame_id = "map";
        
          // // 如果距离敌人小于1m，则计算一个保持距离的目标点
        // if (distance_to_enemy < 2.0f && distance_to_enemy > 0.01f)
        // {
        //     // 计算机器人到敌人的向量
        //     float dx = enemy_x - current_position_.x;
        //     float dy = enemy_y - current_position_.y;
        //     // 计算单位向量指向敌人
        //     float ux = dx / distance_to_enemy;
        //     float uy = dy / distance_to_enemy;

        //     // 设置目标点在距离敌人1m的位置（沿机器人到敌人的反方向）
        //     goal.pose.position.x = enemy_x - ux * 1.0f;
        //     goal.pose.position.y = enemy_y - uy * 1.0f;

        //     RCLCPP_INFO(node_->get_logger(), "Too close to enemy (%.2fm), moving to safe distance", distance_to_enemy);
        // }
        // else{
        //     // 距离足够，直接以敌人位置为目标
        //     goal.pose.position.x = enemy_x;
        //     goal.pose.position.y = enemy_y;
        // }
if (distance_to_enemy < 2.0f && distance_to_enemy > 0.01f)
{
    // 计算机器人到敌人的向量
    float dx = enemy_x - current_position_.x;
    float dy = enemy_y - current_position_.y;
    // 计算单位向量指向敌人
    float ux = dx / distance_to_enemy;
    float uy = dy / distance_to_enemy;

    // 计算机器人和敌人之间的比例位置（例如距离机器人的70%处）
    float ratio = 0.5f; // 可调整这个参数控制目标点位置
    float intermediate_x = current_position_.x + ux * distance_to_enemy * ratio;
    float intermediate_y = current_position_.y + uy * distance_to_enemy * ratio;
    
    // 计算该中间点到敌人的距离
    float intermediate_to_enemy_dx = enemy_x - intermediate_x;
    float intermediate_to_enemy_dy = enemy_y - intermediate_y;
    float intermediate_distance_to_enemy = std::sqrt(intermediate_to_enemy_dx * intermediate_to_enemy_dx + 
                                                    intermediate_to_enemy_dy * intermediate_to_enemy_dy);
    
    // 如果中间点到敌人的距离小于1米，则在连线上选择距离敌人1米的位置
    if (intermediate_distance_to_enemy < 2.0f) {
        // 设置目标点在距离敌人1米的位置（沿机器人到敌人的反方向）
        goal.pose.position.x = enemy_x - ux * 1.5f;
        goal.pose.position.y = enemy_y - uy * 1.5f;
        // goal.pose.position.x = enemy_x - 2.0f;
        // goal.pose.position.y = enemy_y - 2.0f;
    } else {
        // 中间点距离敌人已经足够远，使用中间点
        goal.pose.position.x = intermediate_x;
        goal.pose.position.y = intermediate_y;
    }

    RCLCPP_INFO(node_->get_logger(), "Too close to enemy (%.2fm), moving to safe distance", distance_to_enemy);
}
else{
    // 距离足够，直接以敌人位置为目标
    goal.pose.position.x = enemy_x;
    goal.pose.position.y = enemy_y;
}     
        goal.pose.orientation.w = 1.0;
        // // 分段移动逻辑
        // float segment_length = 1.5f; // 每段长度为1.4米

        // // 计算从当前位置到目标位置的总距离
        // float dx_total = goal.pose.position.x - current_position_.x;
        // float dy_total = goal.pose.position.y - current_position_.y;
        // float total_distance = std::sqrt(dx_total*dx_total + dy_total*dy_total);

        // // 如果总距离超过分段长度，则进行分段
        // if (total_distance > segment_length) {
        //     // 计算分段点
        //     float ratio = segment_length / total_distance;
        //     goal.pose.position.x = current_position_.x + dx_total * ratio;
        //     goal.pose.position.y = current_position_.y + dy_total * ratio;
            
        //     RCLCPP_INFO(node_->get_logger(), "分段移动: 总距离 %.2fm, 移动 %.2fm 至中间点", 
        //                total_distance, segment_length);
        // }

        geometry_msgs::msg::PoseStamped goal1;
        goal1.header.frame_id = "map";
        goal1.pose.position.x = 6.0;
        goal1.pose.position.y = -1.6  ;
        goal1.pose.orientation.w = 1.0;
        
        // 边界检查
        if(goal.pose.position.x > 12 || goal.pose.position.y < -8 || goal.pose.position.x < -1 || goal.pose.position.y > 2)
        // if(goal.pose.position.x > 12 || goal.pose.position.y < -8)
        {
            publisher_->publish(goal1);
        }
        else
        {
            publisher_->publish(goal);
        }

        RCLCPP_INFO(node_->get_logger(),"定时追击ing (已持续 %.2f 秒, 目标丢失 %.2f 秒)", 
                   total_elapsed_time, target_lost_time);
        RCLCPP_INFO(node_->get_logger(),"Current pos: (%.2f, %.2f)", current_position_.x, current_position_.y);
        RCLCPP_INFO(node_->get_logger(),"Enemy pos: (%.2f, %.2f)", enemy_x, enemy_y);
        RCLCPP_INFO(node_->get_logger(),"Sending Goal: (%.2f, %.2f)", goal.pose.position.x, goal.pose.position.y);
        RCLCPP_INFO(node_->get_logger(),"Distance to enemy: %.2fm", distance_to_enemy);

        // 返回 SUCCESS 表示单次执行完成
        return BT::NodeStatus::SUCCESS;
    }

private:
    // 自身位置的回调函数
    void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
    {
        current_position_.x = msg->pose.pose.position.x;
        current_position_.y = msg->pose.pose.position.y;

        RCLCPP_DEBUG(node_->get_logger(), "Received new position: x = %f, y = %f",
        current_position_.x, current_position_.y);

        position_updated_ = true;
    }

    // 机器人状态回调函数（包含视觉数据）
    void robot_status_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
    {
        // 获取robot_status_msg用于后续处理
        if (msg)
        {
            robot_status_msg.aim_x = msg->aim_x;
            robot_status_msg.aim_y = msg->aim_y;
            robot_status_msg.distance_3d = msg->distance_3d;
            robot_status_msg.mode = msg->mode;
            
            // 如果接收到有效的敌人数据，更新最后有效目标时间
            if (robot_status_msg.distance_3d > 0.0 && robot_status_msg.distance_3d <= 10.0 && robot_status_msg.mode != 0) {
                last_valid_target_time_ = std::chrono::steady_clock::now();
            }
            
            RCLCPP_DEBUG(node_->get_logger(), "收到机器人状态数据: aim_x=%.2f, aim_y=%.2f, distance_3d=%.2f, mode=%d",
                        robot_status_msg.aim_x, robot_status_msg.aim_y, robot_status_msg.distance_3d, robot_status_msg.mode);
        }
        else
        {
            RCLCPP_WARN(node_->get_logger(), "Not robot_status_msg WARN!!!");
        }
    }

    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odometry_sub_;
    rclcpp::Node::SharedPtr node_;

    struct Position
    {
        double x = 0.0;
        double y = 0.0;
    }current_position_;

    struct RobotStatusMsg {
        double aim_x = 0.0;
        double aim_y = 0.0;
        double distance_3d = 0.0;
        uint8_t mode = 0;
    } robot_status_msg; 

    bool position_updated_ = false;
    
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher_;
    
    // 追击计时器
    std::chrono::steady_clock::time_point chase_start_time_;
    std::chrono::steady_clock::time_point last_valid_target_time_;
};}


//机器人朝向
// #pragma once
// #include "rclcpp/rclcpp.hpp"
// #include "behaviortree_cpp/action_node.h"
// #include <geometry_msgs/msg/pose_stamped.hpp>
// #include "std_msgs/msg/string.hpp"
// #include "rm_decision_interfaces/msg/robot_status.hpp"
// #include <nav_msgs/msg/odometry.hpp>
// #include <chrono>
// #include <cmath>
// #include <vector>
// #include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
// #include "tf2/convert.h"
// #include "tf2/LinearMath/Quaternion.h"

// using json = nlohmann::json;

// namespace action
// {
// class SendEnemy : public BT::SyncActionNode
// {
// public:

//     SendEnemy(const std::string& name, const BT::NodeConfiguration& config)
//     : BT::SyncActionNode(name, config)
//     {
//         std::string unique_name = "timed_chase_enemy_node_" +
//                                 std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
//         node_ = rclcpp::Node::make_shared(unique_name);
//         //创建目标点发布者
//         publisher_ = node_ -> create_publisher<geometry_msgs::msg::PoseStamped>("/goal_pose",10);
//         // 自身位置
//         odometry_sub_ = node_ -> create_subscription<nav_msgs::msg::Odometry>(
//             "/Odometry", 1,
//             std::bind(&SendEnemy::odom_callback, this, std::placeholders::_1));
//         // 机器人状态消息（包含视觉数据）
//         robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
//         "/sentry/robot_status", 10,
//         std::bind(&SendEnemy::robot_status_callback, this, std::placeholders::_1));
        
//         // 初始化追击计时器
//         chase_start_time_ = std::chrono::steady_clock::now();
//         last_valid_target_time_ = std::chrono::steady_clock::now();
//     }

//     static BT::PortsList providedPorts()
//     {
//         return { 
//             BT::InputPort<double>("max_chase_time", 15.0, "Maximum time to chase before giving up"),
//             BT::InputPort<double>("max_target_lost_time", 3.0, "Maximum time to continue when target is lost")
//         };
//     }

//     BT::NodeStatus tick() override
//     {
//         // 获取参数
//         double max_chase_time, max_target_lost_time;
//         if (!getInput<double>("max_chase_time", max_chase_time)) {
//             max_chase_time = 5.0; 
//         }
//         if (!getInput<double>("max_target_lost_time", max_target_lost_time)) {
//             max_target_lost_time = 3.0; 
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
//         double robot_yaw = tf2::getYaw(quat);  // 获取四元数对应的偏航角(yaw)

//         // 计算敌人在地图上的坐标，考虑机器人朝向
//         // 将视觉系统给出的相对坐标从机器人坐标系转换到地图坐标系
//         float enemy_x = current_position_.x + robot_status_msg.aim_x * cos(robot_yaw) - robot_status_msg.aim_y * sin(robot_yaw);
//         float enemy_y = current_position_.y + robot_status_msg.aim_x * sin(robot_yaw) + robot_status_msg.aim_y * cos(robot_yaw);

//         // 计算当前机器人到敌人的距离
//         float distance_to_enemy = robot_status_msg.distance_3d;

//         rclcpp::spin_some(node_);

//         auto current_time = std::chrono::steady_clock::now();
//         auto total_elapsed_time = std::chrono::duration_cast<std::chrono::duration<double>>(current_time - chase_start_time_).count();
//         auto target_lost_time = std::chrono::duration_cast<std::chrono::duration<double>>(current_time - last_valid_target_time_).count();
        
//         // 检查追击时间是否超过限制
//         if (total_elapsed_time > max_chase_time) {
//             RCLCPP_INFO(node_->get_logger(), "追击时间超时 (%.2f秒 > %.2f秒)，切换策略", total_elapsed_time, max_chase_time);
//             // 重置计时器
//             chase_start_time_ = std::chrono::steady_clock::now();
//             last_valid_target_time_ = std::chrono::steady_clock::now();
//             return BT::NodeStatus::FAILURE; // 返回FAILURE以切换到其他行为
//         }

//         // 检查是否丢失目标过长时间
//         if (target_lost_time > max_target_lost_time) {
//             RCLCPP_INFO(node_->get_logger(), "目标丢失时间过长 (%.2f秒 > %.2f秒)，切换策略", target_lost_time, max_target_lost_time);
//             // 重置计时器
//             chase_start_time_ = std::chrono::steady_clock::now();
//             last_valid_target_time_ = std::chrono::steady_clock::now();
//             return BT::NodeStatus::FAILURE;
//         }

//         // 检查是否有有效的敌人数据
//         if (distance_to_enemy <= 0.01 || distance_to_enemy > 10.0) { // 假设大于10米为无效数据
//             RCLCPP_WARN(node_->get_logger(), "未检测到有效敌人或敌人距离过远: %.2fm", distance_to_enemy);
//             // 不返回FAILURE，而是继续等待目标重新出现
//             RCLCPP_INFO(node_->get_logger(), "等待目标中... 已等待 %.2f 秒", target_lost_time);
//             return BT::NodeStatus::FAILURE;
//         }
        
//         // 检查是否识别到目标
//         if (robot_status_msg.mode == 0) {
//             RCLCPP_WARN(node_->get_logger(), "未识别到目标，模式值为: %d", robot_status_msg.mode);
//             return BT::NodeStatus::FAILURE;
//         }
        
//         // 更新最后有效目标时间
//         last_valid_target_time_ = current_time;

//         geometry_msgs::msg::PoseStamped goal;
//         goal.header.frame_id = "map";
        
// if (distance_to_enemy < 2.0f && distance_to_enemy > 0.01f)
// {
//     // 计算机器人到敌人的向量
//     float dx = enemy_x - current_position_.x;
//     float dy = enemy_y - current_position_.y;
//     // 计算单位向量指向敌人
//     float ux = dx / distance_to_enemy;
//     float uy = dy / distance_to_enemy;

//     // 计算机器人和敌人之间的比例位置（例如距离机器人的70%处）
//     float ratio = 0.7f; // 可调整这个参数控制目标点位置
//     float intermediate_x = current_position_.x + ux * distance_to_enemy * ratio;
//     float intermediate_y = current_position_.y + uy * distance_to_enemy * ratio;
    
//     // 计算该中间点到敌人的距离
//     float intermediate_to_enemy_dx = enemy_x - intermediate_x;
//     float intermediate_to_enemy_dy = enemy_y - intermediate_y;
//     float intermediate_distance_to_enemy = std::sqrt(intermediate_to_enemy_dx * intermediate_to_enemy_dx + 
//                                                     intermediate_to_enemy_dy * intermediate_to_enemy_dy);
    
//     // 如果中间点到敌人的距离小于1米，则在连线上选择距离敌人1米的位置
//     if (intermediate_distance_to_enemy < 1.0f) {
//         // 设置目标点在距离敌人1米的位置（沿机器人到敌人的反方向）
//         goal.pose.position.x = enemy_x - ux * 1.0f;
//         goal.pose.position.y = enemy_y - uy * 1.0f;
//     } else {
//         // 中间点距离敌人已经足够远，使用中间点
//         goal.pose.position.x = intermediate_x;
//         goal.pose.position.y = intermediate_y;
//     }

//     RCLCPP_INFO(node_->get_logger(), "Too close to enemy (%.2fm), moving to safe distance", distance_to_enemy);
// }
// else{
//     // 距离足够，直接以敌人位置为目标
//     goal.pose.position.x = enemy_x;
//     goal.pose.position.y = enemy_y;
// }     
//         goal.pose.orientation.w = 1.0;

//         geometry_msgs::msg::PoseStamped goal1;
//         goal1.header.frame_id = "map";
//         goal1.pose.position.x = 3.9;
//         goal1.pose.position.y = -4.3  ;
//         goal1.pose.orientation.w = 1.0;
        
//         // 边界检查
//         if(goal.pose.position.x > 9.5 && goal.pose.position.y > -8)
//         {
//             publisher_->publish(goal1);
//         }
//         else
//         {
//             publisher_->publish(goal);
//         }

//         RCLCPP_INFO(node_->get_logger(),"定时追击ing (已持续 %.2f 秒, 目标丢失 %.2f 秒)", 
//                    total_elapsed_time, target_lost_time);
//         RCLCPP_INFO(node_->get_logger(),"Current pos: (%.2f, %.2f)", current_position_.x, current_position_.y);
//         RCLCPP_INFO(node_->get_logger(),"Enemy pos: (%.2f, %.2f)", enemy_x, enemy_y);
//         RCLCPP_INFO(node_->get_logger(),"Sending Goal: (%.2f, %.2f)", goal.pose.position.x, goal.pose.position.y);
//         RCLCPP_INFO(node_->get_logger(),"Distance to enemy: %.2fm", distance_to_enemy);

//         // 返回 SUCCESS 表示单次执行完成
//         return BT::NodeStatus::SUCCESS;
//     }

// private:
//     // 自身位置的回调函数
//     void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
//     {
//         current_position_.x = msg->pose.pose.position.x;
//         current_position_.y = msg->pose.pose.position.y;
//         current_orientation_ = msg->pose.pose.orientation;

//         RCLCPP_DEBUG(node_->get_logger(), "Received new position: x = %f, y = %f",
//         current_position_.x, current_position_.y);

//         position_updated_ = true;
//     }

//     // 机器人状态回调函数（包含视觉数据）
//     void robot_status_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
//     {
//         // 获取robot_status_msg用于后续处理
//         if (msg)
//         {
//             robot_status_msg.aim_x = msg->aim_x;
//             robot_status_msg.aim_y = msg->aim_y;
//             robot_status_msg.distance_3d = msg->distance_3d;
//             robot_status_msg.mode = msg->mode;
            
//             // 如果接收到有效的敌人数据，更新最后有效目标时间
//             if (robot_status_msg.distance_3d > 0.0 && robot_status_msg.distance_3d <= 10.0 && robot_status_msg.mode != 0) {
//                 last_valid_target_time_ = std::chrono::steady_clock::now();
//             }
            
//             RCLCPP_DEBUG(node_->get_logger(), "收到机器人状态数据: aim_x=%.2f, aim_y=%.2f, distance_3d=%.2f, mode=%d",
//                         robot_status_msg.aim_x, robot_status_msg.aim_y, robot_status_msg.distance_3d, robot_status_msg.mode);
//         }
//         else
//         {
//             RCLCPP_WARN(node_->get_logger(), "Not robot_status_msg WARN!!!");
//         }
//     }

//     rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
//     rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odometry_sub_;
//     rclcpp::Node::SharedPtr node_;

//     struct Position
//     {
//         double x = 0.0;
//         double y = 0.0;
//     }current_position_;

//     struct RobotStatusMsg {
//         double aim_x = 0.0;
//         double aim_y = 0.0;
//         double distance_3d = 0.0;
//         uint8_t mode = 0;
//     } robot_status_msg; 

//     bool position_updated_ = false;
    
//     rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher_;
    
//     // 追击计时器
//     std::chrono::steady_clock::time_point chase_start_time_;
//     std::chrono::steady_clock::time_point last_valid_target_time_;
    
//     // 添加机器人的方向信息
//     geometry_msgs::msg::Quaternion current_orientation_;
// };
// }