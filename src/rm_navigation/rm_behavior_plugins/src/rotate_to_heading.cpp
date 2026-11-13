#include "rm_behavior_plugins/rotate_to_heading.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>

#include "angles/angles.h"
#include "nav2_util/node_utils.hpp"
#include "nav2_util/robot_utils.hpp"
#include "tf2/utils.h"

namespace rm_behavior_plugins
{

void RotateToHeading::onConfigure()
{
  auto node = node_.lock();
  if (!node) {
    throw std::runtime_error("Failed to lock behavior_server node");
  }

  nav2_util::declare_parameter_if_not_declared(
    node, behavior_name_ + ".kp", rclcpp::ParameterValue(5.0));
  nav2_util::declare_parameter_if_not_declared(
    node, behavior_name_ + ".ki", rclcpp::ParameterValue(0.5));
  nav2_util::declare_parameter_if_not_declared(
    node, behavior_name_ + ".kd", rclcpp::ParameterValue(0.05));
  nav2_util::declare_parameter_if_not_declared(
    node, behavior_name_ + ".max_integral", rclcpp::ParameterValue(1.0));
  nav2_util::declare_parameter_if_not_declared(
    node, behavior_name_ + ".min_rotational_vel", rclcpp::ParameterValue(0.4));
  nav2_util::declare_parameter_if_not_declared(
    node, behavior_name_ + ".max_rotational_vel", rclcpp::ParameterValue(3.0));
  nav2_util::declare_parameter_if_not_declared(
    node, behavior_name_ + ".yaw_tolerance", rclcpp::ParameterValue(0.05));

  node->get_parameter(behavior_name_ + ".kp", kp_);
  node->get_parameter(behavior_name_ + ".ki", ki_);
  node->get_parameter(behavior_name_ + ".kd", kd_);
  node->get_parameter(behavior_name_ + ".max_integral", max_integral_);
  node->get_parameter(behavior_name_ + ".min_rotational_vel", min_rotational_vel_);
  node->get_parameter(behavior_name_ + ".max_rotational_vel", max_rotational_vel_);
  node->get_parameter(behavior_name_ + ".yaw_tolerance", yaw_tolerance_);

  RCLCPP_INFO(
    logger_,
    "Configured %s: kp=%.2f, ki=%.2f, kd=%.2f, max_integral=%.2f, "
    "min_vel=%.2f, max_vel=%.2f, tolerance=%.3f rad",
    behavior_name_.c_str(), kp_, ki_, kd_, max_integral_,
    min_rotational_vel_, max_rotational_vel_, yaw_tolerance_);
}

bool RotateToHeading::getRobotYaw(double & yaw)
{
  geometry_msgs::msg::PoseStamped current_pose;
  if (!nav2_util::getCurrentPose(
      current_pose, *tf_, global_frame_, robot_base_frame_, transform_tolerance_))
  {
    RCLCPP_WARN_THROTTLE(
      logger_, *clock_, 1000,
      "Failed to get robot pose in frame '%s'", global_frame_.c_str());
    return false;
  }

  yaw = tf2::getYaw(current_pose.pose.orientation);
  return true;
}

nav2_behaviors::Status RotateToHeading::onRun(
  const std::shared_ptr<const nav2_msgs::action::Spin::Goal> command)
{
  target_yaw_ = angles::normalize_angle(command->target_yaw);
  time_allowance_ = rclcpp::Duration(command->time_allowance);
  start_time_ = clock_->now();
  last_cycle_time_ = start_time_;
  integral_ = 0.0;
  prev_error_ = 0.0;
  has_prev_error_ = false;

  RCLCPP_INFO(
    logger_, "Rotating to absolute yaw %.3f rad in frame '%s'",
    target_yaw_, global_frame_.c_str());

  return nav2_behaviors::Status::SUCCEEDED;
}

nav2_behaviors::Status RotateToHeading::onCycleUpdate()
{
  if (time_allowance_.seconds() > 0.0 && (clock_->now() - start_time_) > time_allowance_) {
    RCLCPP_WARN(logger_, "Timed out rotating to yaw %.3f rad", target_yaw_);
    stopRobot();
    return nav2_behaviors::Status::FAILED;
  }

  double current_yaw = 0.0;
  if (!getRobotYaw(current_yaw)) {
    // 位姿暂时不可用，等下一周期重试，同时丢弃微分历史避免 dt 累积出尖峰
    has_prev_error_ = false;
    last_cycle_time_ = clock_->now();
    return nav2_behaviors::Status::RUNNING;
  }

  const double error = angles::normalize_angle(target_yaw_ - current_yaw);
  if (std::fabs(error) < yaw_tolerance_) {
    stopRobot();
    RCLCPP_INFO(logger_, "Reached yaw %.3f rad (error %.4f)", target_yaw_, error);
    return nav2_behaviors::Status::SUCCEEDED;
  }

  const rclcpp::Time now = clock_->now();
  const double dt = std::max((now - last_cycle_time_).seconds(), 1e-3);
  last_cycle_time_ = now;

  // 积分项（带抗饱和限幅）
  integral_ = std::clamp(integral_ + error * dt, -max_integral_, max_integral_);

  // 微分项（对误差求导）
  double derivative = 0.0;
  if (has_prev_error_) {
    derivative = (error - prev_error_) / dt;
  }
  prev_error_ = error;
  has_prev_error_ = true;

  double angular_vel = kp_ * error + ki_ * integral_ + kd_ * derivative;
  angular_vel = std::clamp(angular_vel, -max_rotational_vel_, max_rotational_vel_);
  if (std::fabs(angular_vel) < min_rotational_vel_) {
    angular_vel = std::copysign(min_rotational_vel_, error);
  }

  geometry_msgs::msg::Twist cmd_vel;
  cmd_vel.angular.z = angular_vel;
  vel_pub_->publish(cmd_vel);

  return nav2_behaviors::Status::RUNNING;
}

}  // namespace rm_behavior_plugins

#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(rm_behavior_plugins::RotateToHeading, nav2_core::Behavior)
