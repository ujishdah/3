colcon build --symlink-install

cmds=(
        " ros2 launch livox_ros_driver2 msg_MID360_launch.py                                             "
	
		" ros2 launch pb_rm_simulation rm_real.launch.py                            \use_sim_time:=false  "

		" ros2 launch imu_complementary_filter complementary_filter.launch.py       \use_sim_time:=false  "

		" ros2 launch fast_lio mapping_mid360.launch.py rviz:=true                  \use_sim_time:=false  "
		#" ros2 launch point_lio mapping_mid360.launch.py rviz:=true                 \use_sim_time:=false  "

		" ros2 launch pointcloud_to_laserscan pointcloud_to_laserscan_launch.py     \use_sim_time:=false  "

		" ros2 launch linefit_ground_segmentation_ros segmentation.launch.py        \use_sim_time:=false  "

        " ros2 launch rm_nav_bringup online_async_launch.py                          \use_sim_time:=false  "

	    " ros2 launch rm_nav_bringup bringup_no_amcl_launch.py                       \use_sim_time:=false  "

		" ros2 launch rm_serial_driver serial_driver.launch.py                      \use_sim_time:=false  "
)

for cmd in "${cmds[@]}"
do
	echo Current CMD : "$cmd"
	gnome-terminal -- bash -c "cd $(pwd);source install/setup.bash;$cmd;exec bash;"
	sleep 0.2
done