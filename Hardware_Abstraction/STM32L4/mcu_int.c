// file:    mcu_int.c
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:


// Includes----------------------------------

#include "mcu_int.h"

#include "stm32l4xx_hal.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Static Function Prototypes----------------


// Static Global Variables-------------------


// Static Functions--------------------------


// Functions---------------------------------
/**
  * @brief This function handles EXTI line0 interrupt.
  */
void EXTI0_IRQHandler(void)
{

	vGPIO_INT_Handler(EXTI_0_IDX);

}

/**
  * @brief This function handles EXTI line1 interrupt.
  */
void EXTI1_IRQHandler(void)
{

	vGPIO_INT_Handler(EXTI_1_IDX);

}

/**
  * @brief This function handles EXTI line2 interrupt.
  */
void EXTI2_IRQHandler(void)
{

	vGPIO_INT_Handler(EXTI_2_IDX);

}

/**
  * @brief This function handles EXTI line3 interrupt.
  */
void EXTI3_IRQHandler(void)
{

	vGPIO_INT_Handler(EXTI_3_IDX);

}

/**
  * @brief This function handles EXTI line4 interrupt.
  */
void EXTI4_IRQHandler(void)
{

	vGPIO_INT_Handler(EXTI_4_IDX);

}

/**
  * @brief This function handles EXTI line[9:5] interrupts.
  */
void EXTI9_5_IRQHandler(void)
{

	vGPIO_INT_Handler(EXTI_5_9_IDX);

}

/**
  * @brief This function handles EXTI line[15:10] interrupts.
  */
void EXTI15_10_IRQHandler(void)
{

	vGPIO_INT_Handler(EXTI_10_15_IDX);

}



// EOF
