// SendGoalThroughSync.hpp
// 一次下发“经过中间点 -> 终点”的 NavigateThroughPoses 目标。
// 和 SendGoalSync 的区别：
//   SendGoalSync 每调用一次就发一条 /goal_pose，bt_navigator 会把它变成一个独立的
//   navigate_to_pose 目标。连续两个点就是“先到点 1，再取消点 1、重新规划去点 2”，
//   FollowPath 被取消时 controller_server 会执行 stopRobot()，所以中间点必然顿一下。
//   本节点把中间点和终点放进同一个 navigate_through_poses action：
//   planner_server 会把“起点->中间点->终点”拼成一条完整路径，controller 只执行一次
//   FollowPath，中间点没有 goal checker，不会停车，只有到达最后一个点才返回 SUCCESS。
// 端口：
//   x, y             终点（必填，map 坐标系）
//   via_x, via_y     可选第 1 个中间点；两个都给才会生效
//   via_x2, via_y2   可选第 2 个中间点；两个都给才会生效
//   via_x3, via_y3   可选第 3 个中间点；两个都给才会生效
//   via_x4, via_y4   可选第 4 个中间点；两个都给才会生效
//   中间点按顺序依次排列，最终目标为 (x, y)；planner 会拼成一条完整路径，中间点不停车
// 注意：本节点自己等待 action 结果，所以行为树里不要再用 CheckAtPosition 包这一段。
//   CheckAtPosition 在“车没动”时会往 /goal_pose 重发目标，那个目标会抢占本节点的
//   navigate_through_poses 目标，把连续路径打断。
// 示例：
//<SendGoalThroughSync x="10.0" y="5.0"
//                     via_x="3.0" via_y="2.0"
//                     via_x2="6.0" via_y2="7.0"
//                     via_x3="8.0" via_y3="3.0" />
#pragma once
#include <atomic>
#include <chrono>
#include <cmath>
#include <limits>
#include <memory>
#include <string>
#include <behaviortree_cpp/action_node.h>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <nav2_msgs/action/navigate_through_poses.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
namespace action
{
class SendGoalThroughSync : public BT::StatefulActionNode
{
public:
    using NavigateThroughPoses = nav2_msgs::action::NavigateThroughPoses;
    using GoalHandle = rclcpp_action::ClientGoalHandle<NavigateThroughPoses>;
    SendGoalThroughSync(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config)
    {
        // 复用 t01 持续 spin 的节点：分支被 halt 后，迟到的目标确认也必须能处理。
        node_ = config.blackboard->get<rclcpp::Node::SharedPtr>("node");
        client_ = rclcpp_action::create_client<NavigateThroughPoses>(
            node_, "navigate_through_poses");
    }
    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<double>("x", "final X in map frame"),
            BT::InputPort<double>("y", "final Y in map frame"),
            BT::InputPort<double>("via_x", std::numeric_limits<double>::quiet_NaN(),
                                  "optional via X in map frame (1st point)"),
            BT::InputPort<double>("via_y", std::numeric_limits<double>::quiet_NaN(),
                                  "optional via Y in map frame (1st point)"),
            BT::InputPort<double>("via_x2", std::numeric_limits<double>::quiet_NaN(),
                                  "optional via X in map frame (2nd point)"),
            BT::InputPort<double>("via_y2", std::numeric_limits<double>::quiet_NaN(),
                                  "optional via Y in map frame (2nd point)"),
            BT::InputPort<double>("via_x3", std::numeric_limits<double>::quiet_NaN(),
                                  "optional via X in map frame (3rd point)"),
            BT::InputPort<double>("via_y3", std::numeric_limits<double>::quiet_NaN(),
                                  "optional via Y in map frame (3rd point)"),
            BT::InputPort<double>("via_x4", std::numeric_limits<double>::quiet_NaN(),
                                  "optional via X in map frame (4th point)"),
            BT::InputPort<double>("via_y4", std::numeric_limits<double>::quiet_NaN(),
                                  "optional via Y in map frame (4th point)"),
        };
    }
    BT::NodeStatus onStart() override
    {
        double x = 0.0, y = 0.0;
        if (!getInput("x", x) || !getInput("y", y))
        {
            throw BT::RuntimeError("SendGoalThroughSync: missing required input [x,y]");
        }
        goal_ = NavigateThroughPoses::Goal();
        auto addVia = [this](const std::string& name_x, const std::string& name_y) {
            double vx = std::numeric_limits<double>::quiet_NaN();
            double vy = std::numeric_limits<double>::quiet_NaN();
            getInput(name_x, vx);
            getInput(name_y, vy);
            const bool ok_x = std::isfinite(vx);
            const bool ok_y = std::isfinite(vy);
            if (ok_x != ok_y)
            {
                throw BT::RuntimeError("SendGoalThroughSync: " + name_x + " and " + name_y + " must be given together");
            }
            if (ok_x)
            {
                goal_.poses.push_back(makePose(vx, vy));
            }
        };
        addVia("via_x", "via_y");
        addVia("via_x2", "via_y2");
        addVia("via_x3", "via_y3");
        addVia("via_x4", "via_y4");
        goal_.poses.push_back(makePose(x, y));
        sent_ = false;
        goal_handle_.reset();
        result_future_ = {};
        return onRunning();
    }
    BT::NodeStatus onRunning() override
    {
        if (!sent_)
        {
            if (!client_->action_server_is_ready())
            {
                RCLCPP_WARN_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
                    "waiting for navigate_through_poses action server (Nav2 bt_navigator)");
                return BT::NodeStatus::RUNNING;
            }
            try
            {
                cancel_requested_ = std::make_shared<std::atomic_bool>(false);
                const auto cancelled = cancel_requested_;
                const std::weak_ptr<rclcpp_action::Client<NavigateThroughPoses>> weak_client = client_;
                rclcpp_action::Client<NavigateThroughPoses>::SendGoalOptions options;
                options.goal_response_callback = [cancelled, weak_client](GoalHandle::SharedPtr handle) {
                    if (handle && cancelled->load()) {
                        if (const auto client = weak_client.lock()) {
                            cancelGoal(client, handle);
                        }
                    }
                };
                goal_handle_future_ = client_->async_send_goal(goal_, options);
            }
            catch (const std::exception& e)
            {
                RCLCPP_ERROR(node_->get_logger(),
                    "failed to send navigate_through_poses goal: %s", e.what());
                return BT::NodeStatus::FAILURE;
            }
            sent_ = true;
            RCLCPP_INFO(node_->get_logger(),
                "Sending ThroughPoses Goal (%zu poses), final (%.2f, %.2f)",
                goal_.poses.size(),
                goal_.poses.back().pose.position.x,
                goal_.poses.back().pose.position.y);
            return BT::NodeStatus::RUNNING;
        }
        if (!goal_handle_)
        {
            if (goal_handle_future_.wait_for(std::chrono::seconds(0)) !=
                std::future_status::ready)
            {
                return BT::NodeStatus::RUNNING;
            }

            goal_handle_ = goal_handle_future_.get();
            if (!goal_handle_)
            {
                RCLCPP_ERROR(node_->get_logger(),
                    "navigate_through_poses goal rejected by Nav2");
                return BT::NodeStatus::FAILURE;
            }

            result_future_ = client_->async_get_result(goal_handle_);
            return BT::NodeStatus::RUNNING;
        }
        if (result_future_.wait_for(std::chrono::seconds(0)) !=
            std::future_status::ready)
        {
            return BT::NodeStatus::RUNNING;
        }
        const auto result = result_future_.get();
        if (result.code == rclcpp_action::ResultCode::SUCCEEDED)
        {
            RCLCPP_INFO(node_->get_logger(),
                "ThroughPoses goal reached: (%.2f, %.2f)",
                goal_.poses.back().pose.position.x,
                goal_.poses.back().pose.position.y);
            return BT::NodeStatus::SUCCESS;
        }
        RCLCPP_ERROR(node_->get_logger(),
            "ThroughPoses goal failed, result code = %d",
            static_cast<int>(result.code));
        return BT::NodeStatus::FAILURE;
    }
    void onHalted() override
    {
        // 不等待取消完成；新分支可在同一次 tick 发送导航任务。
        // 确认尚未到达时，回调会按这一次请求的句柄补发取消，不会取消新目标。
        if (cancel_requested_) {
            cancel_requested_->store(true);
        }
        if (!goal_handle_ && goal_handle_future_.valid() &&
            goal_handle_future_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            goal_handle_ = goal_handle_future_.get();
        }
        if (goal_handle_) {
            cancelGoal(client_, goal_handle_);
        }
        sent_ = false;
        goal_handle_.reset();
        goal_handle_future_ = {};
        result_future_ = {};
    }
