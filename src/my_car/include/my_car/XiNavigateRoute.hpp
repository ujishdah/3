// XiNavigateRoute.hpp —— 按名字走一条路线：所有航点放进同一个 navigate_through_poses 目标
//
// 继承 SendGoalThroughSync（复用它的 action client、等结果、被 halt 时取消目标），区别：
//   - 航点从 map/3v3xi_zones.xml 里按名字取（<Route> 名或 "a;b;c"），XML 里不写坐标；
//     配置加载时已校验过航点不在高地/敌方补给禁区附近；
//   - <Route> 有多个 <Option from="区域..."> 时，按车当前所在区域选走法（位姿来自共用的 XiPose）；
//   - 任意多个中间点（SendGoalThroughSync 只有一个 via），中间点不停车，只有终点停；
//   - 超时（默认配置里的 nav_timeout_s）就取消目标并返回 FAILURE，不会无限等；
//   - Nav2 报 SUCCEEDED 后核对车是不是真在终点（arrive_tolerance 内）：Humble 里新目标抢占时
//     如果车正好停在旧目标上，控制器会直接报 "Reached the goal"，新目标 50ms 内就“成功”了、车根本没动
//     （仿真里实测到过）。这种情况重发目标，最多 2 次，还不在终点就判失败。
// 3v3xi 里所有移动都用它（单点也是），不用 SendGoalSync/CheckAtPosition：
//   Nav2 Humble 的 bt_navigator 在一个导航器（to_pose / through_poses）还在跑时会直接拒绝另一个的请求
//   （nav2_bt_navigator/navigator.hpp: "Requested navigation ... while another navigator is processing"），
//   而 SendGoalSync 被 halt 时不取消它发出的 /goal_pose 目标。分支一切换，两种目标混用就会互相拒绝。
//   统一用 through_poses 并在 halt 时取消，分支切换才干净。
#pragma once
#include <chrono>
#include <cmath>
#include <sstream>
#include <string>

#include "my_car/SendGoalThroughSync.hpp"
#include "my_car/XiConfig.hpp"
#include "my_car/XiPose.hpp"

namespace action
{
class XiNavigateRoute : public SendGoalThroughSync
{
public:
    XiNavigateRoute(const std::string & name, const BT::NodeConfiguration & config)
    : SendGoalThroughSync(name, config)
    {}

    static BT::PortsList providedPorts()
    {
        return {
            BT::InputPort<std::string>("route", "<Route> 名字，或用 ; 隔开的航点名"),
            BT::InputPort<std::string>("config", xi::kDefaultConfig, "区域/航点配置文件"),
            BT::InputPort<double>("timeout_s", -1.0, "导航超时秒数；<=0 用配置里的 nav_timeout_s"),
        };
    }

    BT::NodeStatus onStart() override
    {
        std::string route;
        if (!getInput("route", route) || route.empty()) {
            throw BT::RuntimeError("XiNavigateRoute[" + name() + "]: 缺少 route");
        }
        std::string cfg_path = xi::kDefaultConfig;
        getInput("config", cfg_path);
        cfg_ = xi::loadZoneConfig(cfg_path);
        double timeout = -1.0;
        getInput("timeout_s", timeout);
        timeout_s_ = timeout > 0.0 ? timeout : cfg_->param("nav_timeout_s");
        route_ = route;
        resolved_ = false;
        resends_ = 0;
        sent_ = false;
        goal_handle_.reset();
        result_future_ = {};
        start_ = std::chrono::steady_clock::now();
        return onRunning();
    }

    BT::NodeStatus onRunning() override
    {
        const double elapsed =
            std::chrono::duration<double>(std::chrono::steady_clock::now() - start_).count();
        if (!resolved_) {
            // 走法要按车所在区域选：位姿还没有（刚启动 TF 没到）就等一会儿，别直接用默认走法
            const auto pose = xi::PoseProvider::instance().get();
            if (!pose && elapsed < cfg_->param("pose_wait_s")) {
                return BT::NodeStatus::RUNNING;
            }
            resolve(pose ? &*pose : nullptr);
        }
        if (elapsed > timeout_s_) {
            RCLCPP_WARN(node_->get_logger(), "[路线] %s 超时 %.0fs（被堵/规划不出来），取消目标", route_.c_str(),
                timeout_s_);
            onHalted();
            return BT::NodeStatus::FAILURE;
        }
        const BT::NodeStatus status = SendGoalThroughSync::onRunning();
        if (status != BT::NodeStatus::SUCCESS) {return status;}
        // 核对真的到了终点（防抢占竞态的“假成功”）
        const auto pose = xi::PoseProvider::instance().get();
        if (!pose) {return status;}
        const double miss = std::hypot(pose->x - final_.x, pose->y - final_.y);
        if (miss <= cfg_->param("arrive_tolerance")) {return status;}
        if (resends_ < 2) {
            ++resends_;
            RCLCPP_WARN(node_->get_logger(),
                "[路线] %s：Nav2 报到达但车离终点还有 %.2fm（目标抢占竞态），重发第 %d 次", route_.c_str(), miss,
                resends_);
            sent_ = false;
            goal_handle_.reset();
            result_future_ = {};
            return BT::NodeStatus::RUNNING;
        }
        RCLCPP_WARN(node_->get_logger(), "[路线] %s：重发 2 次仍离终点 %.2fm，判失败", route_.c_str(), miss);
        return BT::NodeStatus::FAILURE;
    }

private:
    void resolve(const xi::Vec2 * pose)
    {
        std::string why;
        const auto points = cfg_->resolveRoute(route_, pose, &why);
        goal_ = NavigateThroughPoses::Goal();
        std::ostringstream desc;
        for (const auto & wp : points) {
            goal_.poses.push_back(makePose(wp.p.x, wp.p.y));
            desc << (desc.tellp() > 0 ? " -> " : "") << wp.name << "(" << wp.p.x << "," << wp.p.y << ")";
        }
        RCLCPP_INFO(node_->get_logger(), "[路线] %s（%s）：%s 共 %zu 点，超时 %.0fs", route_.c_str(), why.c_str(),
            desc.str().c_str(), points.size(), timeout_s_);
        final_ = points.back().p;
        resolved_ = true;
    }

    std::shared_ptr<const xi::ZoneConfig> cfg_;
    bool resolved_ = false;
    int resends_ = 0;
    xi::Vec2 final_;
    std::string route_;
    double timeout_s_ = 25.0;
    std::chrono::steady_clock::time_point start_{};
};
}  // namespace action
