#include "Comunication.h"

// ------------------------------
// VARIABLES MICRO-ROS
// ------------------------------

rcl_node_t node;
rclc_support_t support;
rcl_allocator_t allocator;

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
// MEMORIA DE LOS MENSAJES
// ------------------------------

int32_t sensors_data[6] = {0};
int32_t motor_vel_data[2] = {0};

// ------------------------------
// TEMPORIZACIÓN
// ------------------------------

unsigned long last_publish = 0;
const unsigned long publish_interval = 100;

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

    // Configurar mensaje de sensores
    sensors_msg.data.data = sensors_data;
    sensors_msg.data.size = 6;
    sensors_msg.data.capacity = 6;

    // Configurar mensaje de velocidades
    motor_vel_msg.data.data = motor_vel_data;
    motor_vel_msg.data.size = 2;
    motor_vel_msg.data.capacity = 2;

    // --------------------------
    // PUBLISHER SENSORS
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
    // PUBLISHER MOTOR VELOCITY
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
    // PUBLISHER STATUS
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
}

// ------------------------------
// PUBLICAR INFORMACIÓN DEL ROBOT
// ------------------------------

void microROS_spin(Control* control,  Motor* motores, Sensores* sensores) {

    // Publicar cada 50 ms (20 Hz)
    if (millis() - last_publish < publish_interval) {
        return;
    }

    last_publish = millis();

    // --------------------------
    // SENSORES
    // --------------------------

    for (int i = 0; i < 6; i++) {
        sensors_data[i] = sensores->sensorValues[i];
    }

    rcl_ret_t ret_sensors = rcl_publish(
        &sensors_pub,
        &sensors_msg,
        NULL
    );

    // --------------------------
    // VELOCIDADES DE MOTORES
    // --------------------------

    motor_vel_data[0] = motores[0].PWM;
    motor_vel_data[1] = motores[1].PWM;

    rcl_ret_t ret_motor_vel = rcl_publish(
        &motor_vel_pub,
        &motor_vel_msg,
        NULL
    );

    // --------------------------
    // ESTADO DEL ROBOT
    // --------------------------

    status_msg.data = Control_getStart(control) ? 1 : 0;

    rcl_ret_t ret_status = rcl_publish(
        &status_pub,
        &status_msg,
        NULL
    );

    // Reservado para manejo de errores
    (void)ret_sensors;
    (void)ret_motor_vel;
    (void)ret_status;
}