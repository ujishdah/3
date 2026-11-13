* 采用八邻域搜索的navfn的A星  配合teb/pid轨迹跟踪
    
1. 安装依赖

    ```sh
    cd ~/hx_Sentry_jc_2025_small_pointlio

    rosdep install -r --from-paths src --ignore-src --rosdistro humble -y
    ```

2. 编译

    ```sh
    colcon build --symlink-install
    ```
    
3. 仿真

    ```sh
    ./sim_nav.sh
    ```
    实车

    ```sh
    ./real_nav.sh
    ```
4. 地图保存

    ```sh
    点云地图:ros2 service call /map_save std_srvs/srv/Trigger
    ```
5. 小工具

    ```sh
    ros2 run teleop_twist_keyboard teleop_twist_keyboard
    ```

0. 依赖
    1. 安装 [Livox SDK2](https://github.com/Livox-SDK/Livox-SDK2)

    ```sh
    git clone https://github.com/Livox-SDK/Livox-SDK2.git
    cd ./Livox-SDK2/
    mkdir build
    cd build
    cmake .. && make -j
    sudo make install
    ```
    2. 安装 [small_icp](https://github.com/koide3/small_gicp)

    ```zsh
    sudo apt install -y libeigen3-dev libomp-dev

    git clone https://github.com/koide3/small_gicp.git
    cd small_gicp
    mkdir build && cd build
    cmake .. -DCMAKE_BUILD_TYPE=Release && make -j
    sudo make install
    ```
    
Tips:
    1. 保存点云 pcd 文件：需先在 [fast_lio/mid360.yaml](src/rm_localization/fast_lio/config/mid360.yaml) `pcd_save_en` 改为 `true`，并设置 .pcd 文件的路径，运行时新开终端输入命令 `ros2 service call /map_save std_srvs/srv/Trigger`，即可保存点云文件。
    2. 保存地图：请参考 [如何保存 .pgm 和 .posegraph 地图？](https://gitee.com/SMBU-POLARBEAR/pb_rmsimulation/issues/I9427I)。地图名需要与 `YOUR_WORLD_NAME` 保持一致。

Tips：
	1、注意雷达驱动中雷达的相对位置 坐标变换 MID360_config.json
	2、确保启动脚本后每个launch文件都启动成功
	3、注意点云分割包中的参数 雷达距离地面的高度
	4、注意雷达正方向  可以修改Pointlio中task
	5、注意车的初始位置 可以修法Pointlio中的初始位置 （这个初始位置是基于原先地图上车的原来初始位置的坐标）

优化点：
	1.增加Pointlio 基于先验地图进行定位 减小激光odometry的误差 ；并且增加卡尔曼滤波可以在一定误差内（xy坐标偏移不大 雷达与初始正方向的角度不到10度）都能初始化成功；并且提供旋转矩阵 使得雷达初始方向可以相对于原先设定的方向 yaw上旋转180
	2.修改动态点云包 采用华农的基于先验地图差分出来的包，经过调参 加上欧式聚类效果：
								   加上点云裁剪效果：仿真：能提取台阶点云 但是上下坡点云杂乱
	3.修改地面分割的包 在原来基础上增加正方体滤波 （记得修改参数）去除机体点云  台阶点云提取也比较准确  
	4.加上时空提素层 配备滤波滤除机体点云后 动态障碍物的提取效果不错
    
    cd ~/hx_Sentry_jc_2025_small_pointlio/hx_Sentry_jc_2025_small_pointlio

    source sim_env.sh
    source /opt/ros/humble/setup.bash
    source install/setup.bash

    ros2 param set /zhuanfa_node game_process 4
    ros2 param set /zhuanfa_node current_hp 400
    ros2 param set /zhuanfa_node bullets_fired 100