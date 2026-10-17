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

Dog_State_e eCurrentStateGet(void);

bool bInit_Task_IdentifyState(void);

void vTaskHandlesSet(TaskHandle_t * const tDisplayTaskHandle, TaskHandle_t * const tServoTaskHandle);

void vTask_IdentifyState(void *pvParameters);

#endif /* TASK_IDENTIFY_STATE_H_ */

// EOF
