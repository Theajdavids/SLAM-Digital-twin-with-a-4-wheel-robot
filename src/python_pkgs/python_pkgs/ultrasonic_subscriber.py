#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import Float32  # Assuming distance is published as Float32

class UltraSonicSensorSubscriberNode(Node):
    def __init__(self):
        super().__init__("ultrasonic_subscriber")

        # Create subscription to the topic "ultrasonic_distance"
        # The callback will be called whenever a new message is received
        self.ultrasonic_subs_ = self.create_subscription(
            Float32,                       # Message type
            'ultrasonic_distance',          # Topic name
            self.distance_callback,         # Callback function
            10                              # QoS history depth
        )
        self.get_logger().info("Ultrasonic subscriber node started!")

    def distance_callback(self, msg):
        distance = msg.data
        self.get_logger().info(f"Received distance: {distance:.2f} meters")


def main(args=None):
    rclpy.init(args=args)
    node = UltraSonicSensorSubscriberNode()
    rclpy.spin(node)
    rclpy.shutdown()


if __name__ == "__main__":
    main()
