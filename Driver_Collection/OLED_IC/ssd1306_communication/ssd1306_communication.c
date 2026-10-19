// file:    ssd1306_communication.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    May 2026
// license: MIT
// brief:

// Includes----------------------------------

#include "ssd1306_communication.h"

#include "driver_collection_config.h"
// Defines-----------------------------------

#define DEFAULT_COM_HDL { 	.eBusType = No_Type, .tBusidx = -1, 				\
							.u16I2CAddr = INVALID_I2C_ADDR,						\
							.tCSPin = -1, .tSPIcmdPin = -1, .tSPIresetPin = -1, \
							.tOLEDconfig = OLED_IC_CONFIG_DEFAULT    			}

// Typedefs----------------------------------

typedef enum{
	No_Type,
	SPI_Type,
	I2C_Type
}BusType_e;

typedef struct SSD1306_Com_Hdl_str{
	BusType_e eBusType;
	BusIdx_t tBusidx;
	uint16_t u16I2CAddr;
	Pin_Index_t tCSPin;
	Pin_Index_t tSPIcmdPin;
	Pin_Index_t tSPIresetPin;

	OLED_config_t tOLEDconfig;
}SSD1306_Com_Hdl_t;

// Makros------------------------------------


// Static Function Prototypes----------------

static bool m_bInit(OLED_Com_Index_t tOLEDcomIdx, OLED_Size_e eOLEDsize);

// Static Global Variables-------------------

static int8_t m_i8OLEDi2c = -1;

static SSD1306_Com_Hdl_t m_atHdlTbl[OLED_IC_CNT] = {
#if (OLED_IC_CNT >= 1)
		DEFAULT_COM_HDL,
#endif
#if (OLED_IC_CNT >= 2)
		DEFAULT_COM_HDL,
#endif
#if (OLED_IC_CNT >= 3)
		DEFAULT_COM_HDL,
#endif
};

// Static Functions--------------------------

static bool m_bInit(OLED_Com_Index_t tOLEDcomIdx, OLED_Size_e eOLEDsize){
	bool bRetVal = false;
	bool bBusRet = true;

	uint8_t u8Cmd = 0;

	eBlockingDelay(100);

	bBusRet &= bOLED_Com_Reset(tOLEDcomIdx);

	bBusRet &= bOLED_Com_OpenBus(tOLEDcomIdx);

	// Display OFF
	u8Cmd = CMD_DISP_OFF;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_SET_MEM_ADDR_MODE;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	u8Cmd = CMD_VAL_ADDRMODE_HORIZONTAL;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_MIRROR_VERTICAL_NONE;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = 0x00; // Write Low Collumn Addr
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	u8Cmd = 0x10; // Write High Collumn Addr
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_CONTRAST_CRTL;	// Set Contrast Value
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	u8Cmd = 0xFF;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_MIRROR_HORIZONTAL_NONE;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_INVERSE_COLOUR_NONE;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_SET_MULTIPLEX;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	if(OLED_SSD1306_128x32 == eOLEDsize){
		u8Cmd = CMD_VAL_MULTIPLEX_128x32;
	}
	else if(OLED_SSD1306_128x64 == eOLEDsize){
		u8Cmd = CMD_VAL_MULTIPLEX_128x64;
	}
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_DISP_FOLLOWS_RAM_CONTENT;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_SET_DISP_OFFSET;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	u8Cmd = 0x00;	// No Offset
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_SET_CLOCK_DEVIDE;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	u8Cmd = CMD_VAL_DEFAULT_CLOCK_DEVIDE_RATIO;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_SET_PRECHARGE_PERIOD;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	u8Cmd = CMD_VAL_PRECHARGE_DEFAULT;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_SET_COM_HW_CONFIG;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	if(OLED_SSD1306_128x32 == eOLEDsize){
		u8Cmd = CMD_VAL_COM_HW_128x32;
	}
	else if(OLED_SSD1306_128x64 == eOLEDsize){
		u8Cmd = CMD_VAL_COM_HW_128x64;
	}
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_SET_VCOM;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	u8Cmd = CDM_VAL_VCOM_LEVEL_DEFAULT;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	u8Cmd = CMD_SET_CHARGE_PUMP_EN;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
	u8Cmd = CMD_VAL_CHARGE_PUMP_EN;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	// Display ON
	u8Cmd = CMD_DISP_ON;
	bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);

	bBusRet &= bOLED_Com_CloseBus(tOLEDcomIdx);

	if(bBusRet){
		bRetVal = true;
	}

	return bRetVal;
}


// Functions---------------------------------