protected:
    static void cancelGoal(
        const rclcpp_action::Client<NavigateThroughPoses>::SharedPtr& client,
        const GoalHandle::SharedPtr& handle)
    {
        try {
            client->async_cancel_goal(handle);
        } catch (const rclcpp_action::exceptions::UnknownGoalHandleError&) {
            // 结果已处理，旧任务已经结束，无需再取消。
        }
    }
    // protected：3v3xi 的 XiNavigateRoute 继承本节点，复用 action client / 等结果 / halt 取消
    geometry_msgs::msg::PoseStamped makePose(double x, double y)
    {
        geometry_msgs::msg::PoseStamped pose;
        pose.header.frame_id = "map";
        pose.header.stamp = node_->now();
        pose.pose.position.x = x;
        pose.pose.position.y = y;
        pose.pose.orientation.w = 1.0;
        return pose;
    }
    rclcpp::Node::SharedPtr node_;
    rclcpp_action::Client<NavigateThroughPoses>::SharedPtr client_;
    NavigateThroughPoses::Goal goal_;
    bool sent_ = false;
    std::shared_ptr<std::atomic_bool> cancel_requested_;
    std::shared_future<GoalHandle::SharedPtr> goal_handle_future_;
    GoalHandle::SharedPtr goal_handle_;
    std::shared_future<GoalHandle::WrappedResult> result_future_;
};
} 
