#include <memory>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "ackermann_msgs/msg/ackermann_drive_stamped.hpp"

using namespace std::chrono_literals;

class Talker : public rclcpp::Node
{
public:
	Talker()
	: Node("talker")
	{
		// Create publisher
		publisher_ = this->create_publisher<ackermann_msgs::msg::AckermannDriveStamped>("drive", 10);	// keep last, depth 10, reliable, volatile
	
		// Declare parameters
		this->declare_parameter("v", 0.0);	// The parameter type is inferred from the default value.
		this->declare_parameter("d", 0.0);

		// ROS2 Kilted: https://docs.ros.org/en/kilted/Tutorials/Intermediate/Monitoring-For-Parameter-Changes-CPP.html

		// Initialize timer
		timer_ = this->create_wall_timer(10ms, std::bind(&Talker::timer_callback, this));
	}

private:
	void timer_callback()
	{
		double v = this->get_parameter("v").as_double();
		double d = this->get_parameter("d").as_double();

		RCLCPP_INFO(this->get_logger(), "v: %.2f, d: %.2f", v, d);
	
		// Create the message object
		auto message = ackermann_msgs::msg::AckermannDriveStamped();

		// Fill the header
		message.header.stamp = this->now();
		message.header.frame_id = "base_link";

		// Fill the data
		message.drive.speed = v;
		message.drive.steering_angle = d;

		// Publish
		publisher_->publish(message);
	}

	rclcpp::Publisher<ackermann_msgs::msg::AckermannDriveStamped>::SharedPtr publisher_;
	rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char* argv[])
{
	rclcpp::init(argc, argv);
	rclcpp::spin(std::make_shared<Talker>());
	rclcpp::shutdown();
	return 0;
}
