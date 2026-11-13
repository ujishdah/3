cmake_minimum_required(VERSION 3.16)
project(my_car)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 默认构建类型为 Release
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# 查找必要的包
find_package(ament_cmake REQUIRED)
find_package(behaviortree_cpp REQUIRED)
find_package(rclcpp REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED) 
find_package(nav2_msgs REQUIRED)
find_package(rm_decision_interfaces REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(tinyxml2_vendor REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(std_msgs REQUIRED)
# 包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 添加可执行文件 - 移除 PositionSubscriber.cpp
add_executable(t01 src/t01.cpp)

# 链接库 - 使用现代CMake语法
target_link_libraries(t01
    behaviortree_cpp::behaviortree_cpp
    rclcpp::rclcpp
    tinyxml2 
    rclcpp_action::rclcpp_action
)
# 设置包含目录
target_include_directories(t01 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 设置编译选项
target_compile_options(t01 PRIVATE 
    -Wall 
    -Wextra 
    -O2
)
# 设置编译定义
target_compile_definitions(t01 PRIVATE
    "BEHAVIORTREE_CPP_V3"
)
# 添加依赖
ament_target_dependencies(t01
    rclcpp
    ament_index_cpp
    rclcpp_action
    geometry_msgs
    nav_msgs
    nav2_msgs
    rm_decision_interfaces
    tf2
    tf2_ros
    tf2_geometry_msgs
    visualization_msgs  
    std_msgs
)
# 安装目标
install(TARGETS  t01
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

# 安装包含目录
install(DIRECTORY include/
  DESTINATION include/
)

# 安装XML文件
install(DIRECTORY xml/
  DESTINATION share/${PROJECT_NAME}/xml
)

# 安装launch文件
install(DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

# 安装语义地图（CheckSemanticArea*/CheckNoFireZone/PoseBasedAttitudeMode 里按包路径读）
install(DIRECTORY map/
  DESTINATION share/${PROJECT_NAME}/map
)

# 安装 RViz2 配置（决策仿真用：看 /map /inflated_map /global_costmap /plan 和机器人模型）
install(DIRECTORY rviz/
  DESTINATION share/${PROJECT_NAME}/rviz
)

# 安装 URDF（决策仿真里的虚拟机器人显示模型，由 zhuanfa 通过 /robot_description 发布）
install(DIRECTORY urdf/
  DESTINATION share/${PROJECT_NAME}/urdf
)

# 导出依赖
ament_export_dependencies(
  rclcpp
  ament_index_cpp
  rclcpp_action
  geometry_msgs
  nav_msgs
  nav2_msgs
  behaviortree_cpp
  rm_decision_interfaces
  tf2
  tf2_ros
  tf2_geometry_msgs
)

ament_package()