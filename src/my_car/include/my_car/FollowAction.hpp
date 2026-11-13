#pragma once

#include "rclcpp/rclcpp.hpp"
#include "behaviortree_cpp/action_node.h"
#include "geometry_msgs/msg/point.hpp" 
#include "geometry_msgs/msg/point_stamped.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "rm_decision_interfaces/msg/robot_status.hpp"

#include <chrono>
// 添加 TF2 相关头文件
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "nav_msgs/msg/occupancy_grid.hpp"
#include "visualization_msgs/msg/marker_array.hpp"

using F_Point = geometry_msgs::msg::Point;
using PointStamped = geometry_msgs::msg::PointStamped;
using PoseStamped = geometry_msgs::msg::PoseStamped;
using OccupancyGrid = nav_msgs::msg::OccupancyGrid;

namespace action
{
class FollowAction : public BT::SyncActionNode
{
public:
    FollowAction(const std::string& name, const BT::NodeConfiguration& config)
    : BT::SyncActionNode(name, config)
    {
        std::string unique_name = "follow_action_node_" +
                                std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);

        publisher_ = node_->create_publisher<geometry_msgs::msg::PoseStamped>("/goal_pose",10);

        marker_pub_ = node_->create_publisher<visualization_msgs::msg::MarkerArray>(
        "/attack_pose_markers", 10);

        //代价地图订阅
        auto costmap_qos=rclcpp::QoS(10);
        costmap_qos.reliability(rclcpp::ReliabilityPolicy::Reliable);
        costmap_qos.durability(rclcpp::DurabilityPolicy::TransientLocal);
        costmap_sub_ = node_->create_subscription<OccupancyGrid>(
        "/global_costmap/costmap", costmap_qos,
        std::bind(&FollowAction::costmap_callback, this, std::placeholders::_1));

        // 机器人状态消息订阅（包含视觉数据）
        robot_status_sub_ = node_->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
        "/sentry/robot_status", 10,
        std::bind(&FollowAction::robot_status_callback, this, std::placeholders::_1));

        // 初始化 TF2 工具
        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        // 初始化参数
        params_.attack_radius = 3.0; // 默认攻击半径
        params_.num_sectors = 18;     // 默认扇区数
        params_.cost_threshold =10;  // 默认代价阈值
    }

    static BT::PortsList providedPorts()
    {
        return {};
    }

    BT::NodeStatus tick() override
    {
        // 优先处理订阅消息，确保获取最新数据
        rclcpp::spin_some(node_);

        // 通过 TF2 获取当前在 map 系下的位置
        const auto current_pose = getCurrentPose();
        if (!current_pose) {
            RCLCPP_WARN(node_->get_logger(), "无法通过 TF2 获取当前位置");
            return BT::NodeStatus::FAILURE;
        }
        if (!global_costmap_)
        {
            RCLCPP_WARN(node_->get_logger(), "等待代价地图数据...");
            return BT::NodeStatus::FAILURE;
        }

        // 修改：使用 robot_status_msg 计算敌人位置
        if(robot_status_msg.aim_x != 0.0 || robot_status_msg.aim_y != 0.0)
        {
            // 修改：从减法改为加法（aim_x/y 是相对偏移量）
            enemy_position.x = current_pose->x + robot_status_msg.aim_x;
            enemy_position.y = current_pose->y + robot_status_msg.aim_y;
            last_enemy_point = enemy_position;  // 始终更新最后已知位置
            has_valid_position_ = true;
        }

        RCLCPP_INFO(node_->get_logger(),"aim_x,aim_y: (%.2f, %.2f)",
                    robot_status_msg.aim_x, robot_status_msg.aim_y);
        RCLCPP_INFO(node_->get_logger(),"敌人位置：(%.2f, %.2f)",
                    enemy_position.x, enemy_position.y);

        // 声明候选攻击点容器
        std::vector<F_Point> candidates;
        // 声明可行攻击点容器
        std::vector<F_Point> feasible_points;
        //生成候选点
        candidates = generateCandidatePoints(last_enemy_point);
        // 筛选可行点
        feasible_points = filterFeasiblePoints(candidates,*global_costmap_);
        if (feasible_points.empty()) 
        {
            RCLCPP_WARN(node_->get_logger(), "未找到可行攻击点");
            return BT::NodeStatus::RUNNING;
        }

        // 选择最佳点
        F_Point best_point = selectBestPoint(feasible_points, *current_pose);

        geometry_msgs::msg::PoseStamped goal;
        goal.header.frame_id = "map";
        goal.header.stamp = node_->get_clock()->now();
        
        if(has_valid_position_)
        {
            goal.pose.position.x = best_point.x;
            goal.pose.position.y = best_point.y;
        }
        else
        {
            goal.pose.position.x = last_enemy_point.x;
            goal.pose.position.y = last_enemy_point.y;
        }
    
        publisher_->publish(goal);
        RCLCPP_INFO(node_->get_logger(),"Sending Goal: (%.2f, %.2f)", 
                    enemy_position.x, enemy_position.y);

        // 创建并发布可视化标记
        visualization_msgs::msg::MarkerArray markers;
        createVisualizationMarkers
        (
         markers,
         enemy_position,
         candidates,
         feasible_points,
         *current_pose,
         *global_costmap_
        );
        marker_pub_->publish(markers);

        return BT::NodeStatus::SUCCESS;
    }
