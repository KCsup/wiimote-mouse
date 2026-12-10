#ifndef WIIMOTE_MAIN
#define WIIMOTE_MAIN

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

typedef struct {
    float gy;
    float gz;
    uint8_t left_press; // L
    uint8_t right_press; // ZL
    uint8_t middle_press; // left stick pressed, to reset position
    // have receiver track simulated distances, allowing for max
    // or min tracking for rumble
    uint8_t simulated_distance;
} cont_gyro_data;

extern QueueHandle_t gyro_q;

void uart_tx_task();

#endif
