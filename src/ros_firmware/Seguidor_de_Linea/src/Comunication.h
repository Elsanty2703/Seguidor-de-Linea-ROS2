#ifndef COMUNICATION_H
#define COMUNICATION_H

#include <Arduino.h>

void microROS_init();
void microROS_loop();

void publish_sensors(int32_t data[6]);
void publish_motor_vel(int32_t A, int32_t B);
void publish_status(int32_t status);

void Serial_print(int message);

#endif