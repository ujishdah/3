import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, LogInfo, TimerAction
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PythonExpression
from launch_ros.actions import Node
def _require(pkg):
    try:
        return get_package_share_directory(pkg)
    except Exception as exc:  
        raise RuntimeError(
            "找不到包 '{}'，请先编译并 source 本工作区：\n"
            "  source /opt/ros/humble/setup.bash\n"
            "  source ~/hx_Sentry_jc_2025_small_pointlio/hx_Sentry_jc_2025_small_pointlio/install/setup.bash".format(pkg)
        ) from exc
def generate_launch_description():
    my_car_share = _require('my_car')
    caipan_share = _require('caipan')
    _require('zhuanfa')
    nav_bringup_share = _require('rm_nav_bringup')

    default_tree = os.path.join(my_car_share, 'xml', '3V3.xml')
    default_urdf = os.path.join(my_car_share, 'urdf', 'sentry.urdf')
    default_rviz = os.path.join(my_car_share, 'rviz', 'sentry_sim.rviz')
    default_map = os.path.join(nav_bringup_share, 'map', '3V3.yaml')
    # 决策仿真专用 Nav2 参数：队友 nav2_params_pid.yaml 去掉需要雷达的层
    default_nav2_params = os.path.join(nav_bringup_share, 'config', 'nav2_params_pid.yaml')
    stage = LaunchConfiguration('stage')
    def _stage_in(*names):
        opts = ', '.join("'{}'".format(n) for n in ('all',) + names)
        return IfCondition(PythonExpression(["'", stage, "' in (", opts, ")"]))

    caipan_on = IfCondition(PythonExpression([
        "'", stage, "' in ('all', 'referee', 'caipan')",
        " and '", LaunchConfiguration('referee'), "' == 'true'",
        " and '", LaunchConfiguration('caipan'), "' == 'true'"]))
    zhuanfa_on = IfCondition(PythonExpression([
        "'", stage, "' in ('all', 'referee', 'zhuanfa')",
        " and '", LaunchConfiguration('zhuanfa'), "' == 'true'"]))
    # 队友 Nav2 导航栈
    nav2_on = IfCondition(PythonExpression(["'", stage, "' in ('all', 'nav')"]))
    # RViz2
    rviz_on = IfCondition(PythonExpression([
        "'", stage, "' in ('all', 'rviz')",
        " and '", LaunchConfiguration('rviz'), "' == 'true'"]))
    # 决策行为树
    tree_on = _stage_in('tree')

    args = [
        DeclareLaunchArgument('stage', default_value='all',
                              description='all=全开 | caipan=虚拟裁判 | zhuanfa=虚拟机器人 | '
                                          'referee=caipan+zhuanfa | nav=队友Nav2 | '
                                          'rviz=RViz2 | tree=行为树'),
        DeclareLaunchArgument('tree', default_value=default_tree,
                              description='行为树 XML（绝对路径，或 xml/ 下的文件名）'),
        DeclareLaunchArgument('rviz', default_value='true'),
        DeclareLaunchArgument('referee', default_value='true',
                              description='是否同时启动 caipan + zhuanfa 虚拟裁判/虚拟机器人'),
        DeclareLaunchArgument('caipan', default_value=LaunchConfiguration('referee'),
                              description='是否起 caipan 虚拟裁判；false=自己往 /zhuanfa 灌裁判数据'),
        DeclareLaunchArgument('zhuanfa', default_value=LaunchConfiguration('referee'),
                              description='是否起 zhuanfa 虚拟机器人（发 /map /tf /Odometry，收 /cmd_vel）'),
        DeclareLaunchArgument('nav2_params', default_value=default_nav2_params,
                              description='Nav2 参数文件（可换成 nav2_params_teb.yaml / mppi）'),
        # caipan 虚拟裁判参数
        DeclareLaunchArgument('game_process', default_value='4', description='0=比赛未开始'),
        DeclareLaunchArgument('self_aim', default_value='0', description='1=已锁头'),
        DeclareLaunchArgument('current_hp', default_value='400'),
        DeclareLaunchArgument('bullets_fired', default_value='750'),
        DeclareLaunchArgument('remain_time', default_value='300'),
        DeclareLaunchArgument('robot_id', default_value='7'),
        DeclareLaunchArgument('target_x', default_value='6.0'),
        DeclareLaunchArgument('target_y', default_value='6.0'),
        DeclareLaunchArgument('caipan_params',
                              default_value=os.path.join(caipan_share, 'config', 'caipan_3v3.yaml'),
                              description='caipan 3v3 控制区参数文件（控制区进度/控制度/隧道增益/复活）'),
        DeclareLaunchArgument('virtual_x', default_value='2.0',
                              description='虚拟小车出生点 X（map 坐标系，默认跟行为树 g_x0 对齐）'),
        DeclareLaunchArgument('virtual_y', default_value='7.5',
                              description='虚拟小车出生点 Y（map 坐标系，默认跟行为树 g_y0 对齐）'),
        DeclareLaunchArgument('virtual_z', default_value='0.0'),
        DeclareLaunchArgument('virtual_yaw', default_value='0.0', description='虚拟小车出生点朝向（弧度，0=正东，逆时针）'),
        DeclareLaunchArgument('map_load_delay', default_value='5.0',
                              description='启动行为树前等待 RViz 收地图 + Nav2 起来的秒数'),
        DeclareLaunchArgument('groot2_port', default_value='1667'),
        DeclareLaunchArgument('tick_rate', default_value='10.0'),
        DeclareLaunchArgument('urdf_path', default_value=default_urdf),
        DeclareLaunchArgument('map_yaml_path', default_value=default_map),
    ]
    caipan = Node(
        package='caipan',
        executable='caipan_node',
        name='caipan_node',
        output='screen',
        condition=caipan_on,
        parameters=[LaunchConfiguration('caipan_params'), {
            'game_process': LaunchConfiguration('game_process'),
            'self_aim': LaunchConfiguration('self_aim'),
            'current_hp': LaunchConfiguration('current_hp'),
            'bullets_fired': LaunchConfiguration('bullets_fired'),
            'remain_time': LaunchConfiguration('remain_time'),
            'robot_id': LaunchConfiguration('robot_id'),
            'target_x': LaunchConfiguration('target_x'),
            'target_y': LaunchConfiguration('target_y'),
        }],
    )
    zhuanfa_common = {
        'virtual_x': LaunchConfiguration('virtual_x'),
        'virtual_y': LaunchConfiguration('virtual_y'),
        'virtual_z': LaunchConfiguration('virtual_z'),
        'virtual_yaw': LaunchConfiguration('virtual_yaw'),
        'map_yaml_path': LaunchConfiguration('map_yaml_path'),
        'urdf_path': LaunchConfiguration('urdf_path'),
        'map_mode': 'trinary',
    }
    # 虚拟底盘交给 Nav2 的 /cmd_vel 驱动，发布标准 map->odom->base 链
    zhuanfa = Node(
        package='zhuanfa',
        executable='zhuanfa_node',
        name='robot_status_relay',
        output='screen',
        condition=zhuanfa_on,
        parameters=[dict(zhuanfa_common, **{
            'odom_frame': 'odom',
        })],
    )
    # 队友的 Nav2 导航栈（无 AMCL、无 map_server；/map 来自 zhuanfa）
    nav2 = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(nav_bringup_share, 'launch', 'navigation_launch.py')),
        condition=nav2_on,
        launch_arguments={
            'params_file': LaunchConfiguration('nav2_params'),
            'use_sim_time': 'false',
            'use_composition': 'False',
            'autostart': 'true',
        }.items(),
    )

    rviz = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        output='screen',
        condition=rviz_on,
        arguments=['-d', default_rviz],
    )
    tree_node = Node(
        package='my_car',
        executable='t01',
        name='behavior_tree_main',
        output='screen',
        condition=tree_on,
        arguments=['--xml', LaunchConfiguration('tree'),
                   '--groot2-port', LaunchConfiguration('groot2_port'),
                   '--tick-rate', LaunchConfiguration('tick_rate')],
    )
    return LaunchDescription(args + [
        caipan,
        zhuanfa,
        nav2,
        rviz,
        LogInfo(
            condition=tree_on,
            msg='sim_decision: 等 {} s 让 RViz 收到地图 + Nav2 起来后再起行为树'.format(
                LaunchConfiguration('map_load_delay'))),
        TimerAction(
            period=LaunchConfiguration('map_load_delay'),
            actions=[tree_node],
            condition=tree_on,
        ),
    ])