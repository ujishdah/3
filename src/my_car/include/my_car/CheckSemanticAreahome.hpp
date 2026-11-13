#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "behaviortree_cpp/condition_node.h"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tinyxml2.h"
#include "semantic_map.hpp"
#include "rm_decision_interfaces/msg/mode.hpp"
namespace condition
{
class CheckSemanticAreahome : public BT::ConditionNode
{
public:
    CheckSemanticAreahome(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config)
    {
        // 通过配置获取节点
        node_ = config.blackboard->template get<rclcpp::Node::SharedPtr>("node");
        publisher_ = node_->create_publisher<rm_decision_interfaces::msg::Mode>("/mode", 10);
        
        // 初始化TF相关工具
        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        // 加载语义地图
        load_semantic_map();
    }
    static BT::PortsList providedPorts()
    {
        return {BT::OutputPort<std::uint8_t>("home_flag")};
    }
    BT::NodeStatus tick() override
    {
        setOutput<std::uint8_t>("home_flag", 0);

        // 获取当前在map坐标系中的位置
        const auto current_pose = getCurrentPose();
        if (!current_pose) {
            RCLCPP_WARN(node_->get_logger(), "无法获取当前位置");
            return BT::NodeStatus::SUCCESS;
        }

        for (const auto& area : semantic_map_.areas) 
        {
            if (area.name == "收枪头" && point_in_area(*current_pose, area).has_value())
            {
                setOutput<std::uint8_t>("home_flag", 1);
                rm_decision_interfaces::msg::Mode msg;
                msg.mode = 0;
                publisher_->publish(msg);
                RCLCPP_INFO_THROTTLE(
                    node_->get_logger(), *node_->get_clock(), 1000,
                    "在“收枪头区域”，保持模式0");
                break;
            }
        }

        return BT::NodeStatus::SUCCESS;  
    } 
protected:
    void load_semantic_map()
    {
        XmlParser parser;
        semantic_map_ = parser.ParseMap(myCarPackagePath("map/3v3map.xml"));
        
        if (semantic_map_.areas.empty()) {
            RCLCPP_ERROR(node_->get_logger(), "语义地图加载失败!");
        } else {
            RCLCPP_INFO(node_->get_logger(), "已加载 %zu 个语义区域", 
                       semantic_map_.areas.size());
        }
    }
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
    std::optional<Area> point_in_area(const Point& point, const Area& area)
    {
        int crossingCount = 0;
        const auto& boundaries = area.boundaries;
        const size_t n = boundaries.size();

        for (size_t i = 0; i < n; ++i) {
            const Point& p1 = boundaries[i];
            const Point& p2 = boundaries[(i+1)%n];
            constexpr float epsilon = 1e-5F;
            const float cross = (point.x - p1.x) * (p2.y - p1.y) -
                                (point.y - p1.y) * (p2.x - p1.x);
            if (std::abs(cross) <= epsilon &&
                point.x >= std::min(p1.x, p2.x) - epsilon &&
                point.x <= std::max(p1.x, p2.x) + epsilon &&
                point.y >= std::min(p1.y, p2.y) - epsilon &&
                point.y <= std::max(p1.y, p2.y) + epsilon) {
                return area;
            }

            if (p1.y == p2.y) {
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
        // 射线法判断：交叉次数为奇数则点在区域内
        if (crossingCount % 2 == 1) {
            return area;
        }
        return std::nullopt;  // 点不在区域内
    }
private:
    rclcpp::Node::SharedPtr node_;
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    rclcpp::Publisher<rm_decision_interfaces::msg::Mode>::SharedPtr publisher_;
    SemanticMap semantic_map_;
};
} // namespace condition