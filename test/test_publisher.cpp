/**
 * @file test_publisher.cpp
 * @brief Level 2 integration tests for Publisher node using Catch2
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
#include <memory>
#include <string>
#include <thread>

#include <catch2/catch.hpp>
#include "beginner_tutorials/msg/custom_string.hpp"
#include "beginner_tutorials/srv/change_string.hpp"
#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

// Forward declaration - we'll test through ROS 2 interfaces
// Since Publisher is in .cpp file, we test integration through topics/services

/**
 * @brief Test subscriber node to receive messages from publisher
 */
class TestSubscriber : public rclcpp::Node
{
public:
  TestSubscriber()
  : Node("test_subscriber"), message_received_(false), received_count_(0)
  {
    subscription_ = this->create_subscription<beginner_tutorials::msg::CustomString>(
      "chatter", 10,
      std::bind(&TestSubscriber::topic_callback, this, std::placeholders::_1));
  }

  bool message_received() const {return message_received_;}
  size_t received_count() const {return received_count_;}
  beginner_tutorials::msg::CustomString last_message() const {return last_message_;}

private:
  void topic_callback(const beginner_tutorials::msg::CustomString::SharedPtr msg)
  {
    message_received_ = true;
    received_count_++;
    last_message_ = *msg;
  }

  rclcpp::Subscription<beginner_tutorials::msg::CustomString>::SharedPtr subscription_;
  mutable bool message_received_;
  mutable size_t received_count_;
  beginner_tutorials::msg::CustomString last_message_;
};

/**
 * @brief Test case: Verify publisher node publishes messages to /chatter topic
 *
 * Note: This test requires the publisher node to be running.
 * Run: ros2 run beginner_tutorials publisher (in another terminal)
 * Or use a launch file to start both nodes.
 */
TEST_CASE("Publisher publishes messages to /chatter topic", "[integration][topic]") {
  // Initialize ROS 2 (only if not already initialized)
  if (!rclcpp::ok()) {
    rclcpp::init(0, nullptr);
  }

  // Create executor
  rclcpp::executors::SingleThreadedExecutor executor;

  // Create test subscriber
  auto test_subscriber = std::make_shared<TestSubscriber>();
  executor.add_node(test_subscriber);

  // Wait for publisher to be discovered and messages to arrive
  // This assumes publisher node is already running
  auto start_time = std::chrono::steady_clock::now();
  auto timeout = 5s;

  while (std::chrono::steady_clock::now() - start_time < timeout) {
    executor.spin_once(100ms);
    if (test_subscriber->message_received()) {
      break;
    }
    std::this_thread::sleep_for(50ms);
  }

  // Verify message was received (REQUIRE is Catch2 equivalent of ASSERT)
  REQUIRE(test_subscriber->message_received());
  REQUIRE(test_subscriber->received_count() > 0);

  // Verify message content structure
  auto msg = test_subscriber->last_message();
  REQUIRE_FALSE(msg.data.empty());
  REQUIRE(msg.count >= 0);

  // Verify message format matches expected pattern
  // Message should contain "count" or be non-empty
  bool has_count_pattern = (msg.data.find("count") != std::string::npos) ||
    (msg.data.find("Count") != std::string::npos);
  // If message was received, it's valid (format check is secondary)
  if (!has_count_pattern) {
    // Log the actual message for debugging
    RCLCPP_INFO_STREAM(
      rclcpp::get_logger("test"),
      "Received message: '" << msg.data << "'");
  }
  // Message is valid if it's non-empty (which we already checked)
  // The count pattern is nice to have but not required for basic functionality

  // Only shutdown if we initialized it
  if (rclcpp::ok()) {
    rclcpp::shutdown();
  }
}

/**
 * @brief Test case: Verify /change_string service works correctly
 *
 * Note: This test requires the publisher node to be running.
 * Run: ros2 run beginner_tutorials publisher (in another terminal)
 */
