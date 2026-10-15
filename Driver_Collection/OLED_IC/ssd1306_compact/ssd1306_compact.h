// file:    compact_ssd1306.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef _COMPACT_SSD1306_H_
#define _COMPACT_SSD1306_H_

// Includes----------------------------------

#include "oled_ic.h"

#include <stdarg.h>

// Defines-----------------------------------


// Typedefs----------------------------------

typedef int8_t OLED_Compact_Line_t;

// Makros------------------------------------


// Functions---------------------------------

OLED_Index_t tOLED_Compact_I2C_Init(I2C_Index_t tI2Cidx, uint16_t u16I2CAddr, OLED_Size_e eOLEDsize, int8_t i8OffsetX);
OLED_Index_t tOLED_Compact_SPI_Init(SPI_Index_t tSPIidx, Pin_Index_t tCSPin, Pin_Index_t tSPIcmdPin, Pin_Index_t tSPIresetPin, OLED_Size_e eOLEDsize, int8_t i8OffsetX);

OLED_Result_e eOLED_Compact_Config(OLED_Index_t tOLEDidx, OLED_config_t tOLEDconfig);
OLED_Result_e eOLED_Compact_Reset(OLED_Index_t tOLEDidx);

OLED_Result_e eOLED_Compact_SetLine(OLED_Index_t tOLEDidx, OLED_Compact_Line_t tOLEDline);
OLED_Compact_Line_t tOLED_Compact_GetLine(OLED_Index_t tOLEDidx);
OLED_Result_e eOLED_Compact_ClearLine(OLED_Index_t tOLEDidx, OLED_Compact_Line_t tOLEDline);

OLED_Result_e eOLED_Compact_printf(OLED_Index_t tOLEDidx, char * pcFormat, ...);
OLED_Result_e eOLED_Compact_putchar(OLED_Index_t tOLEDidx, char cChar);


#endif /* _COMPACT_SSD1306_H_ */

// EOF
