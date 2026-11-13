#include "rm_serial_driver/rm_serial_driver.hpp"
#include <tf2/LinearMath/Quaternion.h>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <rclcpp/logging.hpp>
#include <rclcpp/qos.hpp>
#include <rclcpp/utilities.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <serial_driver/serial_driver.hpp>
#include <string>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <vector>
#include "rm_serial_driver/crc.hpp"
#include "rm_serial_driver/packet.hpp"
namespace rm_serial_driver
{
RMSerialDriver::RMSerialDriver(const rclcpp::NodeOptions & options)
: Node("rm_serial_driver", options),
  owned_ctx_{new IoContext(2)},
  serial_driver_{new drivers::serial_driver::SerialDriver(*owned_ctx_)},
  current_attitude_(3), // 初始化为移动姿态 (MOVE = 0)
  current_attitude_name_("MOVE"),
  attitude_timestamp_(0.0)
{
  RCLCPP_INFO(get_logger(), "Start RMSerialDriver!");

  getParams();

  //裁判数据发布方
  robot_status_pub_ =
    this->create_publisher<rm_decision_interfaces::msg::RobotStatus>("/sentry/robot_status", 10);

  try {
    serial_driver_->init_port(device_name_, *device_config_);
    if (!serial_driver_->port()->is_open()) {
      serial_driver_->port()->open();
      receive_thread_ = std::thread(&RMSerialDriver::receiveData, this);
      // LOG.
      RCLCPP_INFO(get_logger(), "serial open OK!");
    }
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(
      get_logger(), "Error creating serial port: %s - %s", device_name_.c_str(), ex.what());
    throw ex;
  }
  //创建订阅方
  //并发送速度消息到下位机
  twist_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
    "/cmd_vel", rclcpp::SensorDataQoS(),
    std::bind(&RMSerialDriver::sendData, this, std::placeholders::_1));
  //订阅姿态消息
  attitude_sub_ = this->create_subscription<rm_decision_interfaces::msg::Attitude>(
    "/attitude", rclcpp::SensorDataQoS(),
    std::bind(&RMSerialDriver::attitudeCallback, this, std::placeholders::_1)); 
  mode_sub_ = this->create_subscription<rm_decision_interfaces::msg::Mode>(
    "/mode", rclcpp::SensorDataQoS(),
    std::bind(&RMSerialDriver::modeCallback, this, std::placeholders::_1));
  flag_sub_ = this->create_subscription<rm_decision_interfaces::msg::Flag>("/cmd_flag", 1,
    std::bind(&RMSerialDriver::flagCallback, this, std::placeholders::_1));
  yaw_sub_ = this->create_subscription<rm_decision_interfaces::msg::Yaw>(
    "/radar_yaw", rclcpp::SensorDataQoS(),
    std::bind(&RMSerialDriver::yaw_Callback, this, std::placeholders::_1));
  fire_flag_sub_ = this->create_subscription<rm_decision_interfaces::msg::FireFlag>(
    "/fire_flag", rclcpp::SensorDataQoS(),
    std::bind(&RMSerialDriver::fireFlagCallback, this, std::placeholders::_1));  
  energy_mechanism_sub_ = this->create_subscription<rm_decision_interfaces::msg::EnergyMechanism>(
    "/sentry/energy_mechanism_cmd", rclcpp::SensorDataQoS(),
    std::bind(&RMSerialDriver::energyMechanismCallback, this, std::placeholders::_1));  
}

RMSerialDriver::~RMSerialDriver()
{
  if (receive_thread_.joinable()) {
    receive_thread_.join();
  }

  if (serial_driver_->port()->is_open()) {
    serial_driver_->port()->close();
  }

  if (owned_ctx_) {
    owned_ctx_->waitForExit();
  }
}

double RMSerialDriver::quaternionToRadians(const geometry_msgs::msg::Quaternion & quaternion)
{
  // 计算角度的弧度表示
  double roll, pitch, yaw;
  tf2::Quaternion tf_quaternion(quaternion.x, quaternion.y, quaternion.z, quaternion.w);
  tf2::Matrix3x3(tf_quaternion).getRPY(roll, pitch, yaw);

  return yaw;  // 这里返回yaw角度，你可以根据需要选择其他角度
}

