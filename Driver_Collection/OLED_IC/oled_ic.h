// file:    oled_ic.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef OLED_IC_H_
#define OLED_IC_H_

// Includes----------------------------------

#include "i2c_ctrl_abstraction.h"
#include "spi_main_abstraction.h"
#include "gpio_mcu_abstraction.h"

#include "abstraction_utils.h"

// Defines-----------------------------------

#define OLED_IC_CONFIG_DEFAULT { .eOLED_MirrorVertical = OLED_Mirror_None, .eOLED_MirrorHorizontal = OLED_Mirror_None, \
								 .eOLED_ColourInvert = OLED_InvertNone, .u8Contrast = 0xff, .ptFont = NULL }

// Typedefs----------------------------------

typedef BusIdx_t OLED_Index_t;

typedef enum{
	OLED_Failed = 0,
	OLED_Success = 1,
	OLED_Timeout
}OLED_Result_e;


typedef enum{
	OLED_SSD1306_128x32,
	OLED_SSD1306_128x64,
	OLED_128x128,
}OLED_Size_e;


typedef struct OLED_FontChar_str{
	char cChar;
	uint8_t u8CharWidth;
	uint8_t u8CharHeight;
	uint8_t * pu8CharData;
}OLED_FontChar_t;

typedef struct OLED_Font_str{;
	size_t tCharCnt;
	OLED_FontChar_t * ptFontChar;
}OLED_Font_t;


typedef struct OLED_BitMap_str{
	uint8_t u8SizeX;
	uint8_t u8SizeY;
	uint8_t * pu8BitMapData;
}OLED_BitMap_t;


typedef enum{
	OLED_Black,
	OLED_White
}OLED_Colour_t;

typedef enum{
	OLED_Mirror,
	OLED_Mirror_None,

	OLED_Mirror_Keep
}OLED_Mirror_e;

typedef enum{
	OLED_InvertColour,
	OLED_InvertNone,

	OLED_Invert_Keep
}OLED_ColourInvert_e;

typedef struct OLED_Offset_str{
	int8_t i8OffsetX;
	int8_t i8OffsetY;
}OLED_Offset_t;


typedef struct OLED_config_str{
	OLED_Mirror_e eOLED_MirrorVertical;
	OLED_Mirror_e eOLED_MirrorHorizontal;
	OLED_ColourInvert_e eOLED_ColourInvert;
	uint8_t u8Contrast;
	OLED_Font_t * ptFont;
}OLED_config_t;


// Makros------------------------------------


// Functions---------------------------------


#endif /* OLED_IC_H_ */
