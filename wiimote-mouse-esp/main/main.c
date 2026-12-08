// Example file - Public Domain
// Need help? http://bit.ly/bluepad32-help

#include <stdlib.h>

#include <btstack_port_esp32.h>
#include <btstack_run_loop.h>
#include <btstack_stdio_esp32.h>
#include <hci_dump.h>
#include <hci_dump_embedded_stdout.h>
#include <uni.h>

#include "sdkconfig.h"
#include "main.h"
#include "driver/uart.h"

// Sanity check
#ifndef CONFIG_BLUEPAD32_PLATFORM_CUSTOM
#error "Must use BLUEPAD32_PLATFORM_CUSTOM"
#endif

#define GYRO_QUEUE_LEN 1
#define UART_NUM UART_NUM_2
#define UART_TX_PIN 17
#define UART_BAUD 115200

// Defined in my_platform.c
struct uni_platform* get_my_platform(void);

QueueHandle_t gyro_q;

int app_main(void) {

    // setup UART
    const uart_config_t uart_conf = {
        .baud_rate = UART_BAUD,
        .data_bits  = UART_DATA_8_BITS,
        .parity     = UART_PARITY_DISABLE,
        .stop_bits  = UART_STOP_BITS_1,
        .flow_ctrl  = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(UART_NUM, 256, 1024, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_NUM, &uart_conf));
    ESP_ERROR_CHECK(uart_set_pin(UART_NUM, UART_TX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    
    gyro_q = xQueueCreate(GYRO_QUEUE_LEN, sizeof(cont_gyro_data));

    // assume bluepad is on core 0
    xTaskCreatePinnedToCore(uart_tx_task, "gyro_uart_tx", 4096, NULL, 5, NULL, 1);
    
    // If you enable HCI Dump better to disable "Bluepad32 USB Console" from "idf.py menuconfig".
    // hci_dump_init(hci_dump_embedded_stdout_get_instance());

    // Don't use BTstack buffered UART. It conflicts with the console.
#ifdef CONFIG_ESP_CONSOLE_UART
#ifndef CONFIG_BLUEPAD32_USB_CONSOLE_ENABLE
    btstack_stdio_init();
#endif  // CONFIG_BLUEPAD32_USB_CONSOLE_ENABLE
#endif  // CONFIG_ESP_CONSOLE_UART

    // Configure BTstack for ESP32 VHCI Controller
    btstack_init();

    // Must be called before uni_init()
    uni_platform_set_custom(get_my_platform());

    // Init Bluepad32.
    uni_init(0 /* argc */, NULL /* argv */);

    // Does not return.
    btstack_run_loop_execute();

    return 0;
}

void uart_tx_task()
{
    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(20)); // 20 ms max
        cont_gyro_data gyro_data;
        
        if(xQueueReceive(gyro_q, &gyro_data, portMAX_DELAY) == pdPASS)
        {
            logi("gy: %.2f, gz: %.2f\n", gyro_data.gy, gyro_data.gz);
            uart_write_bytes(UART_NUM, &gyro_data, sizeof(cont_gyro_data));
        }
    }
}
