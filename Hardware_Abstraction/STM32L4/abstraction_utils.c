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


Utility_Result_e eBlockingDelay(uint32_t u32Milliseconds){
	uint32_t u32DelayTicks;
	uint32_t u32TickStart;
	HAL_TickFreqTypeDef tTickFreq = HAL_GetTickFreq();

	switch(tTickFreq){

	case HAL_TICK_FREQ_1KHZ:
		u32DelayTicks = u32Milliseconds;
		break;

	case HAL_TICK_FREQ_10HZ:
		u32DelayTicks = u32Milliseconds/100;
		break;

	case HAL_TICK_FREQ_100HZ:
		u32DelayTicks = u32Milliseconds/10;
		break;
	}

	u32TickStart = HAL_GetTick();

	while ((HAL_GetTick() - u32TickStart) < u32DelayTicks)
	{
	}

	return Utility_Success;
}


uint32_t u32TickGet(void){
	return HAL_GetTick();
}

TickFrequncy_e eTickFrequencyGet(void){
	TickFrequncy_e eRetVal;
	HAL_TickFreqTypeDef tTickFreq = HAL_GetTickFreq();

	switch(tTickFreq){
	case HAL_TICK_FREQ_1KHZ:
		eRetVal = Tick_Freq_1KHZ;
		break;

	case HAL_TICK_FREQ_10HZ:
		eRetVal = Tick_Freq_10HZ;
		break;

	case HAL_TICK_FREQ_100HZ:
		eRetVal = Tick_Freq_100HZ;
		break;

	default:
		eRetVal = Tick_Freq_Undefined;
		break;
	}

	return tTickFreq;
}

// EOF

