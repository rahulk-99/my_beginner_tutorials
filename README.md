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

- **ROS 2**: Humble Hawksbill
- **OS**: Ubuntu 22.04 (or compatible)
- **Required packages**: `rclcpp`, `geometry_msgs`, `tf2_ros`, `rosidl_default_generators`, `launch_ros`

## Build Instructions

```bash
# Create workspace
mkdir -p ~/colcon_ws/src
cd ~/colcon_ws/src
git clone https://github.com/rahulk-99/my_beginner_tutorials.git beginner_tutorials

# Build
cd ~/colcon_ws
source /opt/ros/humble/setup.bash
colcon build --packages-select beginner_tutorials
source install/setup.bash
```

## Running Nodes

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

**Using launch file:**
```bash
ros2 launch beginner_tutorials pub_sub.launch.py
ros2 launch beginner_tutorials pub_sub.launch.py frequency:=1.0  # Custom frequency
```

## Using the Service

The publisher node provides a service called `/change_string` that allows you to dynamically change the base output string used in published messages.

### Service
- Service: `/change_string`
- Type: `beginner_tutorials/srv/ChangeString`
- Usage:
  ```bash
  ros2 service call /change_string beginner_tutorials/srv/ChangeString "{new_base_string: 'New message: '}"
  ```

### TF2 Transform Broadcasting
- Transform: `/world` → `/talk`
- Translation: [1.0, 2.0, 0.5] meters
- Rotation: yaw = 0.5 radians

**Verify transform:**
```bash
ros2 run tf2_ros tf2_echo world talk
ros2 run tf2_tools view_frames  # Generates frames.pdf
```

## Testing

**Run Catch2 integration tests:**
```bash
# Terminal 1: Start publisher
ros2 run beginner_tutorials publisher

# Terminal 2: Run your Catch2 tests directly
cd ~/colcon_ws
./build/beginner_tutorials/test_publisher
```

**Option 2: Run via colcon (includes all tests including linting):**
```bash
# Terminal 1: Start publisher
ros2 run beginner_tutorials publisher

# Terminal 2: Run all tests
cd ~/colcon_ws
colcon test --packages-select beginner_tutorials

# View test results (shows only failures/errors)
colcon test-result --verbose

# Or view all test results (including passing tests)
colcon test-result --all --verbose
```

**Note:** Sourcing the workspace before testing is not necessary. `colcon test` ensures tests run with the correct environment and dependencies.

## ROS 2 Bag Recording

**Record all topics using launch file:**
```bash
# Terminal 1: Start publisher
ros2 run beginner_tutorials publisher

# Terminal 2: Record bag with duration (default: 15 seconds)
cd ~/colcon_ws
source install/setup.bash
ros2 launch beginner_tutorials record_bag.launch.py record_bag:=true duration:=15

# Or specify custom duration (in seconds)
ros2 launch beginner_tutorials record_bag.launch.py record_bag:=true duration:=10

# For infinite recording (until Ctrl+C), use duration:=0
ros2 launch beginner_tutorials record_bag.launch.py record_bag:=true duration:=0
```

**Disable bag recording:**
```bash
ros2 launch beginner_tutorials record_bag.launch.py record_bag:=false
```

**Verify bag contents:**
```bash
# List bag directories
ls results/

# Check bag info (replace with your bag directory name)
ros2 bag info results/bag_YYYYMMDD_HHMMSS/
```

**Play back bag file:**
```bash
# Terminal 1: Run subscriber only (no publisher)
ros2 run beginner_tutorials subscriber

# Terminal 2: Play the bag file (use directory path, NOT the .db3 file)
cd ~/colcon_ws
source install/setup.bash
ros2 bag play results/bag_YYYYMMDD_HHMMSS

# Example with full path:
# ros2 bag play /home/rahulk99/Fall25/ENPM700/Assignments/Assign6/my_beginner_tutorials/results/bag_20251117_210318

# Subscriber should print messages from the bag
```

## Package Structure

```
beginner_tutorials/
├── CMakeLists.txt
├── package.xml
├── LICENSE
├── msg/CustomString.msg
├── srv/ChangeString.srv
├── launch/
│   ├── pub_sub.launch.py
│   └── record_bag.launch.py
├── src/
│   ├── publisher.cpp
│   └── subscriber.cpp
├── test/
│   └── test_publisher.cpp
└── results/
    ├── frames.pdf
    └── bag_YYYYMMDD_HHMMSS/  # Bag directories (created when recording)
```

## License

Apache-2.0

## Maintainer

rahulk99 <rahulk99@umd.edu>
