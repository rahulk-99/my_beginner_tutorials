/**
 * @file publisher.cpp
 * @brief Publisher node that publishes custom string messages
 */

#include <chrono>
#include <memory>
#include <string>

#include "beginner_tutorials/msg/custom_string.hpp"
#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

/**
 * @class Publisher
 * @brief A ROS 2 node that publishes custom string messages
 */
class Publisher : public rclcpp::Node {
 public:
  /**
   * @brief Constructor for Publisher node
   */
  Publisher() : Node("publisher"), count_(0) {
    publisher_ = this->create_publisher<beginner_tutorials::msg::CustomString>(
        "chatter", 10);
    timer_ = this->create_wall_timer(
        500ms, std::bind(&Publisher::timer_callback, this));
    RCLCPP_INFO(this->get_logger(), "Publisher node started");
  }

 private:
  /**
   * @brief Timer callback function that publishes messages
   */
  void timer_callback() {
    auto message = beginner_tutorials::msg::CustomString();
    message.data = "Hello, ROS 2! Message count: " + std::to_string(count_);
    message.count = count_;
    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher_->publish(message);
    ++count_;
  }

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<beginner_tutorials::msg::CustomString>::SharedPtr
      publisher_;
  size_t count_;
};

/**
 * @brief Main function
 * @param argc Number of command line arguments
 * @param argv Command line arguments
 * @return Exit status
 */
int main(int argc, char* argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Publisher>());
  rclcpp::shutdown();
  return 0;
}

