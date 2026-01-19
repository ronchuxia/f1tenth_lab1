#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from ackermann_msgs.msg import AckermannDriveStamped


class Relay(Node):
    def __init__(self):
        super().__init__("relay")
        self.subscription = self.create_subscription(
            AckermannDriveStamped,
            'drive',
            self.drive_callback,
            10
        )
        self.publisher = self.create_publisher(
            AckermannDriveStamped,
            "drive_relay",
            10
        )

    def drive_callback(self, msg):
        v = msg.drive.speed
        d = msg.drive.steering_angle

        self.get_logger().info(f'relay_v: {v*3}, relay_d: {d*3}')

        relay_msg = AckermannDriveStamped()
        relay_msg.header.stamp = self.get_clock().now().to_msg()
        relay_msg.header.frame_id = 'base_link'
        relay_msg.drive.speed = v * 3
        relay_msg.drive.steering_angle = d * 3
        self.publisher.publish(msg)
        

def main(args=None):
    rclpy.init(args=args)
    relay = Relay()
    rclpy.spin(relay)


if __name__ == "__main__":
    main()