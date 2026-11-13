//SendGoalSync.hpp
//没有result，发点成功即返回
//2026-10-15 修：原来是 SyncActionNode，一 tick 就直接 publish 一次。行为树的
//  第一 tick 往往发生在 t01 进程刚起来 1s 左右，这时 DDS 才刚完成发现，
//  这条 /goal_pose 会直接丢在发送端（订阅者一条都收不到），而且行为树不会重发，
//  于是后面的 CheckAtPosition 永远在等一个从没被执行过的终点 —— 现象就是
//  "日志里 Sending Goal 只出现一次、Nav2 那边没有 Begin navigating、车原地不动"。
//  实测同样时序连跑两次，一次送达一次全丢（跟 Nav2 起没起来、插件编没编都无关）。
//  所以改成 StatefulActionNode：先看 publisher_ 到底匹配到几个订阅者，
//  匹配上了再发（发完即 SUCCESS），没匹配上就返回 RUNNING 下一 tick 再看。
//  这样既不会白发，又保留了"发出去就算成功"的原语义（不阻塞、不等结果）。
#pragma once
#include <chrono>
#include <string>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <rclcpp/rclcpp.hpp>
#include "behaviortree_cpp/action_node.h"
namespace action
{
class SendGoalSync : public BT::StatefulActionNode
{
public:
    SendGoalSync(const std::string& name, const BT::NodeConfiguration &config)
        : BT::StatefulActionNode(name,config)
    {
        std::string unique_name = "send_goalsync_node_" +
                                std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        node_ = rclcpp::Node::make_shared(unique_name);
        publisher_ = node_ -> create_publisher<geometry_msgs::msg::PoseStamped>("/goal_pose",10);
    }

    static BT::PortsList providedPorts()
    {
        return {BT::InputPort<float>("x"), BT::InputPort<float>("y")};
    }

    // 进入本节点时把端口里的坐标存下来，onRunning 里只负责发
    BT::NodeStatus onStart() override
    {
        float x,y;
        if (!getInput<float>("x",x) || !getInput<float>("y",y))
        {
            throw BT::RuntimeError("missing required input [x,y]");
        }

        goal_ = geometry_msgs::msg::PoseStamped();
        goal_.header.frame_id = "map";
        goal_.pose.position.x = x;
        goal_.pose.position.y = y;
        goal_.pose.orientation.w = 1.0;

        return onRunning();
    }
    BT::NodeStatus onRunning() override
    {
        // 还没发现订阅者（Nav2 的 bt_navigator）就先别发，发了也是石沉大海
        if (publisher_->get_subscription_count() == 0)
        {
            RCLCPP_WARN_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000,
                "waiting for /goal_pose subscriber (DDS discovery), hold goal (%.2f, %.2f)",
                goal_.pose.position.x, goal_.pose.position.y);
            return BT::NodeStatus::RUNNING;
        }

        goal_.header.stamp = node_->now();
        publisher_->publish(goal_);
        RCLCPP_INFO(node_->get_logger(),"Sending Goal: (%.2f, %.2f)",
            goal_.pose.position.x, goal_.pose.position.y);
        return BT::NodeStatus::SUCCESS;
    }
    void onHalted() override {}
private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher_;
    geometry_msgs::msg::PoseStamped goal_;
};
}