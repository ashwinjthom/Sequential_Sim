#include "driver/uart.h"
#include "UART.h"

#define UART_PORT_NUM 0
#define UART_BAUD_RATE 115200
#define UART_BUF_SIZE (1024 * 2)

//QueueHandle_t uart_queue;

void UART_init(void) {
    uart_config_t uart_config = {
        .baud_rate = UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    
    uart_param_config(UART_PORT_NUM, &uart_config);
    uart_set_pin(UART_PORT_NUM, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, 
                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    ESP_ERROR_CHECK(uart_driver_install(UART_PORT_NUM, UART_BUF_SIZE * 2, 0, 0, NULL, 0));
}

void UART_outSwitchState(uint32_t state) {
    char buffer[20];
    int len = snprintf(buffer, sizeof(buffer), "Switch: %lu\n", state);
    uart_write_bytes(UART_PORT_NUM, buffer, len);
}

void UART_outChar(const char* c) {
    uart_write_bytes(UART_PORT_NUM, c, 1);
}