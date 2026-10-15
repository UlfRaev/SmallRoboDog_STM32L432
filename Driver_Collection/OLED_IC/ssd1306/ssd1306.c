// file:    ssd1306.c
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

// Includes----------------------------------

#include "ssd1306.h"

#include "driver_collection_config.h"

#include "ssd1306_communication.h"
// #include "font_default_compact.h"

#include <string.h>

// Defines-----------------------------------

#define DEFAULT_OLED_HDL {  .tOLEDcomIdx = -1, 							\
							.eOLEDsize = OLED_SSD1306_128x32, 			\
							.u8CursorX = 0, .u8CursorY = 0, 			\
							.u8OffsetX_Lower = 0, .u8OffsetX_Upper = 0,	\
							.pu8ScreenBuffer = NULL	}

// Typedefs----------------------------------

typedef struct SSD1306_Hdl_str{
	OLED_Com_Index_t tOLEDcomIdx;

	OLED_Size_e eOLEDsize;

	uint8_t u8OffsetX_Lower;
	uint8_t u8OffsetX_Upper;

	uint8_t u8CursorX;
	uint8_t u8CursorY;

	uint8_t * pu8ScreenBuffer;
}SSD1306_Hdl_t;

// Makros------------------------------------


// Static Function Prototypes----------------

static bool m_bUpdateScreen(SSD1306_Hdl_t * ptHdl);
static bool m_bSetPixel(SSD1306_Hdl_t * ptHdl, uint8_t u8X, uint8_t u8Y, OLED_Colour_t tColour);

// Static Global Variables-------------------

static SSD1306_Hdl_t m_atHdlTbl[OLED_IC_CNT] = {
#if (OLED_IC_CNT >= 1)
		DEFAULT_OLED_HDL,
#endif
#if (OLED_IC_CNT >= 2)
		DEFAULT_OLED_HDL,
#endif
#if (OLED_IC_CNT >= 3)
		DEFAULT_OLED_HDL,
#endif
};

// Static Functions--------------------------

static bool m_bUpdateScreen(SSD1306_Hdl_t * ptHdl){
	bool bBusRet = true;

	uint8_t u8ForIdx = 0;
	uint8_t u8ForMax = 0;

	uint8_t u8PageAddr = 0;

	if(OLED_SSD1306_128x32 == ptHdl->eOLEDsize){
		u8ForMax = 4; // 32 / 8
	}
	else if(OLED_SSD1306_128x64 == ptHdl->eOLEDsize){
		u8ForMax = 8; // 64 / 8
	}
	else{
		bBusRet = false;
	}

	for(u8ForIdx = 0; u8ForIdx < u8ForMax && bBusRet; u8ForIdx++ ){

		u8PageAddr = CMD_SET_CURR_RAM_PAGE_ADDR + u8ForIdx;
		bBusRet &= bOLED_Com_Tx(ptHdl->tOLEDcomIdx, &u8PageAddr, 1, Command_Type);

		u8PageAddr = 0x00 + ptHdl->u8OffsetX_Lower;
		bBusRet &= bOLED_Com_Tx(ptHdl->tOLEDcomIdx, &u8PageAddr, 1, Command_Type);

		u8PageAddr = 0x10 + ptHdl->u8OffsetX_Upper;
		bBusRet &= bOLED_Com_Tx(ptHdl->tOLEDcomIdx, &u8PageAddr, 1, Command_Type);

		bBusRet &= bOLED_Com_Tx(ptHdl->tOLEDcomIdx, &ptHdl->pu8ScreenBuffer[128 * u8ForIdx], 128, BufferData_Type);
	}

	return bBusRet;
}


static bool m_bSetPixel(SSD1306_Hdl_t * ptHdl, uint8_t u8X, uint8_t u8Y, OLED_Colour_t tColour){
	bool bRet = false;
	uint8_t u8Page = 0;
	uint8_t u8PageY = 0;
	uint8_t u8PageMax = 0;

	if(OLED_SSD1306_128x32 == ptHdl->eOLEDsize){
		u8PageMax = 4; // 32 / 8
	}
	else if(OLED_SSD1306_128x64 == ptHdl->eOLEDsize){
		u8PageMax = 8; // 64 / 8
	}

	if(0 != u8PageMax && u8X < 128 && u8Y < (u8PageMax *8) ){
		u8Page = u8Y / 8;
		u8PageY = u8Y % 8;

		if(OLED_Black == tColour){
			// Reset the Bit
			ptHdl->pu8ScreenBuffer[ (128 * u8Page) + u8X] &= (~(1 << u8PageY));
		}
		else{
			// Anyother colour but Black
			// Set the Bit
			ptHdl->pu8ScreenBuffer[ (128 * u8Page) + u8X] |= (1 << u8PageY);
		}
		bRet = true;
	}

	return bRet;
}

