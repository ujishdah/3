// #pragma once

// #include <rclcpp/rclcpp.hpp>
// #include <behaviortree_cpp/condition_node.h>
// #include <tf2_ros/buffer.h>
// #include <tf2_ros/transform_listener.h>
// #include <chrono>
// #include <string>
// #include <memory>
// #include <mutex>
// #include "rm_decision_interfaces/msg/attitude.hpp"  
// #include "rm_decision_interfaces/msg/robot_status.hpp"
// #include "my_car/semantic_map.hpp"

// namespace Condition
// {
//     enum class AttitudeType
//     {
//         ATTACK = 1,                  //进攻
//         DEFENSE = 2,                 //防御
//         MOVE = 3                    //移动
//     };

//     class PoseBasedAttitudeMode : public BT::ConditionNode
//     {
//     public:
//         PoseBasedAttitudeMode(const std::string& name, const BT::NodeConfiguration& config)
//             : BT::ConditionNode(name, config)
//         {
//             // 初始化ROS2节点
//             std::string unique_name = "pose_based_attitude_mode_" +
//                                      std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
//             node_ = rclcpp::Node::make_shared(unique_name);

//             // 初始化TF相关工具
//             tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
//             tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
//             publisher_ = node_->create_publisher<rm_decision_interfaces::msg::Attitude>("/attitude", 10);
            
//             // 订阅机器人状态消息以获取血量和剩余时间
//             robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
//                 "/sentry/robot_status", 10,
//                 std::bind(&PoseBasedAttitudeMode::robotStatusCallback, this, std::placeholders::_1));
            
//             // 加载姿态区域地图
//             load_attitude_map();

//             // 初始化姿态管理变量
//             last_attitude_switch_time_ = std::chrono::steady_clock::now();
//             current_attitude_ = AttitudeType::MOVE;  // 默认为移动姿态
//             forced_switch_flag_ = false;
//             cooldown_start_time_ = std::chrono::steady_clock::time_point::min();
//             current_hp_ = 0;  // 初始化血量为0
//             remain_time_ = 0;  // 初始化剩余时间为0
//         }

//         static BT::PortsList providedPorts()
//         {
//             return {};
//         }

//         BT::NodeStatus tick() override
//         {
//             rclcpp::spin_some(node_);

//             // 检查当前血量
//             bool is_low_hp = (current_hp_ <= 160);
            
//             if (is_low_hp)
//             {
//                 // 血量不大于160时，强制保持移动姿态
//                 rm_decision_interfaces::msg::Attitude msg;
//                 current_attitude_ = AttitudeType::MOVE;
//                 msg.attitude_type = static_cast<uint8_t>(AttitudeType::MOVE);
//                 msg.attitude_name = "MOVE";
//                 msg.timestamp = rclcpp::Time(node_->get_clock()->now()).seconds();
//                 publisher_->publish(msg);
                
//                 RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
//                                     "[低血量] 当前血量: %d, 强制保持移动姿态", current_hp_);
                
//                 return BT::NodeStatus::SUCCESS;
//             }

//             // 血量大于160时，正常执行原代码逻辑
//             // 获取当前在map坐标系中的位置
//             const auto current_pose = getCurrentPose();
//             if (!current_pose)
//             {
//                 RCLCPP_WARN(node_->get_logger(), "无法获取当前位置");
//                 return BT::NodeStatus::FAILURE;
//             }
//             // 添加当前位置日志输出
//             RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
//                                 "当前位置: (%.2f, %.2f)", current_pose->x, current_pose->y);

//             // 检查是否处于冷却期
//             bool in_cooldown = false;
//             if (forced_switch_flag_)
//             {
//                 auto elapsed = std::chrono::steady_clock::now() - cooldown_start_time_;
//                 if (elapsed < std::chrono::milliseconds(5500))  // 5秒冷却时间
//                 {
//                     in_cooldown = true;
//                 }
//                 else
//                 {
//                     forced_switch_flag_ = false;  // 冷却结束
//                 }
//             }

//             rm_decision_interfaces::msg::Attitude msg;  // 修改为使用新的消息类型

