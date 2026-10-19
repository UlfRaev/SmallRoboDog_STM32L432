// file:    task_servo.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:


// Includes----------------------------------
#include "main.h"
#include "tim.h"

#include "abstraction_utils.h"
#include "timer_abstraction.h"

#include "walking.h"

#include "task_servo.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Static Function Prototypes----------------


// Static Global Variables-------------------
static QueueHandle_t m_tQueue2Servo = NULL;

static TaskHandle_t m_tServoTaskHandle = NULL;

static EventGroupHandle_t m_tInitEventGroup = NULL;

// Static Functions--------------------------


// Functions---------------------------------

void vTask_Servo_InitEventGet(EventGroupHandle_t tInitEventGroup){
	m_tInitEventGroup = tInitEventGroup;
}

bool bInit_Task_Servo(TaskHandle_t tServoTaskHandle){
	bool bRetVal = false;
	Timer_Result_e eTim1Ret = Timer_Failed, eTim16Ret = Timer_Failed;

	PWM_Index_t tFrontRight = -1;
	PWM_Index_t tBackRight = -1;
	PWM_Index_t tFrontLeft = -1;
	PWM_Index_t tTail = -1;
	PWM_Index_t tBackLeft = -1;

	m_tServoTaskHandle = tServoTaskHandle;

	// Setup Timer, PWM and Legs
	Timer_Index_t tTIMER_1 = tTimer_Init(&htim1, Bus_Blocking);
	Timer_Index_t tTIMER_16 = tTimer_Init(&htim16, Bus_Blocking);

	TimerConfig_t tTimerConfig_ServoPWM = {
			.tfTimer_INT_CB = NULL,
			.eTimerCountType = TIM_COUNTERMODE_UP,
			.u32Prescaler = WALKING_PSC_VAL,
			.u32AutoReloadRegister = WALKING_ARR_VAL
	};

	if(-1 != tTIMER_1 && -1 != tTIMER_16){
		eTim1Ret = eTimer_Config(tTIMER_1, tTimerConfig_ServoPWM);
		eTim16Ret = eTimer_Config(tTIMER_16, tTimerConfig_ServoPWM);
	}

	if(Timer_Success == eTim1Ret && Timer_Success == eTim16Ret ){
		tFrontRight = tPWM_Init(tTIMER_1, 4, PWM_DefaultPin);
		tBackRight = tPWM_Init(tTIMER_1, 1, PWM_DefaultPin);
		tFrontLeft = tPWM_Init(tTIMER_1, 3, PWM_ComplimenteryPin);
		tTail = tPWM_Init(tTIMER_1, 2, PWM_ComplimenteryPin);
		tBackLeft = tPWM_Init(tTIMER_16, 1, PWM_ComplimenteryPin);
	}

	m_tQueue2Servo = xQueueCreate(1, sizeof(Dog_State_e));

	if(-1 != tFrontRight && -1 != tBackRight && -1 != tFrontLeft && -1 != tBackLeft && -1 != tTail){
		if( Walking_Success == eWlk_Legs_Init(tFrontLeft, tFrontRight, tBackLeft, tBackRight, tTail) ){
			bRetVal = true;
		}
	}

	return bRetVal;
}

RTOS_Handles_t ptHandlesOfServoGet(void){
	RTOS_Handles_t tRetVal = {.tQueueHandle = m_tQueue2Servo, .tTaskHandle = m_tServoTaskHandle};
	return tRetVal;
}

void vTask_Servo(void *pvParameters){
	Dog_State_e eDogState = Dog_Default;
	BaseType_t tQueueRecRet = pdPASS;

	xEventGroupWaitBits( m_tInitEventGroup, INIT_DONE_BIT, pdFALSE, pdTRUE, portMAX_DELAY);

	for(;;){

		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

		tQueueRecRet = xQueueReceive(m_tQueue2Servo, &eDogState, 0);

		if( !(errQUEUE_EMPTY == tQueueRecRet) ){

			/*
				Dog_Default, 	used
				Dog_Excted,  	used
				Dog_Pet,		used
				Dog_PetFinish,
				Dog_PetDisapointed
			  */

			  switch(eDogState){

			  case Dog_Default:
				  eWlk_LayDown();
				  break;

			  case Dog_Excted:
				  eWlk_Sit();
				  break;

			  case Dog_Pet:
				  eWlk_Happy();
				  // eWlk_Stand();
				  break;

			  case Dog_PetFinish:

				  break;

			  case Dog_PetDisapointed:

				  break;

			  case Dog_EmptyBattery:
				  // Do Nothing
				  __NOP();
				  break;
			  } // end switch
		} // end if
	} // end for
}


// EOF
