// file:    bus_utils.c
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    April 2026
// license: MIT
// brief:

// Includes----------------------------------
#include "bus_utils.h"

#include "stm32l4xx_hal.h"

#include <stdbool.h>

// Defines-----------------------------------
#define HDL_DEFAULT { .bTxRx = false}

#define BUS_TIMEOUT 500

// Typedefs----------------------------------

typedef enum{
	Bus_Idle,
	Bus_Hold,
	Bus_IntFirst
}Bus_State_e;

typedef struct Bus_Hdl_str{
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
	Bus_Result_e eRetVal = Bus_Failed;

	m_atHdlTbl[tBusDstIdx].bTxRx = true;

	return eRetVal;
}

Bus_Result_e eBus_HandleINT(BusIdx_t tBusDstIdx){
	Bus_Result_e eRetVal = Bus_Failed;

	if(m_atHdlTbl[tBusDstIdx].bTxRx){
		m_atHdlTbl[tBusDstIdx].bTxRx = false;
		eRetVal = Bus_Success;
	}

	return eRetVal;
}



Bus_Result_e eBus_Hold(BusIdx_t tBusDstIdx){
	Bus_Result_e eRetVal = Bus_Success;

	uint32_t u32TimeOut = HAL_GetTick() + BUS_TIMEOUT;
	uint32_t u32StartTick = HAL_GetTick();

	while(m_atHdlTbl[tBusDstIdx].bTxRx && Bus_Success == eRetVal){
		//if( u32TimeOut == HAL_GetTick() ){
		if( (HAL_GetTick() - u32StartTick) >= BUS_TIMEOUT ){
			eRetVal = Bus_Timeout;
			break;
		}
	}

	m_atHdlTbl[tBusDstIdx].bTxRx = false;
	return eRetVal;
}


// EOF
