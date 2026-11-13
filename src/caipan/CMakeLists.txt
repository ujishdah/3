cmake_minimum_required(VERSION 3.8)
project(caipan)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rm_decision_interfaces REQUIRED)
find_package(nav_msgs REQUIRED)

add_executable(caipan_node src/caipan_node.cpp)
# add_executable(zhuanfa_node src/zhuanfa_node.cpp)

target_include_directories(caipan_node PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(caipan_node PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17
ament_target_dependencies(
  caipan_node
  "rclcpp"
  "rm_decision_interfaces"
  "nav_msgs"
)

# ament_target_dependencies(
#   zhuanfa_node
#   "rclcpp"
#   "rm_decision_interfaces"
# )

install(TARGETS 
  caipan_node
  # zhuanfa_node
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY config
  DESTINATION share/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
