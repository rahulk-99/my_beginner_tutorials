"""
Launch file for ROS 2 bag recording.

This launch file records all topics using ros2 bag record.
It includes an argument flag to enable/disable bag recording.
"""

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess, LogInfo, OpaqueFunction
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration, PythonExpression
from launch_ros.actions import Node
import os
from datetime import datetime


def create_bag_record_action(context, bag_dir):
    """
    Create bag recording action with optional timeout based on duration.

    Parameters
    ----------
    context : LaunchContext
        Launch context
    bag_dir : str
        Bag directory path

    Returns
    -------
    ExecuteProcess
        Bag recording process action
    """
    duration = int(context.launch_configurations.get('duration', '15'))
    record_bag = context.launch_configurations.get('record_bag', 'false').lower() == 'true'
    
    if not record_bag:
        return None
    
    base_cmd = ['ros2', 'bag', 'record', '-a', '-o', bag_dir]
    
    # If duration > 0, use timeout; if 0, run indefinitely
    if duration > 0:
        cmd = ['timeout', str(duration)] + base_cmd
    else:
        cmd = base_cmd
    
    return ExecuteProcess(cmd=cmd, output='screen')


def generate_launch_description():
    """
    Generate launch description for bag recording.

    Returns
    -------
    LaunchDescription
        Launch description with bag recording action
    """
    # Declare launch argument for enabling/disabling bag recording
    record_bag_arg = DeclareLaunchArgument(
        'record_bag',
        default_value='false',
        description='Enable bag recording (true/false)'
    )

    # Declare launch argument for recording duration (in seconds, 0 = infinite)
    duration_arg = DeclareLaunchArgument(
        'duration',
        default_value='15',
        description='Recording duration in seconds (0 = record until Ctrl+C, default: 15)'
    )

    # Get the package directory to store bags in results folder
    # Try to find source package directory (works when launched from source or install)
    launch_file_dir = os.path.dirname(os.path.abspath(__file__))
    # Go up from launch/ to package root
    package_dir = os.path.dirname(launch_file_dir)
    results_dir = os.path.join(package_dir, 'results')
    
    # If running from install directory, use workspace source path
    if 'install' in package_dir or 'share' in package_dir:
        # Extract workspace path and use source directory
        workspace_path = os.path.expanduser('~/Fall25/ENPM700/Assignments/Assign6/my_beginner_tutorials')
        results_dir = os.path.join(workspace_path, 'results')
    
    os.makedirs(results_dir, exist_ok=True)

    # Generate bag directory name with timestamp
    timestamp = datetime.now().strftime('%Y%m%d_%H%M%S')
    bag_dir = os.path.join(results_dir, f'bag_{timestamp}')

    # Bag recording command using OpaqueFunction to conditionally add timeout
    def create_bag_cmd(context):
        """Create bag recording command with duration handling."""
        return [create_bag_record_action(context, bag_dir)]
    
    bag_record_cmd = OpaqueFunction(
        function=create_bag_cmd,
        condition=IfCondition(LaunchConfiguration('record_bag'))
    )

    # Log message when recording is enabled
    log_recording = LogInfo(
        msg=['Recording bag to: ', bag_dir],
        condition=IfCondition(LaunchConfiguration('record_bag'))
    )

    return LaunchDescription([
        record_bag_arg,
        duration_arg,
        log_recording,
        bag_record_cmd,
    ])

