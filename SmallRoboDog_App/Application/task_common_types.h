// file:    task_common_typesy.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

#ifndef TASK_COMMON_TYPES_H_
#define TASK_COMMON_TYPES_H_

// Includes----------------------------------

#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "queue.h"
#include "event_groups.h"

// Defines-----------------------------------

#define INIT_DONE_BIT	(1U << 0)


// Typedefs----------------------------------

typedef enum{
	Dog_Default,
	Dog_Excted,
	Dog_Pet,
	Dog_PetFinish,
	Dog_PetDisapointed,

	Dog_EmptyBattery
}Dog_State_e;

typedef struct RTOS_Handles_str{
	TaskHandle_t tTaskHandle;
	QueueHandle_t tQueueHandle;
}RTOS_Handles_t;

// Makros------------------------------------

// Functions---------------------------------

#endif /* TASK_COMMON_TYPES_H_ */
