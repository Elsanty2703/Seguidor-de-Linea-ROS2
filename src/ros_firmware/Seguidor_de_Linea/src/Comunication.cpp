#include <Arduino.h>
#include "Comunication.h"

#include <micro_ros_platformio.h>

#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

#include <std_msgs/msg/int32.h>
#include <std_msgs/msg/int32_multi_array.h>

// ------------------------------
// VARIABLES MICRO-ROS
// ------------------------------

rcl_node_t node;
rclc_support_t support;
rcl_allocator_t allocator;
rclc_executor_t executor;

// ------------------------------
// PUBLISHERS
// ------------------------------

rcl_publisher_t sensors_pub;
rcl_publisher_t motor_vel_pub;
rcl_publisher_t status_pub;

// ------------------------------
// MENSAJES
// ------------------------------

std_msgs__msg__Int32MultiArray sensors_msg;
std_msgs__msg__Int32MultiArray motor_vel_msg;
std_msgs__msg__Int32 status_msg;

// ------------------------------
// DATOS
// ------------------------------

int32_t sensors_data[6] = {0};
int32_t motor_vel_data[2] = {0};

// ------------------------------
// INICIALIZACIÓN MICRO-ROS
// ------------------------------

void microROS_init() {

    Serial.begin(115200);

    set_microros_serial_transports(Serial);

    delay(2000);

    allocator = rcl_get_default_allocator();

    // Inicializar soporte
    rclc_support_init(
        &support,
        0,
        NULL,
        &allocator
    );

    // Crear nodo
    rclc_node_init_default(
        &node,
        "esp32_robot",
        "",
        &support
    );

    // Configurar memoria de sensores
    sensors_msg.data.data = sensors_data;
    sensors_msg.data.size = 6;
    sensors_msg.data.capacity = 6;

    // Configurar memoria de velocidades
    motor_vel_msg.data.data = motor_vel_data;
    motor_vel_msg.data.size = 2;
    motor_vel_msg.data.capacity = 2;

    // --------------------------
    // PUBLISHER SENSORES
    // --------------------------

    rclc_publisher_init_default(
        &sensors_pub,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(
            std_msgs,
            msg,
            Int32MultiArray
        ),
        "robot/sensors"
    );

    // --------------------------
    // PUBLISHER VELOCIDADES
    // --------------------------

    rclc_publisher_init_default(
        &motor_vel_pub,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(
            std_msgs,
            msg,
            Int32MultiArray
        ),
        "robot/motor_vel"
    );

    // --------------------------
    // PUBLISHER ESTADO
    // --------------------------

    rclc_publisher_init_default(
        &status_pub,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(
            std_msgs,
            msg,
            Int32
        ),
        "robot/status"
    );

    Serial.println("Micro-ROS initialized");
}

// ------------------------------
// PUBLICAR SENSORES
// ------------------------------

void publish_sensors(int32_t data[6]) {

    for (int i = 0; i < 6; i++) {
        sensors_data[i] = data[i];
    }

    rcl_publish(
        &sensors_pub,
        &sensors_msg,
        NULL
    );
}

// ------------------------------
// PUBLICAR VELOCIDADES
// ------------------------------

void publish_motor_vel(int32_t left, int32_t right) {

    motor_vel_data[0] = left;
    motor_vel_data[1] = right;

    rcl_publish(
        &motor_vel_pub,
        &motor_vel_msg,
        NULL
    );
}

// ------------------------------
// PUBLICAR ESTADO
// ------------------------------

void publish_status(int32_t status) {

    status_msg.data = status;

    rcl_publish(
        &status_pub,
        &status_msg,
        NULL
    );
}

// ------------------------------
// LOOP MICRO-ROS
// ------------------------------

void microROS_loop() {

    rclc_executor_spin_some(
        &executor,
        RCL_MS_TO_NS(10)
    );

}

// ------------------------------
// SERIAL PRINT
// ------------------------------

void Serial_print(int message) {

    Serial.println(message);
}