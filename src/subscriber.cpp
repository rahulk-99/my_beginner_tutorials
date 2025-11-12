/**
 * @file subscriber.cpp
 * @brief Subscriber node that subscribes to custom string messages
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

#include <memory>

#include "beginner_tutorials/msg/custom_string.hpp"
#include "rclcpp/rclcpp.hpp"

/**
 * @class Subscriber
 * @brief A ROS 2 node that subscribes to custom string messages from the /chatter topic
 * 
 * This class implements a subscriber node that:
 * - Subscribes to CustomString messages on the /chatter topic
 * - Processes and displays received messages
 * - Uses all five ROS 2 logging levels (DEBUG, INFO, WARN, ERROR, FATAL)
 * - Validates message content and logs warnings/errors as needed
 */
class Subscriber : public rclcpp::Node {
 public:
  /**
   * @brief Constructor for Subscriber node
   * 
   * Initializes the subscriber node with:
   * - A subscription to the /chatter topic
   * - Message counter for tracking received messages
   */
  Subscriber() : Node("subscriber"), message_count_(0) {
    subscription_ = this->create_subscription<beginner_tutorials::msg::CustomString>(
        "chatter", 10,
        std::bind(&Subscriber::topic_callback, this, std::placeholders::_1));
    
    // Use INFO_STREAM for node startup
    RCLCPP_INFO_STREAM(this->get_logger(), "Subscriber node started, subscribed to topic: /chatter");
    
    // Use DEBUG_STREAM for detailed subscription info
    RCLCPP_DEBUG_STREAM(this->get_logger(), "Subscription created with queue size: 10, "
                        << "waiting for CustomString messages...");
  }

 private:
  /**
   * @brief Subscription callback function that processes received messages
   * @param msg The received custom string message
   */
  void topic_callback(
      const beginner_tutorials::msg::CustomString::SharedPtr msg) const {
    message_count_++;
    
    // Use DEBUG_STREAM for detailed message reception info
    RCLCPP_DEBUG_STREAM(this->get_logger(), "Received message #" << message_count_ 
                        << " with count value: " << msg->count);
    
    // Use INFO_STREAM for normal message reception
    RCLCPP_INFO_STREAM(this->get_logger(), "I heard: '" << msg->data 
                       << "' (message count: " << msg->count << ")");
    
    // Use WARN_STREAM if message count is unexpectedly high (indicates old messages)
    // This helps detect when messages from a previous publisher instance are received
    if (msg->count > 100 && message_count_ < 10) {
      RCLCPP_WARN_STREAM(this->get_logger(), "Received message with high count (" 
                         << msg->count << ") early in subscription. "
                         << "This may indicate messages from a previous publisher instance.");
    }
    
    // Use ERROR_STREAM if message data is empty (shouldn't happen but demonstrates usage)
    if (msg->data.empty()) {
      RCLCPP_ERROR_STREAM(this->get_logger(), "Received message with empty data field! "
                          << "This indicates a problem with the publisher.");
    }
  }
  
  mutable size_t message_count_;

  rclcpp::Subscription<beginner_tutorials::msg::CustomString>::SharedPtr
      subscription_;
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
    rclcpp::spin(std::make_shared<Subscriber>());
  } catch (const std::exception& e) {
    // Use FATAL_STREAM for critical failures that prevent node operation
    RCLCPP_FATAL_STREAM(rclcpp::get_logger("subscriber"), 
                        "Fatal error in subscriber node: " << e.what());
    rclcpp::shutdown();
    return 1;
  }
  
  rclcpp::shutdown();
  return 0;
}

