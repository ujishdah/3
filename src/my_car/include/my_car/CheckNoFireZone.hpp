// #pragma once

// #include "behaviortree_cpp/condition_node.h"
// #include "rclcpp/rclcpp.hpp"
// #include "nav_msgs/msg/odometry.hpp"
// #include "rm_decision_interfaces/msg/robot_status.hpp"
// #include "rm_decision_interfaces/msg/fire_flag.hpp"
// #include "tinyxml2.h"
// #include "semantic_map.hpp"
// #include "tf2_ros/buffer.h"
// #include "tf2_ros/transform_listener.h"
// #include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
// #include "geometry_msgs/msg/transform_stamped.hpp"
// #include <chrono>
// #include <optional>
// #include <mutex>

// namespace condition
// {

// class CheckNoFireZone : public BT::ConditionNode
// {
// public:
//     CheckNoFireZone(const std::string& name, const BT::NodeConfiguration& config)
//         : BT::ConditionNode(name, config)
//     {
//         std::string unique_name = "check_no_fire_zone_" + 
//                                  std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
//         node_ = rclcpp::Node::make_shared(unique_name);

//         tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
//         tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

//         robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
//             "/sentry/robot_status", 10,
//             std::bind(&CheckNoFireZone::topic_callback, this, std::placeholders::_1));

//         fire_flag_publisher_ = node_->create_publisher<rm_decision_interfaces::msg::FireFlag>(
//             "/fire_flag", 10);

//         load_semantic_map();
        
//         last_fire_flag_ = -1;
//         RCLCPP_INFO(node_->get_logger(), "CheckNoFireZone 初始化完成 (0=开火,1=禁火)");
//     }

//     static BT::PortsList providedPorts()
//     {
//         return {};
//     }

//     BT::NodeStatus tick() override
//     {
//         rclcpp::spin_some(node_);

//         const auto current_pose = getCurrentPose();
//         if (!current_pose) {
//             RCLCPP_WARN(node_->get_logger(), "无法获取当前位置");
//             return BT::NodeStatus::FAILURE;
//         }

//         Point enemy_pos{
//             "",
//             static_cast<float>(current_pose->x + target_msg.aim_x),
//             static_cast<float>(current_pose->y + target_msg.aim_y),
//             ""
//         };

//         bool in_no_fire_zone = false;
//         std::string zone_name;

//         for (const auto& area : semantic_map_.areas) 
//         {
//             if (point_in_area(enemy_pos, area)) 
//             {
//                 in_no_fire_zone = true;
//                 zone_name = area.name;
//                 break;
//             }
//         }
//         RCLCPP_INFO(node_->get_logger(), "当前敌人坐标: (%.2f, %.2f)", enemy_pos.x, enemy_pos.y);

//      //   int fire_flag = in_no_fire_zone ? 1 : 0;

//         if (in_no_fire_zone) 
//         {
//             if (last_fire_flag_ != 0) {
//                 RCLCPP_INFO(node_->get_logger(), "敌人在禁射区 [%s]，发送禁火指令 (flag=0)", zone_name.c_str());
//                 publishFireFlag(0);
//                 last_fire_flag_ = 0;
//             } else {
//                 RCLCPP_INFO(node_->get_logger(), "保持禁火状态 - 敌人在 [%s]", zone_name.c_str());
//             }
//             return BT::NodeStatus::SUCCESS;
//         }
//         else
//         {
//             if (last_fire_flag_ != 2) {
//                 RCLCPP_INFO(node_->get_logger(), "敌人离开禁射区，允许开火 (flag=2)");
//                 publishFireFlag(2);
//                 last_fire_flag_ = 2;
//             } else {
//                 RCLCPP_INFO(node_->get_logger(), "保持可开火状态");
//             }
//             return BT::NodeStatus::SUCCESS;
//         }
//     }

// protected:
//     void load_semantic_map()
//     {
//         XmlParser parser;
//         semantic_map_ = parser.ParseMap("/home/zjr/hx_Sentry_jc_2025_small_pointlio/src/my_car/map/no_fire_zones.xml");
//         if (semantic_map_.areas.empty()) {
//             RCLCPP_ERROR(node_->get_logger(), "加载语义地图失败！");
//         } else {
//             RCLCPP_INFO(node_->get_logger(), "成功加载 %zu 个禁射区域", 
//                        semantic_map_.areas.size());
            
//             for (const auto& area : semantic_map_.areas) {
//                 RCLCPP_INFO(node_->get_logger(), "  - 区域：%s", area.name.c_str());
//             }
//         }
//     }