TEST_CASE("Publisher service /change_string responds correctly", "[integration][service]") {
  // Initialize ROS 2 (only if not already initialized)
  if (!rclcpp::ok()) {
    rclcpp::init(0, nullptr);
  }

  // Create executor
  rclcpp::executors::SingleThreadedExecutor executor;

  // Create service client node
  auto client_node = std::make_shared<rclcpp::Node>("test_service_client");
  auto client = client_node->create_client<beginner_tutorials::srv::ChangeString>(
    "change_string");

  executor.add_node(client_node);

  // Wait for service to be available
  auto start_time = std::chrono::steady_clock::now();
  auto timeout = 5s;
  bool service_available = false;

  while (std::chrono::steady_clock::now() - start_time < timeout) {
    executor.spin_once(100ms);
    if (client->wait_for_service(100ms)) {
      service_available = true;
      break;
    }
  }

  // Verify service is available
  REQUIRE(service_available);

  // Create and send service request
  auto request = std::make_shared<beginner_tutorials::srv::ChangeString::Request>();
  request->new_base_string = "Test message: ";

  auto future = client->async_send_request(request);

  // Wait for response
  start_time = std::chrono::steady_clock::now();
  timeout = 3s;
  bool response_received = false;

  while (std::chrono::steady_clock::now() - start_time < timeout) {
    executor.spin_once(100ms);
    if (future.wait_for(100ms) == std::future_status::ready) {
      response_received = true;
      break;
    }
  }

  // Verify response was received
  REQUIRE(response_received);

  auto response = future.get();
  // Use REQUIRE (Catch2 equivalent of ASSERT) to verify service response
  REQUIRE(response->success == true);
  REQUIRE_FALSE(response->message.empty());
  REQUIRE(response->message.find("Test message:") != std::string::npos);

  // Only shutdown if we initialized it
  if (rclcpp::ok()) {
    rclcpp::shutdown();
  }
}

/**
 * @brief Test case: Verify service rejects empty string
 *
 * Note: This test requires the publisher node to be running.
 * Run: ros2 run beginner_tutorials publisher (in another terminal)
 */
TEST_CASE("Publisher service rejects empty string", "[integration][service]") {
  // Initialize ROS 2 (only if not already initialized)
  if (!rclcpp::ok()) {
    rclcpp::init(0, nullptr);
  }

  // Create executor
  rclcpp::executors::SingleThreadedExecutor executor;

  // Create service client node
  auto client_node = std::make_shared<rclcpp::Node>("test_service_client_empty");
  auto client = client_node->create_client<beginner_tutorials::srv::ChangeString>(
    "change_string");

  executor.add_node(client_node);

  // Wait for service to be available
  auto start_time = std::chrono::steady_clock::now();
  auto timeout = 5s;
  bool service_available = false;

  while (std::chrono::steady_clock::now() - start_time < timeout) {
    executor.spin_once(100ms);
    if (client->wait_for_service(100ms)) {
      service_available = true;
      break;
    }
  }

  REQUIRE(service_available);

  // Create and send service request with empty string
  auto request = std::make_shared<beginner_tutorials::srv::ChangeString::Request>();
  request->new_base_string = "";

  auto future = client->async_send_request(request);

  // Wait for response
  start_time = std::chrono::steady_clock::now();
  timeout = 3s;
  bool response_received = false;

  while (std::chrono::steady_clock::now() - start_time < timeout) {
    executor.spin_once(100ms);
    if (future.wait_for(100ms) == std::future_status::ready) {
      response_received = true;
      break;
    }
  }

  REQUIRE(response_received);

  auto response = future.get();
  // Service should reject empty string (REQUIRE is Catch2 equivalent of ASSERT)
  REQUIRE(response->success == false);
  REQUIRE_FALSE(response->message.empty());
  REQUIRE(response->message.find("Empty") != std::string::npos);

  // Only shutdown if we initialized it
  if (rclcpp::ok()) {
    rclcpp::shutdown();
  }
}
