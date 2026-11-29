#ifndef COMUNICATION_H
#define COMUNICATION_H

#include <Arduino.h>
#include "Control.h"
#include "Motor.h"
#include "Sensores.h"

#include <micro_ros_platformio.h>

#include <rcl/rcl.h>
#include <rclc/rclc.h>

#include <std_msgs/msg/int32.h>
#include <std_msgs/msg/int32_multi_array.h>


void microROS_init();
void microROS_spin(Control* control, Motor* motores, Sensores* sensores);


#endif