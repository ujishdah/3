#pragma once
#include "behaviortree_cpp/condition_node.h"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tinyxml2.h"
#include "semantic_map.hpp"
#include "rm_decision_interfaces/msg/mode.hpp"
namespace condition
{
// ======================= 只需要改这里 =======================
// 每行一条：{ 区域文件(map/下), 底盘模式 }
// 从上往下判断，先命中的生效；增删区域就增删一行即可
struct AreaModeRule { const char* file; std::uint8_t mode; };

inline const AreaModeRule kAreaModeRules[] = {
    {"map/testyou.xml",   6},
    {"map/testzhong.xml", 5},
    {"map/testzuo.xml",   3},
};
// 不在任何区域时发的模式
inline constexpr std::uint8_t kDefaultMode = 3;
// ============================================================
class CheckSemanticAreaMode : public BT::ConditionNode
{
public:
    CheckSemanticAreaMode(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config)
    {
        // 初始化ROS2节点
        std::string unique_name = "check_semantic_area_mode_" + 
                                 std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);

        // 初始化TF相关工具
        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        publisher_ = node_->create_publisher<rm_decision_interfaces::msg::Mode>("/mode", 10);
        load_3v3_map();
    }
    static BT::PortsList providedPorts()
    {
        return {};
    }
    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);

        // 获取当前在map坐标系中的位置
        const auto current_pose = getCurrentPose();
        if (!current_pose) 
        {
            RCLCPP_WARN(node_->get_logger(), "无法获取当前位置");
            return BT::NodeStatus::SUCCESS;
        }
        rm_decision_interfaces::msg::Mode msg;
        msg.mode = kDefaultMode;
        const char* hit = "无";
        for (size_t i = 0; i < maps_.size(); ++i)
        {
            if (in_map(*current_pose, maps_[i]))
            {
                msg.mode = kAreaModeRules[i].mode;
                hit = kAreaModeRules[i].file;
                break;
            }
        }
        RCLCPP_INFO(node_->get_logger(), "命中区域: %s，发布模式%d", hit, msg.mode);
        publisher_->publish(msg);
        return BT::NodeStatus::SUCCESS;
    }
protected:
    void load_3v3_map()
    {
        XmlParser parser;
        for (const auto& rule : kAreaModeRules)
        {
            maps_.push_back(parser.ParseMap(myCarPackagePath(rule.file)));
            if (maps_.back().areas.empty()) {
                RCLCPP_WARN(node_->get_logger(), "%s 加载失败或没有区域", rule.file);
            } else {
                RCLCPP_INFO(node_->get_logger(), "%s 已加载 %zu 个区域 -> 模式%d",
                            rule.file, maps_.back().areas.size(), rule.mode);
            }
        }
    }
    // 当前位置落在该地图任意一个区域内就返回 true
    bool in_map(const Point& p, const SemanticMap& map)
    {
        for (const auto& area : map.areas)
        {
            if (point_in_area(p, area).has_value()) return true;
        }
        return false;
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
            if (p1.y == p2.y) {
                if (point.y == p1.y && 
                    point.x >= std::min(p1.x, p2.x) && 
                    point.x <= std::max(p1.x, p2.x)) {
                    return area;  // 点在区域边界上，返回当前区域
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
        // 射线法判断：交叉次数为奇数则点在区域内
        if (crossingCount % 2 == 1) {
            return area;
        }
        return std::nullopt;  // 点不在区域内
    }
    rclcpp::Node::SharedPtr node_;
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    rclcpp::Publisher<rm_decision_interfaces::msg::Mode>::SharedPtr publisher_;
    std::vector<SemanticMap> maps_;  // 和 kAreaModeRules 一一对应
};
} // namespace condition