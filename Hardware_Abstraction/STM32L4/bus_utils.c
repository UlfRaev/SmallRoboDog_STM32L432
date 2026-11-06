// file:    bus_utils.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    April 2026
// license: MIT
// brief:

// Includes----------------------------------

#include <stdbool.h>

#include "stm32l4xx_hal.h"

#include "bus_utils.h"

#if RTOS

#if FREERTOS
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"
#else
#error "NO RTOS defined"
#endif

#endif

// Defines-----------------------------------

#if BAREMETAL

#define HDL_DEFAULT { .bTxRx = false}

#elif RTOS

#if FREERTOS

	#define HDL_DEFAULT { .bTxRx = false, .tWaitingTaskHdl = NULL}

#endif

#endif



#define BUS_TIMEOUT 500

// Typedefs----------------------------------

typedef enum{
	Bus_Idle,
	Bus_Hold,
	Bus_IntFirst
}Bus_State_e;

typedef struct Bus_Hdl_str{

#ifdef RTOS

#ifdef FREERTOS
	volatile TaskHandle_t tWaitingTaskHdl;
#endif

#endif

	volatile bool bTxRx;				// Is an communication ongoing
}Bus_Hdl_t;

// Makros------------------------------------


// Static Function Prototypes----------------


// Static Global Variables-------------------
static Bus_Hdl_t m_atHdlTbl[ ] = {
#if 1 <= BUS_CNT
		HDL_DEFAULT,
#endif
#if 2 <= BUS_CNT
		HDL_DEFAULT,
#endif
#if 3 <= BUS_CNT
		HDL_DEFAULT
#endif
};

static BusIdx_t m_tBusCnt = 0;


// Static Functions--------------------------


// Functions---------------------------------
BusIdx_t tBus_Register(Bus_Protocoll_e eBusProtocoll, BusIdx_t tBusSrcIdx){
	CHECK_ARRAY_HDL_SIZE(BUS_CNT, m_atHdlTbl);
	BusIdx_t tRetVal = -1;

	if( BUS_CNT >= (m_tBusCnt +1) ){
		tRetVal = eBusProtocoll + tBusSrcIdx;
	}

	return tRetVal;
}


Bus_Result_e eBus_SetBusy(BusIdx_t tBusDstIdx){
	m_atHdlTbl[tBusDstIdx].bTxRx = true;

#ifdef RTOS

#ifdef FREERTOS
	m_atHdlTbl[tBusDstIdx].tWaitingTaskHdl = xTaskGetCurrentTaskHandle( );
#endif

#endif

	return Bus_Success;
}

Bus_Result_e eBus_HandleINT(BusIdx_t tBusDstIdx){
	Bus_Result_e eRetVal = Bus_Failed;

	if(m_atHdlTbl[tBusDstIdx].bTxRx){
		m_atHdlTbl[tBusDstIdx].bTxRx = false;

#ifdef RTOS

#ifdef FREERTOS
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
		xTaskNotifyFromISR( m_atHdlTbl[tBusDstIdx].tWaitingTaskHdl, (1UL << tBusDstIdx), eSetBits, &xHigherPriorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
#endif

#endif

		eRetVal = Bus_Success;
	}

	return eRetVal;
}



Bus_Result_e eBus_Hold(BusIdx_t tBusDstIdx){
	Bus_Result_e eRetVal = Bus_Success;

#ifdef BAREMETAL
	uint32_t u32TimeOut = HAL_GetTick() + BUS_TIMEOUT;
	uint32_t u32StartTick = HAL_GetTick();

	while(m_atHdlTbl[tBusDstIdx].bTxRx && Bus_Success == eRetVal){
		//if( u32TimeOut == HAL_GetTick() ){
		if( (HAL_GetTick() - u32StartTick) >= BUS_TIMEOUT ){
			eRetVal = Bus_Timeout;
			break;
		}
	}
#else

#ifdef FREERTOS

	while(m_atHdlTbl[tBusDstIdx].bTxRx && Bus_Success == eRetVal){

		if( pdFALSE == xTaskNotifyWait( 0, (1UL << tBusDstIdx), NULL, portMAX_DELAY) ){
			eRetVal = Bus_Timeout;
		}

	}
#endif

#endif

	m_atHdlTbl[tBusDstIdx].bTxRx = false;
	return eRetVal;
}


// EOF
