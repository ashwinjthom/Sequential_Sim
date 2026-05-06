/*
 * Switch.h
 * Aswhin Thomas
 * Sequential DIY limit switch handling
 * Created: 2024-06-01
 * Last modified: 2024-06-01
 */

#include <stdio.h>
#include <stdint.h>

//Initialize switch on PB4 and PB5
void Switch_Init(void);

//Read switch state, return as bitfield (bit 0 for PB5, bit 1 for PB4)
uint32_t Switch_Read(void);