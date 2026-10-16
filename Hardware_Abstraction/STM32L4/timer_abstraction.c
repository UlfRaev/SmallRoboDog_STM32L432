// file:    timer_abstraction.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    April 2026
// license: MIT
// brief:
// Note:	The overall goal is to overhaul the timer_abstraction to be based on a
//			complete new own implementation.

// Includes----------------------------------
#include "timer_abstraction.h"

#include "stm32l4xx_hal.h"

#include "stdbool.h"

// Defines-----------------------------------


// Typedefs----------------------------------

typedef enum{
	Timer_NoConfig,
	Timer_Ready,
	Timer_BusyTiming,
	Timer_BusyPWM,
}TimerStates_e;


typedef enum{
	PWM_NotAvailable,
	PWM_Ready,
	PWM_NotInit
}PWM_States_e;

struct Timer_Hdl_str;

typedef struct PWM_Hdl_str{
	PWM_States_e ePWMstate;
}PWM_Hdl_t;

typedef struct Timer_Hdl_str{
	const TIM_TypeDef * cptTimerPeripheral;
	TIM_HandleTypeDef * ptHALTimerHdl;
	vTimer_INT_CB_tf * tfTimer_INT_CB;
	Bus_Type_e eBusType;

	TimerStates_e eTimerState;

	const uint8_t cu8TimerResulution;

	const uint8_t cu8PWMChannelCnt;
	PWM_Hdl_t atPWM_Hdl_CH[6];
}Timer_Hdl_t;

// Makros------------------------------------


// Static Function Prototypes----------------
static Timer_Index_t m_tTimerFindHdl(TIM_HandleTypeDef * ptHALTimerHdl);


// Static Global Variables-------------------

// Note: This Table is entirely dependent on the MCU Family used.
// Please refer to the Application AN4013 provided by ST
static Timer_Hdl_t m_atTimerHdl[ ] = {

// Advanced Timer:
#ifdef TIM1
		{ 	.cptTimerPeripheral = TIM1, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 6,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit} }
		},
#endif
#ifdef TIM8
		{ 	.cptTimerPeripheral = TIM8, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 6,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit} }
		},
#endif

