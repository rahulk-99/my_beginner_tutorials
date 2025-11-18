/**
 * @file publisher.cpp
 * @brief Publisher node that publishes custom string messages
 * 
 * Copyright 2025 rahulk99
 * 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * 
 *     http://www.apache.org/licenses/LICENSE-2.0
 * 
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <chrono>
#include <cmath>
#include <memory>
#include <string>

#include "beginner_tutorials/msg/custom_string.hpp"
#include "beginner_tutorials/srv/change_string.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_broadcaster.h"

using namespace std::chrono_literals;

/**
 * @class Publisher
 * @brief A ROS 2 node that publishes custom string messages to the /chatter topic
 * 
 * This class implements a publisher node that:
 * - Publishes CustomString messages at a configurable frequency
 * - Provides a service to change the base output string dynamically
 * - Broadcasts TF2 transform from /world to /talk frame
 * - Uses all five ROS 2 logging levels (DEBUG, INFO, WARN, ERROR, FATAL)
 * - Supports runtime parameter configuration for publish frequency
 */
class Publisher : public rclcpp::Node {
 public:
  /**
   * @brief Constructor for Publisher node
   * 
   * Initializes the publisher node with:
   * - A publisher on the /chatter topic
   * - A timer for periodic message publishing (default 2.0 Hz)
   * - A service server for changing the base output string
   * - A TF2 transform broadcaster for /talk frame
   * - ROS 2 parameter for publish frequency
   */
  Publisher() : Node("publisher"), count_(0), base_string_("Hello, ROS 2! Message count: ") {
    // Initialize TF2 transform broadcaster
    tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);
    // Declare parameter for publish frequency (default: 2.0 Hz = 500ms)
    this->declare_parameter<double>("publish_frequency", 2.0);
    double frequency = this->get_parameter("publish_frequency").as_double();
    auto timer_period = std::chrono::milliseconds(static_cast<int>(1000.0 / frequency));
    
    publisher_ = this->create_publisher<beginner_tutorials::msg::CustomString>(
        "chatter", 10);
    timer_ = this->create_wall_timer(
        timer_period, std::bind(&Publisher::timer_callback, this));
    
    // Create service server to change base string
    service_ = this->create_service<beginner_tutorials::srv::ChangeString>(
        "change_string",
        std::bind(&Publisher::change_string_callback, this,
                  std::placeholders::_1, std::placeholders::_2));
    
    // Use INFO_STREAM for node startup
    RCLCPP_INFO_STREAM(this->get_logger(), "Publisher node started with frequency: " 
                       << frequency << " Hz (period: " << timer_period.count() << " ms)");
    
    // Use DEBUG_STREAM for detailed initialization info
    RCLCPP_DEBUG_STREAM(this->get_logger(), "Initial base string: '" << base_string_ 
                        << "', Topic: /chatter, Queue size: 10");
    RCLCPP_DEBUG_STREAM(this->get_logger(), "TF2 broadcaster initialized. "
                        << "Will broadcast /talk frame with parent /world");
  }

 private:
  /**
   * @brief Timer callback function that publishes messages and broadcasts TF transform
   */
  void timer_callback() {
    auto message = beginner_tutorials::msg::CustomString();
    message.data = base_string_ + std::to_string(count_);
    message.count = count_;
    
    // Use INFO_STREAM for normal publishing
    RCLCPP_INFO_STREAM(this->get_logger(), "Publishing message #" << count_ 
                       << ": '" << message.data << "'");
    
    // Use WARN_STREAM if count gets very high (example use case)
    if (count_ > 1000) {
      RCLCPP_WARN_STREAM(this->get_logger(), "High message count detected: " << count_ 
                         << ". Consider resetting if needed.");
    }
    
    publisher_->publish(message);
    
    // Broadcast TF2 transform from /world to /talk
    geometry_msgs::msg::TransformStamped transform;
    transform.header.stamp = this->now();
    transform.header.frame_id = "world";
    transform.child_frame_id = "talk";
    
    // Set non-zero translation (x=1.0, y=2.0, z=0.5)
    transform.transform.translation.x = 1.0;
    transform.transform.translation.y = 2.0;
    transform.transform.translation.z = 0.5;
    
    // Set non-zero rotation (yaw = 0.5 radians around z-axis)
    // Using quaternion: q = [0, 0, sin(θ/2), cos(θ/2)] for rotation around z-axis
    double yaw = 0.5;  // 0.5 radians
    transform.transform.rotation.x = 0.0;
    transform.transform.rotation.y = 0.0;
    transform.transform.rotation.z = std::sin(yaw / 2.0);
    transform.transform.rotation.w = std::cos(yaw / 2.0);
    
    // Broadcast the transform
    tf_broadcaster_->sendTransform(transform);
    
    // Use DEBUG_STREAM for TF broadcasting info
    RCLCPP_DEBUG_STREAM(this->get_logger(), "Broadcasting TF transform: /world -> /talk "
                        << "(translation: [" << transform.transform.translation.x << ", "
                        << transform.transform.translation.y << ", "
                        << transform.transform.translation.z << "])");
    
    ++count_;
    
    // Use DEBUG_STREAM for detailed state information
    RCLCPP_DEBUG_STREAM(this->get_logger(), "Message published successfully. " 
                        << "Next count will be: " << count_);
  }

  /**
   * @brief Service callback to change the base output string
   * @param request Service request containing new base string
   * @param response Service response with success status and message
   */
  void change_string_callback(
      const std::shared_ptr<beginner_tutorials::srv::ChangeString::Request> request,
      std::shared_ptr<beginner_tutorials::srv::ChangeString::Response> response) {
    // Use DEBUG_STREAM to log service call details
    RCLCPP_DEBUG_STREAM(this->get_logger(), "Service call received. " 
                        << "Requested new base string: '" << request->new_base_string << "'");
    
    if (request->new_base_string.empty()) {
      response->success = false;
      response->message = "Error: Empty string not allowed";
      // Use ERROR_STREAM for service call failures
      RCLCPP_ERROR_STREAM(this->get_logger(), "Service call failed: Empty string provided. "
                          << "Current base string unchanged: '" << base_string_ << "'");
      return;
    }
    
    std::string old_string = base_string_;
    base_string_ = request->new_base_string;
    response->success = true;
    response->message = "Base string changed successfully to: " + base_string_;
    
    // Use INFO_STREAM for successful service call
    RCLCPP_INFO_STREAM(this->get_logger(), "Base string changed from '" << old_string 
                       << "' to '" << base_string_ << "'");
  }

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<beginner_tutorials::msg::CustomString>::SharedPtr
      publisher_;
  rclcpp::Service<beginner_tutorials::srv::ChangeString>::SharedPtr service_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
  size_t count_;
  std::string base_string_;
};

/**
 * @brief Main function
 * @param argc Number of command line arguments
 * @param argv Command line arguments
 * @return Exit status
 */
int main(int argc, char* argv[]) {
  rclcpp::init(argc, argv);
  
  try {
    rclcpp::spin(std::make_shared<Publisher>());
  } catch (const std::exception& e) {
    // Use FATAL_STREAM for critical failures that prevent node operation
    RCLCPP_FATAL_STREAM(rclcpp::get_logger("publisher"), 
                        "Fatal error in publisher node: " << e.what());
    rclcpp::shutdown();
    return 1;
  }
  
  rclcpp::shutdown();
  return 0;
}

