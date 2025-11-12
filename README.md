# Beginner Tutorials ROS 2 Package

## Overview

This repository contains the `beginner_tutorials` ROS 2 package, which includes both a publisher and subscriber node that work with custom string messages. The package demonstrates basic ROS 2 pub/sub functionality with a custom message type.

**Note**: This repository root contains the ROS 2 package files directly. When cloning, clone it into your colcon workspace's `src` directory as `beginner_tutorials`.

### Features

- Custom message type (`CustomString`) containing a string data field and an integer count field
- Publisher node (`publisher`) that publishes custom messages at 2 Hz
- Subscriber node (`subscriber`) that subscribes to and displays custom messages
- Code follows Google C++ Style Guide conventions

## Dependencies

### Assumptions

- **ROS 2 Distribution**: ROS 2 Humble Hawksbill
- **Operating System**: Ubuntu 22.04 (or compatible)
- **Build System**: colcon

### Required ROS 2 Packages

- `rclcpp` - ROS 2 C++ client library
- `rosidl_default_generators` - For generating custom message interfaces
- `rosidl_default_runtime` - Runtime support for generated interfaces
- `ament_cmake` - Build system for ROS 2 packages

## Build Instructions

### Option 1: Using a Colcon Workspace (Recommended)

1. **Clone this repository into your workspace's src directory as `beginner_tutorials`**:
   ```bash
   cd /path/to/your/colcon_workspace/src
   git clone https://github.com/rahulk-99/my_beginner_tutorials.git beginner_tutorials
   ```
   
   This will create `workspace/src/beginner_tutorials/` with all package files.

2. **Source ROS 2 environment**:
   ```bash
   source /opt/ros/humble/setup.bash
   ```

3. **Build the package**:
   ```bash
   cd /path/to/your/colcon_workspace
   colcon build --packages-select beginner_tutorials
   ```

4. **Source the workspace**:
   ```bash
   source install/setup.bash
   ```

### Option 2: Standalone Build

1. **Source ROS 2 environment**:
   ```bash
   source /opt/ros/humble/setup.bash
   ```

2. **Navigate to the cloned directory and build**:
   ```bash
   cd beginner_tutorials
   mkdir -p build && cd build
   cmake .. && make
   ```

3. **Source the build** (if needed):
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

## Repository Structure

This repository root contains the ROS 2 package files directly:

```
my_beginner_tutorials/ (repository root)
├── README.md               # This file
├── CMakeLists.txt          # Build configuration
├── package.xml             # Package manifest
├── msg/
│   └── CustomString.msg    # Custom message definition
├── src/
│   ├── publisher.cpp       # Publisher node source code
│   └── subscriber.cpp      # Subscriber node source code
└── include/
    └── beginner_tutorials/ # Header files (if needed)
```

When cloned into a workspace as `beginner_tutorials`, the structure becomes:
```
workspace/src/beginner_tutorials/
├── CMakeLists.txt
├── package.xml
├── msg/
├── src/
└── include/
```

## Custom Message

The `CustomString` message contains:
- `string data` - The message content
- `int32 count` - A counter value

## Code Style

The code follows the Google C++ Style Guide with the following modifications:
- Uses ROS 2 naming conventions for nodes and topics
- Follows ROS 2 logging practices (RCLCPP_INFO)
- Uses modern C++ features (smart pointers, chrono literals)

## License

Apache-2.0

## Maintainer

rahulk99 <rahuliitdh789@gmail.com>