void RMSerialDriver::receiveData()
{
  std::vector<uint8_t> header(1);  //unsigned int (16)
  std::vector<uint8_t> data;
  data.reserve(sizeof(ReceivePacket));

  while (rclcpp::ok()) {
    try {
      serial_driver_->port()->receive(header);

      if (header[0] == 0xB6) {
        data.resize(sizeof(ReceivePacket) - 1);
        serial_driver_->port()->receive(data);

        data.insert(data.begin(), header[0]);
        ReceivePacket packet = fromVector(data);

        bool crc_ok =
          crc16::Verify_CRC16_Check_Sum(reinterpret_cast<const uint8_t *>(&packet), sizeof(packet));
        if (crc_ok) {
          // RCLCPP_INFO(get_logger(), "CRC OK!");

          rm_decision_interfaces::msg::RobotStatus robot_status_msg;
          robot_status_msg.current_hp = packet.current_hp;
          robot_status_msg.game_process = packet.time;
          robot_status_msg.bullets_fired = packet.bullets_fired;
          robot_status_msg.remaining_energy = packet.remaining_energy;
          robot_status_msg.base_hp = packet.base_HP;
          robot_status_msg.remain_time = packet.remain_time;
         // robot_status_msg.enemy_outpost_hp = packet.enemy_outpost_HP;
          robot_status_msg.energy_rune = packet.energy_rune;
          robot_status_msg.aim_x = packet.aim_x;
          robot_status_msg.aim_y = packet.aim_y;
          robot_status_msg.distance_3d = packet.distance_3d;
          robot_status_msg.mode = packet.mode;
          if (get_parameter("publish_referee").as_bool()) {
            robot_status_pub_->publish(robot_status_msg);
          }
          
          //7v7
          // RCLCPP_INFO(get_logger(),"1:%d,2:%d,3:%d,4:%d,5:%d,6:%d,7:%d,8:%d",robot_status_msg.outpost_hp,robot_status_msg.enemy_outpost_hp,robot_status_msg.current_hp,robot_status_msg.game_process,robot_status_msg.bullets_fired,robot_status_msg.base_hp,robot_status_msg.enemy_base_hp,robot_status_msg.remaining_energy);
        } else {
          RCLCPP_ERROR(get_logger(), "CRC error!");
        }
      } else {
        RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 20, "Invalid header: %02X", header[0]);
      }
    } catch (const std::exception & ex) {
      RCLCPP_ERROR_THROTTLE(
        get_logger(), *get_clock(), 20, "Error while receiving data: %s", ex.what());
      reopenPort();
    }
  }
}

// 修改回调函数和发送函数
void RMSerialDriver::modeCallback(const rm_decision_interfaces::msg::Mode::SharedPtr msg) {
    std::lock_guard<std::mutex> lock(mode_mutex_);
    current_mode_ = *msg;
    // RCLCPP_INFO(get_logger(), "云台模式 updated: %d", current_mode_.mode);
}

void RMSerialDriver::yaw_Callback(const rm_decision_interfaces::msg::Yaw::SharedPtr msg) {
    aim_yaw_ = *msg;

}

void RMSerialDriver::flagCallback(const rm_decision_interfaces::msg::Flag::SharedPtr msg)
{
  if (msg)
  {
    stop_flag_ = *msg;
    RCLCPP_INFO(get_logger(), "stop_flag_ is %d", stop_flag_.flag);
  }
  else
  {
    RCLCPP_WARN(get_logger(), "stop_flag_ is null");
  }
}
// 姿态回调函数
void RMSerialDriver::attitudeCallback(const rm_decision_interfaces::msg::Attitude::SharedPtr msg)
{
    // 只有当姿态真正改变时才更新和记录
    if (current_attitude_ != msg->attitude_type) {
        uint8_t old_attitude = current_attitude_;
        current_attitude_ = msg->attitude_type;
        
        RCLCPP_INFO(get_logger(), "姿态变更: %d → %d (%s)", 
                    old_attitude, current_attitude_, msg->attitude_name.c_str());
    }
}
void RMSerialDriver::fireFlagCallback(const rm_decision_interfaces::msg::FireFlag::SharedPtr msg)
{
    std::lock_guard<std::mutex> lock(mode_mutex_);
    current_fire_flag_ = static_cast<uint8_t>(msg->fire_flag);
    RCLCPP_DEBUG(get_logger(), "收到开火标志: %d", current_fire_flag_);
}

void RMSerialDriver::energyMechanismCallback(const rm_decision_interfaces::msg::EnergyMechanism::SharedPtr msg)
{
    std::lock_guard<std::mutex> lock(mode_mutex_);
    current_energy_mechanism_ = static_cast<uint8_t>(msg->energymechanism);
    RCLCPP_DEBUG(get_logger(), "收到开符标志: %d", current_energy_mechanism_);
}

