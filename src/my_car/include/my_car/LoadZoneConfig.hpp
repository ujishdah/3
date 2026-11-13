// LoadZoneConfig.hpp —— 加载并校验 3v3xi 区域/航点/阈值配置，写到黑板
//
// 第一次 tick 解析 map/3v3xi_zones.xml（XiConfig.hpp 里会校验：航点不在禁区附近、路线航点都存在、
// 相邻航点间距够、必要参数齐全），之后每 tick 直接 SUCCESS。
// 写到黑板的东西（行为树 XML 里用 {名字} 引用，坐标/阈值不用写在 XML 里）：
//   每个 <Param>        -> {参数名}            double，例如 {hold_north_s}
//   每个 <Waypoint>     -> {wp_名字_x} {wp_名字_y}  double（给 SendGoalThroughSync 之类直接用坐标的节点）
//   {chassis_mode} = 3  底盘模式请求的初值
// 配置有错就一直返回 FAILURE（行为树不往下走，车不动），并打印原因。
#pragma once
#include <behaviortree_cpp/action_node.h>
#include <chrono>
#include <string>
#include <rclcpp/rclcpp.hpp>
#include "my_car/XiConfig.hpp"
namespace action
{
class LoadZoneConfig : public BT::SyncActionNode
{
public:
    LoadZoneConfig(const std::string & name, const BT::NodeConfiguration & config)
    : BT::SyncActionNode(name, config)
    {
        node_ = rclcpp::Node::make_shared(
            "load_zone_config_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    }

    static BT::PortsList providedPorts()
    {
        return {BT::InputPort<std::string>("config", xi::kDefaultConfig, "区域/航点/阈值配置文件（包内相对路径或绝对路径）")};
    }

    BT::NodeStatus tick() override
    {
        if (loaded_) {return BT::NodeStatus::SUCCESS;}
        std::string path = xi::kDefaultConfig;
        getInput("config", path);
        std::shared_ptr<const xi::ZoneConfig> cfg;
        try {
            cfg = xi::loadZoneConfig(path);
        } catch (const std::exception & e) {
            RCLCPP_ERROR_THROTTLE(node_->get_logger(), *node_->get_clock(), 2000,
                "3v3xi 配置加载失败，行为树不执行：%s", e.what());
            return BT::NodeStatus::FAILURE;
        }
        auto bb = config().blackboard;
        for (const auto & [name, value] : cfg->params) {
            bb->set<double>(name, value);
        }
        for (const auto & [name, wp] : cfg->waypoints) {
            bb->set<double>("wp_" + name + "_x", wp.p.x);
            bb->set<double>("wp_" + name + "_y", wp.p.y);
        }
        bb->set<int>("chassis_mode", 3);
        bb->set<int>("branch_failed", 0);
        RCLCPP_INFO(node_->get_logger(),
            "已加载 3v3xi 配置 %s（side=%s：%zu 个区域、%zu 个航点、%zu 条路线、%zu 个参数，禁区校验通过）",
            cfg->path.c_str(), cfg->side.c_str(), cfg->areas.size(), cfg->waypoints.size(), cfg->routes.size(),
            cfg->params.size());
        loaded_ = true;
        return BT::NodeStatus::SUCCESS;
    }
private:
    rclcpp::Node::SharedPtr node_;
    bool loaded_ = false;
};
}  // namespace action