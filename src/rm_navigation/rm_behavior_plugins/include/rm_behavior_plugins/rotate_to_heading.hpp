#ifndef RM_BEHAVIOR_PLUGINS__ROTATE_TO_HEADING_HPP_
#define RM_BEHAVIOR_PLUGINS__ROTATE_TO_HEADING_HPP_

#include <memory>

#include "nav2_behaviors/timed_behavior.hpp"
#include "nav2_msgs/action/spin.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "rclcpp/rclcpp.hpp"

namespace rm_behavior_plugins
{

/**
 * @brief 原地旋转到全局坐标系下的绝对朝向。
 *
 * 复用 nav2_msgs/action/Spin 接口，但 target_yaw 表示 global_frame（通常为 map）
 * 下的绝对偏航角，而不是相对当前朝向的增量。
 */
class RotateToHeading
  : public nav2_behaviors::TimedBehavior<nav2_msgs::action::Spin>
{
public:
  RotateToHeading() = default;
  ~RotateToHeading() override = default;

  nav2_behaviors::Status onRun(
    const std::shared_ptr<const nav2_msgs::action::Spin::Goal> command) override;

  void onConfigure() override;

  nav2_behaviors::Status onCycleUpdate() override;

protected:
  bool getRobotYaw(double & yaw);

  double target_yaw_{0.0};
  double kp_{5.0};
  double ki_{0.5};
  double kd_{0.05};
  double max_integral_{1.0};
  double integral_{0.0};
  double prev_error_{0.0};
  bool has_prev_error_{false};
  double min_rotational_vel_{0.4};
  double max_rotational_vel_{3.0};
  double yaw_tolerance_{0.05};
  rclcpp::Time start_time_;
  rclcpp::Time last_cycle_time_;
  rclcpp::Duration time_allowance_{rclcpp::Duration::from_seconds(10.0)};
};

}  // namespace rm_behavior_plugins

#endif  // RM_BEHAVIOR_PLUGINS__ROTATE_TO_HEADING_HPP_
