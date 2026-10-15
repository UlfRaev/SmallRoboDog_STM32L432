// file:    adc_mcu_abstraction.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    May 2026
// license: MIT
// brief:

// Includes----------------------------------

#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>

#include "stm32l4xx_hal.h"

#include "adc_mcu_abstraction.h"
#include "mcu_int.h"

// Defines-----------------------------------

#define DEFAULT_ADC_CHL_HDL { 	.ptHAL_ADC_Hdl = NULL, .tBusIdx = -1, .eBusType = Bus_NoType, .u8CntSignificantBit = 0, \
								.i8ADC_Chl = -1, .tfADC_INT_CB = NULL, .bInInterrupt = false  }

// Typedefs----------------------------------

typedef struct ADC_Chl_Hdl_str{
	ADC_HandleTypeDef * ptHAL_ADC_Hdl;
	BusIdx_t tBusIdx;
	Bus_Type_e eBusType;
	uint8_t u8CntSignificantBit;
	int8_t i8ADC_Chl;
	vADC_INT_CB_tf * tfADC_INT_CB;
	volatile bool bInInterrupt;
}ADC_Chl_Hdl_t;


typedef struct ADC_Instance_str{
	const ADC_TypeDef * ptADC_Instance_Hdl;
	ADC_Index_t tADC_Idx;
}ADC_Instance_t;

// Makros------------------------------------


// Static Function Prototypes----------------


// Static Global Variables-------------------

static ADC_Instance_t m_atADC_InstanceTbl[ ] = {
#ifdef ADC1
		{ .ptADC_Instance_Hdl = ADC1, .tADC_Idx = -1 },
#endif
#ifdef ADC2
		{ .ptADC_Instance_Hdl = ADC2, .tADC_Idx = -1 },
#endif
#ifdef ADC3
		{ .ptADC_Instance_Hdl = ADC3, .tADC_Idx = -1 },
#endif
};


static ADC_Chl_Hdl_t m_atADC_Chl_HdlTbl[ ] = {
#if 1 <= ADC_CNT
		DEFAULT_ADC_CHL_HDL,
#endif
#if 2 <= ADC_CNT
		DEFAULT_ADC_CHL_HDL,
#endif
#if 3 <= ADC_CNT
		DEFAULT_ADC_CHL_HDL,
#endif
#if 4 <= ADC_CNT
		DEFAULT_ADC_CHL_HDL,
#endif
#if 5 <= ADC_CNT
		DEFAULT_ADC_CHL_HDL,
#endif
#if 6 <= ADC_CNT
		DEFAULT_ADC_CHL_HDL,
#endif
#if 7 <= ADC_CNT
		DEFAULT_ADC_CHL_HDL,
#endif
#if 8 <= ADC_CNT
		DEFAULT_ADC_CHL_HDL,
#endif
};


// Static Functions--------------------------

static ADC_Instance_t * tFindInstanceHdl( ADC_HandleTypeDef * ptHAL_ADC_Hdl){
	ADC_Instance_t * ptRetVal = NULL;
	uint8_t u8ForIdx = 0;

	for(u8ForIdx = 0; u8ForIdx < (sizeof(m_atADC_InstanceTbl)/sizeof(m_atADC_InstanceTbl[0])); u8ForIdx++){
		if( ptHAL_ADC_Hdl->Instance == m_atADC_InstanceTbl[u8ForIdx].ptADC_Instance_Hdl ){
			ptRetVal = &m_atADC_InstanceTbl[u8ForIdx];
			break;
		}
	}

	return ptRetVal;
}

// Functions---------------------------------

