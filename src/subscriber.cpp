/**
 * @file subscriber.cpp
 * @brief Subscriber node that subscribes to custom string messages
 */

#include <memory>

#include "beginner_tutorials/msg/custom_string.hpp"
#include "rclcpp/rclcpp.hpp"

/**
 * @class Subscriber
 * @brief A ROS 2 node that subscribes to custom string messages
 */
class Subscriber : public rclcpp::Node {
 public:
  /**
   * @brief Constructor for Subscriber node
   */
  Subscriber() : Node("subscriber") {
    subscription_ = this->create_subscription<beginner_tutorials::msg::CustomString>(
        "chatter", 10,
        std::bind(&Subscriber::topic_callback, this, std::placeholders::_1));
    RCLCPP_INFO(this->get_logger(), "Subscriber node started, waiting for messages...");
  }

 private:
  /**
   * @brief Subscription callback function that processes received messages
   * @param msg The received custom string message
   */
  void topic_callback(
      const beginner_tutorials::msg::CustomString::SharedPtr msg) const {
    RCLCPP_INFO(this->get_logger(), "I heard: '%s' (count: %d)", msg->data.c_str(),
                msg->count);
  }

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
  rclcpp::spin(std::make_shared<Subscriber>());
  rclcpp::shutdown();
  return 0;
}

