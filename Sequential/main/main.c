#include <stdio.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_system.h"
#include "esp_task_wdt.h"
#include "esp_log.h"
#include "Switch.h"
#include "Clock.h"
#include "UART.h"

void app_main(void)
{   
    UART_init();
    esp_log_level_set("*", ESP_LOG_NONE);
    Switch_Init();

    esp_task_wdt_config_t wdt_config = {
        .timeout_ms = 2000, // Set timeout to 2000 ms
        .idle_core_mask = 0, // Monitor all cores
        .trigger_panic = false // Disable panic on timeout
    };
    esp_task_wdt_init(&wdt_config);

    uint32_t old_state = 0;
    while(1){
        uint32_t switch_state = Switch_Read();
        Clock_Delay(10); //Debounce switch

        if(switch_state != 0 && old_state == 0) {
            old_state = switch_state;
            //UART_outSwitchState(switch_state);
            char out  = 0x6A + switch_state; //Convert to char (k or l)
            UART_outChar(&out);    

            //wait for release
            while(Switch_Read() != 0) Clock_Delay(10);
            Clock_Delay(10);
            old_state = 0;
        }
    }
}