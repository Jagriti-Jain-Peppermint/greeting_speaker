#include "../include/greeting_speaker/greeting_node.hpp"
#include "rclcpp/rclcpp.hpp"

namespace greeting_speaker {

GreetingNode::GreetingNode() : Node("greeting_node") {
  bootup_greeting();
  // Create a timer callback
  greeting_timer_ = this->create_wall_timer(
      std::chrono::seconds(900),
      std::bind(&GreetingNode::timerCallback, this));

  RCLCPP_INFO(this->get_logger(), "Greeting Node initialized");
}
GreetingNode::~GreetingNode() {
  RCLCPP_INFO(this->get_logger(), "Greeting Node shutting down");
}
void GreetingNode::bootup_greeting() {
  std::time_t now = std::time(nullptr);
  std::tm* local_time = std::localtime(&now);
  int hour = local_time->tm_hour; 
    if (hour >= 5 && hour < 12) {
        play_greeting(morning_greeting_);
    } else if (hour >= 12 && hour < 18) {
        play_greeting(afternoon_greeting_);
    } else {
        play_greeting(evening_greeting_);
    }
}
void GreetingNode::timerCallback() {    
    play_greeting(peppermint_robot_moving_greeting_);
}

void GreetingNode::play_greeting(const std::string &greeting) {
    std::string command = "mpg123 " + audio_file_path_ + greeting;
    system(command.c_str());
}


}  // namespace greeting_speaker

int main(int argc, char* argv[]) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<greeting_speaker::GreetingNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}