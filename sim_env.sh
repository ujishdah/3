# ============================================================================
# sim_env.sh —— 仿真专用 ROS 视界（sim_nav.sh 与"手动排查终端"共用）
# 作用：让 sim_nav.sh 起的节点，和你自己手动开的 ros2 / rviz2 终端，
#       落在同一个 ROS 视界里，才能互相看到话题与 TF。
# 两个关键变量：
#   ROS_DOMAIN_ID      ：把仿真放到一个专用域（默认 42），跟队友/实车默认的
#                        域 0 隔离，避免 /map、odom->base_link、
#                        /sentry/robot_status 这些重名话题串台。
#   ROS_LOCALHOST_ONLY ：只在本机 loopback 发现，进一步禁止跨机串台。
# !!! 重点：ROS_LOCALHOST_ONLY 是"进程各自设置"的。
#     只在 sim_nav.sh 的终端里设、你手动开的终端没设，两边就互相看不到
#     （现象就是 tf2_echo 报 `Invalid frame ID "map" ... frame does not exist`、
#      RViz 没有 map/小车位姿）。
#     所以：任何要连上这套仿真的终端，先 source 本文件：
#         source ~/hx_Sentry_Double_jc_2025/hx_Sentry_Double_jc_2025/sim_env.sh
#     然后再 ros2 run tf2_ros tf2_echo ... / ros2 run rviz2 rviz2 ... 即可。
# ============================================================================
export ROS_DOMAIN_ID="${SIM_ROS_DOMAIN_ID:-42}"
export ROS_LOCALHOST_ONLY=1