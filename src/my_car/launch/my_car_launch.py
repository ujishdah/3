from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
def generate_launch_description():
    # 行为树 XML：默认 my_car/xml/7 2.xml（第二套代码里能完整加载的 7 2 主树）。
    # 只写文件名时 t01 会到 my_car 的 xml 目录（装好的 share/my_car/xml，或源码树 src/my_car/xml）里找；
    # 也可以直接给绝对路径。注意 ros2 launch 按空格切参数，名字带空格的树（比如 "7 2.xml"）
    # 直接写在命令行上会被切碎，改这里最省事。
    file_path_arg = DeclareLaunchArgument(
        'file_path',
        default_value='7 2.xml',
        description='Path to the behavior tree XML configuration file'
    )
    use_sim_time_arg = DeclareLaunchArgument(
        'use_sim_time',
        default_value='false',
        description='Use simulation (Gazebo) clock if true'
    )
    return LaunchDescription([
        file_path_arg,
        use_sim_time_arg,
        Node(
            package='my_car',
            executable='t01',
            output='screen',
            arguments=['--xml', LaunchConfiguration('file_path')],
            parameters=[{'use_sim_time': LaunchConfiguration('use_sim_time')}],
        ),
    ])