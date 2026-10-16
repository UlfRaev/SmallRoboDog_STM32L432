// file:    task_display.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

// Includes----------------------------------
#include "main.h"
#include "i2c.h"

#include "FreeRTOS.h"
#include "task.h"

#include "abstraction_utils.h"
#include "i2c_ctrl_abstraction.h"

#include "ssd1306.h"

#include "dogface.h"
#include "batteryindicator.h"

#include "task_display.h"
#include "task_common_types.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Static Function Prototypes----------------
static void m_vDogFaceHandler(void);

// Static Global Variables-------------------
static OLED_Index_t m_tSSD1306;
static uint8_t m_au8ScreenBuffer[SSD1306_BUFFERSIZE_128x64];

static Dog_State_e m_eDogState = Dog_Default;
static bool m_bDogBlink = false;
volatile bool m_bFaceDrawn = false;

static bool m_bEmptyBattery = false;

// Static Functions--------------------------

static void m_vDogFaceHandler(void){

	/*
	Dog_Default,
	Dog_Excted,
	Dog_Pet,
	Dog_PetFinish,
	Dog_PetDisapointed
	 */
	OLED_Result_e eOLEDret = OLED_Failed;

	if(!m_bFaceDrawn){

		switch(m_eDogState){

		case Dog_Default:
			if(m_bDogBlink){
				eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogDefaultBlink);
			}
			else{
				eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogDefault);
			}
			break;

		case Dog_Excted:
			if(m_bDogBlink){
				eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogExcitedBlink);
			}
			else{
				eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogExcited);
			}
			break;

		case Dog_Pet:
			eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPet);
			break;

		case Dog_PetFinish:
			eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPetFinish);
			break;

		case Dog_PetDisapointed:
			eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPetStop);
			break;

		case Dog_EmptyBattery:
			eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_BatteryLow);
			break;

		} // end switch
	} // end if (!m_bFaceDrawn)

	if(OLED_Success == eOLEDret){
		m_bFaceDrawn = true;
	}
} // end m_vDogFaceHandler

// Functions---------------------------------

bool bInit_Task_Display(void){
	bool bRetVal = false;
	OLED_Result_e eOLEDconfigRet;

	// Set up I2C and Display
	I2C_Index_t tI2Cidx = tI2C_Ctrl_Init(&hi2c1, Bus_Interrupt);

	if(-1 != tI2Cidx){
		m_tSSD1306 = tOLED_SSD1306_I2C_Init(tI2Cidx, 0x3C, OLED_SSD1306_128x64, m_au8ScreenBuffer, 2);

		if(-1 != m_tSSD1306){
			OLED_config_t tOLEDconfig = {	.eOLED_ColourInvert = OLED_InvertNone,
										.eOLED_MirrorHorizontal = OLED_Mirror_None,
										.eOLED_MirrorVertical = OLED_Mirror_None,
										.u8Contrast = 0x01,
										.ptFont = NULL };
			eOLEDconfigRet = eOLED_SSD1306_Config(m_tSSD1306, tOLEDconfig);

			if(OLED_Success == eOLEDconfigRet){
				bRetVal = true;
			}
		}
	}

	return bRetVal;
}

void vTask_Display(void *pvParameters){

	for(;;){

		m_vDogFaceHandler();

	}
}


// EOF
