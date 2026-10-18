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
static TaskHandle_t * m_ptInitTaskHandle = NULL;

static TaskHandle_t * m_ptDisplayTaskHandle = NULL;
static TaskHandle_t * m_ptIdentifyStateTaskHandle = NULL;
static TaskHandle_t * m_ptServoTaskHandle = NULL;

// Static Functions--------------------------


// Functions---------------------------------
void vTaskCreation(void){



	xTaskCreate(
			vTask_Init,       // Function pointer
	        "Init Task",      // Task name
	        128,              // Stack depth (words)
	        NULL,             // Parameters passed to task
	        32,               // Task Priority
			m_ptInitTaskHandle // Task handle pointer
	    );

	xTaskCreate( vTask_Display, "Display Task", 128, NULL, 1, m_ptDisplayTaskHandle);

	xTaskCreate( vTask_IdentifyState, "IdentifyState Task", 128, NULL, 1, m_ptIdentifyStateTaskHandle);

	xTaskCreate( vTask_Servo, "Servo Task", 128, NULL, 1, m_ptServoTaskHandle );

	// vTaskHandlesSet(*tDisplayTaskHandle, *tServoTaskHandle);

}


void vTask_Init(void *pvParameters){

	bInit_Task_Display(m_ptDisplayTaskHandle);

	bInit_Task_IdentifyState(m_ptIdentifyStateTaskHandle);

	bInit_Task_Servo(m_ptServoTaskHandle);

	if( NULL != m_ptInitTaskHandle ){
		vTaskDelete( *m_ptInitTaskHandle );
	}

	// If the deletion fails, this Task has nothing more to do
	for(;;){
		eDelay(1);
	}
}


// EOF