//             if (in_cooldown)
//             {
//                 // 在冷却期间，继续使用强制切换后的姿态
//                 msg.attitude_type = static_cast<uint8_t>(current_attitude_);
//             }
//             else
//             {
//                 // 获取当前区域应使用的姿态
//                 AttitudeType target_attitude = getTargetAttitudeByPosition(*current_pose);

//                 // 检查是否需要强制切换（超过2分50秒 = 170秒）
//                 auto elapsed = std::chrono::steady_clock::now() - last_attitude_switch_time_;
//                 bool needs_force_switch = elapsed >= std::chrono::seconds(170);

//                 if (needs_force_switch)
//                 {
//                     // 强制切换姿态
//                     if (current_attitude_ == AttitudeType::DEFENSE)
//                     {
//                         current_attitude_ = AttitudeType::ATTACK;  // 防御→攻击
//                     }
//                     else
//                     {
//                         current_attitude_ = AttitudeType::DEFENSE;  // 其他→防御
//                     }

//                     // 开始冷却
//                     forced_switch_flag_ = true;
//                     cooldown_start_time_ = std::chrono::steady_clock::now();
//                     last_attitude_switch_time_ = std::chrono::steady_clock::now();

//                     msg.attitude_type = static_cast<uint8_t>(current_attitude_);

//                     // 设置姿态名称
//                     switch(current_attitude_) {
//                         case AttitudeType::ATTACK:
//                             msg.attitude_name = "ATTACK";
//                             break;
//                         case AttitudeType::MOVE:
//                             msg.attitude_name = "MOVE";
//                             break;
//                         case AttitudeType::DEFENSE:
//                             msg.attitude_name = "DEFENSE";
//                             break;
//                     }

//                     RCLCPP_INFO(node_->get_logger(), "强制切换姿态: %s, 开始5.5秒冷却", msg.attitude_name.c_str());
//                 }
//                 else
//                 {
//                     // 按区域决定姿态
//                     if (target_attitude != current_attitude_)
//                     {
//                         current_attitude_ = target_attitude;
//                         last_attitude_switch_time_ = std::chrono::steady_clock::now();  // 重置计时器
//                     }

//                     msg.attitude_type = static_cast<uint8_t>(current_attitude_);

//                     // 设置姿态名称
//                     switch(current_attitude_) {
//                         case AttitudeType::ATTACK:
//                             msg.attitude_name = "ATTACK";
//                             break;
//                         case AttitudeType::MOVE:
//                             msg.attitude_name = "MOVE";
//                             break;
//                         case AttitudeType::DEFENSE:
//                             msg.attitude_name = "DEFENSE";
//                             break;
//                     }
//                 }
//             }

//             msg.timestamp = rclcpp::Time(node_->get_clock()->now()).seconds();
//             publisher_->publish(msg);
//             RCLCPP_DEBUG(node_->get_logger(), "当前姿态: %s, 位置: (%.2f, %.2f), 血量: %d, 剩余时间: %d", 
//                          msg.attitude_name.c_str(), current_pose->x, current_pose->y, current_hp_, remain_time_);
//             // 添加持续的姿态日志输出（每秒一次）
//             RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
//                                 "当前姿态: %s (类型: %d), 位置: (%.2f, %.2f), 血量: %d, 剩余时间: %d", 
//                                 msg.attitude_name.c_str(), 
//                                 static_cast<int>(current_attitude_),
//                                 current_pose->x, current_pose->y,
//                                 current_hp_,
//                                 remain_time_);

//             return BT::NodeStatus::SUCCESS;
//         }

//     protected:
//         void robotStatusCallback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
//         {
//             if (msg)
//             {
//                 current_hp_ = msg->current_hp;
//                 remain_time_ = msg->remain_time;
//             }
//         }

//         void load_attitude_map()
//         {
//             XmlParser parser;
//             attitude_map_ = parser.ParseMap("/home/rm/hx_Sentry_jc_2025_small_pointlio/src/my_car/map/77yyzitai.xml");

//             if (attitude_map_.areas.empty())
//             {
//                 RCLCPP_ERROR(node_->get_logger(), "Failed to load attitude map!");

