# v1.6 0x0201 机器人性能体系数据
uint8 robot_id # 机器人ID （1~7->红，101~107->蓝）
uint16 current_hp # 血量
bool friend_colcor #友方机器人颜色
# v1.6 0x0202 实时功率热量数据
uint16 shooter_heat # 枪口热量 
uint16 remain_time #剩余时间
uint8 game_process #比赛进程
uint8 hit_warning #受击警告
uint8 base_virtual_shield #基地虚拟护盾
uint8 resurrection #复活
uint16 outpost_hp #己方前哨战
uint16 enemy_outpost_hp #敌方前哨战
uint16 base_hp #己方基地
uint16 enemy_base_hp #敌方基地
uint16 bullets_fired #剩余发弹量
uint16 remaining_energy #剩余能量
uint8 energy_rune #己方符
#视觉消息
uint8 self_aim #是否识别到 识别到为1
float64 target_x #目标X坐标
float64 target_y #目标Y坐标
#雷达
uint8 radar_set
float64 radar_x
float64 radar_y
#云台手标点
float64 ext_x #手标点X坐标
float64 ext_y #手标点Y坐标

float64 aim_x
float64 aim_y
int16   mode
float64 distance_3d

# ===================== RMUL 2027 观测接口 =====================
# 依据2026-10-29协议。这里是ROS内部消息，不是电控自定义0xB6包布局。
# 当前实车rm_serial_driver尚未转发控制区/控制度；需电控配套后赋值，不能改包长冒充接入。
# 我方/敌方相对robot_id阵营；R/B固定场地区域需在接入层转换为own/enemy_highland。
# 默认未知；stamp=0/超时不得当作中立。精确进度等仅供显式full调试或有来源的估计。

# 官方0x0101不发送0~5进度。-1未知，0~5仅仿真内部真值调试。
int8 center_ours_progress -1
int8 center_enemy_progress -1
int8 own_highland_ours_progress -1
int8 own_highland_enemy_progress -1
int8 enemy_highland_ours_progress -1
int8 enemy_highland_enemy_progress -1

# 0x0101控制归属：0中立、1我控、2敌控、255未知；不以争夺覆盖既有控制权。
uint8 center_owner 255
uint8 own_highland_owner 255
uint8 enemy_highland_owner 255

# 0x0003双方控制度：初始600；65535未知。与控制区占领进度不是同一量。
uint16 our_control_score 65535
uint16 enemy_control_score 65535

# 常规串口0x0204无隧道来源/剩余时间；真实观测模式保持未知。
# 仅显式full调试或具备来源及有效性的本地估计可填；不可把未知remaining=0当作已到期。
uint8 tunnel_buff_active 255
uint16 tunnel_buff_remaining_s 0

# 无官方直接虚弱布尔。0正常/1复活虚弱/255未知；full真值或连续HP+补给卡推断。
uint8 virtual_state 255

# 非裁判直接信息：仅视觉等独立感知/显式full单测可填。255未知。
uint8 enemy_on_highland_num 255
uint8 enemy_in_center_num 255

# 生成时间，转发原样保留；不能用此10Hz整包时间代替下方1Hz区域采样时间。
builtin_interfaces/Time stamp

# 0x0101 event_data_2：激活和归属独立；0无/1己/2敌/3双方/255未知。
# R高地bit16~17、B高地bit20~21、中央bit24~25；own/enemy需按阵营映射。
uint8 center_activation 255
uint8 own_highland_activation 255
uint8 enemy_highland_activation 255
builtin_interfaces/Time zone_stamp

# 0x0209 bit0：本机当前检测己方补给区卡，0未检出/1检出/255未知。
# 不是离卡延时2秒的激活保持状态，也不代表双方控制区激活。
uint8 own_supply_rfid 255
