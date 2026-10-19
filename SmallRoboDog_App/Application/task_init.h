// file:    task_init.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

#ifndef TASK_INIT_H_
#define TASK_INIT_H_

// Includes----------------------------------
#include "stdbool.h"

// Defines-----------------------------------

// Typedefs----------------------------------

// Makros------------------------------------

// Functions---------------------------------
void vTaskCreation(void);

void vTask_Init(void *pvParameters);

#endif /* TASK_INIT_H_ */

// EOF
