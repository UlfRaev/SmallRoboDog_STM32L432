// file:    ssd1306.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef SSD1306_H_
#define SSD1306_H_

// Includes----------------------------------

#include "i2c_ctrl_abstraction.h"
#include "spi_main_abstraction.h"
#include "gpio_mcu_abstraction.h"

#include "abstraction_utils.h"

#include "oled_ic.h"

#include <stdarg.h>

// Defines-----------------------------------

#define SSD1306_BUFFERSIZE_128x64 (128 * (64/8) )
#define SSD1306_BUFFERSIZE_128x32 (128 * (32/8) )

// Typedefs----------------------------------


// Makros------------------------------------


// Functions---------------------------------

OLED_Index_t tOLED_SSD1306_I2C_Init(I2C_Index_t tI2Cidx, uint16_t u16I2CAddr, OLED_Size_e eOLEDsize, uint8_t * pu8ScreenBuffer, int8_t i8OffsetX);
OLED_Index_t tOLED_SSD1306_SPI_Init(SPI_Index_t tSPIidx, Pin_Index_t tCSPin, Pin_Index_t tSPIcmdPin, Pin_Index_t tSPIresetPin, OLED_Size_e eOLEDsize, uint8_t * pu8ScreenBuffer, int8_t i8OffsetX);

OLED_Result_e eOLED_SSD1306_Config(OLED_Index_t tOLEDidx, OLED_config_t tOLEDconfig);
OLED_Result_e eOLED_SSD1306_Reset(OLED_Index_t tOLEDidx);

OLED_Result_e eOLED_SSD1306_Fill(OLED_Index_t tOLEDidx, OLED_Colour_t tOLEDcolour);

OLED_Result_e eOLED_SSD1306_SetCursor(OLED_Index_t tOLEDidx, uint8_t u8X, uint8_t u8Y);
OLED_Result_e eOLED_SSD1306_putchar(OLED_Index_t tOLEDidx, char cChar);
OLED_Result_e eOLED_SSD1306_printf(OLED_Index_t tOLEDidx, char * pcFormat, ...);

OLED_Result_e eOLED_SSD1306_SetPixel(OLED_Index_t tOLEDidx, uint8_t u8X, uint8_t u8Y, OLED_Colour_t tColour);
OLED_Result_e eOLED_SSD1306_DrawBitMap(OLED_Index_t tOLEDidx, OLED_BitMap_t * ptBitMap);


// ToDo: Modulinterne Draw Pixel Funktion die von allen Funktionen aufgerufen wird. Globale SetPixel-Funktion ruft die Modulweite auf und macht dann ein Modul internes Update Screen

#endif /* SSD1306_H_ */

// EOF
