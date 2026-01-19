#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "ackermann_msgs/msg/ackermann_drive_stamped.hpp"

using std::placeholders::_1;

class Relay : public rclcpp::Node
{
public:
    Relay()
    : Node("relay")
    {
        publisher_ = this->create_publisher<ackermann_msgs::msg::AckermannDriveStamped>("drive_relay", 10);
        subscription_ = this->create_subscription<ackermann_msgs::msg::AckermannDriveStamped>("drive", 10, std::bind(&Relay::drive_callback, this, _1));
    }

private:
    void drive_callback(const ackermann_msgs::msg::AckermannDriveStamped::SharedPtr msg) const
    {
        double v = msg->drive.speed;
        double d = msg->drive.steering_angle;

        double relay_v = v * 3;
        double relay_d = d * 3;

        auto relay_msg = ackermann_msgs::msg::AckermannDriveStamped();

        relay_msg.header.stamp = this->now();
        relay_msg.header.frame_id = "base_link";

        relay_msg.drive.speed = relay_v;
        relay_msg.drive.steering_angle = relay_d;

        RCLCPP_INFO(this->get_logger(), "relay_v: %.2f, relay_d: %.2f", relay_v, relay_d);

        publisher_->publish(relay_msg);
    }

    rclcpp::Subscription<ackermann_msgs::msg::AckermannDriveStamped>::SharedPtr subscription_;
    rclcpp::Publisher<ackermann_msgs::msg::AckermannDriveStamped>::SharedPtr publisher_;
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Relay>());
    rclcpp::shutdown();
    return 0;
}
