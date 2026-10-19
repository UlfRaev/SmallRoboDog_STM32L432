// file:    i2c_ctrl_abstraction.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    April 2026
// license: MIT
// brief:

// Includes----------------------------------
#include "i2c_ctrl_abstraction.h"

#include "stm32l4xx_hal.h"

#include <stdbool.h>

// Defines-----------------------------------
#define I2C_HDL_DEFAULT { 	.ptI2C_HAL_Hdl = NULL,				\
							.u16I2CTrgtAddr = INVALID_I2C_ADDR,	\
							.eAddrType = I2C_NoType,			\
							.tBusIdx = -1,						\
							.eBusType = Bus_NoType,				\
							.eDirection = I2C_Tx,				\
							.bStarted = false,					\
							.bRestart = false }

#define I2C_BLOCKING_TIMEOUT 800

// Typedefs----------------------------------

typedef struct I2C_Hdl_str{
	I2C_HandleTypeDef * ptI2C_HAL_Hdl;
	uint16_t u16I2CTrgtAddr;
	I2C_AddrType_e eAddrType;
	BusIdx_t tBusIdx;
	Bus_Type_e eBusType;
	I2C_Direction_e eDirection;
	bool bStarted;

	volatile bool bRestart;
}I2C_Hdl_t;

// Makros------------------------------------


// Static Function Prototypes----------------
static uint32_t m_u32SeqCmdGet(I2C_Hdl_t * ptHdl, I2C_Direction_e eCurrDirection, I2C_Flow_e eFlow);

static I2C_Index_t m_tI2CFindHdl(I2C_HandleTypeDef * ptI2C_HAL_Hdl);

// Static Global Variables-------------------
static I2C_Hdl_t m_atHdlTbl[I2C_CTRL_CNT] = {
#if 1 <= I2C_CTRL_CNT
		I2C_HDL_DEFAULT,
#endif
#if 2 <= I2C_CTRL_CNT
		I2C_HDL_DEFAULT,
#endif
#if 3 <= I2C_CTRL_CNT
		I2C_HDL_DEFAULT,
#endif
};


// Static Functions--------------------------
static uint32_t m_u32SeqCmdGet(I2C_Hdl_t * ptHdl, I2C_Direction_e eCurrDirection, I2C_Flow_e eFlow){
	uint32_t u32HALcmd;

	if(!ptHdl->bStarted){
		// Not yet started, Start/Continue
		// Not yet Started, End
		if(I2C_StartContinue == eFlow){
			u32HALcmd = I2C_FIRST_AND_NEXT_FRAME;
		}
		else{
			u32HALcmd = I2C_FIRST_AND_LAST_FRAME;
		}
	}
	else{
		if(ptHdl->eDirection == eCurrDirection){
			if(I2C_StartContinue == eFlow){
				u32HALcmd = I2C_NEXT_FRAME;
			}
			else{
				u32HALcmd = I2C_LAST_FRAME;
			}
		}
		else{

			ptHdl->bRestart = true;

			switch(ptHdl->eBusType){

			case Bus_Interrupt:
				HAL_I2C_Master_Seq_Transmit_IT(ptHdl->ptI2C_HAL_Hdl,
												ptHdl->u16I2CTrgtAddr,
												NULL, 0, I2C_LAST_FRAME_NO_STOP);
				break;

			case Bus_DMA:
				HAL_I2C_Master_Seq_Transmit_DMA(ptHdl->ptI2C_HAL_Hdl,
												ptHdl->u16I2CTrgtAddr,
												NULL, 0, I2C_LAST_FRAME_NO_STOP);
				break;
			}

			while(ptHdl->bRestart){
				__NOP();
			}

			if(I2C_StartContinue == eFlow){
				u32HALcmd = I2C_OTHER_FRAME;
			}
			else{
				u32HALcmd = I2C_OTHER_AND_LAST_FRAME;
			}
		}
	}

	ptHdl->eDirection = eCurrDirection;

	if(!ptHdl->bStarted){
		ptHdl->bStarted = true;
	}

	return u32HALcmd;
}


static I2C_Index_t m_tI2CFindHdl(I2C_HandleTypeDef * ptI2C_HAL_Hdl){
	I2C_Index_t tForIdx = 0;
	bool bFound = false;

	for(tForIdx = 0; tForIdx < I2C_CTRL_CNT; tForIdx++){
		if(ptI2C_HAL_Hdl == m_atHdlTbl[tForIdx].ptI2C_HAL_Hdl){
			bFound = true;
			break;
		}
	}

	return (bFound?(tForIdx):(-1));
}

