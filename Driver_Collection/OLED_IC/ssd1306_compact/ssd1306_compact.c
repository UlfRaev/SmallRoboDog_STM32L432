// file:    compact_ssd1306.c
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

// Includes----------------------------------

#include "ssd1306_compact.h"

#include "driver_collection_config.h"

#include "ssd1306_communication.h"
#include "font_default_compact.h"

#include <string.h>

// Defines-----------------------------------

#define DEFAULT_OLED_HDL {  .tOLEDcomIdx = -1, 							\
							.eOLEDsize = OLED_SSD1306_128x32, 			\
							.tLine = 0, .u8Cursor = 0, 					\
							.u8OffsetX_Lower = 0, .u8OffsetX_Upper = 0  }

// Typedefs----------------------------------

typedef struct SSD1306_Hdl_str{
	OLED_Com_Index_t tOLEDcomIdx;

	OLED_Size_e eOLEDsize;

	uint8_t u8OffsetX_Lower;
	uint8_t u8OffsetX_Upper;

	OLED_Compact_Line_t tLine;
	uint8_t u8Cursor;
}SSD1306_Hdl_t;

// Makros------------------------------------


// Static Function Prototypes----------------

static OLED_Compact_Line_t m_tMaxLineGet(SSD1306_Hdl_t * ptHdl);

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

static OLED_Compact_Line_t m_tMaxLineGet(SSD1306_Hdl_t * ptHdl){
	OLED_Compact_Line_t tRetVal = 0;

	switch(ptHdl->eOLEDsize){

		case OLED_SSD1306_128x64:
			tRetVal = 4;
			break;

		case OLED_SSD1306_128x32:
			tRetVal = 2;
			break;

		default:
			tRetVal = 0;
			break;
		}

	return tRetVal;
}


// Functions---------------------------------

OLED_Index_t tOLED_Compact_I2C_Init(I2C_Index_t tI2Cidx, uint16_t u16I2CAddr, OLED_Size_e eOLEDsize, int8_t i8OffsetX){
	OLED_Index_t tRetVal= -1;
	OLED_Index_t tForIdx = 0;
	OLED_Compact_Line_t tMaxLinesCnt = 0;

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
			m_atHdlTbl[tForIdx].tLine = 0;
			m_atHdlTbl[tForIdx].eOLEDsize = eOLEDsize;

			m_atHdlTbl[tForIdx].tOLEDcomIdx = tOLED_Com_Init_I2C(tI2Cidx, u16I2CAddr, eOLEDsize);

			if(-1 != m_atHdlTbl[tForIdx].tOLEDcomIdx){
				tMaxLinesCnt = m_tMaxLineGet(&m_atHdlTbl[tForIdx]);
				tRetVal = tForIdx;

				for(tForIdx = 0; tForIdx < tMaxLinesCnt && 0 != tMaxLinesCnt; tForIdx++){
					eOLED_Compact_ClearLine(tRetVal, tForIdx*2);
				}
			}
			break;
		}
	}

	return tRetVal;
}

OLED_Index_t tOLED_Compact_SPI_Init(SPI_Index_t tSPIidx, Pin_Index_t tCSPin, Pin_Index_t tSPIcmdPin, Pin_Index_t tSPIresetPin, OLED_Size_e eOLEDsize, int8_t i8OffsetX){
	OLED_Index_t tRetVal= -1;
	OLED_Index_t tForIdx = 0;
	OLED_Compact_Line_t tMaxLinesCnt = 0;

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
			m_atHdlTbl[tForIdx].tLine = 0;
			m_atHdlTbl[tForIdx].eOLEDsize = eOLEDsize;

			m_atHdlTbl[tForIdx].tOLEDcomIdx = tOLED_Com_Init_SPI(tSPIidx, tCSPin, tSPIcmdPin, tSPIresetPin, eOLEDsize);

			if(-1 != m_atHdlTbl[tForIdx].tOLEDcomIdx){
				tMaxLinesCnt = m_tMaxLineGet(&m_atHdlTbl[tForIdx]);
				tRetVal = tForIdx;

				for(tForIdx = 0; tForIdx < tMaxLinesCnt && 0 != tMaxLinesCnt; tForIdx++){
					eOLED_Compact_ClearLine(tRetVal, tForIdx*2);
				}
			}
			break;
		}
	}

	return tRetVal;
}


