#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from ackermann_msgs.msg import AckermannDriveStamped


class Talker(Node):
    def __init__(self):
        super().__init__("talker")

        # Create publisher
        self.publisher_ = self.create_publisher(AckermannDriveStamped, 'drive', 10)

        # Declare parameters
        self.declare_parameter("v", 0.0)
        self.declare_parameter("d", 0.0)

        # Initialize timer
        self.timer = self.create_timer(0.01, self.timer_callback)

    def timer_callback(self):
        v = self.get_parameter("v").value
        d = self.get_parameter("d").value

        self.get_logger().info(f'v: {v}, d: {d}')

        msg = AckermannDriveStamped()

        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = 'base_link'

        msg.drive.speed = v
        msg.drive.steering_angle = d

        self.publisher_.publish(msg)


def main(args=None):
    rclpy.init(args=args)
    talker = Talker()
    rclpy.spin(talker)


if __name__ == '__main__':
    main()