ADC_Index_t tADC_Channel_Init(void * pvTimerHdl, uint8_t u8ADC_Chl, Bus_Type_e eBusType){
	CHECK_ARRAY_HDL_SIZE(ADC_CNT, m_atADC_Chl_HdlTbl);
	ADC_Index_t tRetVal = -1;
	uint8_t u8ForIdx = 0;

	if(NULL != pvTimerHdl && (Bus_Blocking == eBusType || Bus_Interrupt == eBusType) ){
		for(u8ForIdx = 0; u8ForIdx < ADC_CNT; u8ForIdx++ ){
			if(NULL == m_atADC_Chl_HdlTbl[u8ForIdx].ptHAL_ADC_Hdl){
				m_atADC_Chl_HdlTbl[u8ForIdx].eBusType = eBusType;
				m_atADC_Chl_HdlTbl[u8ForIdx].ptHAL_ADC_Hdl = pvTimerHdl;
				m_atADC_Chl_HdlTbl[u8ForIdx].i8ADC_Chl = u8ADC_Chl;

				switch(m_atADC_Chl_HdlTbl[u8ForIdx].ptHAL_ADC_Hdl->Init.Resolution){

				case ADC_RESOLUTION_12B:
					m_atADC_Chl_HdlTbl[u8ForIdx].u8CntSignificantBit = 12;
					break;

				case ADC_RESOLUTION_10B:
					m_atADC_Chl_HdlTbl[u8ForIdx].u8CntSignificantBit = 10;
					break;

				case ADC_RESOLUTION_8B:
					m_atADC_Chl_HdlTbl[u8ForIdx].u8CntSignificantBit = 8;
					break;

				case ADC_RESOLUTION_6B:
					m_atADC_Chl_HdlTbl[u8ForIdx].u8CntSignificantBit = 6;
					break;
				}

				m_atADC_Chl_HdlTbl[u8ForIdx].tBusIdx = tBus_Register(Bus_ADC, u8ForIdx);
				tRetVal = u8ForIdx;
				break;
			}
		}
	}

	return tRetVal;
}

ADC_Result_e eADC_Channel_Config(ADC_Index_t tADC_Idx, ADC_Config_t tADC_config){
	ADC_Result_e eRetVal = ADC_Failed;

	if(-1 != tADC_Idx){
		if(Bus_Interrupt == m_atADC_Chl_HdlTbl[tADC_Idx].eBusType && NULL != tADC_config.tfADC_INT_CB){
			m_atADC_Chl_HdlTbl[tADC_Idx].tfADC_INT_CB = tADC_config.tfADC_INT_CB;
			eRetVal = ADC_Success;
		}
	}

	return eRetVal;
}


ADC_Result_e eADC_RequestValue(ADC_Index_t tADC_Idx){
	ADC_Result_e eRetVal = ADC_Failed;
	ADC_ChannelConfTypeDef tConfig = {0};
	ADC_Instance_t * ptInstanceHdl = NULL;

	if(-1 != tADC_Idx){

		ptInstanceHdl = tFindInstanceHdl(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl);
		if(-1 != ptInstanceHdl->tADC_Idx){
			eRetVal = ADC_Busy;
		}
		else{
			ptInstanceHdl->tADC_Idx = tADC_Idx;

			if(Bus_Blocking == m_atADC_Chl_HdlTbl[tADC_Idx].eBusType){

				// Calculate the Channel Value used by the HAL
				tConfig.Channel = (uint32_t)m_atADC_Chl_HdlTbl[tADC_Idx].i8ADC_Chl * 0x04300000u;
				if (m_atADC_Chl_HdlTbl[tADC_Idx].i8ADC_Chl >= 10){
					tConfig.Channel += 0x00200000u;
				}
				tConfig.Channel += (1u << m_atADC_Chl_HdlTbl[tADC_Idx].i8ADC_Chl);

				tConfig.Rank = ADC_REGULAR_RANK_1;

				// Read the Sampling Time from the corresponding register
				// tConfig.SamplingTime = ADC_SAMPLETIME_810CYCLES_5;
				if(m_atADC_Chl_HdlTbl[tADC_Idx].i8ADC_Chl >= 10){
					tConfig.SamplingTime = m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl->Instance->SMPR2 >> ((m_atADC_Chl_HdlTbl[tADC_Idx].i8ADC_Chl -10) *3);
				}
				else{
					tConfig.SamplingTime = m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl->Instance->SMPR1 >> (m_atADC_Chl_HdlTbl[tADC_Idx].i8ADC_Chl *3);
				}
				tConfig.SamplingTime &= 0x00000007u;

				tConfig.SingleDiff = ADC_SINGLE_ENDED;
				tConfig.OffsetNumber = ADC_OFFSET_NONE;
				tConfig.Offset = 0;
				if ( HAL_OK == HAL_ADC_ConfigChannel(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl, &tConfig) ) {
					HAL_ADC_Start(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl);
					eRetVal = ADC_Success;
				}
			}
			else if(Bus_Interrupt == m_atADC_Chl_HdlTbl[tADC_Idx].eBusType){
				eBus_SetBusy(m_atADC_Chl_HdlTbl[tADC_Idx].tBusIdx);
				HAL_ADC_Start_IT(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl);
				eRetVal = ADC_Success;
			}
		} // end if Instance Handle is free
	}

	return eRetVal;
}