OLED_Com_Index_t tOLED_Com_Init_I2C(I2C_Index_t tI2Cidx, uint16_t u16I2CAddr, OLED_Size_e eOLEDsize){
	OLED_Com_Index_t tRetVal = -1;
	OLED_Com_Index_t tForIdx = 0;

	for(tForIdx = 0; tForIdx < OLED_IC_CNT && -1 == m_i8OLEDi2c; tForIdx++ ){
		if(No_Type == m_atHdlTbl[tForIdx].eBusType ){

			m_atHdlTbl[tForIdx].eBusType = I2C_Type;
			m_atHdlTbl[tForIdx].tBusidx = tI2Cidx;
			m_atHdlTbl[tForIdx].u16I2CAddr = u16I2CAddr;

			if( m_bInit(tForIdx, eOLEDsize) ){
				tRetVal = tForIdx;
				m_i8OLEDi2c = tRetVal;
				break;
			}
		}
	}

	return tRetVal;
}


OLED_Com_Index_t tOLED_Com_Init_SPI(SPI_Index_t tSPIidx, Pin_Index_t tCSPin, Pin_Index_t tSPIcmdPin, Pin_Index_t tSPIresetPin, OLED_Size_e eOLEDsize){
	OLED_Com_Index_t tRetVal = -1;
	OLED_Com_Index_t tForIdx = 0;

	for(tForIdx = 0; tForIdx < OLED_IC_CNT; tForIdx++ ){
		if(No_Type == m_atHdlTbl[tForIdx].eBusType){

			m_atHdlTbl[tForIdx].eBusType = SPI_Type;
			m_atHdlTbl[tForIdx].tBusidx = tSPIidx;
			m_atHdlTbl[tForIdx].tCSPin = tCSPin;
			m_atHdlTbl[tForIdx].tSPIcmdPin = tSPIcmdPin;
			m_atHdlTbl[tForIdx].tSPIresetPin = tSPIresetPin;

			if( m_bInit(tForIdx, eOLEDsize) ){
				tRetVal = tForIdx;
				break;
			}
		}
	}

	return tRetVal;
}


bool bOLED_Com_OpenBus(OLED_Com_Index_t tOLEDcomIdx){
	bool bRetVal = false;
	I2C_Result_e eI2Cret = I2C_Failed;
	GPIO_Result_e eGPIOret = GPIO_Failed;

	if(-1 != tOLEDcomIdx){
		if(I2C_Type == m_atHdlTbl[tOLEDcomIdx].eBusType){
			eI2Cret = eI2C_Ctrl_TrgtAddr_Set(m_atHdlTbl[tOLEDcomIdx].tBusidx, m_atHdlTbl[tOLEDcomIdx].u16I2CAddr, I2C_7BitAddr);
			eGPIOret = GPIO_Success;
		}
		else if(SPI_Type ==  m_atHdlTbl[tOLEDcomIdx].eBusType){
			eGPIOret = eGPIO_PinWrite(m_atHdlTbl[tOLEDcomIdx].tCSPin, GPIO_LOW);
			eI2Cret = I2C_Success;
		}

		if(I2C_Success == eI2Cret && GPIO_Success == eGPIOret){
			bRetVal = true;
		}
	}

	return bRetVal;
}


bool bOLED_Com_CloseBus(OLED_Com_Index_t tOLEDcomIdx){
	bool bRetVal = false;
	GPIO_Result_e eGPIOret = GPIO_Failed;

	if(-1 != tOLEDcomIdx){
		if(I2C_Type == m_atHdlTbl[tOLEDcomIdx].eBusType){
			eGPIOret = GPIO_Success;
		}
		else if(SPI_Type == m_atHdlTbl[tOLEDcomIdx].eBusType){
			eGPIOret = eGPIO_PinWrite(m_atHdlTbl[tOLEDcomIdx].tCSPin, GPIO_HIGH);
		}
	}

	if(GPIO_Success == eGPIOret){
		bRetVal = true;
	}

	return bRetVal;
}


bool bOLED_Com_Tx(OLED_Com_Index_t tOLEDcomIdx, uint8_t * pu8Data, size_t tDataSize, DataType_e eDataType){
	bool bRetVal = false;
	I2C_Result_e eI2Cret = I2C_Failed;
	SPI_Result_e eSPIret = SPI_Failed;

	uint8_t u8Reg = 0;

	if(-1 != tOLEDcomIdx){
		if(I2C_Type == m_atHdlTbl[tOLEDcomIdx].eBusType){

			if(Command_Type == eDataType){
				u8Reg = COMMAND_REG;
				eI2Cret = eI2C_Ctrl_Tx(m_atHdlTbl[tOLEDcomIdx].tBusidx, &u8Reg, 1, I2C_StartContinue);
				if(I2C_Success == eI2Cret){
					eI2Cret = eI2C_Ctrl_Tx(m_atHdlTbl[tOLEDcomIdx].tBusidx, pu8Data, tDataSize, I2C_End);
				}
			}
			else{
				u8Reg = DATA_REG;
				eI2Cret = eI2C_Ctrl_Tx(m_atHdlTbl[tOLEDcomIdx].tBusidx, &u8Reg, 1, I2C_StartContinue);
				if(I2C_Success == eI2Cret){
					eI2Cret = eI2C_Ctrl_Tx(m_atHdlTbl[tOLEDcomIdx].tBusidx, pu8Data, tDataSize, I2C_End);
				}
			}

			if(I2C_Success == eI2Cret){
				eI2Cret = eI2C_Ctrl_Flush(m_atHdlTbl[tOLEDcomIdx].tBusidx);
			}

			eSPIret = SPI_Success;
		}
		else if(SPI_Type == m_atHdlTbl[tOLEDcomIdx].eBusType){
			//
			eI2Cret = I2C_Success;
		}
	}

	if(I2C_Success == eI2Cret && SPI_Success == eSPIret){
		bRetVal = true;
	}

	return bRetVal;
}