//                 // 如果加载失败，创建默认区域
//                 createDefaultAttitudeZones();
//             }
//             else
//             {
//                 RCLCPP_INFO(node_->get_logger(), "Loaded %zu attitude zones", attitude_map_.areas.size());
//             }
//         }

//         void createDefaultAttitudeZones()
//         {
//             // 创建默认姿态区域作为后备方案
//             RCLCPP_WARN(node_->get_logger(), "Creating default attitude zones");
//         }

//         std::optional<Point> getCurrentPose()
//         {
//             try {
//                 // 直接尝试获取变换，使用最简单的方式
//                 auto transform = tf_buffer_->lookupTransform("map", "base_link", tf2::TimePointZero);
                
//                 RCLCPP_DEBUG(node_->get_logger(), "成功获取TF变换: map -> base_link");
                
//                 return Point{
//                     "",
//                     static_cast<float>(transform.transform.translation.x),
//                     static_cast<float>(transform.transform.translation.y),
//                     ""
//                 };
//             }
//             catch (const tf2::TransformException& ex) {
//                 RCLCPP_WARN_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
//                                     "TF查询失败: %s", ex.what());
//                 return std::nullopt;
//             }
//         }

//         std::string getCurrentAreaName(const Point& point)
//         {
//             for (const auto& area : attitude_map_.areas)
//             {
//                 if (pointInArea(point, area))
//                 {
//                     return area.name;
//                 }
//             }
//             return "unknown_area";  // 不在任何已知区域内
//         }

//         AttitudeType getTargetAttitudeByPosition(const Point& point)
//         {
//             RCLCPP_INFO(node_->get_logger(), "=== 区域判断开始 ===");
//             RCLCPP_INFO(node_->get_logger(), "检查位置: (%.2f, %.2f)", point.x, point.y);
//             RCLCPP_INFO(node_->get_logger(), "当前剩余时间: %d 秒", remain_time_);
            
//             for (const auto& area : attitude_map_.areas)
//             {
//                 RCLCPP_INFO(node_->get_logger(), "检查区域: '%s'", area.name.c_str());
                
//                 bool in_area = pointInArea(point, area);
//                 RCLCPP_INFO(node_->get_logger(), "  点(%.2f, %.2f)是否在'%s'内: %s", 
//                            point.x, point.y, area.name.c_str(), in_area ? "是" : "否");
                
//                 if (in_area)
//                 {
//                     if (area.name.find("attack") != std::string::npos)
//                     {
//                         RCLCPP_INFO(node_->get_logger(), "  匹配到攻击区域");
//                         return AttitudeType::ATTACK;
//                     }
//                     else if (area.name.find("defense") != std::string::npos)
//                     {
//                         RCLCPP_INFO(node_->get_logger(), "  匹配到防御区域");
//                         return AttitudeType::DEFENSE;
//                     }
//                     else if (area.name.find("move") != std::string::npos)
//                     {
//                         RCLCPP_INFO(node_->get_logger(), "  匹配到移动区域");
//                         return AttitudeType::MOVE;
//                     }
//                     else
//                     {
//                         RCLCPP_WARN(node_->get_logger(), "  区域名称'%s'不匹配任何已知类型!", area.name.c_str());
//                     }
//                 }
//             }

//             // 不在任何特定区域时，根据剩余时间决定默认姿态
//             if (remain_time_ > 180)
//             {
//                 RCLCPP_INFO(node_->get_logger(), "  不在任何特定区域，剩余时间>180秒，返回默认进攻姿态");
//                 RCLCPP_INFO(node_->get_logger(), "=== 区域判断结束 ===");
//                 return AttitudeType::ATTACK;  // 剩余时间大于180秒，默认进攻姿态
//             }
//             else
//             {
//                 RCLCPP_INFO(node_->get_logger(), "  不在任何特定区域，剩余时间<=180秒，返回默认防御姿态");
//                 RCLCPP_INFO(node_->get_logger(), "=== 区域判断结束 ===");
//                 return AttitudeType::DEFENSE;  // 剩余时间小于等于180秒，默认防御姿态
//             }
//         }
//         bool pointInArea(const Point& point, const Area& area)
//         {
//             int crossingCount = 0;
//             const auto& boundaries = area.boundaries;
//             const size_t n = boundaries.size();

