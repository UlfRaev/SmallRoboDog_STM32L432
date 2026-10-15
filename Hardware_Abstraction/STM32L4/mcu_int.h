// file:    gpio_mcu_abstraction.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef STM32L4_MCU_INT_H_
#define STM32L4_MCU_INT_H_

// Includes----------------------------------

#include "bus_utils.h"

// Defines-----------------------------------

#define EXTI_0_IDX 0
#define EXTI_1_IDX 1
#define EXTI_2_IDX 2
#define EXTI_3_IDX 3
#define EXTI_4_IDX 4
#define EXTI_5_9_IDX 5
#define EXTI_10_15_IDX 6

#define EXTI_GPIO_CNT 7

// Typedefs----------------------------------


// Makros------------------------------------


// Functions---------------------------------

void vGPIO_INT_Handler(int16_t i16IntIdx);


#endif /* STM32L4_MCU_INT_H_ */

// EOF
