#pragma once

#include "behaviortree_cpp/condition_node.h"
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "rm_decision_interfaces/msg/robot_status.hpp"
#include "tinyxml2.h"
#include "semantic_map.hpp"
#include "rm_decision_interfaces/msg/mode.hpp"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.h"

namespace condition
{

class CheckSemanticAreaEnemy : public BT::ConditionNode
{
public:
    CheckSemanticAreaEnemy(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config)
    {
        // 初始化ROS2节点
        std::string unique_name = "check_semantic_area_enemy_" + 
                                 std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);

        // 订阅里程计信息
        // odometry_sub_ = node_->create_subscription<nav_msgs::msg::Odometry>(
        //     "/Odometry", 10,
        // std::bind(&CheckSemanticAreaEnemy::odom_callback, this, std::placeholders::_1));
        // 初始化TF相关工具
        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        //视觉消息
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&CheckSemanticAreaEnemy::topic_callback, this, std::placeholders::_1));

        // 加载语义地图
        load_semantic_map();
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
         Point enemy_pos{ "", 
            static_cast<float>(current_pose->x + target_msg.aim_x), 
            static_cast<float>(current_pose->y + target_msg.aim_y), 
            "" };

        // 添加调试输出
        RCLCPP_INFO(node_->get_logger(), "机器人位置: (%.2f, %.2f)", current_pose->x, current_pose->y);
        RCLCPP_INFO(node_->get_logger(), "目标相对位置: (%.2f, %.2f)", target_msg.aim_x, target_msg.aim_y);
        RCLCPP_INFO(node_->get_logger(), "目标绝对位置: (%.2f, %.2f)", enemy_pos.x, enemy_pos.y);

        for (const auto& area : semantic_map_.areas) 
        {
            RCLCPP_INFO(node_->get_logger(), "检查区域: %s", area.name.c_str());
            if (point_in_area(enemy_pos, area)) 
            {
               
                RCLCPP_INFO(node_->get_logger(), "目标在区域 %s 内", area.name.c_str());
                
                if (area.name == "可追击1" || area.name == "可追击2") 
                {
                    RCLCPP_INFO(node_->get_logger(), "在可追击区域，返回 SUCCESS");
                    return BT::NodeStatus::SUCCESS;
                }
                else
                {
                    RCLCPP_INFO(node_->get_logger(), "在区域 %s 但不是可追击区域，返回 FAILURE", area.name.c_str());
                    return BT::NodeStatus::FAILURE;
                }
            }
        }
        
        RCLCPP_INFO(node_->get_logger(), "不在追击2");

        return BT::NodeStatus::FAILURE;
    } 
protected:
    void load_semantic_map()
    {
        XmlParser parser;
        semantic_map_ = parser.ParseMap(myCarPackagePath("map/77yyzhuiji.xml"));
        
        if (semantic_map_.areas.empty()) {
            RCLCPP_ERROR(node_->get_logger(), "Failed to load semantic map!");
        } else {
            RCLCPP_INFO(node_->get_logger(), "Loaded %zu semantic areas", 
                       semantic_map_.areas.size());
        }
    }

    // void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
    // {
    //     std::lock_guard<std::mutex> lock(mutex_);
    //     current_position_.x = msg->pose.pose.position.x;
    //     current_position_.y = msg->pose.pose.position.y;
    //     //RCLCPP_INFO(node_->get_logger(), "Received new position: x = %f, y = %f",
    //     //current_position_.x, current_position_.y);
    //     position_updated_ = true;
    // }
    std::optional<Point> getCurrentPose()
    {
        try {
            auto transform = tf_buffer_->lookupTransform(
                "map", 
                "base_link",  // 根据实际机器人配置调整坐标系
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
                                "TF查询失败: %s", ex.what());
            return std::nullopt;
        }
    }

    //视觉消息回调函数

        void topic_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
    {
        if (msg)
        {
            target_msg = *msg;
        }
        else
        {
            RCLCPP_WARN(rclcpp::get_logger(""),"Not target_msg");
        }
    }

    bool point_in_area(const Point& point, const Area& area)
    {
        // 复用原有的点区域判断逻辑
        int crossingCount = 0;
        const auto& boundaries = area.boundaries;
        const size_t n = boundaries.size();

        for (size_t i = 0; i < n; ++i) {
            const Point& p1 = boundaries[i];
            const Point& p2 = boundaries[(i+1)%n];

            // 处理水平边
            if (p1.y == p2.y) {
                if (point.y == p1.y && 
                    point.x >= std::min(p1.x, p2.x) && 
                    point.x <= std::max(p1.x, p2.x)) {
                    return true;
                }
                continue;
            }
            // 射线法判断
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
    //rclcpp::Subscription<auto_aim_interfaces::msg::Target>::SharedPtr target_sub_;
    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
    // rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odometry_sub_;
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    rclcpp::Publisher<rm_decision_interfaces::msg::Mode>::SharedPtr publisher_;
    rm_decision_interfaces::msg::RobotStatus target_msg;
    SemanticMap semantic_map_;
    // Point current_position_;
    Point enemy_position_;
    std::mutex mutex_;
};
} // namespace condition