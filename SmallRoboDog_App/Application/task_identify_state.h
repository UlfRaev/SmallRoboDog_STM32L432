// file:    task_identify_state.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

#ifndef TASK_IDENTIFY_STATE_H_
#define TASK_IDENTIFY_STATE_H_

// Includes----------------------------------
#include "stdbool.h"

#include "FreeRTOS.h"
#include "task.h"

#include "task_common_types.h"

// Defines-----------------------------------

// Typedefs----------------------------------

// Makros------------------------------------

// Functions---------------------------------

void vTask_Identify_InitEventGet(EventGroupHandle_t tInitEventGroup);

bool bInit_Task_IdentifyState(TaskHandle_t tIdentifyStateTaskHandle);

void vTask_IdentifyState(void *pvParameters);

#endif /* TASK_IDENTIFY_STATE_H_ */

// EOF
