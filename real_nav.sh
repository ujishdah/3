colcon build --symlink-install
cmds=(
        " ros2 launch livox_ros_driver2  msg_MID360_launch.py                                             "

		" ros2 launch pb_rm_simulation rm_real.launch.py                            \use_sim_time:=false  "

		" ros2 launch imu_complementary_filter complementary_filter.launch.py       \use_sim_time:=false  "

		" ros2 launch point_lio mapping_mid360.launch.py rviz:=true                 \use_sim_time:=false  "

		# " ros2 launch fast_lio mapping_mid360.launch.py  rviz:=true              \use_sim_time:=falae     "

		" ros2 launch small_gicp_relocalization small_gicp_relocalization_launch.py                       "

		" ros2 launch pointcloud_to_laserscan pointcloud_to_laserscan_launch.py     \use_sim_time:=false  "

		" ros2 launch linefit_ground_segmentation_ros segmentation.launch.py        \use_sim_time:=false  "

		" ros2 launch rm_nav_bringup bringup_launch.py                               \use_sim_time:=false  "

		" ros2 run tf2_ros static_transform_publisher 0 0 0 0 0 0 map odom                                "

		# publish_referee:=false：现场没有真裁判系统，禁用串口端的裁判数据发布，
		# 把 /sentry/robot_status 让给下面的 caipan_node 独占（避免两个发布者冲突）。
		# 串口驱动的其余功能（/cmd_vel 下发下位机、/mode /attitude /radar_yaw /fire_flag
		# /sentry/energy_mechanism_cmd 等）照常工作，所以这行不能注释掉。
		# 有真裁判系统时把 publish_referee 去掉（默认就是 true）即可。
		" ros2 launch rm_serial_driver serial_driver.launch.py  publish_referee:=false \
		     \use_sim_time:=false  "

		# 裁判数据来源二选一：
		#   有真裁判系统：rm_serial_driver 串口发 /sentry/robot_status（publish_referee 保持 true）。
		#   没有真裁判系统：上面 serial_driver 已 publish_referee:=false，改由 caipan 虚拟裁判独占发布：
		   " ros2 run caipan caipan_node --ros-args -p output_topic:=/sentry/robot_status \
		        -p game_process:=4 -p current_hp:=400 -p bullets_fired:=100 "
		# 注意别在实车上起 zhuanfa（那个是仿真用的虚拟机器人，会发 /map /tf /Odometry，抢真定位话题）。
		# 换行为树：改 src/my_car/launch/my_car_launch.py 里 file_path 的默认值，或加 file_path:=7zhuantai.xml
		" ros2 launch my_car my_car_launch.py use_sim_time:=false "
)
for cmd in "${cmds[@]}"
do
	echo Current CMD : "$cmd"
	gnome-terminal -- bash -c "cd $(pwd);source install/setup.bash;$cmd;exec bash;"
	sleep 0.2
done