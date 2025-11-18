cmake_minimum_required(VERSION 3.8)
project(beginner_tutorials)

# Set C++14 standard (required for modern C++ features)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(tf2_ros REQUIRED)

# Custom message and service
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/CustomString.msg"
  "srv/ChangeString.srv"
)

# Get typesupport target for custom messages
rosidl_get_typesupport_target(cpp_typesupport_target
  ${PROJECT_NAME} "rosidl_typesupport_cpp")

# Publisher executable
add_executable(publisher src/publisher.cpp)
ament_target_dependencies(publisher
  geometry_msgs
  rclcpp
  tf2_ros
)
target_link_libraries(publisher "${cpp_typesupport_target}")

# Subscriber executable
add_executable(subscriber src/subscriber.cpp)
ament_target_dependencies(subscriber
  rclcpp
)
target_link_libraries(subscriber "${cpp_typesupport_target}")

# Install executables
install(TARGETS
  publisher
  subscriber
  DESTINATION lib/${PROJECT_NAME})

# Install launch files
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}/
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