//     std::optional<Point> getCurrentPose()
//     {
//         try {
//             auto transform = tf_buffer_->lookupTransform(
//                 "map", 
//                 "base_link",
//                 tf2::TimePointZero);
            
//             return Point{
//                 "",
//                 static_cast<float>(transform.transform.translation.x),
//                 static_cast<float>(transform.transform.translation.y),
//                 ""
//             };
//         } 
//         catch (const tf2::TransformException& ex) {
//             RCLCPP_WARN_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000, 
//                                 "TF 查询失败：%s", ex.what());
//             return std::nullopt;
//         }
//     }

//     void topic_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
//     {
//         if (msg) {
//             target_msg = *msg;
//         } else {
//             RCLCPP_WARN(rclcpp::get_logger(""), "未收到目标信息");
//         }
//     }

//     void publishFireFlag(int flag)
//     {
//         auto msg = rm_decision_interfaces::msg::FireFlag();
//         msg.fire_flag = flag;
//         msg.timestamp = node_->now().seconds();
//         fire_flag_publisher_->publish(msg);
        
//         if (flag == 0) {
//             RCLCPP_WARN(node_->get_logger(), ">>> 禁火指令已发送 (flag=0) <<<");
//         } else {
//             RCLCPP_INFO(node_->get_logger(), ">>> 允许开火指令已发送 (flag=2) <<<");
//         }
//     }

//     bool point_in_area(const Point& point, const Area& area)
//     {
//         int crossingCount = 0;
//         const auto& boundaries = area.boundaries;
//         const size_t n = boundaries.size();

//         for (size_t i = 0; i < n; ++i) {
//             const Point& p1 = boundaries[i];
//             const Point& p2 = boundaries[(i+1)%n];

//             if (p1.y == p2.y) {
//                 if (point.y == p1.y && 
//                     point.x >= std::min(p1.x, p2.x) && 
//                     point.x <= std::max(p1.x, p2.x)) {
//                     return true;
//                 }
//                 continue;
//             }

//             if ((p1.y > point.y) != (p2.y > point.y)) {
//                 const double xIntersection = (point.y - p1.y) * (p2.x - p1.x) / 
//                                            (p2.y - p1.y) + p1.x;
//                 if (point.x < xIntersection) {
//                     ++crossingCount;
//                 }
//             }
//         }
//         return (crossingCount % 2) == 1;
//     }
    
//     rclcpp::Node::SharedPtr node_;
//     rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
//     rclcpp::Publisher<rm_decision_interfaces::msg::FireFlag>::SharedPtr fire_flag_publisher_;
//     std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
//     std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    
//     rm_decision_interfaces::msg::RobotStatus target_msg;
//     SemanticMap semantic_map_;
//     std::mutex mutex_;
    
//     int last_fire_flag_;
// };

// } // namespace condition



#pragma once
#include "behaviortree_cpp/condition_node.h"
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include "rm_decision_interfaces/msg/fire_flag.hpp"
#include "tinyxml2.h"
#include "semantic_map.hpp"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include <chrono>
#include <optional>
#include <mutex>
namespace condition
{
class CheckNoFireZone : public BT::ConditionNode
{
public:
    CheckNoFireZone(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config)
    {
        std::string unique_name = "check_no_fire_zone_" + 
                                 std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);

        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
            "/sentry/robot_status", 10,
            std::bind(&CheckNoFireZone::topic_callback, this, std::placeholders::_1));

        fire_flag_publisher_ = node_->create_publisher<rm_decision_interfaces::msg::FireFlag>(
            "/fire_flag", 10);

        load_semantic_map();
        
