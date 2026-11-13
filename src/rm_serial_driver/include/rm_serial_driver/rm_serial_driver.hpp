// #ifndef RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
// #define RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_

// #include <tf2_ros/transform_broadcaster.h>

// #include <geometry_msgs/msg/transform_stamped.hpp>
// #include <geometry_msgs/msg/twist.hpp>
// #include <geometry_msgs/msg/point_stamped.hpp>
// #include <nav_msgs/msg/odometry.hpp>
// #include <rclcpp/publisher.hpp>
// #include <rclcpp/rclcpp.hpp>
// #include <rclcpp/subscription.hpp>
// #include <sensor_msgs/msg/imu.hpp>

// #include <rm_decision_interfaces/msg/robot_status.hpp>
// #include <rm_decision_interfaces/msg/mode.hpp>
// #include "rm_decision_interfaces/msg/flag.hpp"
// #include "rm_decision_interfaces/msg/yaw.hpp"
// #include "rm_decision_interfaces/msg/attitude.hpp" 
// #include <serial_driver/serial_driver.hpp>
// #include <std_msgs/msg/float64.hpp>
// #include <std_srvs/srv/trigger.hpp>
// #include <visualization_msgs/msg/marker.hpp>
// // C++ system
// #include <future>
// #include <memory>
// #include <string>
// #include <thread>
// #include <vector>

// namespace rm_serial_driver
// {
// class RMSerialDriver : public rclcpp::Node
// {
// public:
//   explicit RMSerialDriver(const rclcpp::NodeOptions & options);

//   ~RMSerialDriver() override;
// private:
//   void getParams();

//   double quaternionToRadians(const geometry_msgs::msg::Quaternion &quaternion);

//   void sendData(const geometry_msgs::msg::Twist::SharedPtr msg);

//   void modeCallback(const rm_decision_interfaces::msg::Mode::SharedPtr msg);

//   void yaw_Callback(const rm_decision_interfaces::msg::Yaw::SharedPtr msg);

//   void attitudeCallback(const rm_decision_interfaces::msg::Attitude::SharedPtr msg);

//   void reopenPort();

//   void receiveData();

//   // Serial port
//   std::unique_ptr<IoContext> owned_ctx_;
//   std::string device_name_;
//   std::unique_ptr<drivers::serial_driver::SerialPortConfig> device_config_;
//   std::unique_ptr<drivers::serial_driver::SerialDriver> serial_driver_;

//   //pub_

//   rclcpp::Publisher<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_pub_;

//   // sub_
//   rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr twist_sub_;
//   rclcpp::Subscription<rm_decision_interfaces::msg::Mode>::SharedPtr mode_sub_;
//   rclcpp::Subscription<geometry_msgs::msg::PointStamped>::SharedPtr carrot_sub_;
//   rclcpp::Subscription<rm_decision_interfaces::msg::Flag>::SharedPtr flag_sub_;
//   rclcpp::Subscription<rm_decision_interfaces::msg::Yaw>::SharedPtr yaw_sub_;
//   rclcpp::Subscription<rm_decision_interfaces::msg::Attitude>::SharedPtr attitude_sub_; // 姿态订阅者
 
//   // 姿态管理
//   uint8_t current_attitude_; // 当前姿态
//   std::string current_attitude_name_; // 当前姿态名称
//   double attitude_timestamp_; // 姿态时间戳

//   // 日志输出控制
//   int attitude_log_counter_; // 姿态日志计数器
//   static constexpr int ATTITUDE_LOG_INTERVAL = 10; // 每50次调用输出一次日志

//   void flagCallback(const rm_decision_interfaces::msg::Flag::SharedPtr msg);
//   rm_decision_interfaces::msg::Flag stop_flag_;
  
//   rm_decision_interfaces::msg::Mode current_mode_;
//   rm_decision_interfaces::msg::Yaw aim_yaw_;
//   std::thread receive_thread_;
//   float aim_angle_;
//   std::mutex mode_mutex_;//互斥锁
// };
// }  // namespace rm_serial_driver

// #endif  // RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_


#ifndef RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
#define RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_

