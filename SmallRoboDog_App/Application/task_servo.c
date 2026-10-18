// file:    task_servo.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:


// Includes----------------------------------
#include "main.h"
#include "tim.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "abstraction_utils.h"
#include "timer_abstraction.h"

#include "walking.h"

#include "task_servo.h"
#include "task_identify_state.h"
#include "task_common_types.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Static Function Prototypes----------------


// Static Global Variables-------------------
static QueueHandle_t m_tQueue2Servo = NULL;

// Static Functions--------------------------


// Functions---------------------------------

bool bInit_Task_Servo(void){
	bool bRetVal = false;
	Timer_Result_e eTim1Ret = Timer_Failed, eTim16Ret = Timer_Failed;

	PWM_Index_t tFrontRight = -1;
	PWM_Index_t tBackRight = -1;
	PWM_Index_t tFrontLeft = -1;
	PWM_Index_t tTail = -1;
	PWM_Index_t tBackLeft = -1;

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

QueueHandle_t * ptQueue2ServoSet(void){
	return &m_tQueue2Servo;
}

void vTask_Servo(void *pvParameters){
	Dog_State_e eDogState = Dog_Default;

	for(;;){

		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

		taskENTER_CRITICAL();
		eDogState = eCurrentStateGet();
		taskEXIT_CRITICAL();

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
		  }

	}
}


// EOF