//             for (size_t i = 0; i < n; ++i)
//             {
//                 const Point& p1 = boundaries[i];
//                 const Point& p2 = boundaries[(i+1)%n];

//                 if (p1.y == p2.y)
//                 {
//                     if (point.y == p1.y &&
//                         point.x >= std::min(p1.x, p2.x) &&
//                         point.x <= std::max(p1.x, p2.x))
//                     {
//                         return true;  // 点在区域边界上
//                     }
//                     continue;
//                 }

//                 if ((p1.y > point.y) != (p2.y > point.y))
//                 {
//                     const double xIntersection = (point.y - p1.y) * (p2.x - p1.x) /
//                                                (p2.y - p1.y) + p1.x;
//                     if (point.x < xIntersection)
//                     {
//                         ++crossingCount;
//                     }
//                 }
//             }

//             // 射线法判断：交叉次数为奇数则点在区域内
//             return (crossingCount % 2) == 1;
//         }

//     private:
//         rclcpp::Node::SharedPtr node_;
//         std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
//         std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
//         rclcpp::Publisher<rm_decision_interfaces::msg::Attitude>::SharedPtr publisher_;
//         rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
//         SemanticMap attitude_map_;

//         // 姿态管理变量
//         AttitudeType current_attitude_;
//         std::chrono::steady_clock::time_point last_attitude_switch_time_;
//         std::chrono::steady_clock::time_point cooldown_start_time_;
//         bool forced_switch_flag_;
//         uint16_t current_hp_;  // 当前血量
//         uint16_t remain_time_;  // 剩余时间
//     };
// }






#pragma once
#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/condition_node.h>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>
#include <chrono>
#include <string>
#include <memory>
#include <mutex>
#include "rm_decision_interfaces/msg/attitude.hpp"  
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include "my_car/semantic_map.hpp"
namespace Condition
{
    enum class AttitudeType
    {
        ATTACK = 1,                  //进攻
        DEFENSE = 2,                 //防御
        MOVE = 3                    //移动
    };

    class PoseBasedAttitudeMode : public BT::ConditionNode
    {
    public:
        PoseBasedAttitudeMode(const std::string& name, const BT::NodeConfiguration& config)
            : BT::ConditionNode(name, config)
        {
            // 初始化ROS2节点
            std::string unique_name = "pose_based_attitude_mode_" +
                                     std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
            node_ = rclcpp::Node::make_shared(unique_name);

            // 初始化TF相关工具
            tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
            tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
            publisher_ = node_->create_publisher<rm_decision_interfaces::msg::Attitude>("/attitude", 10);
            
            // 订阅机器人状态消息以获取血量和剩余时间
            robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
                "/sentry/robot_status", 10,
                std::bind(&PoseBasedAttitudeMode::robotStatusCallback, this, std::placeholders::_1));
            
            // 加载姿态区域地图
            load_attitude_map();

            // 初始化姿态管理变量
            last_attitude_switch_time_ = std::chrono::steady_clock::now();
            current_attitude_ = AttitudeType::DEFENSE;  // 默认为防御姿态
            enemy_detected_ = false;
            current_hp_ = 0;
            remain_time_ = 0;
            current_mode_ = 0;
        }

        static BT::PortsList providedPorts()
        {
            return {};
        }

        BT::NodeStatus tick() override
        {
            rclcpp::spin_some(node_);

            // 检查当前血量
            bool is_low_hp = (current_hp_ <= 160);
            
            if (is_low_hp)
            {
                // 血量不大于160时，强制保持移动姿态
                rm_decision_interfaces::msg::Attitude msg;
                current_attitude_ = AttitudeType::MOVE;
                msg.attitude_type = static_cast<uint8_t>(AttitudeType::MOVE);
                msg.attitude_name = "MOVE";
                msg.timestamp = rclcpp::Time(node_->get_clock()->now()).seconds();
                publisher_->publish(msg);
                
                RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
                                    "[低血量] 当前血量: %d, 强制保持移动姿态", current_hp_);
                
                return BT::NodeStatus::SUCCESS;
            }

            // 血量大于160时，根据敌人检测和区域决定姿态
            bool has_enemy = (current_mode_ != 0);
            
