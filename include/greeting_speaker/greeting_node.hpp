#ifndef GREETING_SPEAKER_GREETING_NODE_HPP
#define GREETING_SPEAKER_GREETING_NODE_HPP

#include "rclcpp/rclcpp.hpp"
#include <string>

namespace greeting_speaker {

class GreetingNode : public rclcpp::Node {
    public:
    GreetingNode();
    ~GreetingNode();

    //Timers
    rclcpp::TimerBase::SharedPtr greeting_timer_;
    //Methods
    void bootup_greeting();
    void play_greeting(const std::string &greeting);
    void timerCallback();
    //Variables
    const std::string audio_file_path_ = "/usr/local/share/peppermint/";
    const std::string morning_greeting_ = "GoodMorning.mp3";
    const std::string afternoon_greeting_ = "GoodAfternoon.mp3";
    const std::string evening_greeting_ = "GoodEvening.mp3";
    const std::string peppermint_robot_moving_greeting_ = "peppermintrobotmoving.mp3";
    
};

}  // namespace greeting_speaker

#endif  // GREETING_SPEAKER_GREETING_NODE_HPP