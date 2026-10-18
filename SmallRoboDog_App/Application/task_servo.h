// file:    task_servo.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

#ifndef TASK_SERVO_H_
#define TASK_SERVO_H_

// Includes----------------------------------

#include <stdbool.h>

#include "task_common_types.h"

// Defines-----------------------------------

// Typedefs----------------------------------

// Makros------------------------------------

// Functions---------------------------------

bool bInit_Task_Servo(TaskHandle_t * ptServoTaskHandle);

RTOS_Handles_t ptHandlesOfServoGet(void);

void vTask_Servo(void *pvParameters);


#endif /* TASK_SERVO_H_ */

// EOF