            rm_decision_interfaces::msg::Attitude msg;
            AttitudeType target_attitude;

            if (has_enemy)
            {
                // 检测到敌人，切换到攻击姿态
                target_attitude = AttitudeType::ATTACK;
                
                if (current_attitude_ != AttitudeType::ATTACK)
                {
                    current_attitude_ = AttitudeType::ATTACK;
                    last_attitude_switch_time_ = std::chrono::steady_clock::now();
                    RCLCPP_INFO(node_->get_logger(), "[敌人检测] 检测到敌人(mode=%d)，切换到攻击姿态", current_mode_);
                }
            }
            else
            {
                // 没有敌人，根据位置和默认策略决定姿态
                const auto current_pose = getCurrentPose();
                if (!current_pose)
                {
                    RCLCPP_WARN(node_->get_logger(), "无法获取当前位置，保持当前姿态");
                    target_attitude = current_attitude_;
                }
                else
                {
                    // 获取当前区域应使用的姿态
                    target_attitude = getTargetAttitudeByPosition(*current_pose);
                    
                    // 如果目标姿态与当前姿态不同，则切换
                    if (target_attitude != current_attitude_)
                    {
                        current_attitude_ = target_attitude;
                        last_attitude_switch_time_ = std::chrono::steady_clock::now();
                        
                        std::string attitude_name;
                        switch(target_attitude) {
                            case AttitudeType::ATTACK:
                                attitude_name = "ATTACK";
                                break;
                            case AttitudeType::MOVE:
                                attitude_name = "MOVE";
                                break;
                            case AttitudeType::DEFENSE:
                                attitude_name = "DEFENSE";
                                break;
                        }
                        RCLCPP_INFO(node_->get_logger(), "[区域判断] 切换到姿态: %s", attitude_name.c_str());
                    }
                }
            }

            // 发布姿态消息
            msg.attitude_type = static_cast<uint8_t>(current_attitude_);
            
            switch(current_attitude_) {
                case AttitudeType::ATTACK:
                    msg.attitude_name = "ATTACK";
                    break;
                case AttitudeType::MOVE:
                    msg.attitude_name = "MOVE";
                    break;
                case AttitudeType::DEFENSE:
                    msg.attitude_name = "DEFENSE";
                    break;
            }
            
            msg.timestamp = rclcpp::Time(node_->get_clock()->now()).seconds();
            publisher_->publish(msg);
            