        last_fire_flag_ = -1;
        RCLCPP_INFO(node_->get_logger(), "CheckNoFireZone 初始化完成 (2=开火,0=禁火)");
    }

    static BT::PortsList providedPorts()
    {
        return {};
    }

    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);

        const auto current_pose = getCurrentPose();
        if (!current_pose) {
            RCLCPP_WARN(node_->get_logger(), "无法获取当前位置");
            return BT::NodeStatus::FAILURE;
        }

        Point enemy_pos{
            "",
            static_cast<float>(current_pose->x + target_msg.aim_x),
            static_cast<float>(current_pose->y + target_msg.aim_y),
            ""
        };

        bool in_no_fire_zone = false;
        std::string zone_name;

        for (const auto& area : semantic_map_.areas) 
        {
            if (point_in_area(enemy_pos, area)) 
            {
                in_no_fire_zone = true;
                zone_name = area.name;
                break;
            }
        }
        RCLCPP_INFO(node_->get_logger(), "当前敌人坐标: (%.2f, %.2f), robot_id: %d", enemy_pos.x, enemy_pos.y, target_msg.robot_id);

        bool should_forbid_fire = in_no_fire_zone && (target_msg.robot_id == 2);

        if (should_forbid_fire) 
        {
            if (last_fire_flag_ != 0) {
                RCLCPP_INFO(node_->get_logger(), "敌方机器人ID=%d在禁射区 [%s]，发送禁火指令 (flag=0)", target_msg.robot_id, zone_name.c_str());
                publishFireFlag(0);
                last_fire_flag_ = 0;
            } else {
                RCLCPP_INFO(node_->get_logger(), "保持禁火状态 - 敌方ID=%d在 [%s]", target_msg.robot_id, zone_name.c_str());
            }
            return BT::NodeStatus::SUCCESS;
        }
        else
        {
            if (last_fire_flag_ != 2) {
                if (in_no_fire_zone) {
                    RCLCPP_INFO(node_->get_logger(), "敌方机器人ID=%d在禁射区但非ID=2，允许开火 (flag=2)", target_msg.robot_id);
                } else {
                    RCLCPP_INFO(node_->get_logger(), "敌人离开禁射区，允许开火 (flag=2)");
                }
                publishFireFlag(2);
                last_fire_flag_ = 2;
            } else {
                RCLCPP_INFO(node_->get_logger(), "保持可开火状态");
            }
            return BT::NodeStatus::SUCCESS;
        }
    }

protected:
    void load_semantic_map()
    {
        XmlParser parser;
        semantic_map_ = parser.ParseMap(myCarPackagePath("map/no_fire_zones.xml"));
        if (semantic_map_.areas.empty()) {
            RCLCPP_ERROR(node_->get_logger(), "加载语义地图失败！");
        } else {
            RCLCPP_INFO(node_->get_logger(), "成功加载 %zu 个禁射区域", 
                       semantic_map_.areas.size());
            
            for (const auto& area : semantic_map_.areas) {
                RCLCPP_INFO(node_->get_logger(), "  - 区域：%s", area.name.c_str());
            }
        }
    }
    std::optional<Point> getCurrentPose()
    {
        try {
            auto transform = tf_buffer_->lookupTransform(
                "map", 
                "base_link",
                tf2::TimePointZero);
            
            return Point{
                "",
                static_cast<float>(transform.transform.translation.x),
                static_cast<float>(transform.transform.translation.y),
                ""
            };
        } 
        catch (const tf2::TransformException& ex) {
            RCLCPP_WARN_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000, 
                                "TF 查询失败：%s", ex.what());
            return std::nullopt;
        }
    }
    void topic_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
    {
        if (msg) {
            target_msg = *msg;
        } else {
            RCLCPP_WARN(rclcpp::get_logger(""), "未收到目标信息");
        }
    }

    void publishFireFlag(int flag)
    {
        auto msg = rm_decision_interfaces::msg::FireFlag();
        msg.fire_flag = flag;
        msg.timestamp = node_->now().seconds();
        fire_flag_publisher_->publish(msg);
        
        if (flag == 0) {
            RCLCPP_WARN(node_->get_logger(), ">>> 禁火指令已发送 (flag=0) <<<");
        } else {
            RCLCPP_INFO(node_->get_logger(), ">>> 允许开火指令已发送 (flag=2) <<<");
        }
    }

    bool point_in_area(const Point& point, const Area& area)
    {
        int crossingCount = 0;
        const auto& boundaries = area.boundaries;
        const size_t n = boundaries.size();

        for (size_t i = 0; i < n; ++i) {
            const Point& p1 = boundaries[i];
            const Point& p2 = boundaries[(i+1)%n];

            if (p1.y == p2.y) {
                if (point.y == p1.y && 
                    point.x >= std::min(p1.x, p2.x) && 
                    point.x <= std::max(p1.x, p2.x)) {
                    return true;
                }
                continue;
            }

            if ((p1.y > point.y) != (p2.y > point.y)) {
                const double xIntersection = (point.y - p1.y) * (p2.x - p1.x) / 
                                           (p2.y - p1.y) + p1.x;
                if (point.x < xIntersection) {
                    ++crossingCount;
                }
            }
        }
        return (crossingCount % 2) == 1;
    }
    rclcpp::Node::SharedPtr node_;
    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
    rclcpp::Publisher<rm_decision_interfaces::msg::FireFlag>::SharedPtr fire_flag_publisher_;
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    
    rm_decision_interfaces::msg::RobotStatus target_msg;
    SemanticMap semantic_map_;
    std::mutex mutex_;
    
    int last_fire_flag_;
};
} // namespace condition