// Functions---------------------------------

OLED_Index_t tOLED_SSD1306_I2C_Init(I2C_Index_t tI2Cidx, uint16_t u16I2CAddr, OLED_Size_e eOLEDsize, uint8_t * pu8ScreenBuffer, int8_t i8OffsetX){
	OLED_Index_t tRetVal= -1;
	OLED_Index_t tForIdx = 0;

	for(tForIdx = 0; tForIdx < OLED_IC_CNT; tForIdx++ ){
		if(-1 == m_atHdlTbl[tForIdx].tOLEDcomIdx){

			if(0 != i8OffsetX){
				m_atHdlTbl[tForIdx].u8OffsetX_Lower = i8OffsetX & 0x0F;
				m_atHdlTbl[tForIdx].u8OffsetX_Upper = (i8OffsetX >> 4) & 0x07;
			}
			else{
				m_atHdlTbl[tForIdx].u8OffsetX_Lower = 0;
				m_atHdlTbl[tForIdx].u8OffsetX_Upper = 0;
			}
			m_atHdlTbl[tForIdx].u8CursorX = 0;
			m_atHdlTbl[tForIdx].u8CursorY = 0;
			m_atHdlTbl[tForIdx].eOLEDsize = eOLEDsize;
			m_atHdlTbl[tForIdx].pu8ScreenBuffer = pu8ScreenBuffer;

			m_atHdlTbl[tForIdx].tOLEDcomIdx = tOLED_Com_Init_I2C(tI2Cidx, u16I2CAddr, eOLEDsize);

			if(-1 != m_atHdlTbl[tForIdx].tOLEDcomIdx){
				if(OLED_Success == eOLED_SSD1306_Fill(tForIdx, OLED_Black) ){
					tRetVal = tForIdx;
				}
			}
			break;
		}
	}

	return tRetVal;
}


OLED_Index_t tOLED_SSD1306_SPI_Init(SPI_Index_t tSPIidx, Pin_Index_t tCSPin, Pin_Index_t tSPIcmdPin, Pin_Index_t tSPIresetPin, OLED_Size_e eOLEDsize, uint8_t * pu8ScreenBuffer, int8_t i8OffsetX){
	OLED_Index_t tRetVal= -1;
	OLED_Index_t tForIdx = 0;

	for(tForIdx = 0; tForIdx < OLED_IC_CNT; tForIdx++ ){
		if(-1 == m_atHdlTbl[tForIdx].tOLEDcomIdx){

			if(0 != i8OffsetX){
				m_atHdlTbl[tForIdx].u8OffsetX_Lower = i8OffsetX & 0x0F;
				m_atHdlTbl[tForIdx].u8OffsetX_Upper = (i8OffsetX >> 4) & 0x07;
			}
			else{
				m_atHdlTbl[tForIdx].u8OffsetX_Lower = 0;
				m_atHdlTbl[tForIdx].u8OffsetX_Upper = 0;
			}
			m_atHdlTbl[tForIdx].u8CursorX = 0;
			m_atHdlTbl[tForIdx].u8CursorY = 0;
			m_atHdlTbl[tForIdx].eOLEDsize = eOLEDsize;
			m_atHdlTbl[tForIdx].pu8ScreenBuffer = pu8ScreenBuffer;

			m_atHdlTbl[tForIdx].tOLEDcomIdx = tOLED_Com_Init_SPI(tSPIidx, tCSPin, tSPIcmdPin, tSPIresetPin, eOLEDsize);

			if(-1 != m_atHdlTbl[tForIdx].tOLEDcomIdx){
				if(OLED_Success == eOLED_SSD1306_Fill(tForIdx, OLED_Black) ){
					tRetVal = tForIdx;
				}
			}
			break;
		}
	}

	return tRetVal;
}


OLED_Result_e eOLED_SSD1306_Config(OLED_Index_t tOLEDidx, OLED_config_t tOLEDconfig){
	OLED_Result_e eRet = OLED_Failed;
	bool bBusRet = true;

	if(-1 != tOLEDidx){
		bBusRet = bOLED_Com_Config(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, tOLEDconfig);

		if(bBusRet){
			eRet = OLED_Success;
		}
	}

	return eRet;
}


