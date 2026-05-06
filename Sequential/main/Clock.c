#include "Clock.h"
#include "esp_rom_sys.h"

void Clock_Delay(uint32_t ms)
{
    // Convert milliseconds to ticks
    esp_rom_delay_us(ms * 1000);
}