bool bOLED_Com_Config(OLED_Com_Index_t tOLEDcomIdx, OLED_config_t tOLEDconfig){
	bool bBusRet = true;
	uint8_t u8Cmd;

	if(-1 != tOLEDcomIdx){
		bBusRet &= bOLED_Com_OpenBus(tOLEDcomIdx);

		if(OLED_Mirror_Keep != tOLEDconfig.eOLED_MirrorHorizontal){
			if(tOLEDconfig.eOLED_MirrorHorizontal != m_atHdlTbl[tOLEDcomIdx].tOLEDconfig.eOLED_MirrorHorizontal){
				if(OLED_Mirror == tOLEDconfig.eOLED_MirrorHorizontal){
					u8Cmd = CMD_MIRROR_HORIZONTAL;
					bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
				}
				else{ // OLED_Mirror_None == tOLEDconfig.eOLED_MirrorHorizontal
					u8Cmd = CMD_MIRROR_HORIZONTAL_NONE;
					bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
				}
			}
		}

		if(OLED_Mirror_Keep != tOLEDconfig.eOLED_MirrorVertical){
			if(tOLEDconfig.eOLED_MirrorVertical != m_atHdlTbl[tOLEDcomIdx].tOLEDconfig.eOLED_MirrorVertical){
				if(OLED_Mirror == tOLEDconfig.eOLED_MirrorVertical){
					u8Cmd = CMD_MIRROR_VERTICAL;
					bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
				}
				else{ // OLED_Mirror_None == tOLEDconfig.eOLED_MirrorVertical
					u8Cmd = CMD_MIRROR_VERTICAL_NONE;
					bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
				}
			}
		}

		if(OLED_Invert_Keep != tOLEDconfig.eOLED_ColourInvert){
			if(tOLEDconfig.eOLED_ColourInvert != m_atHdlTbl[tOLEDcomIdx].tOLEDconfig.eOLED_ColourInvert){
				if(OLED_InvertColour == tOLEDconfig.eOLED_ColourInvert){
					u8Cmd = CMD_INVERSE_COLOUR;
					bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
				}
				else{ // OLED_InvertNone == tOLEDconfig.eOLED_ColourInvert
					u8Cmd = CMD_INVERSE_COLOUR_NONE;
					bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
				}
			}
		}

		if(tOLEDconfig.u8Contrast != m_atHdlTbl[tOLEDcomIdx].tOLEDconfig.u8Contrast){
			u8Cmd = CMD_CONTRAST_CRTL;	// Set Contrast Value
			bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
			u8Cmd = tOLEDconfig.u8Contrast;
			bBusRet &= bOLED_Com_Tx(tOLEDcomIdx, &u8Cmd, 1, Command_Type);
		}

		if(NULL == tOLEDconfig.ptFont){
			if(NULL != m_atHdlTbl[tOLEDcomIdx].tOLEDconfig.ptFont){
				// Default Font
				// ToDo
			}
		}
		else{
			m_atHdlTbl[tOLEDcomIdx].tOLEDconfig.ptFont = tOLEDconfig.ptFont;
		}

		bBusRet &= bOLED_Com_CloseBus(tOLEDcomIdx);

	}
	return bBusRet;
}



OLED_Font_t * ptOLED_Com_GetFont(OLED_Com_Index_t tOLEDcomIdx){
	OLED_Font_t * ptOLEDfontRet = NULL;

	if(-1 != tOLEDcomIdx){
		ptOLEDfontRet = m_atHdlTbl[tOLEDcomIdx].tOLEDconfig.ptFont;
	}

	return ptOLEDfontRet;
}


bool bOLED_Com_Reset(OLED_Com_Index_t tOLEDcomIdx){
	bool bRet = false;

	if(-1 != tOLEDcomIdx){
		if(I2C_Type == m_atHdlTbl[tOLEDcomIdx].eBusType){
			bRet = true;
		}
		else if(SPI_Type == m_atHdlTbl[tOLEDcomIdx].eBusType){
			// ToDo
		}
	}

	return bRet;
}

// EOF
