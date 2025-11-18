# Beginner Tutorials ROS 2 Package

## Overview

This repository contains the `beginner_tutorials` ROS 2 package, which includes both a publisher and subscriber node that work with custom string messages. The package demonstrates basic ROS 2 pub/sub functionality with a custom message type.

**Note**: This repository root contains the ROS 2 package files directly. Clone it into your colcon workspace's `src` directory as `beginner_tutorials`.

### Features

- Custom message type (`CustomString`) containing a string data field and an integer count field
- Custom service (`ChangeString`) to dynamically change the publisher's base output string
- Publisher node (`publisher`) that publishes custom messages at configurable frequency
- Publisher node broadcasts TF2 transform from `/world` to `/talk` frame
- Subscriber node (`subscriber`) that subscribes to and displays custom messages
- Launch file that starts both nodes with configurable parameters
- Comprehensive logging using all five ROS 2 logging levels (DEBUG, INFO, WARN, ERROR, FATAL)
- Code follows Google C++ Style Guide conventions

## Dependencies

### Assumptions

- **ROS 2 Distribution**: ROS 2 Humble Hawksbill
- **Operating System**: Ubuntu 22.04 (or compatible)
- **Build System**: colcon

### Required ROS 2 Packages

- `rclcpp` - ROS 2 C++ client library
- `geometry_msgs` - Geometry message types for TF2 transforms
- `tf2_ros` - ROS 2 TF2 transform library
- `rosidl_default_generators` - For generating custom message and service interfaces
- `rosidl_default_runtime` - Runtime support for generated interfaces
- `launch_ros` - ROS 2 launch system for Python launch files
- `ament_cmake` - Build system for ROS 2 packages

## Build Instructions