ADC_Result_e eADC_Flush(ADC_Index_t tADC_Idx){
	ADC_Result_e eRetVal = ADC_Failed;
	Bus_Result_e eBusResult = Bus_Failed;

	if(-1 != tADC_Idx && NULL != m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl){
		if(Bus_Blocking == m_atADC_Chl_HdlTbl[tADC_Idx].eBusType){
			eBusResult = Bus_Success;
		}
		else if(Bus_Interrupt == m_atADC_Chl_HdlTbl[tADC_Idx].eBusType){
			eBusResult = eBus_Hold(m_atADC_Chl_HdlTbl[tADC_Idx].tBusIdx);
		}

		if(Bus_Success == eBusResult){
			eRetVal = ADC_Success;
		}
		else if(Bus_Timeout == eBusResult){
			eRetVal = ADC_Timeout;
		}
	}

	return eRetVal;
}


ADC_Result_e eADC_GetValue(ADC_Index_t tADC_Idx, ADC_Value_t * tADC_Value){
	ADC_Result_e eRetVal = ADC_Failed;
	uint32_t u32ADC_Val = 0;
	ADC_Instance_t * ptInstanceHdl = NULL;

	if(-1 != tADC_Idx){

		ptInstanceHdl = tFindInstanceHdl(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl);
		if(tADC_Idx != ptInstanceHdl->tADC_Idx){
			eRetVal = ADC_Busy;
		}
		else{
			if(Bus_Blocking == m_atADC_Chl_HdlTbl[tADC_Idx].eBusType){
				HAL_ADC_PollForConversion(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl, 100);
				u32ADC_Val = HAL_ADC_GetValue(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl);
				HAL_ADC_Stop(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl);
				eRetVal = ADC_Success;
			}
			else if(Bus_Interrupt == m_atADC_Chl_HdlTbl[tADC_Idx].eBusType){

				if(!m_atADC_Chl_HdlTbl[tADC_Idx].bInInterrupt){
					eRetVal = eADC_Flush(tADC_Idx);
				}

				if(ADC_Success == eRetVal){
					u32ADC_Val = HAL_ADC_GetValue(m_atADC_Chl_HdlTbl[tADC_Idx].ptHAL_ADC_Hdl);
				}
			}
			ptInstanceHdl->tADC_Idx = -1;
		}

		tADC_Value->Data_u.u32 = 0;
		if(ADC_Success == eRetVal){
			if( 32 >= m_atADC_Chl_HdlTbl[tADC_Idx].u8CntSignificantBit && 16 < m_atADC_Chl_HdlTbl[tADC_Idx].u8CntSignificantBit){
				tADC_Value->Data_u.u32 = u32ADC_Val;
			}
			else if(16 >= m_atADC_Chl_HdlTbl[tADC_Idx].u8CntSignificantBit && 8 < m_atADC_Chl_HdlTbl[tADC_Idx].u8CntSignificantBit){
				tADC_Value->Data_u.u16 = u32ADC_Val;
			}
			else if(8 >= m_atADC_Chl_HdlTbl[tADC_Idx].u8CntSignificantBit && 0 < m_atADC_Chl_HdlTbl[tADC_Idx].u8CntSignificantBit){
				tADC_Value->Data_u.u8 = u32ADC_Val;
			}
			tADC_Value->u8CntSignificantBit = m_atADC_Chl_HdlTbl[tADC_Idx].u8CntSignificantBit;
		}
		else{
			tADC_Value->u8CntSignificantBit = 0;
		}
	}

	return eRetVal;
}


// Interrupt Callbacks-----------------------
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef * ptHAL_ADC_Hdl){
	ADC_Instance_t * ptInstanceHdl = NULL;

	// Find the ADC_Idx
	ptInstanceHdl = tFindInstanceHdl(ptHAL_ADC_Hdl);
	if(-1 != ptInstanceHdl->tADC_Idx){
		m_atADC_Chl_HdlTbl[ptInstanceHdl->tADC_Idx].bInInterrupt = true;
		if(NULL != m_atADC_Chl_HdlTbl[ptInstanceHdl->tADC_Idx].tfADC_INT_CB){
			m_atADC_Chl_HdlTbl[ptInstanceHdl->tADC_Idx].tfADC_INT_CB(ptInstanceHdl->tADC_Idx);
		}
		eBus_HandleINT(m_atADC_Chl_HdlTbl[ptInstanceHdl->tADC_Idx].tBusIdx);
		m_atADC_Chl_HdlTbl[ptInstanceHdl->tADC_Idx].bInInterrupt = false;
	}

}


// EOF
