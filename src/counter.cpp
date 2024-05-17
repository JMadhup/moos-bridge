#include "rclcpp/rclcpp.hpp"
#include <chrono>
#include <functional>
#include <memory>
#include <string>
#include "std_msgs/msg/int32.hpp"
#include <sstream>

using namespace std::chrono_literals;

class Counter : public rclcpp::Node
{
    public:
        Counter()
        : Node("counter"), count_(0)
        {
            publisher_ = this->create_publisher<std_msgs::msg::Int32>("CounterFromROS",1000);
            timer_ = this->create_wall_timer(
                500ms, std::bind(&Counter::timer_callback, this));
        }

    private:
        void timer_callback() {
            auto msg = std_msgs::msg::Int32();
            msg.data = count_++;
            publisher_->publish(msg);
        }
        rclcpp::TimerBase::SharedPtr timer_;
        rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
        size_t count_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<Counter>());
    rclcpp::shutdown();
    return 0;
}