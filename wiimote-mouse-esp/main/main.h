#ifndef WIIMOTE_MAIN
#define WIIMOTE_MAIN

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

typedef struct {
    float gy;
    float gz;
} cont_gyro_data;

extern QueueHandle_t gyro_q;

void uart_tx_task();

#endif
