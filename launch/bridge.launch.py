from launch import LaunchDescription
from launch_ros.actions import Node
import os
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    # Get the share directory for the moos_bridge package
    package_share_dir = get_package_share_directory('moos_bridge')

    # Construct paths to the configuration files
    config_file_1 = os.path.join(package_share_dir, 'config', 'counters.xml')
    config_file_2 = os.path.join(package_share_dir, 'config', 'bridge.moos')

    return LaunchDescription([
        Node(
            package='moos_bridge',
            executable='bridge',
            name='bridge',
            arguments=[config_file_1, config_file_2],
            output='screen',
        ),
        Node(
            package='moos_bridge',
            executable='counter',
            name='counter',
            output='screen',
        ),
    ])
