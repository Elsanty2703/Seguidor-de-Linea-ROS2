#include "PID.h"

void PID_init(PID* pid, float Kp, float Ki, float Kd, float Ts) {

    pid->type = P;

    pid->enabled = false;
    pid->ready = false;

    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;

    pid->Error = 0;
    pid->lastError = 0;

    pid->integral = 0;
    pid->Ts = Ts;

    pid->output = 0;
}

void PID_reset(PID* pid) {

    pid->type = P;

    pid->Error = 0;
    pid->lastError = 0;

    pid->integral = 0;

    pid->output = 0;

    pid->enabled = false;
    pid->ready = false;
}

void PID_setEnabled(PID* pid, bool value) {
    pid->enabled = value;
}

void PID_setReady(PID* pid, bool value) {
    pid->ready = value;
}

bool PID_getEnabled(PID* pid) {
    return pid->enabled;
}

bool PID_getReady(PID* pid) {
    return pid->ready;
}

int PID_getOutput(PID* pid) {
    return pid->output;
}

void PID_calculate(PID* pid) {

    if (pid->ready) {
        return;
    }

    switch (pid->type) {

        case P:

            // Término proporcional
            pid->output = roundf(pid->Kp * pid->Error);

            // Comprobar saturación
            if (pid->output > 255 || pid->output < -255) {

                pid->output = constrain(pid->output, -255, 255);
                // Guardar error anterior
                pid->lastError = pid->Error;
                pid->type = P;
                pid->ready = true;

                break;
            }

            pid->type = I;

            break;


        case I:

            // Acumulación integral discreta
            pid->integral += pid->Error * pid->Ts;

            // Acumular término integral en output
            pid->output += roundf(pid->Ki * pid->integral);

            // Comprobar saturación
            if (pid->output > 255 || pid->output < -255) {

                pid->output = constrain(pid->output, -255, 255);
                
                pid->lastError = pid->Error;
                pid->type = P;
                pid->ready = true;

                break;
            }

            pid->type = D;

            break;


        case D:

            // Término derivativo discreto
            pid->output += roundf(
                pid->Kd * (pid->Error - pid->lastError) / pid->Ts
            );

            // Comprobar saturación
            if (pid->output > 255 || pid->output < -255) {

                pid->output = constrain(pid->output, -255, 255);

            }

            // Guardar error anterior
            pid->lastError = pid->Error;

            // Reiniciar FSM
            pid->type = P;

            // Resultado disponible
            pid->ready = true;

            break;
    }
}
