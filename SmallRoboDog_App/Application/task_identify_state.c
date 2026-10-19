// file:    task_idetify_state.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:


// Includes----------------------------------
#include "main.h"
#include "adc.h"

#include "abstraction_utils.h"
#include "adc_mcu_abstraction.h"
#include "gpio_mcu_abstraction.h"

#include "task_identify_state.h"
#include "task_servo.h"
#include "task_display.h"

// Defines-----------------------------------
#define BATTERY_MIN_OPERATIONAL 1.9

// Typedefs----------------------------------


// Makros------------------------------------
#define VALUE_OPERATIONAL( Value ) (BATTERY_MIN_OPERATIONAL <= Value && Value <= 3.3)


// Static Function Prototypes----------------
static vGPIO_INT_CB_tf tfGPIO_CB;

// Static Global Variables-------------------

// GPIO Pin indices and states
static Pin_Index_t m_tBttRight = -1;
static Pin_Index_t m_tBttMiddle = -1;
static Pin_Index_t m_tBttLeft = -1;

static Pin_Index_t m_tInterrupt = -1;

static Pin_Index_t m_tLED_Pin = -1;

volatile Dog_State_e m_eDogState = Dog_Default;

// ADC Indices and States
static ADC_Index_t m_tADC_Pin = -1;

static bool m_bEmptyBattery = false;

const float cfV_Ref = 3.3;
const uint32_t cu32MaxVal = (1 << (12) )-1;

// Other Task Handels to communicate
static RTOS_Handles_t m_tDisplayRTOSHandles = {.tQueueHandle = NULL, .tTaskHandle = NULL};
static RTOS_Handles_t m_tServoRTOSHandles = {.tQueueHandle = NULL, .tTaskHandle = NULL};

static EventGroupHandle_t m_tInitEventGroup = NULL;

// Static Functions--------------------------

void tfGPIO_CB(Pin_Index_t tPinIdx){
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;
	Dog_State_e eDogState = Dog_Default;

#if 0
	if(tPinIdx == m_tInterrupt){
		if( GPIO_LOW == eGPIO_PinRead(tPinIdx) ) {
		__NOP();
		}
	}
#endif

	if(!m_bEmptyBattery){
		if(GPIO_LOW == eGPIO_PinRead(m_tBttRight) ){
			m_eDogState = eDogState = Dog_Excted;
		}

		if(GPIO_LOW == eGPIO_PinRead(m_tBttMiddle) ){
			m_eDogState = eDogState = Dog_Default;
		}

		if(GPIO_LOW == eGPIO_PinRead(m_tBttLeft) ){
			m_eDogState = eDogState = Dog_Pet;
		}

		xQueueOverwriteFromISR(m_tDisplayRTOSHandles.tQueueHandle, &eDogState, &xHigherPriorityTaskWoken);
		xQueueOverwriteFromISR(m_tServoRTOSHandles.tQueueHandle, &eDogState, &xHigherPriorityTaskWoken);

		vTaskNotifyGiveFromISR(m_tDisplayRTOSHandles.tTaskHandle, &xHigherPriorityTaskWoken);
		vTaskNotifyGiveFromISR(m_tServoRTOSHandles.tTaskHandle, &xHigherPriorityTaskWoken);
	}
}


// Functions---------------------------------

void vTask_Identify_InitEventGet(EventGroupHandle_t tInitEventGroup){
	m_tInitEventGroup = tInitEventGroup;
}


