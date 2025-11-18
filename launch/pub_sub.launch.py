"""
Launch file for publisher and subscriber nodes.

This launch file starts both the publisher and subscriber nodes,
and allows configuring the publish frequency via command-line argument.
"""

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    """
    Generate launch description for publisher and subscriber nodes.

    Returns
    -------
    LaunchDescription
        Launch description with nodes and arguments

    """
    # Declare launch argument for publish frequency
    frequency_arg = DeclareLaunchArgument(
        'frequency',
        default_value='2.0',
        description='Publish frequency in Hz (default: 2.0)'
    )

    # Publisher node with parameter
    publisher_node = Node(
        package='beginner_tutorials',
        executable='publisher',
        name='publisher',
        parameters=[{
            'publish_frequency': LaunchConfiguration('frequency')
        }],
        output='screen'
    )

    # Subscriber node
    subscriber_node = Node(
        package='beginner_tutorials',
        executable='subscriber',
        name='subscriber',
        output='screen'
    )

    return LaunchDescription([
        frequency_arg,
        publisher_node,
        subscriber_node
    ])
