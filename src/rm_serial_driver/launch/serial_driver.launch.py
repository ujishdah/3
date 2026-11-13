import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    config = os.path.join(
        get_package_share_directory('rm_serial_driver'), 'config', 'serial_driver.yaml')

    publish_referee = LaunchConfiguration('publish_referee', default='true')

    rm_serial_driver_node = Node(
        package='rm_serial_driver',
        executable='rm_serial_driver_node',
        namespace='',
        output='both',
        emulate_tty=True,
        parameters=[config, {'publish_referee': publish_referee}],
    )

    return LaunchDescription([
        DeclareLaunchArgument('publish_referee', default_value='true',
                              description='是否发布真裁判数据到 /sentry/robot_status'),
        rm_serial_driver_node,
    ])