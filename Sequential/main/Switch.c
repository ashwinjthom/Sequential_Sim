#include <stdint.h>
#include <stdio.h>
#include "Switch.h"
#include "driver/gpio.h"

void Switch_Init(void)
{
    // Initialize switch hardware here

    //Pin 4 limit switch input
    gpio_config_t io_conf = {
    .pin_bit_mask = (1ULL << GPIO_NUM_4), // Bit mask of the pins
    .mode = GPIO_MODE_INPUT,              // Set as input
    .pull_up_en = GPIO_PULLUP_DISABLE,      // Disable pull-up
    .pull_down_en = GPIO_PULLDOWN_ENABLE,  // Enable pull-down
    .intr_type = GPIO_INTR_DISABLE          // Disable interrupts
    };
    gpio_config(&io_conf); // Apply configuration

    //Pin 5 limit switch input
    gpio_config_t io_conf2 = {
    .pin_bit_mask = (1ULL << GPIO_NUM_5), // Bit mask of the pins
    .mode = GPIO_MODE_INPUT,               // Set as input
    .pull_up_en = GPIO_PULLUP_DISABLE,       // Disable pull-up
    .pull_down_en = GPIO_PULLDOWN_ENABLE,  // Enable pull-down
    .intr_type = GPIO_INTR_DISABLE          // Disable interrupts
    };
    gpio_config(&io_conf2); // Apply configuration
}

uint32_t Switch_Read(void)
{
    // Read switch state here
    uint32_t switch_state = 0;

    // Read the state of the limit switch on pin 4 and 5
    switch_state |= gpio_get_level(GPIO_NUM_5) << 1; // Shift pin 5 state to the first bit
    switch_state |= gpio_get_level(GPIO_NUM_4) << 0; // Shift pin 4 state to the first bit

    return switch_state;
}