// file:    task_init.c
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

// Includes----------------------------------
#include "main.h"

#include "FreeRTOS.h"
#include "task.h"

#include "abstraction_utils.h"

#include "task_identify_state.h"
#include "task_display.h"
#include "task_servo.h"

#include "task_init.h"



// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Static Function Prototypes----------------


// Static Global Variables-------------------
static TaskHandle_t m_tInitTaskHandle = NULL;

static TaskHandle_t m_tDisplayTaskHandle = NULL;
static TaskHandle_t m_tIdentifyStateTaskHandle = NULL;
static TaskHandle_t m_tServoTaskHandle = NULL;

static EventGroupHandle_t m_tInitEventGroup = NULL;

// Static Functions--------------------------

#if 1
void vApplicationStackOverflowHook( TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;

    taskDISABLE_INTERRUPTS();

    for (;;)
    {
    }
}
#endif

// Functions---------------------------------
void vTaskCreation(void){
	BaseType_t tCreateInitRet;
	BaseType_t tCreateDispRet, tCreateIdentifyRet, tCreateServoRet;

	m_tInitEventGroup = xEventGroupCreate();

	vTask_Identify_InitEventGet(m_tInitEventGroup);
	vTask_Display_InitEventGet(m_tInitEventGroup);
	vTask_Servo_InitEventGet(m_tInitEventGroup);

	tCreateDispRet = xTaskCreate( vTask_Display, "Display Task", 128, NULL, 1, &m_tDisplayTaskHandle);
	tCreateIdentifyRet = xTaskCreate( vTask_IdentifyState, "IdentifyState Task", 128, NULL, 1, &m_tIdentifyStateTaskHandle);
	tCreateServoRet = xTaskCreate( vTask_Servo, "Servo Task", 128, NULL, 1, &m_tServoTaskHandle );

	tCreateInitRet = xTaskCreate(
				vTask_Init,       // Function pointer
		        "Init Task",      // Task name
		        128,              // Stack depth (words)
		        NULL,             // Parameters passed to task
		        32,               // Task Priority
				&m_tInitTaskHandle // Task handle pointer
		    );

	if(pdPASS != tCreateInitRet || pdPASS != tCreateDispRet || pdPASS != tCreateIdentifyRet || pdPASS != tCreateServoRet
			|| NULL == m_tInitEventGroup){
		__NOP();
	}

}


void vTask_Init(void *pvParameters){

		bInit_Task_Display(m_tDisplayTaskHandle);
		bInit_Task_Servo(m_tServoTaskHandle);
		bInit_Task_IdentifyState(m_tIdentifyStateTaskHandle);
		// IdentifyState gets Handles of the other two Tasks, this only works if the other handles
		// are already created

		xEventGroupSetBits(m_tInitEventGroup, INIT_DONE_BIT);

		vTaskDelete(NULL);

	// If the deletion fails, this Task has nothing more to do
	for(;;){
		eDelay(1);
	}
}


// EOF
