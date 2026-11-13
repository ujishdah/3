// XiPose.hpp —— 3v3xi 共用的机器人位姿（map -> base_link），整个进程只开一个 TF 监听
//
// XiNavigateRoute（按所在区域选路线）和 XiChassisMode（隧道收枪头）每个 tick 都要位姿，
// 行为树里有十几个 XiNavigateRoute 实例，各自开 TransformListener 太浪费，这里共用一个（自带 spin 线程）。
#pragma once
#include <chrono>
#include <memory>
#include <mutex>
#include <optional>
#include <string>

#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>

#include "my_car/XiConfig.hpp"

namespace xi
{
class PoseProvider
{
public:
    static PoseProvider & instance()
    {
        static PoseProvider provider;
        return provider;
    }

    // 拿不到 TF 时返回空，并带回原因
    std::optional<Vec2> get(std::string * error = nullptr)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        try {
            const auto t = buffer_->lookupTransform("map", "base_link", tf2::TimePointZero);
            return Vec2{t.transform.translation.x, t.transform.translation.y};
        } catch (const tf2::TransformException & ex) {
            if (error) {*error = ex.what();}
            return std::nullopt;
        }
    }

private:
    PoseProvider()
    {
        node_ = rclcpp::Node::make_shared(
            "xi_pose_provider_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
        listener_ = std::make_shared<tf2_ros::TransformListener>(*buffer_, node_, true);
    }

    std::mutex mutex_;
    rclcpp::Node::SharedPtr node_;
    std::shared_ptr<tf2_ros::Buffer> buffer_;
    std::shared_ptr<tf2_ros::TransformListener> listener_;
};
}  // namespace xi
