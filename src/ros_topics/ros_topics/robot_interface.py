import rclpy
from rclpy.node import Node

from std_msgs.msg import Int32
from std_msgs.msg import Int32MultiArray


class RobotInterface(Node):

    def __init__(self):

        super().__init__('robot_interface')

        # --------------------------------
        # SUBSCRIBER: SENSORES
        # --------------------------------

        self.sensors_sub = self.create_subscription(
            Int32MultiArray,
            'robot/sensors',
            self.sensors_callback,
            10
        )

        # --------------------------------
        # SUBSCRIBER: ESTADO
        # --------------------------------

        self.status_sub = self.create_subscription(
            Int32,
            'robot/status',
            self.status_callback,
            10
        )

        # --------------------------------
        # SUBSCRIBER: VELOCIDADES
        # --------------------------------

        self.motor_vel_sub = self.create_subscription(
            Int32MultiArray,
            'robot/motor_vel',
            self.motor_vel_callback,
            10
        )

        self.get_logger().info(
            'Robot Interface iniciado'
        )

    # --------------------------------
    # CALLBACK SENSORES
    # --------------------------------

    def sensors_callback(self, msg):

        sensors = msg.data

        self.get_logger().info(
            f'Sensores: {list(sensors)}'
        )

    # --------------------------------
    # CALLBACK ESTADO
    # --------------------------------

    def status_callback(self, msg):

        if msg.data == 0:
            state = "DETENIDO"

        elif msg.data == 1:
            state = "EN MOVIMIENTO"

        else:
            state = "ESTADO DESCONOCIDO"

        self.get_logger().info(
            f'Robot: {state}'
        )

    # --------------------------------
    # CALLBACK VELOCIDADES
    # --------------------------------

    def motor_vel_callback(self, msg):

        velocidades = msg.data

        self.get_logger().info(
            f'Velocidades: {list(velocidades)}'
        )

def main(args=None):

    rclpy.init(args=args)

    node = RobotInterface()

    try:
        rclpy.spin(node)

    except KeyboardInterrupt:
        pass

    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()