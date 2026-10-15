// file:    timer_abstraction.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    April 2026
// license: MIT
// brief:

#ifndef TIMER_ABSTRACTION_H_
#define TIMER_ABSTRACTION_H_

// Includes----------------------------------
#include <inttypes.h>
#include <stdbool.h>

#include "abstraction_config.h"
#include "bus_utils.h"

// Defines-----------------------------------
#define CHANEL_UNDEFINDED 0xffffffff

// Typedefs----------------------------------

typedef enum{
	Timer_Failed = 0,
	Timer_Success = 1,
	Timer_Busy
}Timer_Result_e;

typedef enum{
	Timer_Seconds,
	Timer_Milliseconds,
	Timer_Microseconds,
}Timer_TimeBase_e;


typedef enum{
	PWM_DefaultPin,
	PWM_ComplimenteryPin
}PWM_Type_e;

typedef enum{
	Timer_CountUp,
	Timer_CountDown,
}Timer_CountType_e;

typedef BusIdx_t Timer_Index_t;

typedef BusIdx_t PWM_Index_t;

// Interrupt Callback
typedef void vTimer_INT_CB_tf(Timer_Index_t tTimerIdx);

typedef struct TimerConfig_str{
	Timer_CountType_e eTimerCountType;
	uint32_t u32Prescaler;
	uint32_t u32AutoReloadRegister;
	vTimer_INT_CB_tf * tfTimer_INT_CB;
}TimerConfig_t;

typedef struct TimerFeatures_str{
	uint8_t u8PWMChlCnt;
	uint8_t u8TimerResulution;
	uint32_t u32SourceFrequency;
}Timer_Features_t;

// Makros------------------------------------


// Functions---------------------------------

Timer_Index_t tTimer_Init(void * pvTimerHdl, Bus_Type_e eBusType);

Timer_Features_t tTimer_FeaturesGet(Timer_Index_t tTimerIdx);
Timer_Result_e eTimer_Config(Timer_Index_t tTimerIdx, TimerConfig_t tTimerConfig);

Timer_Result_e eTimer_Delay(Timer_Index_t tTimerIdx, Timer_TimeBase_e tTimeBase, uint32_t u32Delay);
Timer_Result_e eTimer_Start(Timer_Index_t tTimerIdx);
Timer_Result_e eTimer_Stop(Timer_Index_t tTimerIdx);
Timer_Result_e eTimer_Reset(Timer_Index_t tTimerIdx);
uint32_t u32Timer_CountGet(Timer_Index_t tTimerIdx);

PWM_Index_t tPWM_Init(Timer_Index_t tTimerIdx, uint8_t u8TimerChannel, PWM_Type_e ePWMtype);
Timer_Result_e ePWM_Write(PWM_Index_t tPWMIdx, uint16_t u16PWMValue);

#endif /* TIMER_ABSTRACTION_H_ */

// EOF