#include <tf2_ros/transform_broadcaster.h>

#include <geometry_msgs/msg/transform_stamped.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <geometry_msgs/msg/point_stamped.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <rclcpp/publisher.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/subscription.hpp>
#include <sensor_msgs/msg/imu.hpp>

#include <rm_decision_interfaces/msg/robot_status.hpp>
#include <rm_decision_interfaces/msg/mode.hpp>
#include "rm_decision_interfaces/msg/flag.hpp"
#include "rm_decision_interfaces/msg/yaw.hpp"
#include "rm_decision_interfaces/msg/attitude.hpp" 
#include "rm_decision_interfaces/msg/fire_flag.hpp"
#include "rm_decision_interfaces/msg/energy_mechanism.hpp"
#include <serial_driver/serial_driver.hpp>
#include <std_msgs/msg/float64.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <visualization_msgs/msg/marker.hpp>
// C++ system
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace rm_serial_driver
{
class RMSerialDriver : public rclcpp::Node
{
public:
  explicit RMSerialDriver(const rclcpp::NodeOptions & options);

  ~RMSerialDriver() override;
private:
  void getParams();

  double quaternionToRadians(const geometry_msgs::msg::Quaternion &quaternion);

  void sendData(const geometry_msgs::msg::Twist::SharedPtr msg);

  void modeCallback(const rm_decision_interfaces::msg::Mode::SharedPtr msg);

  void yaw_Callback(const rm_decision_interfaces::msg::Yaw::SharedPtr msg);

  void attitudeCallback(const rm_decision_interfaces::msg::Attitude::SharedPtr msg);

  void fireFlagCallback(const rm_decision_interfaces::msg::FireFlag::SharedPtr msg);

  void energyMechanismCallback(const rm_decision_interfaces::msg::EnergyMechanism::SharedPtr msg);

  void reopenPort();

  void receiveData();

  // Serial port
  std::unique_ptr<IoContext> owned_ctx_;
  std::string device_name_;
  std::unique_ptr<drivers::serial_driver::SerialPortConfig> device_config_;
  std::unique_ptr<drivers::serial_driver::SerialDriver> serial_driver_;

  //pub_

  rclcpp::Publisher<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_pub_;

  // sub_
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr twist_sub_;
  rclcpp::Subscription<rm_decision_interfaces::msg::Mode>::SharedPtr mode_sub_;
  rclcpp::Subscription<geometry_msgs::msg::PointStamped>::SharedPtr carrot_sub_;
  rclcpp::Subscription<rm_decision_interfaces::msg::Flag>::SharedPtr flag_sub_;
  rclcpp::Subscription<rm_decision_interfaces::msg::Yaw>::SharedPtr yaw_sub_;
  rclcpp::Subscription<rm_decision_interfaces::msg::Attitude>::SharedPtr attitude_sub_; // 姿态订阅者
  rclcpp::Subscription<rm_decision_interfaces::msg::FireFlag>::SharedPtr fire_flag_sub_;
  rclcpp::Subscription<rm_decision_interfaces::msg::EnergyMechanism>::SharedPtr energy_mechanism_sub_;
  // 姿态管理
  uint8_t current_attitude_; // 当前姿态
  std::string current_attitude_name_; // 当前姿态名称
  double attitude_timestamp_; // 姿态时间戳

  // 日志输出控制
  int attitude_log_counter_; // 姿态日志计数器
  static constexpr int ATTITUDE_LOG_INTERVAL = 50; // 每50次调用输出一次日志

  void flagCallback(const rm_decision_interfaces::msg::Flag::SharedPtr msg);
  rm_decision_interfaces::msg::Flag stop_flag_;
  
  rm_decision_interfaces::msg::Mode current_mode_;
  rm_decision_interfaces::msg::Yaw aim_yaw_;
  uint8_t current_fire_flag_ = 0;
  uint8_t current_energy_mechanism_ = 0;
  std::thread receive_thread_;
  float aim_angle_;
  std::mutex mode_mutex_;//互斥锁
};
}  // namespace rm_serial_driver

#endif  // RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_