OLED_Result_e eOLED_Compact_Config(OLED_Index_t tOLEDidx, OLED_config_t tOLEDconfig){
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

OLED_Result_e eOLED_Compact_Reset(OLED_Index_t tOLEDidx){
	OLED_Result_e eRet = OLED_Failed;

	if(-1 != tOLEDidx){
		if(bOLED_Com_Reset(m_atHdlTbl[tOLEDidx].tOLEDcomIdx)){
			eRet = OLED_Success;
		}
	}

	return eRet;
}


OLED_Result_e eOLED_Compact_SetLine(OLED_Index_t tOLEDidx, OLED_Compact_Line_t tOLEDline){
	OLED_Result_e eRet = OLED_Failed;

	OLED_Compact_Line_t tMaxLineCnt = 0;

	if(-1 != tOLEDidx){

		tMaxLineCnt = m_tMaxLineGet(&m_atHdlTbl[tOLEDidx]);

		if( 0 <= tOLEDline && tMaxLineCnt >= tOLEDline && 0 != tMaxLineCnt){
			m_atHdlTbl[tOLEDidx].tLine = tOLEDline*2;
			m_atHdlTbl[tOLEDidx].u8Cursor = 0;
			eRet = OLED_Success;
		}
	}

	return eRet;
}

OLED_Compact_Line_t tOLED_Compact_GetLine(OLED_Index_t tOLEDidx){
	OLED_Compact_Line_t tRetVal = -1;

	if(-1 != tOLEDidx){
		tRetVal = m_atHdlTbl[tOLEDidx].tLine;
	}

	return tRetVal;
}

OLED_Result_e eOLED_Compact_ClearLine(OLED_Index_t tOLEDidx, OLED_Compact_Line_t tOLEDline){
	OLED_Result_e eRet = OLED_Failed;
	bool bBusRet = true;

	OLED_Compact_Line_t tMaxLinesCnt = 0;
	uint8_t u8ForIdxLines = 0;
	uint8_t u8ForIdxPage = 0;
	uint8_t u8BufferAddr;
	uint8_t au8BufferData[16];
	memset(au8BufferData, 0x00, 16);

	if(-1 != tOLEDidx){
		tMaxLinesCnt = m_tMaxLineGet(&m_atHdlTbl[tOLEDidx]) *2;

		if( 0 <= tOLEDline && tMaxLinesCnt >= tOLEDline && 0 != tMaxLinesCnt){

			for(u8ForIdxLines = tOLEDline; u8ForIdxLines <= tOLEDline+1; u8ForIdxLines++ ){
				for(u8ForIdxPage = 0; u8ForIdxPage < 128 && bBusRet; u8ForIdxPage += 16){

					u8BufferAddr = CMD_SET_CURR_RAM_PAGE_ADDR + u8ForIdxLines;
					bBusRet &= bOLED_Com_Tx(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, &u8BufferAddr, 1, Command_Type);

					u8BufferAddr = (0x00 | (0x0F & u8ForIdxPage) ) + m_atHdlTbl[tOLEDidx].u8OffsetX_Lower;
					bBusRet &= bOLED_Com_Tx(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, &u8BufferAddr, 1, Command_Type);

					u8BufferAddr = (0x10 | (0x0F & (u8ForIdxPage >> 4) ) ) + m_atHdlTbl[tOLEDidx].u8OffsetX_Upper;
					bBusRet &= bOLED_Com_Tx(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, &u8BufferAddr, 1, Command_Type);

					bBusRet &= bOLED_Com_Tx(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, au8BufferData, 16, BufferData_Type);
				}
			}

			if(bBusRet){
				eRet = OLED_Success;
				m_atHdlTbl[tOLEDidx].u8Cursor = 0;
			}
		}
	}

	return eRet;
}


OLED_Result_e eOLED_Compact_printf(OLED_Index_t tOLEDidx, char * pcFormat, ...){
	OLED_Result_e eRet = OLED_Failed;

	return eRet;
}

OLED_Result_e eOLED_Compact_putchar(OLED_Index_t tOLEDidx, char cChar){
	OLED_Result_e eRet = OLED_Failed;
	bool bBusRet = true;

	uint8_t u8ForIdxChar = 0;
	uint8_t u8ForIdxLines = 0;
	uint8_t u8ForIdxPage = 0;
	uint8_t u8BufferAddr;

	if(-1 != tOLEDidx){

		// ToDo: Find the desired Char from the Font and use it
		// Filled Char: 0xDB
		uint8_t au8ChatrData[16];
		memset(au8ChatrData, 0xff, 16);
		au8ChatrData[0] = 0xFE;
		OLED_FontChar_t tTestChar = {.u8CharHeight = 16, .u8CharWidth = 8, .cChar = 0xDB, .pu8CharData = au8ChatrData };

		for(u8ForIdxLines = m_atHdlTbl[tOLEDidx].tLine; u8ForIdxLines <= m_atHdlTbl[tOLEDidx].tLine+1; u8ForIdxLines++ ){
			for(u8ForIdxPage = m_atHdlTbl[tOLEDidx].u8Cursor; u8ForIdxPage < (m_atHdlTbl[tOLEDidx].u8Cursor + tTestChar.u8CharWidth) && u8ForIdxPage < 128 && bBusRet; u8ForIdxPage += tTestChar.u8CharWidth){

				u8BufferAddr = CMD_SET_CURR_RAM_PAGE_ADDR + u8ForIdxLines;
				bBusRet &= bOLED_Com_Tx(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, &u8BufferAddr, 1, Command_Type);

				u8BufferAddr = (0x00 | (0x0F & u8ForIdxPage) ) + m_atHdlTbl[tOLEDidx].u8OffsetX_Lower;
				bBusRet &= bOLED_Com_Tx(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, &u8BufferAddr, 1, Command_Type);

				u8BufferAddr = (0x10 | (0x0F & (u8ForIdxPage >> 4) ) ) + m_atHdlTbl[tOLEDidx].u8OffsetX_Upper;
				bBusRet &= bOLED_Com_Tx(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, &u8BufferAddr, 1, Command_Type);

				bBusRet &= bOLED_Com_Tx(m_atHdlTbl[tOLEDidx].tOLEDcomIdx, &tTestChar.pu8CharData[tTestChar.u8CharWidth * u8ForIdxChar], tTestChar.u8CharWidth, BufferData_Type);
			}
			u8ForIdxChar++;
		}

		if(bBusRet){
			m_atHdlTbl[tOLEDidx].u8Cursor += tTestChar.u8CharWidth;
			eRet = OLED_Success;
		}
	}

	return eRet;
}


// EOF