// Functions
I2C_Index_t tI2C_Ctrl_Init(void * pvI2C_Hdl, Bus_Type_e eBusType){
	I2C_Index_t tRetVal = -1;
	uint8_t u8ForIdx = 0;

	if(NULL != pvI2C_Hdl){
		for(u8ForIdx = 0; u8ForIdx < I2C_CTRL_CNT; u8ForIdx++ ){
			if(NULL == m_atHdlTbl[u8ForIdx].ptI2C_HAL_Hdl){
				m_atHdlTbl[u8ForIdx].ptI2C_HAL_Hdl = pvI2C_Hdl;
				m_atHdlTbl[u8ForIdx].eBusType = eBusType;
				m_atHdlTbl[u8ForIdx].tBusIdx = tBus_Register(Bus_I2C_Ctrl, u8ForIdx);
				tRetVal = u8ForIdx;
				break;
			}
		}
	}

	return tRetVal;
}


I2C_Result_e eI2C_Ctrl_Tx(I2C_Index_t tI2Cidx, uint8_t * pu8DataSrc, size_t tDataSize, I2C_Flow_e eFlow){
	I2C_Result_e eRetVal = I2C_Failed;

	HAL_StatusTypeDef tHALret = HAL_ERROR;
	uint32_t u32HALcmd;

	if(NULL != m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl && I2C_Rx != m_atHdlTbl[tI2Cidx].eDirection){
		// It is not possible to generate a Restart from Rx to Tx.

		eRetVal = eI2C_Ctrl_Flush(tI2Cidx);
		u32HALcmd = m_u32SeqCmdGet(&m_atHdlTbl[tI2Cidx], I2C_Tx, eFlow);

		if(I2C_Success == eRetVal){

			switch(m_atHdlTbl[tI2Cidx].eBusType){

			case Bus_Interrupt:
				eBus_SetBusy(m_atHdlTbl[tI2Cidx].tBusIdx);
				tHALret = HAL_I2C_Master_Seq_Transmit_IT(m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl,
															m_atHdlTbl[tI2Cidx].u16I2CTrgtAddr,
															pu8DataSrc,
															tDataSize,
															u32HALcmd);
				break;

			case Bus_DMA:
				eBus_SetBusy(m_atHdlTbl[tI2Cidx].tBusIdx);
				tHALret = HAL_I2C_Master_Seq_Transmit_DMA(m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl,
															m_atHdlTbl[tI2Cidx].u16I2CTrgtAddr,
															pu8DataSrc,
															tDataSize,
															u32HALcmd);
				break;

			case Bus_Blocking:
				tHALret = HAL_I2C_Master_Transmit(m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl,
													m_atHdlTbl[tI2Cidx].u16I2CTrgtAddr,
													pu8DataSrc,
													tDataSize,
													I2C_BLOCKING_TIMEOUT);
				break;

			default:
				tHALret = HAL_ERROR;
				break;
			}
		}

		if(I2C_End == eFlow){
			m_atHdlTbl[tI2Cidx].bStarted = false;
		}

		if( HAL_OK == tHALret ){
			eRetVal = I2C_Success;
		}
	}

	return eRetVal;
}


