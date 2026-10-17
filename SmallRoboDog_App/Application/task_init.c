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
TaskHandle_t * const m_tInitTaskHandle = NULL;

// Static Functions--------------------------


// Functions---------------------------------
void vTaskCreation(void){

	TaskHandle_t * const tDisplayTaskHandle = NULL;
	TaskHandle_t * const tServoTaskHandle = NULL;

	xTaskCreate(
			vTask_Init,       // Function pointer
	        "Init Task",      // Task name
	        128,              // Stack depth (words)
	        NULL,             // Parameters passed to task
	        32,               // Task Priority
			m_tInitTaskHandle // Task handle pointer
	    );

	xTaskCreate( vTask_Display, "Display Task", 128, NULL, 1, tDisplayTaskHandle);

	xTaskCreate( vTask_IdentifyState, "IdentifyState Task", 128, NULL, 1, NULL);

	xTaskCreate( vTask_Servo, "Servo Task", 128, NULL, 1, tServoTaskHandle );

	vTaskHandlesSet(*tDisplayTaskHandle, *tServoTaskHandle);

}


void vTask_Init(void *pvParameters){

	bInit_Task_Display();

	bInit_Task_IdentifyState();

	bInit_Task_Servo();

	if( NULL != m_tInitTaskHandle ){
		vTaskDelete( *m_tInitTaskHandle );
	}

	// If the deletion fails, this Task has nothing more to do
	for(;;){
		eDelay(1);
	}
}


// EOF
