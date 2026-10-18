// file:    task_display.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

#ifndef TASK_DISPLAY_H_
#define TASK_DISPLAY_H_

// Includes----------------------------------

#include <stdbool.h>

#include "task_common_types.h"

// Defines-----------------------------------

// Typedefs----------------------------------

// Makros------------------------------------

// Functions---------------------------------

bool bInit_Task_Display(TaskHandle_t * ptDisplayTaskHandle);

RTOS_Handles_t ptHandlesOfDisplayGet(void);

void vTask_Display(void *pvParameters);


#endif /* TASK_DISPLAY_H_ */

// EOF
