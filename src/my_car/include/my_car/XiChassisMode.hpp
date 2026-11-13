// XiChassisMode.hpp —— 3v3xi 唯一的 /mode 发布者：分支请求的底盘模式 + 隧道强制收枪头
//
// 为什么不用 CheckSemanticAreaMode + SetChassisMode：
//   CheckSemanticAreaMode 每个 tick 都往 /mode 发 3 或 0，SetChassisMode 发的 4（小陀螺）
//   下一个 tick 就被它盖掉（3V3.xml 里 mode 4 实际只闪一下）；而且它加载的 map/3v3dong.xml
//   收枪头区是 x 2.5~4.5，按 map1 实测隧道是 x 2.8~4.8，东口最后 0.3m 会提前抬枪。
// 这里改成：各分支用 Script 写 {chassis_mode}（3 巡航 / 4 小陀螺），本节点每 tick 统一发布一次；
//   车心在配置的 tunnel_retract 区域里时强制 0（收枪头），出隧道才恢复。拿不到位姿时也发 0（宁可不开火也别撞头）。
// /mode 含义见 rm_serial_driver：0 收枪头/隧道，1 底盘跟随，3 巡航，4 大 yaw 不动底盘小陀螺。
#pragma once
#include <behaviortree_cpp/action_node.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <optional>
#include <string>

#include <rclcpp/rclcpp.hpp>

#include "my_car/XiConfig.hpp"
#include "my_car/XiPose.hpp"
#include "rm_decision_interfaces/msg/mode.hpp"

namespace action
{
class XiChassisMode : public BT::SyncActionNode
{
public:
    XiChassisMode(const std::string & name, const BT::NodeConfiguration & config)
    : BT::SyncActionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared(
            "xi_chassis_mode_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        publisher_ = node_->create_publisher<rm_decision_interfaces::msg::Mode>("/mode", 10);
        xi::PoseProvider::instance();  // 建树时就开始收 TF，第一条路线选走法时位姿已就绪
    }

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<std::string>("config", xi::kDefaultConfig, "区域配置文件"),
            BT::InputPort<int>("mode", 3, "分支请求的模式（黑板 {chassis_mode}）"),
            BT::InputPort<std::string>("retract_area", "tunnel_retract", "收枪头区域名"),
            BT::OutputPort<std::uint8_t>("home_flag", "1 = 在收枪头区"),
        };
    }

    BT::NodeStatus tick() override
    {
        rclcpp::spin_some(node_);
        std::string cfg_path = xi::kDefaultConfig;
        getInput("config", cfg_path);
        const auto cfg = xi::loadZoneConfig(cfg_path);
        std::string area_name = "tunnel_retract";
        getInput("retract_area", area_name);
        const auto * area = cfg->area(area_name);
        if (area == nullptr) {
            throw BT::RuntimeError("XiChassisMode: 配置里没有区域 " + area_name);
        }

        int requested = 3;
        if (!getInput("mode", requested)) {requested = 3;}  // {chassis_mode} 还没人写过
        requested = std::clamp(requested, 0, 4);

        std::string why;
        int out = requested;
        std::string tf_error;
        const auto pose = xi::PoseProvider::instance().get(&tf_error);
        if (!pose) {
            RCLCPP_WARN_THROTTLE(node_->get_logger(), *node_->get_clock(), 2000, "TF 查询失败：%s", tf_error.c_str());
        }
        if (!pose) {
            out = 0;
            why = "拿不到 map->base_link，保守收枪头";
        } else if (area->contains(pose->x, pose->y)) {
            out = 0;
            why = "在隧道收枪头区";
        } else {
            why = requested == 4 ? "小陀螺" : (requested == 3 ? "巡航" : "分支请求");
        }

        rm_decision_interfaces::msg::Mode msg;
        msg.mode = static_cast<uint8_t>(out);
        publisher_->publish(msg);
        setOutput<std::uint8_t>("home_flag", (pose && out == 0) ? 1 : 0);
        if (out != last_out_) {
            RCLCPP_INFO(node_->get_logger(), "[底盘模式] %d -> %d（%s）", last_out_, out, why.c_str());
            last_out_ = out;
        }
        return BT::NodeStatus::SUCCESS;
    }

private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<rm_decision_interfaces::msg::Mode>::SharedPtr publisher_;
    int last_out_ = -1;
};
}  // namespace action
