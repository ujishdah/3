// XiHold.hpp —— 不阻塞的“等待/驻守”：每 tick 返回 RUNNING，到时间（或 until 条件成立）才 SUCCESS
//
// 用来代替 WhileNotSuccess（那个节点里是 while(true)+sleep，会卡死整棵树，套 Timeout 也救不回来）
// 和写死毫秒数的 Sleep（时长放在配置里）。被 halt 时什么都不用做。
//   seconds      最长等待秒数（黑板 {参数名}）；不给或 < 0 = 一直等，交给外层守门条件/超时结束
//   min_seconds  至少等这么久，until 才生效
//   until        黑板上的整数，非 0 时提前结束（例如 {cons_trip}：Buff 快到期了）
#pragma once
#include <behaviortree_cpp/action_node.h>

#include <chrono>
#include <string>

#include <rclcpp/rclcpp.hpp>

namespace action
{
class XiHold : public BT::StatefulActionNode
{
public:
    XiHold(const std::string & name, const BT::NodeConfiguration & config)
    : BT::StatefulActionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared(
            "xi_hold_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<double>("seconds", -1.0, "最长等待秒数，<0 一直等"),
            BT::InputPort<double>("min_seconds", 0.0, "至少等待秒数"),
            BT::InputPort<int>("until", "非 0 时提前结束（过了 min_seconds 才看）"),
            BT::InputPort<std::string>("label", "", "日志说明"),
        };
    }

    BT::NodeStatus onStart() override
    {
        seconds_ = -1.0;
        min_seconds_ = 0.0;
        getInput("seconds", seconds_);
        getInput("min_seconds", min_seconds_);
        std::string label;
        getInput("label", label);
        start_ = std::chrono::steady_clock::now();
        const std::string span =
            seconds_ < 0 ? std::string("直到分支切换") : std::to_string(static_cast<int>(seconds_)) + "s";
        RCLCPP_INFO(node_->get_logger(), "[驻守] %s %s（%s）", name().c_str(), label.c_str(), span.c_str());
        return BT::NodeStatus::RUNNING;
    }

    BT::NodeStatus onRunning() override
    {
        const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - start_).count();
        if (seconds_ >= 0.0 && elapsed >= seconds_) {
            return BT::NodeStatus::SUCCESS;
        }
        int until = 0;
        if (elapsed >= min_seconds_ && getInput("until", until) && until != 0) {
            RCLCPP_INFO(node_->get_logger(), "[驻守] %s 提前结束（条件成立，已等 %.1fs）", name().c_str(), elapsed);
            return BT::NodeStatus::SUCCESS;
        }
        return BT::NodeStatus::RUNNING;
    }

    void onHalted() override {}

private:
    rclcpp::Node::SharedPtr node_;
    double seconds_ = -1.0;
    double min_seconds_ = 0.0;
    std::chrono::steady_clock::time_point start_{};
};
}  // namespace action