OLED_Result_e eOLED_SSD1306_Reset(OLED_Index_t tOLEDidx){
	OLED_Result_e eRet = OLED_Failed;

	if(-1 != tOLEDidx){
		if(bOLED_Com_Reset(m_atHdlTbl[tOLEDidx].tOLEDcomIdx)){
			eRet = OLED_Success;
		}
	}

	return eRet;
}


OLED_Result_e eOLED_SSD1306_Fill(OLED_Index_t tOLEDidx, OLED_Colour_t tOLEDcolour){
	OLED_Result_e eRet = OLED_Failed;
	uint8_t u8Data = 0x00;
	size_t tBufferSize = 0;

	if(-1 != tOLEDidx){

		switch(tOLEDcolour){

		case OLED_Black:
			u8Data = 0x00;
			break;

		// If the colour is anything but Black
		default:
			u8Data = 0xFF;
			break;
		}

		if(OLED_SSD1306_128x32 == m_atHdlTbl[tOLEDidx].eOLEDsize){
			tBufferSize = SSD1306_BUFFERSIZE_128x32;
		}
		else if(OLED_SSD1306_128x64 == m_atHdlTbl[tOLEDidx].eOLEDsize){
			tBufferSize = SSD1306_BUFFERSIZE_128x64;
		}

		memset(m_atHdlTbl[tOLEDidx].pu8ScreenBuffer, u8Data, tBufferSize);
		if( m_bUpdateScreen(&m_atHdlTbl[tOLEDidx]) ){
			eRet = OLED_Success;
		}
	}

	return eRet;
}


OLED_Result_e eOLED_SSD1306_SetCursor(OLED_Index_t tOLEDidx, uint8_t u8X, uint8_t u8Y){
	OLED_Result_e eRet = OLED_Failed;
	uint8_t u8MaxSizeX = 0;
	uint8_t u8MaxSizeY = 0;

	if(-1 != tOLEDidx){

		u8MaxSizeX = 128;
		if(OLED_SSD1306_128x32 == m_atHdlTbl[tOLEDidx].eOLEDsize){
			u8MaxSizeY = 32;
		}
		else if(OLED_SSD1306_128x64 == m_atHdlTbl[tOLEDidx].eOLEDsize){
			u8MaxSizeY = 64;
		}

		if(u8X < u8MaxSizeX && u8Y < u8MaxSizeY){
			m_atHdlTbl[tOLEDidx].u8CursorX = u8X;
			m_atHdlTbl[tOLEDidx].u8CursorY = u8Y;
			eRet = OLED_Success;
		}
	}

	return eRet;
}


OLED_Result_e eOLED_SSD1306_putchar(OLED_Index_t tOLEDidx, char cChar){
	OLED_Result_e eRet = OLED_Failed;

	return eRet;
}


OLED_Result_e eOLED_SSD1306_printf(OLED_Index_t tOLEDidx, char * pcFormat, ...){
	OLED_Result_e eRet = OLED_Failed;

	return eRet;
}


OLED_Result_e eOLED_SSD1306_SetPixel(OLED_Index_t tOLEDidx, uint8_t u8X, uint8_t u8Y, OLED_Colour_t tColour){
	OLED_Result_e eRet = OLED_Failed;

	if(-1 != tOLEDidx){
		if(m_bSetPixel(&m_atHdlTbl[tOLEDidx], u8X, u8Y, tColour)){
			if( m_bUpdateScreen(&m_atHdlTbl[tOLEDidx]) ){
				eRet = OLED_Success;
			}
		}
	}

	return eRet;
}


OLED_Result_e eOLED_SSD1306_DrawBitMap(OLED_Index_t tOLEDidx, OLED_BitMap_t * ptBitMap){
	OLED_Result_e eRet = OLED_Failed;
	uint8_t u8MaxSizeX = 0;
	uint8_t u8MaxSizeY = 0;

	if(-1 != tOLEDidx){
		u8MaxSizeX = 128;
		if(OLED_SSD1306_128x32 == m_atHdlTbl[tOLEDidx].eOLEDsize){
			u8MaxSizeY = 32;
		}
		else if(OLED_SSD1306_128x64 == m_atHdlTbl[tOLEDidx].eOLEDsize){
			u8MaxSizeY = 64;
		}

		if(ptBitMap->u8SizeX <= u8MaxSizeX && ptBitMap->u8SizeY <= u8MaxSizeY){
			memcpy(m_atHdlTbl[tOLEDidx].pu8ScreenBuffer, ptBitMap->pu8BitMapData, 128 * (u8MaxSizeY/8) );
			if( m_bUpdateScreen(&m_atHdlTbl[tOLEDidx]) ){
				eRet = OLED_Success;
			}
		}
	}

	return eRet;
}


// EOF
