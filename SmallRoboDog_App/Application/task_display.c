// file:    task_display.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

// Includes----------------------------------
#include "main.h"
#include "i2c.h"

#include "abstraction_utils.h"
#include "i2c_ctrl_abstraction.h"

#include "ssd1306.h"

#include "dogface.h"
#include "batteryindicator.h"

#include "task_display.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Static Function Prototypes----------------
static void m_tfSW_TimerEyesClose_CB(TimerHandle_t xTimer);
static void m_tfSW_TimerEyesOpen_CB(TimerHandle_t xTimer);

// Static Global Variables-------------------
static OLED_Index_t m_tSSD1306;
static uint8_t m_au8ScreenBuffer[SSD1306_BUFFERSIZE_128x64];

static bool m_bDogBlink = false;
volatile bool m_bFaceDrawn = false;


static TimerHandle_t m_tSW_TimerBlink = NULL;

static TaskHandle_t m_tDisplayTaskHandle = NULL;
static QueueHandle_t m_tQueue2Display = NULL;

static EventGroupHandle_t m_tInitEventGroup = NULL;

// Static Functions--------------------------

#if 0
static void m_tfSW_TimerEyesClose_CB( TimerHandle_t xTimer ){
	m_bDogBlink = true;
	xTaskNotifyGive(m_tDisplayTaskHandle);
}

static void m_tfSW_TimerEyesOpen_CB( TimerHandle_t xTimer ){
	m_bDogBlink = false;
	xTaskNotifyGive(m_tDisplayTaskHandle);
}
#endif

static void m_tfSW_TimerBlink_CB(TimerHandle_t xTimer){
	m_bDogBlink = !m_bDogBlink;

	xTimerChangePeriod( m_tSW_TimerBlink, pdMS_TO_TICKS( (m_bDogBlink)?(500):(4000) ), 0 );

	xTaskNotifyGive(m_tDisplayTaskHandle);

}

// Functions---------------------------------

void vTask_Display_InitEventGet(EventGroupHandle_t tInitEventGroup){
	m_tInitEventGroup = tInitEventGroup;
}

bool bInit_Task_Display(TaskHandle_t tDisplayTaskHandle){
	bool bRetVal = false;
	OLED_Result_e eOLEDconfigRet, eOLEDdrawRet;

	// Set up I2C and Display
	I2C_Index_t tI2Cidx = tI2C_Ctrl_Init(&hi2c1, Bus_Interrupt);

	m_tDisplayTaskHandle = tDisplayTaskHandle;
	m_tQueue2Display = xQueueCreate(1, sizeof(Dog_State_e));

	if(-1 != tI2Cidx){
		m_tSSD1306 = tOLED_SSD1306_I2C_Init(tI2Cidx, 0x3C, OLED_SSD1306_128x64, m_au8ScreenBuffer, 2);

		if(-1 != m_tSSD1306){
			OLED_config_t tOLEDconfig = {	.eOLED_ColourInvert = OLED_InvertNone,
										.eOLED_MirrorHorizontal = OLED_Mirror_None,
										.eOLED_MirrorVertical = OLED_Mirror_None,
										.u8Contrast = 0x01,
										.ptFont = NULL };
			eOLEDconfigRet = eOLED_SSD1306_Config(m_tSSD1306, tOLEDconfig);

			eOLEDdrawRet = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogDefault);

#if 0
			m_tSW_TimerEyesClose = xTimerCreate( "Timer Close Eyes", pdMS_TO_TICKS(4000), pdTRUE, (void*) 0, m_tfSW_TimerEyesClose_CB );
			m_tSW_TimerEyesOpen = xTimerCreate( "Timer Open Eyes", pdMS_TO_TICKS(4500), pdTRUE, (void*) 0, m_tfSW_TimerEyesOpen_CB );
#endif
			m_tSW_TimerBlink = xTimerCreate( "Timer Blink Eyes", pdMS_TO_TICKS(4000), pdTRUE, (void*) 0, m_tfSW_TimerBlink_CB );

			if(OLED_Success == eOLEDconfigRet && OLED_Success == eOLEDdrawRet){
				bRetVal = true;
			}
		}
	}

	return bRetVal;
}

RTOS_Handles_t ptHandlesOfDisplayGet(void){
	RTOS_Handles_t tRetVal = {.tQueueHandle = m_tQueue2Display, .tTaskHandle = m_tDisplayTaskHandle};
	return tRetVal;
}

void vTask_Display(void *pvParameters){
	Dog_State_e eDogState = Dog_Default;
	BaseType_t tQueueRecRet = pdPASS;

	xEventGroupWaitBits( m_tInitEventGroup, INIT_DONE_BIT, pdFALSE, pdTRUE, portMAX_DELAY);

#if 0
	xTimerStart( m_tSW_TimerEyesClose, 0 );
	xTimerStart( m_tSW_TimerEyesOpen, 0 );
#endif

	xTimerStart( m_tSW_TimerBlink, 0 );

	for(;;){

		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

		tQueueRecRet = xQueueReceive(m_tQueue2Display, &eDogState, 0);

			/*
			Dog_Default,
			Dog_Excted,
			Dog_Pet,
			Dog_PetFinish,
			Dog_PetDisapointed
			 */

			switch(eDogState){

			case Dog_Default:
				if(m_bDogBlink){
					eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogDefaultBlink);
				}
				else{
					eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogDefault);
				}
				break;

			case Dog_Excted:
				if(m_bDogBlink){
					eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogExcitedBlink);
				}
				else{
					eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogExcited);
				}
				break;

			case Dog_Pet:
				eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPet);
				break;

			case Dog_PetFinish:
				eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPetFinish);
				break;

			case Dog_PetDisapointed:
				eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPetStop);
				break;

			case Dog_EmptyBattery:

#if 0
				xTimerStop( m_tSW_TimerEyesClose, 0);
				xTimerStop( m_tSW_TimerEyesOpen, 0);
#endif
				xTimerStop( m_tSW_TimerBlink, 0);

				eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_BatteryLow);
				break;

			} // end switch

	} // end for
}


// EOF
