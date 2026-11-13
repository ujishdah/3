// #ifndef RM_SERIAL_DRIVER__PACKET_HPP_
// #define RM_SERIAL_DRIVER__PACKET_HPP_

// #include <algorithm>
// #include <cstdint>
// #include <vector>

// namespace rm_serial_driver
// {
// // struct ReceivePacket
// // {
// //   uint8_t header = 0xB6;
// //   //裁判系统消息
// //   uint16_t outpost_HP;          //己方前哨战
// //   uint16_t enemy_outpost_HP;    //敌方前哨战
// //   uint16_t current_hp;    // 血量
// //   uint8_t time;           //比赛进程 0：未开始比赛 1：准备阶段 2：裁判系统15秒自检 3：五秒倒计时 4.比赛中 5.比赛结束
// //   uint16_t bullets_fired; //剩余发弹量   
// //   uint16_t base_HP;          //己方基地
// //   uint16_t enemy_base_HP;    //敌方基地
// //   uint8_t remaining_energy;//剩余能量  
// //   uint8_t self_aim;

// //   //雷达站发布的目标点
// //   uint8_t radar_set;      //是否标记到敌人
// //   float radar_x;
// //   float radar_y;
// //   //视觉消息
// //   float target_x;
// //   float target_y;

// //   float ext_x;
// //   float ext_y;
// //   uint16_t checksum = 0;
// // } __attribute__((packed));

// // ... existing code ...
// struct ReceivePacket
// {
//   uint8_t header = 0xB6;
//   // 裁判系统消息
//   uint16_t current_hp;    // 血量
//   uint8_t time;           //比赛进程 0：未开始比赛 1：准备阶段 2：裁判系统15秒自检 3：五秒倒计时 4.比赛中 5.比赛结束
//   uint16_t bullets_fired; //剩余发弹量 
  
//   // 视觉消息
//   uint8_t mode;
//   float aim_x;
//   float aim_y;
//   float distance_3d;  
  
//   uint16_t checksum=0; 
// } __attribute__((packed));
// // ... existing code ...
// struct SendPacket
// {
//   uint8_t header = 0xA5;
//   //速度消息
//   float vx;
//   float vy;
//   float vz;
//   //决策标志位  
//   uint8_t mode;
//   uint8_t attitude;
//   //yaw
//   uint16_t radar_yaw;
  
//   uint16_t checksum = 0;
// } __attribute__((packed));

// // struct SendPacket
// // {
// //   uint8_t header = 0xA5;
// //   //速度消息
// //   float vx;
// //   float vy;
// //   float vz;
// //   uint16_t radar_yaw;
// //   //决策标志位  
// //   uint8_t mode;
// //   uint16_t checksum = 0;
// // } __attribute__((packed));

// inline ReceivePacket fromVector(const std::vector<uint8_t> & data)
// {
//   ReceivePacket packet;
//   std::copy(data.begin(), data.end(), reinterpret_cast<uint8_t *>(&packet));
//   return packet;
// }

// inline std::vector<uint8_t> toVector(const SendPacket & data)
// {
//   std::vector<uint8_t> packet(sizeof(SendPacket));
//   std::copy(
//     reinterpret_cast<const uint8_t *>(&data),
//     reinterpret_cast<const uint8_t *>(&data) + sizeof(SendPacket), packet.begin());
//   return packet;
// }

// }  // namespace rm_serial_driver

// #endif  // RM_SERIAL_DRIVER__PACKET_HPP_



#ifndef RM_SERIAL_DRIVER__PACKET_HPP_
#define RM_SERIAL_DRIVER__PACKET_HPP_

#include <algorithm>
#include <cstdint>
#include <vector>

namespace rm_serial_driver
{
// struct ReceivePacket
// {
//   uint8_t header = 0xB6;
//   //裁判系统消息
//   uint16_t outpost_HP;          //己方前哨战
//   uint16_t enemy_outpost_HP;    //敌方前哨战
//   uint16_t current_hp;    // 血量
//   uint8_t time;           //比赛进程 0：未开始比赛 1：准备阶段 2：裁判系统15秒自检 3：五秒倒计时 4.比赛中 5.比赛结束
//   uint16_t bullets_fired; //剩余发弹量   
//   uint16_t base_HP;          //己方基地
//   uint16_t enemy_base_HP;    //敌方基地
//   uint8_t remaining_energy;//剩余能量  
//   uint8_t self_aim;

//   //雷达站发布的目标点
//   uint8_t radar_set;      //是否标记到敌人
//   float radar_x;
//   float radar_y;
//   //视觉消息
//   float target_x;
//   float target_y;

//   float ext_x;
//   float ext_y;
//   uint16_t checksum = 0;
// } __attribute__((packed));

// ... existing code ...
struct ReceivePacket
{
  uint8_t header = 0xB6;
  // 裁判系统消息
  uint16_t current_hp;    // 血量
  uint8_t time;           //比赛进程 0：未开始比赛 1：准备阶段 2：裁判系统15秒自检 3：五秒倒计时 4.比赛中 5.比赛结束
  uint16_t bullets_fired; //剩余发弹量

 // 视觉消息 
  uint8_t mode;
  float aim_x;
  float aim_y;
  float distance_3d;

  uint8_t remaining_energy;    //剩余能量
  uint16_t base_HP;            //己方基地
  uint16_t remain_time;   //剩余时间
  //uint16_t enemy_outpost_HP;    //敌方前哨战
  uint8_t energy_rune;          //己方符

 
  
  uint16_t checksum=0; 
} __attribute__((packed));

struct SendPacket
{
  uint8_t header = 0xA5;
  //速度消息
  float vx;
  float vy;
  float vz;

  //决策标志位  
  uint8_t mode;                //底盘姿态转换（0巡逻，1底盘跟随，3小陀螺，5抬头，6折头）
  uint8_t attitude;            //进攻，防御，移动姿态转换（1进攻，2防御，3移动）
  uint8_t fire_flag ;            //是否允许开火（0允许，1禁止开火）
  uint8_t energy_mechanism ;      //向视觉发布是否开符 （0 = 不开符，1 = 去开符）

  //yaw
  uint16_t radar_yaw;

  uint16_t checksum = 0;
} __attribute__((packed));

// struct SendPacket
// {
//   uint8_t header = 0xA5;
//   //速度消息
//   float vx;
//   float vy;
//   float vz;
//   uint16_t radar_yaw;
//   //决策标志位  
//   uint8_t mode;
//   uint16_t checksum = 0;
// } __attribute__((packed));

inline ReceivePacket fromVector(const std::vector<uint8_t> & data)
{
  ReceivePacket packet;
  std::copy(data.begin(), data.end(), reinterpret_cast<uint8_t *>(&packet));
  return packet;
}

inline std::vector<uint8_t> toVector(const SendPacket & data)
{
  std::vector<uint8_t> packet(sizeof(SendPacket));
  std::copy(
    reinterpret_cast<const uint8_t *>(&data),
    reinterpret_cast<const uint8_t *>(&data) + sizeof(SendPacket), packet.begin());
  return packet;
}
}  // namespace rm_serial_driver
#endif  // RM_SERIAL_DRIVER__PACKET_HPP_