I2C_Result_e eI2C_Ctrl_Rx(I2C_Index_t tI2Cidx, uint8_t * pu8DataDst, size_t tDataSize, I2C_Flow_e eFlow){
	I2C_Result_e eRetVal = I2C_Failed;

	HAL_StatusTypeDef tHALret = HAL_ERROR;
	uint32_t u32HALcmd;

	if(NULL != m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl){

		eRetVal = eI2C_Ctrl_Flush(tI2Cidx);
		u32HALcmd = m_u32SeqCmdGet(&m_atHdlTbl[tI2Cidx], I2C_Rx, eFlow);

		if(I2C_Success == eRetVal){

			switch(m_atHdlTbl[tI2Cidx].eBusType){

			case Bus_Interrupt:
				eBus_SetBusy(m_atHdlTbl[tI2Cidx].tBusIdx);
				tHALret = HAL_I2C_Master_Seq_Receive_IT(m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl,
															m_atHdlTbl[tI2Cidx].u16I2CTrgtAddr,
															pu8DataDst,
															tDataSize,
															u32HALcmd);
				break;

			case Bus_DMA:
				eBus_SetBusy(m_atHdlTbl[tI2Cidx].tBusIdx);
				tHALret = HAL_I2C_Master_Seq_Receive_DMA(m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl,
															m_atHdlTbl[tI2Cidx].u16I2CTrgtAddr,
															pu8DataDst,
															tDataSize,
															u32HALcmd);
				break;

			case Bus_Blocking:
				tHALret = HAL_I2C_Master_Receive(m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl,
													m_atHdlTbl[tI2Cidx].u16I2CTrgtAddr,
													pu8DataDst,
													tDataSize,
													I2C_BLOCKING_TIMEOUT);
				break;

			default:
				tHALret = HAL_ERROR;
				break;
			}
		}

		if(I2C_End == eFlow){
			m_atHdlTbl[tI2Cidx].bStarted = false;
			m_atHdlTbl[tI2Cidx].eDirection = I2C_Tx;
		}

		if( HAL_OK == tHALret ){
			eRetVal = I2C_Success;
		}
	}

	return eRetVal;
}


I2C_Result_e eI2C_Ctrl_Flush(I2C_Index_t tI2Cidx){
	I2C_Result_e eRetVal = I2C_Failed;
	Bus_Result_e eBusResult = Bus_Success;

	if(Bus_Blocking == m_atHdlTbl[tI2Cidx].eBusType){
		eRetVal = I2C_Success;
	}
	else{
		eBusResult = eBus_Hold(m_atHdlTbl[tI2Cidx].tBusIdx);
	}

	if(Bus_Success == eBusResult){
		eRetVal = I2C_Success;
	}
	else if(Bus_Timeout == eBusResult){
		eRetVal = I2C_Timeout;
	}

	return eRetVal;
}


I2C_Result_e eI2C_Ctrl_TrgtAddr_Set(I2C_Index_t tI2Cidx, uint16_t u16TrgtAddr, I2C_AddrType_e eAddrType){
	I2C_Result_e eRetVal = I2C_Failed;

	if(NULL != m_atHdlTbl[tI2Cidx].ptI2C_HAL_Hdl){
		if(false == m_atHdlTbl[tI2Cidx].bStarted){
			if(I2C_NoType != eAddrType){
				m_atHdlTbl[tI2Cidx].eAddrType = eAddrType;
				m_atHdlTbl[tI2Cidx].u16I2CTrgtAddr = u16TrgtAddr << 1;
				eRetVal = I2C_Success;
			}
		}
		else{
			eRetVal = I2C_Busy;
		}
	}

	return eRetVal;
}


// Interrupt Callbacks-----------------------

/**
  * @brief  Master Tx Transfer completed callback.
  * @param  hi2c Pointer to a I2C_HandleTypeDef structure that contains
  *                the configuration information for the specified I2C.
  * @retval None
  */
void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef * pthi2c)
{
	I2C_Index_t tI2Cidx = m_tI2CFindHdl(pthi2c);
	if(-1 != tI2Cidx){
		if(m_atHdlTbl[tI2Cidx].bRestart){
			m_atHdlTbl[tI2Cidx].bRestart = false;
		}
		else{
			eBus_HandleINT(m_atHdlTbl[tI2Cidx].tBusIdx);
		}
	}
}

/**
  * @brief  Master Rx Transfer completed callback.
  * @param  hi2c Pointer to a I2C_HandleTypeDef structure that contains
  *                the configuration information for the specified I2C.
  * @retval None
  */
void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef * pthi2c)
{
	I2C_Index_t tI2Cidx = m_tI2CFindHdl(pthi2c);
	if(-1 != tI2Cidx){
		if(m_atHdlTbl[tI2Cidx].bRestart){
			m_atHdlTbl[tI2Cidx].bRestart = false;
		}
		else{
			eBus_HandleINT(m_atHdlTbl[tI2Cidx].tBusIdx);
		}
	}
}


/**
  * @brief  I2C error callback.
  * @param  hi2c Pointer to a I2C_HandleTypeDef structure that contains
  *                the configuration information for the specified I2C.
  * @retval None
  */
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hi2c);
  uint32_t i2c_error_code = 0;
  i2c_error_code = HAL_I2C_GetError(hi2c);

  if(i2c_error_code == HAL_I2C_ERROR_AF){
	  __NOP();
  }
  else{
	  __NOP();
  }

}




// EOF
