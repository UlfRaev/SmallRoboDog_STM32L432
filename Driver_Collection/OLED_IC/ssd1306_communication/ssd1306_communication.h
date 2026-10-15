// file:    ssd1306_communication.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef SSD1306_COMMUNICATION_H_
#define SSD1306_COMMUNICATION_H_

// Includes----------------------------------

#include "oled_ic.h"

#include <stdbool.h>

// Defines-----------------------------------

#define CMD_DISP_ON 0xAF
#define CMD_DISP_OFF 0xAE

#define CMD_SET_MEM_ADDR_MODE 0x20
#define CMD_VAL_ADDRMODE_HORIZONTAL 0x00
#define CMD_VAL_ADDRMODE_VERTICAL	0x01
#define CMD_VAL_ADDRMODE_PAGE		0x02

#define CMD_MIRROR_VERTICAL 0xA0 // 0xC8
#define CMD_MIRROR_VERTICAL_NONE 0xA1 // 0xC0

#define CMD_MIRROR_HORIZONTAL 0xC8 // 0xA0
#define CMD_MIRROR_HORIZONTAL_NONE 0xC0 // 0xA1

#define CMD_CONTRAST_CRTL 0x81

#define CMD_INVERSE_COLOUR 0xA7
#define CMD_INVERSE_COLOUR_NONE 0xA6

#define CMD_SET_MULTIPLEX 0xA8
#define CMD_VAL_MULTIPLEX_128x32 0x1F
#define CMD_VAL_MULTIPLEX_128x64 0x3F

#define CMD_DISP_FOLLOWS_RAM_CONTENT 0xA4

#define CMD_SET_DISP_OFFSET 0xD3

#define CMD_SET_CLOCK_DEVIDE 0xD5
#define CMD_VAL_DEFAULT_CLOCK_DEVIDE_RATIO 0xF0

#define CMD_SET_PRECHARGE_PERIOD 0xD9
#define CMD_VAL_PRECHARGE_DEFAULT 0x22

#define CMD_SET_COM_HW_CONFIG 0xDA
#define CMD_VAL_COM_HW_128x32 0x02
#define CMD_VAL_COM_HW_128x64 0x12

#define CMD_SET_VCOM	0xDB
#define CDM_VAL_VCOM_LEVEL_DEFAULT 0x20

#define CMD_SET_CHARGE_PUMP_EN 0x8D
#define CMD_VAL_CHARGE_PUMP_EN 0x14

#define CMD_SET_CURR_RAM_PAGE_ADDR 0xB0


#define COMMAND_REG 0x00

#define DATA_REG 0x40

// Typedefs----------------------------------

typedef BusIdx_t OLED_Com_Index_t;

typedef enum{
	Command_Type,
	BufferData_Type
}DataType_e;


// Makros------------------------------------


// Functions---------------------------------

OLED_Com_Index_t tOLED_Com_Init_I2C(I2C_Index_t tI2Cidx, uint16_t u16I2CAddr, OLED_Size_e eOLEDsize);
OLED_Com_Index_t tOLED_Com_Init_SPI(SPI_Index_t tSPIidx, Pin_Index_t tCSPin, Pin_Index_t tSPIcmdPin, Pin_Index_t tSPIresetPin, OLED_Size_e eOLEDsize);

bool bOLED_Com_OpenBus(OLED_Com_Index_t tOLEDcomIdx);
bool bOLED_Com_CloseBus(OLED_Com_Index_t tOLEDcomIdx);
bool bOLED_Com_Tx(OLED_Com_Index_t tOLEDcomIdx, uint8_t * pu8Data, size_t tDataSize, DataType_e eDataType);

bool bOLED_Com_Config(OLED_Com_Index_t tOLEDcomIdx, OLED_config_t tOLEDconfig);
OLED_Font_t * ptOLED_Com_GetFont(OLED_Com_Index_t tOLEDcomIdx);

bool bOLED_Com_Reset(OLED_Com_Index_t tOLEDcomIdx);

#endif /* SSD1306_COMMUNICATION_H_ */
