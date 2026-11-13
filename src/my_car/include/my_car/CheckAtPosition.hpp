#pragma once
#include <rclcpp/rclcpp.hpp>
#include <behaviortree_cpp/condition_node.h>
#include <nav_msgs/msg/odometry.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <cmath>
#include <memory>
#include <string>
namespace condition
{
class CheckAtPosition : public BT::ConditionNode
{
    public:
    CheckAtPosition(const std::string& name, const BT::NodeConfiguration& config)
    : BT::ConditionNode(name,config)
    {
        std::string unique_name = "check_at_position_node" +
                                    std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);
        odometry_sub_ = node_->create_subscription<nav_msgs::msg::Odometry>("/Odometry",10,
        std::bind(&CheckAtPosition::odom_callback, this, std::placeholders::_1));
        // 目标点重发用，见下面 retryGoalIfNeeded 的说明
        goal_publisher_ = node_->create_publisher<geometry_msgs::msg::PoseStamped>("/goal_pose",10);
    }

    static BT::PortsList providedPorts()
    {
        return {BT::InputPort<float>("x"), BT::InputPort<float>("y"), BT::InputPort<float>("A")};
    }

    BT::NodeStatus tick() override
    {
        float x, y, A;
        if (!getInput("x",x) || !getInput("y",y) || !getInput("A",A))
        {
            throw BT::RuntimeError("missing required input [x] , [y] or [A]");
        }

        RCLCPP_INFO(node_->get_logger(),"Check current position against target: (%.2f, %.2f), distance: %.2f",x ,y ,A);
        rclcpp::spin_some(node_);
        // 检查是否已更新位置
        if (!position_updated_)
        {
            RCLCPP_WARN(node_->get_logger(), "No odometry data received yet, returning RUNNING");
            return BT::NodeStatus::RUNNING;
        }
        // constexpr double epsilon = A;
        if(std::abs(current_position_.x - x) <= A && std::abs(current_position_.y - y) <= A)
        {
            RCLCPP_INFO(node_->get_logger(),"At position, returning SUCCESS");
            return BT::NodeStatus::SUCCESS;
        }
        else
        {
            RCLCPP_INFO(node_->get_logger(),"Not At position, returning RUNNING");
            retryGoalIfNeeded(x, y);
            return BT::NodeStatus::RUNNING;
        }
    }
    private:
    // 目标点"送达重试"：
    // SendGoalSync 只发一次 /goal_pose，但 t01 这种刚起来的进程偶发会在 DDS 发现/
    // 投递上丢这一条（实测同样的启动时序连跑 4 次，有 1~2 次 bt_navigator 一条都没
    // 收到：日志里 Sending Goal 有、Nav2 里没有 Begin navigating、车原地不动，
    // 而且行为树不会重发，就永远卡在 CheckAtPosition 等一个没人执行的终点）。
    // 所以在"刚下发目标后的 10s 内 + 车一直没动"的前提下，把同一个目标点重发几次；
    // 车一旦动起来就停手，正常导航不受打扰。
    void retryGoalIfNeeded(float x, float y)
    {
        const auto now = node_->now();

        if (std::abs(x - last_x_) > 1e-3 || std::abs(y - last_y_) > 1e-3)
        {
            // 换目标点了：重新开一个重试窗口
            last_x_ = x;
            last_y_ = y;
            window_start_ = now;
            have_last_pub_ = false;
            repub_count_ = 0;
        }

        if (!have_last_pub_)
        {
            // SendGoalSync 刚发过，先给导航/规划留点时间
            pos_at_last_pub_ = current_position_;
            last_pub_time_ = now;
            have_last_pub_ = true;
            return;
        }

        if (repub_count_ >= 5) { return; }                                   // 别无限刷
        if ((now - window_start_).seconds() > 10.0) { return; }              // 只在刚下发的窗口内重试
        if ((now - last_pub_time_).seconds() < 1.5) { return; }

        const double moved = std::hypot(current_position_.x - pos_at_last_pub_.x,
                                       current_position_.y - pos_at_last_pub_.y);
        if (moved > 0.05)
        {
            // 车动了 = 目标点确实被执行了，不再重发
            pos_at_last_pub_ = current_position_;
            last_pub_time_ = now;
            return;
        }

        geometry_msgs::msg::PoseStamped goal;
        goal.header.frame_id = "map";
        goal.header.stamp = now;
        goal.pose.position.x = x;
        goal.pose.position.y = y;
        goal.pose.orientation.w = 1.0;
        goal_publisher_->publish(goal);
        ++repub_count_;
        pos_at_last_pub_ = current_position_;
        last_pub_time_ = now;
        RCLCPP_WARN(node_->get_logger(),
            "车一直没动，重发目标点 (%.2f, %.2f) [第 %d 次]", x, y, repub_count_);
    }

    void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
    {
        current_position_.x = msg->pose.pose.position.x;
        current_position_.y = msg->pose.pose.position.y;
        RCLCPP_INFO(node_->get_logger(), "Received new position: x = %f, y = %f",
        current_position_.x, current_position_.y);
        position_updated_ = true;
    }

    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odometry_sub_;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr goal_publisher_;
    rclcpp::Node::SharedPtr node_;
    struct Position
    {
        double x = 0.0;
        double y = 0.0;
    }

    current_position_;
    Position pos_at_last_pub_;
    bool position_updated_ = false;
    // 目标点重试状态
    double last_x_ = 0.0;
    double last_y_ = 0.0;
    rclcpp::Time window_start_{0, 0, RCL_ROS_TIME};
    rclcpp::Time last_pub_time_{0, 0, RCL_ROS_TIME};
    bool have_last_pub_ = false;
    int repub_count_ = 0;
};
}