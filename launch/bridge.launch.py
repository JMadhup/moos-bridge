from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='moos_bridge',
            executable='bridge',
            name='Bridge',
            arguments=[
                'config/counters.xml',
                'config/bridge.moos'
            ],
            output='screen',
        ),
        Node(
            package='moos_bridge',
            executable='counter',
            name='counter',
            output='screen',
        ),
    ])
