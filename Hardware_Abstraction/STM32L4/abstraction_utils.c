// file:    abstraction_utils.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    April 2026
// license: MIT
// brief:


// Includes----------------------------------

#include "abstraction_utils.h"

#include "stm32l4xx_hal.h"

#if RTOS

#if FREERTOS
#include "FreeRTOS.h"
#include "task.h"
#else
#error "NO RTOS defined"
#endif

#endif



// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Static Function Prototypes----------------


// Static Global Variables-------------------


// Static Functions--------------------------


// Functions---------------------------------

Utility_Result_e eDelay(uint32_t u32Milliseconds){
	Utility_Result_e eRetVal = Utility_Failed;

#ifdef BAREMETAL
		HAL_Delay(u32Milliseconds);
		eRetVal = Utility_Success;
#else
#if FREERTOS
		vTaskDelay(u32Milliseconds);
		eRetVal = Utility_Success;
#endif
#endif
	return eRetVal;
}

// EOF