void RMSerialDriver::sendData(const geometry_msgs::msg::Twist::SharedPtr msg)
{
  try {
    std::lock_guard<std::mutex> lock(mode_mutex_);
    SendPacket packet;
    packet.header = 0xA5;
    // 添加调试信息
    RCLCPP_DEBUG(get_logger(), "sendData called - current_attitude_: %d, current_mode_.mode: %d", 
                 current_attitude_, current_mode_.mode);
    if (stop_flag_.flag==1) //1底盘跟随，0正常巡航，3大小yaw巡逻，底盘不动，4大yaw不动，底盘小陀螺
    {
      packet.vx = 0;
      packet.vy = 0;
    }
    else if(current_mode_.mode == 1)
    {
      packet.mode=1;
      packet.vx = -msg->linear.y*0.5;
      packet.vy = -msg->linear.x*0.5;
      RCLCPP_INFO(get_logger(), "111");
    }
    else if(current_mode_.mode == 0)
    {
      packet.mode=0;
      packet.vx = -msg->linear.y*0.2;
      packet.vy = -msg->linear.x*0.2;
      RCLCPP_INFO(get_logger(), "000");
    }
    else if(current_mode_.mode == 3)
    {
      packet.mode=3;
      packet.vx = -msg->linear.y*0.3;
      packet.vy = -msg->linear.x*0.3;
      RCLCPP_INFO(get_logger(), "333");
    }
    else if(current_mode_.mode == 5)
    {
      packet.mode=5;
      packet.vx = -msg->linear.y*0.3;
      packet.vy = -msg->linear.x*0.3;
      RCLCPP_INFO(get_logger(), "555");
    }
    else if(current_mode_.mode == 6)
    {
      packet.mode=6;
      packet.vx = -msg->linear.y*0.1;
      packet.vy = -msg->linear.x*0.1;
      RCLCPP_INFO(get_logger(), "666");
    }
    else
    {    
      packet.vx = -msg->linear.y*0.25;
      packet.vy = -msg->linear.x*0.25;
    }
    packet.vz = -msg->angular.z;
    packet.radar_yaw = 100*aim_yaw_.radar_yaw;
    packet.attitude = current_attitude_;
    packet.fire_flag = current_fire_flag_;
    packet.energy_mechanism = current_energy_mechanism_;

    RCLCPP_INFO(get_logger(), "vx =%f vy =%f vz=%f radar_yaw =%d mode=%d attitude=%d fire=%d energy=%d", packet.vx, packet.vy ,packet.vz,packet.radar_yaw,packet.mode,packet.attitude, packet.fire_flag, packet.energy_mechanism);

    crc16::Append_CRC16_Check_Sum(reinterpret_cast<uint8_t *>(&packet), sizeof(packet));

    std::vector<uint8_t> data = toVector(packet);
    serial_driver_->port()->send(data);
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(get_logger(), "Error while sending data: %s", ex.what());
    reopenPort();
  }
}
void RMSerialDriver::getParams()
{
  using FlowControl = drivers::serial_driver::FlowControl;
  using Parity = drivers::serial_driver::Parity;
  using StopBits = drivers::serial_driver::StopBits;

  uint32_t baud_rate{};
  auto fc = FlowControl::NONE;
  auto pt = Parity::NONE;
  auto sb = StopBits::ONE;

  try {
    device_name_ = declare_parameter<std::string>("device_name", "");
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The device name provided was invalid");
    throw ex;
  }

  try {
    baud_rate = declare_parameter<int>("baud_rate", 0);
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The baud_rate provided was invalid");
    throw ex;
  }

  try {
    const auto fc_string = declare_parameter<std::string>("flow_control", "");

    if (fc_string == "none") {
      fc = FlowControl::NONE;
    } else if (fc_string == "hardware") {
      fc = FlowControl::HARDWARE;
    } else if (fc_string == "software") {
      fc = FlowControl::SOFTWARE;
    } else {
      throw std::invalid_argument{
        "The flow_control parameter must be one of: none, software, or hardware."};
    }
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The flow_control provided was invalid");
    throw ex;
  }

  try {
    const auto pt_string = declare_parameter<std::string>("parity", "");

    if (pt_string == "none") {
      pt = Parity::NONE;
    } else if (pt_string == "odd") {
      pt = Parity::ODD;
    } else if (pt_string == "even") {
      pt = Parity::EVEN;
    } else {
      throw std::invalid_argument{"The parity parameter must be one of: none, odd, or even."};
    }
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The parity provided was invalid");
    throw ex;
  }

  try {
    const auto sb_string = declare_parameter<std::string>("stop_bits", "");

    if (sb_string == "1" || sb_string == "1.0") {
      sb = StopBits::ONE;
    } else if (sb_string == "1.5") {
      sb = StopBits::ONE_POINT_FIVE;
    } else if (sb_string == "2" || sb_string == "2.0") {
      sb = StopBits::TWO;
    } else {
      throw std::invalid_argument{"The stop_bits parameter must be one of: 1, 1.5, or 2."};
    }
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The stop_bits provided was invalid");
    throw ex;
  }

  declare_parameter<bool>("publish_referee", true);

  device_config_ =
    std::make_unique<drivers::serial_driver::SerialPortConfig>(baud_rate, fc, pt, sb);
}

void RMSerialDriver::reopenPort()
{
  RCLCPP_WARN(get_logger(), "Attempting to reopen port");
  try {
    if (serial_driver_->port()->is_open()) {
      serial_driver_->port()->close();
    }
    serial_driver_->port()->open();
    RCLCPP_INFO(get_logger(), "Successfully reopened port");
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(get_logger(), "Error while reopening port: %s", ex.what());
    if (rclcpp::ok()) {
      rclcpp::sleep_for(std::chrono::seconds(1));
      reopenPort();
    }
  }
}
}  // namespace rm_serial_driver

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(rm_serial_driver::RMSerialDriver)