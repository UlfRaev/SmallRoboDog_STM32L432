// file:    walking.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    June 2026
// license: MIT
// brief:


#ifndef WALKING_H_
#define WALKING_H_

// Includes----------------------------------
#include "abstraction_utils.h"
#include "timer_abstraction.h"

// Defines-----------------------------------

#define WALKING_PSC_VAL 15
#define WALKING_ARR_VAL 39999

// Typedefs----------------------------------
typedef enum{
	Walking_Failed = 0,
	Walking_Success = 1
}Walking_Result_e;


// Makros------------------------------------


// Functions---------------------------------
Walking_Result_e eWlk_Legs_Init(PWM_Index_t tFrontLeft, PWM_Index_t tFrontRight, PWM_Index_t tBackLeft, PWM_Index_t tBackRight, PWM_Index_t tTail);

Walking_Result_e eWlk_LayDown(void);

Walking_Result_e eWlk_Sit(void);
Walking_Result_e eWlk_Stand(void);

Walking_Result_e eWlk_StepForward(void);
Walking_Result_e eWlk_StepBackward(void);

Walking_Result_e eWlk_Happy(void);
Walking_Result_e eWlk_Dance(void);


#endif /* WALKING_H_ */

// EOF
