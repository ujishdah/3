# 生成定位前端的消息与服务，并导出重置事务缓存的 C++ 头文件。
cmake_minimum_required(VERSION 3.16)
project(localization_interfaces)

find_package(ament_cmake REQUIRED)
find_package(builtin_interfaces REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
    "msg/FrontendFrame.msg"
    "msg/FrontendOdometry.msg"
    "msg/FrontendSession.msg"
    "srv/ResetFrontend.srv"
    DEPENDENCIES builtin_interfaces geometry_msgs nav_msgs sensor_msgs
)

install(DIRECTORY include/ DESTINATION include)

# 导出纯 C++ 头文件目标，供消费者通过 ament_target_dependencies 直接使用。
add_library(${PROJECT_NAME}_headers INTERFACE)
target_include_directories(${PROJECT_NAME}_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:include>")
install(TARGETS ${PROJECT_NAME}_headers EXPORT ${PROJECT_NAME}_headersTargets)
install(EXPORT ${PROJECT_NAME}_headersTargets
    DESTINATION share/${PROJECT_NAME}/cmake
    NAMESPACE ${PROJECT_NAME}::)
ament_export_targets(${PROJECT_NAME}_headersTargets)

ament_export_dependencies(rosidl_default_runtime)

ament_package()