private:
    // 机器人状态回调函数（包含视觉数据）
    void robot_status_callback(const rm_decision_interfaces::msg::RobotStatus::SharedPtr msg)
    {
        if (msg)
        {
            robot_status_msg.aim_x = msg->aim_x;
            robot_status_msg.aim_y = msg->aim_y;
            robot_status_msg.distance_3d = msg->distance_3d;
            robot_status_msg.mode = msg->mode;
            
            RCLCPP_DEBUG(node_->get_logger(), 
                "收到机器人状态数据：aim_x=%.2f, aim_y=%.2f, distance_3d=%.2f, mode=%d",
                robot_status_msg.aim_x, robot_status_msg.aim_y, 
                robot_status_msg.distance_3d, robot_status_msg.mode);
        }
        else
        {
            RCLCPP_WARN(node_->get_logger(),"Not robot_status_msg");
        }
    }
    
    // 代价地图回调
    void costmap_callback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg)
    {
        global_costmap_ = msg;
        RCLCPP_INFO(node_->get_logger(), 
        "Received costmap %dx%d @ %.2f m/px", 
        msg->info.width, 
        msg->info.height,
        msg->info.resolution);
    }

    // 通过 TF2 获取 map 系下的当前位置
    std::optional<F_Point> getCurrentPose()
    {
        try {
            auto transform = tf_buffer_->lookupTransform(
                "map", 
                "base_link",  
                tf2::TimePointZero);
            
            F_Point point;
            point.x = transform.transform.translation.x;
            point.y = transform.transform.translation.y;
            point.z = transform.transform.translation.z;
            return point;
        } 
        catch (const tf2::TransformException& ex) {
            RCLCPP_WARN_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000, 
                                "TF 查询失败：%s", ex.what());
            return std::nullopt;
        }
    }

    // 生成候选攻击点（圆形分布）
    std::vector<F_Point> generateCandidatePoints(const F_Point & enemy_position)
    {
      std::vector<F_Point> candidates;
      candidates.reserve(params_.num_sectors); 

      for (int i = 0; i < params_.num_sectors; ++i) 
      {
        const double angle = i * 2 * M_PI / params_.num_sectors;
        F_Point p;
        p.x = enemy_position.x + params_.attack_radius * cos(angle);
        p.y = enemy_position.y + params_.attack_radius * sin(angle);
        candidates.push_back(p);
      }
      return candidates;
    }

    // 过滤可行点
    std::vector<F_Point> filterFeasiblePoints(
      const std::vector<F_Point> & candidates, const nav_msgs::msg::OccupancyGrid & costmap)
    {
      std::vector<F_Point> feasible_points;
      const auto & info = costmap.info;

      for (const auto & p : candidates) 
      {
        const int cell_x = static_cast<int>((p.x - info.origin.position.x) / info.resolution);
        const int cell_y = static_cast<int>((p.y - info.origin.position.y) / info.resolution);

        if (cell_x < 0 || cell_x >= static_cast<int>(info.width) || 
            cell_y < 0 || cell_y >= static_cast<int>(info.height)) {
          continue;
        }
        
        const int index = cell_y * info.width + cell_x;
        const int8_t cost = costmap.data[index];
        if (cost >= 0 && cost <= params_.cost_threshold) {
          feasible_points.push_back(p);
        }
      }
      return feasible_points;
    }

    // 选择最佳攻击点
    F_Point selectBestPoint(
      const std::vector<F_Point> & feasible_points, const F_Point & robot_position)
    {
      auto compare = [&](const auto & a, const auto & b) {
        const double dx1 = a.x - robot_position.x;
        const double dy1 = a.y - robot_position.y;
        const double dx2 = b.x - robot_position.x;
        const double dy2 = b.y - robot_position.y;
        return (dx1 * dx1 + dy1 * dy1) < (dx2 * dx2 + dy2 * dy2);
      };
      return *std::min_element(feasible_points.begin(), feasible_points.end(), compare);
    }

    // 创建可视化标记
    void createVisualizationMarkers(
    visualization_msgs::msg::MarkerArray& msg,
    const F_Point& enemy_position,
    const std::vector<F_Point>& candidates,
    const std::vector<F_Point>& feasible_points,
    const F_Point& robot_position,
    const OccupancyGrid& costmap)
    {
    msg.markers.clear();

    // 1. 敌人位置标记（蓝色球体）
    visualization_msgs::msg::Marker enemy_marker;
    enemy_marker.header.frame_id = costmap.header.frame_id;
    enemy_marker.ns = "enemy";
    enemy_marker.id = 0;
    enemy_marker.type = visualization_msgs::msg::Marker::SPHERE;
    enemy_marker.action = visualization_msgs::msg::Marker::ADD;
    enemy_marker.pose.position = enemy_position;
    enemy_marker.scale.x = enemy_marker.scale.y = enemy_marker.scale.z = 0.3;
    enemy_marker.color.b = 1.0;
    enemy_marker.color.a = 1.0;
    msg.markers.push_back(enemy_marker);

    // 2. 最佳攻击点标记（绿色球体）
    if (!feasible_points.empty()) {
        F_Point best_point = selectBestPoint(feasible_points, robot_position);
        
        visualization_msgs::msg::Marker best_marker;
        best_marker.header.frame_id = costmap.header.frame_id;
        best_marker.ns = "best";
        best_marker.id = 0;
        best_marker.type = visualization_msgs::msg::Marker::SPHERE;
        best_marker.action = visualization_msgs::msg::Marker::ADD;
        best_marker.pose.position = best_point;
        best_marker.scale.x = best_marker.scale.y = best_marker.scale.z = 0.4;
        best_marker.color.g = 1.0;
        best_marker.color.a = 1.0;
        msg.markers.push_back(best_marker);
    }

    // 3. 候选点标记
    const auto& info = costmap.info;
    for (size_t i = 0; i < candidates.size(); ++i) {
        visualization_msgs::msg::Marker marker;
        marker.header.frame_id = costmap.header.frame_id;
        marker.ns = "candidates";
        marker.id = i;
        marker.type = visualization_msgs::msg::Marker::SPHERE;
        marker.action = visualization_msgs::msg::Marker::ADD;
        marker.pose.position = candidates[i];

        int cell_x = static_cast<int>((candidates[i].x - info.origin.position.x) / info.resolution);
        int cell_y = static_cast<int>((candidates[i].y - info.origin.position.y) / info.resolution);
        int8_t cost = -1;
        
        if (cell_x >= 0 && cell_x < static_cast<int>(info.width) &&
            cell_y >= 0 && cell_y < static_cast<int>(info.height)) 
        {
            cost = costmap.data[cell_y * info.width + cell_x];
        }

        const double marker_scale_base = 0.1;
        marker.scale.x = marker.scale.y = marker.scale.z = 
            marker_scale_base + (cost / 100.0) * 0.3;

        const double max_visualization_distance = 10.0;
        double distance = std::hypot(
            candidates[i].x - robot_position.x,
            candidates[i].y - robot_position.y
        );
        float alpha = 0.5 + 0.5 * (1.0 - std::min(distance / max_visualization_distance, 1.0));
        
        marker.color.r = 1.0;
        marker.color.a = alpha;

        bool is_feasible = false;
        for (const auto& feasible : feasible_points) {
            if (std::abs(feasible.x - candidates[i].x) < 1e-3 &&
                std::abs(feasible.y - candidates[i].y) < 1e-3) 
            {
                is_feasible = true;
                break;
            }
        }

        if (!is_feasible) {
            marker.color.a *= 0.3;
        }

        msg.markers.push_back(marker);
    }

    // 4. 攻击半径范围标记（圆形）
    visualization_msgs::msg::Marker circle;
    circle.header.frame_id = costmap.header.frame_id;
    circle.ns = "range";
    circle.id = 0;
    circle.type = visualization_msgs::msg::Marker::LINE_STRIP;
    circle.action = visualization_msgs::msg::Marker::ADD;
    circle.pose.position.z = 0.05;
    circle.scale.x = 0.05;
    circle.color.b = 1.0;
    circle.color.a = 0.5;

    constexpr int circle_points = 36;
    for (int i = 0; i <= circle_points; ++i) {
        double angle = i * 2 * M_PI / circle_points;
        F_Point p;
        p.x = enemy_position.x + params_.attack_radius * std::cos(angle);
        p.y = enemy_position.y + params_.attack_radius * std::sin(angle);
        p.z = 0.0;
        circle.points.push_back(p);
    }
    msg.markers.push_back(circle);
    }
    
    rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_sub_;
    rclcpp::Subscription<OccupancyGrid>::SharedPtr costmap_sub_;
    
    // 修改：使用结构体存储关键数据
    struct RobotStatusMsg {
        double aim_x = 0.0;
        double aim_y = 0.0;
        double distance_3d = 0.0;
        uint8_t mode = 0;
    } robot_status_msg;
    
    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher_;
    rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr marker_pub_;
    
    // TF2 相关成员
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;

    F_Point current_position_;
    F_Point enemy_position;
    F_Point last_enemy_point;
    bool has_valid_position_ = false;

    // 代价地图
    OccupancyGrid::SharedPtr global_costmap_;

    // 参数结构体
    struct Parameters
    {
        double attack_radius;
        int num_sectors;
        int cost_threshold;
        double marker_scale_base = 0.1;
        double max_visualization_distance = 10.0;
    } params_;
};
}