bool bInit_Task_IdentifyState(TaskHandle_t tIdentifyStateTaskHandle){
	bool bRetVal = false;
	bool bRetA = false, bRetB = false, bRetADC = false;
	GPIO_Result_e eConfigRet = GPIO_Success;

	ADC_Value_t tADC_Value;

	Port_Index_t tGPIO_A = -1;
	Port_Index_t tGPIO_B = -1;

	(void)tIdentifyStateTaskHandle;

	// Setup ADC
	// ADC In ADC 1 Chl 12
	m_tADC_Pin = tADC_Channel_Init(&hadc1, 12, Bus_Blocking);

	eADC_RequestValue(m_tADC_Pin);
	eADC_GetValue(m_tADC_Pin, &tADC_Value);
	float fBattVoltage;

	eADC_RequestValue(m_tADC_Pin);
	eADC_GetValue(m_tADC_Pin, &tADC_Value);

	fBattVoltage = (cfV_Ref/cu32MaxVal) * tADC_Value.Data_u.u16;

	// a Measured Value of 1.9 - 2.1 means fully operational
	if( VALUE_OPERATIONAL(fBattVoltage) ){
		bRetADC = true;
	}

	// Setup GPIOs
	if(bRetADC){
		tGPIO_A = tGPIO_Port_Init(GPIOA);
		tGPIO_B = tGPIO_Port_Init(GPIOB);
	}

	// Button Right PB7
	// Button Middle PA3
	// Button Left PA2
	// Interrupt PA12

	if(-1 != tGPIO_B){
		m_tLED_Pin = tGPIO_Pin_Init(tGPIO_B, 3);
		GPIO_Config_t tLedPinConfig = { .bIsInput = 0, .bHasPullUp = 0, .eState = GPIO_LOW };
		eConfigRet &= eGPIO_PinConfig(m_tLED_Pin, tLedPinConfig );

		m_tBttLeft = tGPIO_Pin_Init(tGPIO_B, 7);
		GPIO_Config_t tBttLeftPinConfig = { .bIsInput = 1, .bHasPullUp = 0, .eINTtype = INT_NoINT };
		eConfigRet &= eGPIO_PinConfig(m_tBttLeft, tBttLeftPinConfig);

		if(GPIO_Success == eConfigRet){
			bRetB = true;
		}
	}

	if(-1 != tGPIO_B){
		m_tBttRight = tGPIO_Pin_Init(tGPIO_A, 2);
		GPIO_Config_t tBttRightPinConfig = { .bIsInput = 1, .bHasPullUp = 0, .eINTtype = INT_NoINT};
		eConfigRet &= eGPIO_PinConfig(m_tBttRight, tBttRightPinConfig);

		m_tBttMiddle = tGPIO_Pin_Init(tGPIO_A, 3);
		GPIO_Config_t tBttMiddlePinConfig = { .bIsInput = 1, .bHasPullUp = 0, .eINTtype = INT_NoINT };
		eConfigRet &= eGPIO_PinConfig(m_tBttMiddle, tBttMiddlePinConfig);

		m_tInterrupt = tGPIO_Pin_Init(tGPIO_A, 12);
		GPIO_Config_t tINTconfig = { .bIsInput = 1, .bHasPullUp = 0, .eINTtype = INT_Falling};
		eConfigRet &= eGPIO_PinConfig(m_tInterrupt, tINTconfig);
		eConfigRet &= eGPIO_INT_Register(m_tInterrupt, tfGPIO_CB);

		if(GPIO_Success == eConfigRet){
			bRetA = true;
		}
	}

	m_tDisplayRTOSHandles = ptHandlesOfDisplayGet();
	m_tServoRTOSHandles = ptHandlesOfServoGet();

	if(bRetA && bRetB && bRetADC){
		bRetVal = true;
	}

	return bRetVal;
}


void vTask_IdentifyState(void *pvParameters){
	ADC_Value_t tADC_Value;
	float fBattVoltage;
	Dog_State_e eDogState = Dog_Default;

	xEventGroupWaitBits( m_tInitEventGroup, INIT_DONE_BIT, pdFALSE, pdTRUE, portMAX_DELAY);

	eGPIO_PinWrite(m_tLED_Pin, GPIO_HIGH);

	for(;;){

		eADC_RequestValue(m_tADC_Pin);
		eADC_GetValue(m_tADC_Pin, &tADC_Value);

		fBattVoltage = (cfV_Ref/cu32MaxVal) * tADC_Value.Data_u.u16;

		// a Measured Value of 1.9 - 2.1 means fully operational
		if( !(VALUE_OPERATIONAL(fBattVoltage)) ){
			// Battery no more operational

			m_bEmptyBattery = true;
			m_eDogState = eDogState = Dog_EmptyBattery;
			eGPIO_PinWrite(m_tLED_Pin, GPIO_LOW);

			xQueueOverwrite(m_tDisplayRTOSHandles.tQueueHandle, &eDogState);
			xQueueOverwrite(m_tServoRTOSHandles.tQueueHandle, &eDogState);

			xTaskNotifyGive(m_tDisplayRTOSHandles.tTaskHandle);
			xTaskNotifyGive(m_tServoRTOSHandles.tTaskHandle);
		}

		// The Battery Check is only needed every Second
		eDelay(1000);
	}// end for
}


// EOF

