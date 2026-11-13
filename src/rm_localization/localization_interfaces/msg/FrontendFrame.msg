# 一次激光观测结束时的位姿、去畸变点云与更新状态。
uint64 instance_id
uint64 epoch
uint64 sequence

# 本次新增点云的时间区间起点，终点为 odometry.header.stamp。
builtin_interfaces/Time begin

# 同一时刻的状态估计与去畸变点云，点云位于 odometry.child_frame_id。
nav_msgs/Odometry odometry
sensor_msgs/PointCloud2 cloud

# 最后一轮迭代中的有效点面匹配数。
uint32 matches

# 本次是否接受了激光校正；为 false 时仍可能发布 IMU 传播结果。
bool lidar_updated
