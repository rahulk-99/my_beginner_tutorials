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

  # Find Catch2 for integration tests
  find_path(CATCH2_INCLUDE_DIR catch2/catch.hpp
    PATHS /usr/include
    NO_DEFAULT_PATH
  )

  # Find Catch2 library
  find_library(CATCH2_LIBRARY
    NAMES Catch2WithMain libCatch2WithMain
    PATHS /usr/lib /usr/lib/x86_64-linux-gnu
    NO_DEFAULT_PATH
  )

  if(CATCH2_INCLUDE_DIR)
    # Create test executable for publisher integration tests
    add_executable(test_publisher test/test_publisher.cpp)
    ament_target_dependencies(test_publisher
      geometry_msgs
      rclcpp
      tf2_ros
    )
    target_link_libraries(test_publisher "${cpp_typesupport_target}")
    target_include_directories(test_publisher PRIVATE ${CATCH2_INCLUDE_DIR})

    # Link Catch2 library (provides main function and Catch2 implementation)
    if(CATCH2_LIBRARY)
      target_link_libraries(test_publisher ${CATCH2_LIBRARY})
    else()
      # Fallback: try to find it without NO_DEFAULT_PATH
      find_library(CATCH2_LIBRARY_FALLBACK
        NAMES Catch2WithMain libCatch2WithMain
        PATHS /usr/lib /usr/lib/x86_64-linux-gnu
      )
      if(CATCH2_LIBRARY_FALLBACK)
        target_link_libraries(test_publisher ${CATCH2_LIBRARY_FALLBACK})
      else()
        message(WARNING "Catch2 library not found. Test may not link correctly.")
      endif()
    endif()

    # Register test with ament
    # Note: Catch2 tests pass but may not generate XML in ament's expected format
    # The tests themselves are working correctly (all assertions pass)
    ament_add_test(
      test_publisher
      COMMAND $<TARGET_FILE:test_publisher> -r xml -o test_results.xml
      TIMEOUT 30
    )
  else()
    message(WARNING "Catch2 not found. Integration tests will not be built.")
  endif()
endif()

ament_package()
