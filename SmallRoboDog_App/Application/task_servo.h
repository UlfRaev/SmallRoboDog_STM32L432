// file:    task_servo.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

#ifndef TASK_SERVO_H_
#define TASK_SERVO_H_

// Includes----------------------------------

#include <stdbool.h>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

// Defines-----------------------------------

// Typedefs----------------------------------

// Makros------------------------------------

// Functions---------------------------------

bool bInit_Task_Servo(void);

QueueHandle_t * ptQueue2ServoSet(void);

void vTask_Servo(void *pvParameters);


#endif /* TASK_SERVO_H_ */

// EOF
