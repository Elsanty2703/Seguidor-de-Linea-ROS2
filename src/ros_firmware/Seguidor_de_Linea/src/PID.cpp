#include "PID.h"

void PID_init(PID* pid, float Kp, float Ki, float Kd) {
    
    pid->type = P;
    pid->enabled = false;
    pid->ready = false;

    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;

    pid->Error = 0;
    pid->lastError = 0;
    pid->output = 0;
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

    if (!pid->enabled || pid->ready) {
        return;
    }

    switch (pid->type) {

        // Estado proporcional
        case P:

            pid->sampleError = pid->Error;

            pid->pTerm = pid->Kp * pid->sampleError;

            pid->type = I;

            break;


        // Estado integral
        case I:

            pid->integral += pid->sampleError * pid->Ts;

            pid->iTerm = pid->Ki * pid->integral;

            // Limitar el término integral
            pid->iTerm = constrain(pid->iTerm, -255.0f, 255.0f);

            pid->type = D;

            break;


        // Estado derivativo
        case D: {

            float derivative =
                (pid->sampleError - pid->lastError) / pid->Ts;

            pid->dTerm = pid->Kd * derivative;

            // Sumar los tres términos
            float control =
                pid->pTerm + pid->iTerm + pid->dTerm;

            // Limitar salida del controlador
            pid->output = constrain(
                (int)roundf(control),
                -255,
                255
            );

            // Guardar error para la siguiente iteración
            pid->lastError = pid->sampleError;

            // Reiniciar la máquina de estados
            pid->type = P;

            // Resultado disponible
            pid->ready = true;

            break;
        }

        default:

            pid->type = P;

            break;
    }
}