1. **Create a colcon workspace (if you don't have one)**:
   ```bash
   mkdir -p ~/colcon_ws/src
   cd ~/colcon_ws/src
   ```

2. **Clone this repository as `beginner_tutorials`**:
   ```bash
   git clone https://github.com/rahulk-99/my_beginner_tutorials.git beginner_tutorials
   ```

3. **Source ROS 2 environment**:
   ```bash
   source /opt/ros/humble/setup.bash
   ```

4. **Build the package**:
   ```bash
   cd ~/colcon_ws
   colcon build --packages-select beginner_tutorials
   ```

5. **Source the workspace**:
   ```bash
   source install/setup.bash
   ```

## Run Instructions

1. **Source the workspace** (if not already sourced):
   ```bash
   source install/setup.bash
   ```

2. **Run the publisher node** (in one terminal):
   ```bash
   ros2 run beginner_tutorials publisher
   ```

3. **Run the subscriber node** (in another terminal):
   ```bash
   ros2 run beginner_tutorials subscriber
   ```

   Alternatively, you can view messages using:
   ```bash
   ros2 topic echo /chatter
   ```

## Using the Service

The publisher node provides a service called `/change_string` that allows you to dynamically change the base output string used in published messages.

### Service Definition

- **Service Name**: `/change_string`
- **Request**: `string new_base_string` - The new base string to use
- **Response**: `bool success` - Whether the change was successful, `string message` - Status message

### Calling the Service

1. **List available services**:
   ```bash
   ros2 service list
   ```

2. **Check service type**:
   ```bash
   ros2 service type /change_string
   ```

3. **View service definition**:
   ```bash
   ros2 interface show beginner_tutorials/srv/ChangeString
   ```

4. **Call the service to change the base string**:
   ```bash
   ros2 service call /change_string beginner_tutorials/srv/ChangeString "{new_base_string: 'New message: '}"
   ```

   Example with a different string:
   ```bash
   ros2 service call /change_string beginner_tutorials/srv/ChangeString "{new_base_string: 'Hello from ROS 2! Count is: '}"
   ```

5. **Verify the change**: The publisher will immediately start using the new base string in its published messages.

## TF2 Transform Broadcasting

The publisher node broadcasts a TF2 transform from the `/world` frame to the `/talk` frame. This transform includes:
- **Translation**: x=1.0, y=2.0, z=0.5 meters
- **Rotation**: yaw=0.5 radians (approximately 28.6 degrees) around the z-axis

### Verifying TF2 Transforms

1. **Start the publisher node** (in one terminal):
   ```bash
   ros2 run beginner_tutorials publisher
   ```

2. **Verify the transform using tf2_echo** (in another terminal):
   ```bash
   ros2 run tf2_ros tf2_echo world talk
   ```
   
   You should see output showing the transform between `world` and `talk` frames:
   ```
   At time [timestamp]
   - Translation: [1.000, 2.000, 0.500]
   - Rotation: in Quaternion (xyzw) [0.000, 0.000, 0.247, 0.969]
   - Rotation: in RPY (radian) [0.000, -0.000, 0.500]
   ```

3. **Generate TF tree visualization** (in another terminal):
   ```bash
   ros2 run tf2_tools view_frames
   ```
   
   This command will:
   - Listen to TF data for 5 seconds
   - Generate a PDF file named `frames.pdf` in the current directory
   - The PDF shows the TF tree structure with the `/world` -> `/talk` transform
   
   To save the PDF to the results directory:
   ```bash
   mv frames.pdf results/frames.pdf
   ```

### TF2 Transform Details

- **Parent Frame**: `/world`
- **Child Frame**: `/talk`
- **Transform Type**: Static transform (constant values)
- **Broadcast Frequency**: Same as message publishing frequency (default: 2.0 Hz)

## Using the Launch File

A launch file is provided to start both nodes simultaneously with configurable parameters.

### Launch File Usage

1. **Launch both nodes with default frequency (2.0 Hz)**:
   ```bash
   ros2 launch beginner_tutorials pub_sub.launch.py
   ```

2. **Launch with custom publish frequency**:
   ```bash
   ros2 launch beginner_tutorials pub_sub.launch.py frequency:=1.0
   ```

   This sets the publisher to publish at 1.0 Hz (once per second).

3. **Launch with different frequency**:
   ```bash
   ros2 launch beginner_tutorials pub_sub.launch.py frequency:=5.0
   ```

   This sets the publisher to publish at 5.0 Hz (5 times per second).

### Launch File Parameters

- `frequency` (default: 2.0) - Publish frequency in Hz for the publisher node

## Logging Levels

Both nodes use all five ROS 2 logging levels:

- **DEBUG**: Detailed diagnostic information (initialization details, state information)
- **INFO**: Normal operational messages (node startup, message publishing/receiving)
- **WARN**: Warning messages for non-critical issues (high message count, count mismatches)
- **ERROR**: Error messages for failures (service call failures, empty messages)
- **FATAL**: Fatal errors that prevent node operation (exceptions in main)

To view logs with different levels, use `rqt_console`:
```bash
ros2 run rqt_console rqt_console
```

You can filter logs by level using the logger level GUI in rqt_console.

## Package Structure

```
beginner_tutorials/
├── CMakeLists.txt          # Build configuration
├── package.xml             # Package manifest
├── LICENSE                 # Apache-2.0 license file
├── msg/
│   └── CustomString.msg    # Custom message definition
├── srv/
│   └── ChangeString.srv     # Custom service definition
├── launch/
│   └── pub_sub.launch.py   # Launch file for both nodes
├── src/
│   ├── publisher.cpp       # Publisher node source code (with TF2 broadcasting)
│   └── subscriber.cpp      # Subscriber node source code
├── results/                # Output directory for test results
│   └── frames.pdf          # TF tree visualization (generated by view_frames)
└── include/
    └── beginner_tutorials/ # Header files (if needed)
```

## Custom Message

The `CustomString` message contains:
- `string data` - The message content
- `int32 count` - A counter value

## Custom Service

The `ChangeString` service allows dynamic modification of the publisher's base output string:
- **Request**: `string new_base_string` - The new base string to use
- **Response**: `bool success` - Success status, `string message` - Status message

## Code Style

The code follows the Google C++ Style Guide with the following modifications:
- Uses ROS 2 naming conventions for nodes and topics
- Follows ROS 2 logging practices using _STREAM APIs (RCLCPP_DEBUG_STREAM, RCLCPP_INFO_STREAM, etc.)
- Uses modern C++ features (smart pointers, chrono literals)
- Comprehensive Doxygen documentation for all classes and functions

## License

Apache-2.0

## Maintainer

rahulk99 <rahulk99@umd.edu>