// General propose 32 Bit:
#ifdef TIM2
		{ 	.cptTimerPeripheral = TIM2, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 32, .cu8PWMChannelCnt = 4,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif
#ifdef TIM5
		{ 	.cptTimerPeripheral = TIM5, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 32, .cu8PWMChannelCnt = 4,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif

// General propose 16 Bit:
#ifdef TIM3
		{ 	.cptTimerPeripheral = TIM3, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 4,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif
#ifdef TIM4
		{ 	.cptTimerPeripheral = TIM4, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 4,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif

// Basic
#ifdef TIM6
		{ 	.cptTimerPeripheral = TIM6, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 0,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif
#ifdef TIM7
		{ 	.cptTimerPeripheral = TIM7, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 0,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif

// 2 Channel with complimentary Output
#ifdef TIM15
		{ 	.cptTimerPeripheral = TIM15, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 2,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif

// 1 Channel with complimentary Output
#ifdef TIM16
		{ 	.cptTimerPeripheral = TIM16, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 1,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif
#ifdef TIM17
		{ 	.cptTimerPeripheral = TIM17, .ptHALTimerHdl = NULL, .tfTimer_INT_CB = NULL,
			.eBusType = Bus_NoType, .eTimerState = Timer_NoConfig, .cu8TimerResulution = 16, .cu8PWMChannelCnt = 1,
			.atPWM_Hdl_CH = { {.ePWMstate = PWM_NotInit}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable}, {.ePWMstate = PWM_NotAvailable} }
		},
#endif

};


// Static Functions--------------------------

static Timer_Index_t m_tTimerFindHdl(TIM_HandleTypeDef * ptHALTimerHdl){
	Timer_Index_t tForIdx = 0;
	bool bFound = false;

	for(tForIdx = 0; tForIdx < sizeof(m_atTimerHdl)/sizeof(m_atTimerHdl[0]); tForIdx++){
		if(ptHALTimerHdl == m_atTimerHdl[tForIdx].ptHALTimerHdl){
			bFound = true;
			break;
		}
	}

	return (bFound?(tForIdx):(-1));
}

// Functions---------------------------------


Timer_Index_t tTimer_Init(void * pvTimerHdl, Bus_Type_e eBusType){
	Timer_Index_t tRetVal = -1;
	TIM_HandleTypeDef * ptHALTimerHdl = pvTimerHdl;

	uint8_t u8ForIdx = 0;

	if(NULL != ptHALTimerHdl){

		for(u8ForIdx = 0; u8ForIdx < ( sizeof(m_atTimerHdl)/sizeof(m_atTimerHdl[0]) ); u8ForIdx++){
			if(ptHALTimerHdl->Instance == m_atTimerHdl[u8ForIdx].cptTimerPeripheral){
				if(NULL == m_atTimerHdl[u8ForIdx].ptHALTimerHdl){
					m_atTimerHdl[u8ForIdx].ptHALTimerHdl = ptHALTimerHdl;
					m_atTimerHdl[u8ForIdx].eBusType = eBusType;

					tRetVal = u8ForIdx;
				}
				break;
			}
		}
	}

	return tRetVal;
}

Timer_Features_t tTimer_FeaturesGet(Timer_Index_t tTimerIdx){
	// Timer 2, 3, 6, 7 are sourced by APB1
	// Timer 1, 15, 16 are sourced by APB2
	// Timer 8, 17 are sourced by APB2
	Timer_Features_t tRetVal = { .u32SourceFrequency = 0, .u8PWMChlCnt = 0, .u8TimerResulution = 0};

	if(-1 != tTimerIdx){
		tRetVal.u8PWMChlCnt = m_atTimerHdl[tTimerIdx].cu8PWMChannelCnt;
		tRetVal.u8TimerResulution = m_atTimerHdl[tTimerIdx].cu8TimerResulution;

		switch( (uint32_t)m_atTimerHdl[tTimerIdx].cptTimerPeripheral){

		case (uint32_t)TIM2:
#ifdef TIM3
		case (uint32_t)TIM3:
#endif
#ifdef TIM6
		case (uint32_t)TIM6:
#endif
#ifdef TIM7
		case (uint32_t)TIM7:
#endif
			tRetVal.u32SourceFrequency = HAL_RCC_GetPCLK1Freq();
			break;

		case (uint32_t)TIM1:
#ifdef TIM8
		case (uint32_t)TIM8:
#endif
#ifdef TIM15
		case (uint32_t)TIM15:
#endif
#ifdef TIM16
		case (uint32_t)TIM16:
#endif
#ifdef TIM17
		case (uint32_t)TIM17:
#endif
			tRetVal.u32SourceFrequency = HAL_RCC_GetPCLK2Freq();
			break;

		}
	}

	return tRetVal;
}

Timer_Result_e eTimer_Config(Timer_Index_t tTimerIdx, TimerConfig_t tTimerConfig){
	Timer_Result_e eRetVal = Timer_Failed;
	uint32_t u32MaxValue = 0;
	bool bOverwriteInit = false;

	HAL_StatusTypeDef eHalRet = HAL_ERROR;

	if(-1 != tTimerIdx && Timer_BusyTiming != m_atTimerHdl[tTimerIdx].eTimerState && Timer_BusyPWM != m_atTimerHdl[tTimerIdx].eTimerState ){

		if(16 == m_atTimerHdl[tTimerIdx].cu8TimerResulution){
			u32MaxValue = 0xFFFFu;
		}
		else if(32 == m_atTimerHdl[tTimerIdx].cu8TimerResulution){
			u32MaxValue = 0xFFFFFFFFu;
		}

		if(tTimerConfig.u32Prescaler <= 0xFFFFu && tTimerConfig.u32AutoReloadRegister <= u32MaxValue){

			if(Timer_CountUp == tTimerConfig.eTimerCountType){
				m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Init.CounterMode = TIM_COUNTERMODE_UP;
				bOverwriteInit = true;
			}
			else if(Timer_CountDown == tTimerConfig.eTimerCountType){

				if( TIM1 == m_atTimerHdl[tTimerIdx].cptTimerPeripheral
#ifdef TIM8
					|| TIM8 == m_atTimerHdl[tTimerIdx].cptTimerPeripheral
#endif
#ifdef TIM2
					|| TIM2 == m_atTimerHdl[tTimerIdx].cptTimerPeripheral
#endif
#ifdef TIM5
					|| TIM5 == m_atTimerHdl[tTimerIdx].cptTimerPeripheral
#endif
#ifdef TIM3
					|| TIM3 == m_atTimerHdl[tTimerIdx].cptTimerPeripheral
#endif
#ifdef TIM4
					|| TIM4 == m_atTimerHdl[tTimerIdx].cptTimerPeripheral
#endif
				){
					m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Init.CounterMode = TIM_COUNTERMODE_DOWN;
					bOverwriteInit = true;
				}

			}

			m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Init.Prescaler = tTimerConfig.u32Prescaler;
			m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Init.Period = tTimerConfig.u32AutoReloadRegister;

			if(bOverwriteInit){
				eHalRet = HAL_TIM_Base_Init(m_atTimerHdl[tTimerIdx].ptHALTimerHdl);
				m_atTimerHdl[tTimerIdx].tfTimer_INT_CB = tTimerConfig.tfTimer_INT_CB;
				m_atTimerHdl[tTimerIdx].eTimerState = Timer_Ready;
			}
		}
	}

	if(HAL_OK == eHalRet){
		eRetVal = Timer_Success;
	}

	return eRetVal;
}

Timer_Result_e eTimer_Delay(Timer_Index_t tTimerIdx, Timer_TimeBase_e tTimeBase, uint32_t u32Delay){
	Timer_Result_e eRetVal = Timer_Failed;

	return eRetVal;
}


Timer_Result_e eTimer_Start(Timer_Index_t tTimerIdx){
	Timer_Result_e eRetVal = Timer_Failed;
	HAL_StatusTypeDef tHalRet = HAL_ERROR;

	if(-1 != tTimerIdx && Timer_Ready == m_atTimerHdl[tTimerIdx].eTimerState ){

		switch(m_atTimerHdl[tTimerIdx].eBusType){

		case Bus_Blocking:
			tHalRet = HAL_TIM_Base_Start(m_atTimerHdl[tTimerIdx].ptHALTimerHdl);
			break;

		case Bus_Interrupt:
			tHalRet = HAL_TIM_Base_Start_IT(m_atTimerHdl[tTimerIdx].ptHALTimerHdl);
			break;

#if 0
		case Bus_DMA:
			tHalRet = HAL_TIM_Base_Start_DMA(m_atTimerHdl[tTimerIdx].ptHALTimerHdl, );
			break;
#endif

		default:
			tHalRet = HAL_ERROR;
			break;
		}

	}

	if(HAL_OK == tHalRet){
		m_atTimerHdl[tTimerIdx].eTimerState = Timer_BusyTiming;
		eRetVal = Timer_Success;
	}

	return eRetVal;
}

Timer_Result_e eTimer_Stop(Timer_Index_t tTimerIdx){
	Timer_Result_e eRetVal = Timer_Failed;
	HAL_StatusTypeDef tHalRet = HAL_ERROR;

	if(-1 != tTimerIdx && Timer_BusyTiming == m_atTimerHdl[tTimerIdx].eTimerState){
		switch(m_atTimerHdl[tTimerIdx].eBusType){

		case Bus_Blocking:
			tHalRet = HAL_TIM_Base_Stop(m_atTimerHdl[tTimerIdx].ptHALTimerHdl);
			break;

		case Bus_Interrupt:
			tHalRet = HAL_TIM_Base_Stop_IT(m_atTimerHdl[tTimerIdx].ptHALTimerHdl);
			break;

#if 0
		case Bus_DMA:
			tHalRet = HAL_TIM_Base_Stop_DMA(m_atTimerHdl[tTimerIdx].ptHALTimerHdl);
			break;
#endif

		default:
			tHalRet = HAL_ERROR;
			break;
		}
	}

	if(HAL_OK == tHalRet){
		m_atTimerHdl[tTimerIdx].eTimerState = Timer_Ready;
		eRetVal = Timer_Success;
	}

	return eRetVal;
}

Timer_Result_e eTimer_Reset(Timer_Index_t tTimerIdx){
	Timer_Result_e eRetVal = Timer_Failed;

	return eRetVal;
}

uint32_t u32Timer_CountGet(Timer_Index_t tTimerIdx){
	uint32_t u32RetVal = 0;

	if(-1 != tTimerIdx && Timer_BusyTiming == m_atTimerHdl[tTimerIdx].eTimerState){
		u32RetVal = __HAL_TIM_GET_COUNTER(m_atTimerHdl[tTimerIdx].ptHALTimerHdl);
	}

	return u32RetVal;
}


PWM_Index_t tPWM_Init(Timer_Index_t tTimerIdx, uint8_t u8TimerChannel, PWM_Type_e ePWMtype){
	PWM_Index_t tRetVal = -1;
	HAL_StatusTypeDef tHalRet = HAL_ERROR;

	uint32_t u32HALTimerChannel;
	u8TimerChannel -=1;

	if(-1 != tTimerIdx && Timer_Ready == m_atTimerHdl[tTimerIdx].eTimerState){

		if(u8TimerChannel <= m_atTimerHdl[tTimerIdx].cu8PWMChannelCnt && u8TimerChannel >= 0
			&& PWM_NotInit == m_atTimerHdl[tTimerIdx].atPWM_Hdl_CH[u8TimerChannel].ePWMstate){

			u32HALTimerChannel = ( u8TimerChannel ) *4;

			if(PWM_DefaultPin == ePWMtype){
				tHalRet = HAL_TIM_PWM_Start(m_atTimerHdl[tTimerIdx].ptHALTimerHdl, u32HALTimerChannel);
			}
			else{
				tHalRet = HAL_TIMEx_PWMN_Start(m_atTimerHdl[tTimerIdx].ptHALTimerHdl, u32HALTimerChannel);
			}

			if(HAL_OK == tHalRet){
				m_atTimerHdl[tTimerIdx].atPWM_Hdl_CH[u8TimerChannel].ePWMstate = PWM_Ready;
				tRetVal = (tTimerIdx << 8) | u8TimerChannel;
			}
		}
	}

	return tRetVal;
}

Timer_Result_e ePWM_Write(PWM_Index_t tPWMIdx, uint16_t u16PWMValue){
	Timer_Result_e eRetVal = Timer_Failed;
	Timer_Index_t tTimerIdx;
	uint32_t u32HALTimerChannel;

	if(-1 != tPWMIdx){
		tTimerIdx = tPWMIdx >> 8;
		if(Timer_Ready == m_atTimerHdl[tTimerIdx].eTimerState || Timer_BusyPWM == m_atTimerHdl[tTimerIdx].eTimerState) {
			u32HALTimerChannel = (tPWMIdx & 0x000000FFU) *4;

			if(u16PWMValue > m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Instance->ARR){
				u16PWMValue = m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Instance->ARR;
			}
			// PWM Value has to be lower or equal to the maximum Value of the AutoReloadRegister
			// If it is higher, it needs to be capped

			switch(u32HALTimerChannel){
			case TIM_CHANNEL_1:
				m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Instance->CCR1 = u16PWMValue;
				break;

			case TIM_CHANNEL_2:
				m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Instance->CCR2 = u16PWMValue;
				break;

			case TIM_CHANNEL_3:
				m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Instance->CCR3 = u16PWMValue;
				break;

			case TIM_CHANNEL_4:
				m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Instance->CCR4 = u16PWMValue;
				break;

			case TIM_CHANNEL_5:
				m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Instance->CCR5 = u16PWMValue;
				break;

			case TIM_CHANNEL_6:
				m_atTimerHdl[tTimerIdx].ptHALTimerHdl->Instance->CCR6 = u16PWMValue;
				break;
			}

			if(0 == u16PWMValue){
				m_atTimerHdl[tTimerIdx].eTimerState = Timer_Ready;
			}
			else{
				m_atTimerHdl[tTimerIdx].eTimerState = Timer_BusyPWM;
			}
			eRetVal = Timer_Success;
		}

	}

	return eRetVal;
}


/**
  * @brief  Period elapsed callback in non-blocking mode
  * @param  htim TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	// The systick is used by the RTOS and TIM6 is used for the Tick now
	if (htim->Instance == TIM6)
	{
		HAL_IncTick();
	}

	Timer_Index_t tTimerIdx = m_tTimerFindHdl(htim);
	if(-1 != tTimerIdx && NULL != m_atTimerHdl[tTimerIdx].tfTimer_INT_CB){
		m_atTimerHdl[tTimerIdx].tfTimer_INT_CB(tTimerIdx);
	}
}

// EOF