            const auto current_pose = getCurrentPose();
            if (current_pose)
            {
                RCLCPP_DEBUG(node_->get_logger(), 
                           "当前姿态: %s, 位置: (%.2f, %.2f), 血量: %d, 剩余时间: %d, mode: %d, 有敌人: %s", 
                           msg.attitude_name.c_str(), 
                           current_pose->x, current_pose->y, 
                           current_hp_, remain_time_, current_mode_,
                           has_enemy ? "是" : "否");
                
                RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
                                   "当前姿态: %s (类型: %d), 位置: (%.2f, %.2f), 血量: %d, 剩余时间: %d, mode: %d", 
                                   msg.attitude_name.c_str(), 
                                   static_cast<int>(current_attitude_),
                                   current_pose->x, current_pose->y,
                                   current_hp_, remain_time_, current_mode_);
            }

            return BT::NodeStatus::SUCCESS;
        }

    protected:
        void robotStatusCallback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
        {
            if (msg)
            {
                current_hp_ = msg->current_hp;
                remain_time_ = msg->remain_time;
                current_mode_ = msg->mode;
            }
        }

        void load_attitude_map()
        {
            XmlParser parser;
            attitude_map_ = parser.ParseMap(myCarPackagePath("map/77yyzitai.xml"));

            if (attitude_map_.areas.empty())
            {
                RCLCPP_ERROR(node_->get_logger(), "Failed to load attitude map!");

                // 如果加载失败，创建默认区域
                createDefaultAttitudeZones();
            }
            else
            {
                RCLCPP_INFO(node_->get_logger(), "Loaded %zu attitude zones", attitude_map_.areas.size());
            }
        }

        void createDefaultAttitudeZones()
        {
            // 创建默认姿态区域作为后备方案
            RCLCPP_WARN(node_->get_logger(), "Creating default attitude zones");
        }

        std::optional<Point> getCurrentPose()
        {
            try {
                // 直接尝试获取变换，使用最简单的方式
                auto transform = tf_buffer_->lookupTransform("map", "base_link", tf2::TimePointZero);
                
                RCLCPP_DEBUG(node_->get_logger(), "成功获取TF变换: map -> base_link");
                
                return Point{
                    "",
                    static_cast<float>(transform.transform.translation.x),
                    static_cast<float>(transform.transform.translation.y),
                    ""
                };
            }
            catch (const tf2::TransformException& ex) {
                RCLCPP_WARN_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
                                    "TF查询失败: %s", ex.what());
                return std::nullopt;
            }
        }

        std::string getCurrentAreaName(const Point& point)
        {
            for (const auto& area : attitude_map_.areas)
            {
                if (pointInArea(point, area))
                {
                    return area.name;
                }
            }
            return "unknown_area";
        }

        AttitudeType getTargetAttitudeByPosition(const Point& point)
        {
            RCLCPP_DEBUG(node_->get_logger(), "=== 区域判断开始 ===");
            RCLCPP_DEBUG(node_->get_logger(), "检查位置: (%.2f, %.2f)", point.x, point.y);
            
            for (const auto& area : attitude_map_.areas)
            {
                bool in_area = pointInArea(point, area);
                
                if (in_area)
                {
                    RCLCPP_DEBUG(node_->get_logger(), "  位置在区域: '%s' 内", area.name.c_str());
                    
                    if (area.name.find("attack") != std::string::npos)
                    {
                        RCLCPP_DEBUG(node_->get_logger(), "  匹配到攻击区域");
                        return AttitudeType::ATTACK;
                    }
                    else if (area.name.find("defense") != std::string::npos)
                    {
                        RCLCPP_DEBUG(node_->get_logger(), "  匹配到防御区域");
                        return AttitudeType::DEFENSE;
                    }
                    else if (area.name.find("move") != std::string::npos)
                    {
                        RCLCPP_DEBUG(node_->get_logger(), "  匹配到移动区域");
                        return AttitudeType::MOVE;
                    }
                    else
                    {
                        RCLCPP_WARN(node_->get_logger(), "  区域名称'%s'不匹配任何已知类型!", area.name.c_str());
                    }
                }
            }

            // 不在任何特定区域时，返回默认防御姿态
            RCLCPP_DEBUG(node_->get_logger(), "  不在任何特定区域，返回默认防御姿态");
            RCLCPP_DEBUG(node_->get_logger(), "=== 区域判断结束 ===");
            return AttitudeType::DEFENSE;
        }
        
        bool pointInArea(const Point& point, const Area& area)
        {
            int crossingCount = 0;
            const auto& boundaries = area.boundaries;
            const size_t n = boundaries.size();

            for (size_t i = 0; i < n; ++i)
            {
                const Point& p1 = boundaries[i];
                const Point& p2 = boundaries[(i+1)%n];

                if (p1.y == p2.y)
                {
                    if (point.y == p1.y &&
                        point.x >= std::min(p1.x, p2.x) &&
                        point.x <= std::max(p1.x, p2.x))
                    {
                        return true;
                    }
                    continue;
                }

                if ((p1.y > point.y) != (p2.y > point.y))
                {
                    const double xIntersection = (point.y - p1.y) * (p2.x - p1.x) /
                                               (p2.y - p1.y) + p1.x;
                    if (point.x < xIntersection)
                    {
                        ++crossingCount;
                    }
                }
            }

            return (crossingCount % 2) == 1;
        }

    private:
        rclcpp::Node::SharedPtr node_;
        std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
        std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
        rclcpp::Publisher<rm_decision_interfaces::msg::Attitude>::SharedPtr publisher_;
        rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
        SemanticMap attitude_map_;

        // 姿态管理变量
        AttitudeType current_attitude_;
        std::chrono::steady_clock::time_point last_attitude_switch_time_;
        bool enemy_detected_;
        uint16_t current_hp_;
        uint16_t remain_time_;
        int16_t current_mode_;
    };
}
