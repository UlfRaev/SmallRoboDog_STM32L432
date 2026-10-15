// file:    walking.c
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    April 2026
// license: MIT
// brief:
// Note:	The overall goal is to overhaul the timer_abstraction to be based on a
//			complete new implementation. This abstarction is then used by the Servo
// 			Driver of the Driver-Collection, and this Servo abstraction is then used
//			by this application Driver.

// Includes----------------------------------
#include "walking.h"

#include <stdbool.h>

// Defines-----------------------------------
#define POSITION_STEPS 2
#define SERVO_POSITION_DELAY 900

#define SERVO_POSITION_DELAY_STEPS ( SERVO_POSITION_DELAY / POSITION_STEPS )

// Typedefs----------------------------------

typedef struct PWM_Indicies_str{
	PWM_Index_t tFrontLeftIdx;
	PWM_Index_t tFrontRightIdx;
	PWM_Index_t tBackLeftIdx;
	PWM_Index_t tBackRightIdx;
	PWM_Index_t tTailIdx;
}PWM_Indicies_t;

typedef struct PWM_Values_str{
	int16_t i16FrontLeftVal;
	int16_t i16FrontRightVal;
	int16_t i16BackLeftVal;
	int16_t i16BackRightVal;
	int16_t i16TailVal;
}PWM_Values_t;

// Makros------------------------------------
#if 0
#define CALC_PWM_DIFF( DIF_VAL, FINAL_VAL, CURRENT_VAL, LIMB ) 	\
	do{															\
		if( (FINAL_VAL.LIMB - CURRENT_VAL.LIMB) >= 0){			\
			DIF_VAL.LIMB = FINAL_VAL.LIMB - CURRENT_VAL.LIMB;	\
		}														\
		else{													\
			DIF_VAL.LIMB = CURRENT_VAL.LIMB - FINAL_VAL.LIMB;	\
		}														\
	}while(0)
#endif


// Static Function Prototypes----------------
static Walking_Result_e m_eWriteServos(PWM_Values_t tPWM_Values);


// Static Global Variables-------------------
static PWM_Indicies_t m_tPWM_Indicies = {-1, -1, -1, -1, -1};
static PWM_Values_t m_tPWM_Values = {0,0,0,0,0};

static bool m_bAllInitialized = false;

static const uint16_t m_cu16MaxPWMValue = WALKING_ARR_VAL;

static int16_t m_i16MinServoValue = 0;
static int16_t m_i16MaxServoValue = 0;

// Static Functions--------------------------
static Walking_Result_e m_eWriteServos(PWM_Values_t tPWM_Values){
	Walking_Result_e eRetVal = Walking_Failed;
	Timer_Result_e eTimerRet = Timer_Success;

	uint8_t u8StepIdx = 0;
	PWM_Values_t tPWM_DiffValues;
	PWM_Values_t tPWM_IncremnetValues;
	PWM_Values_t tPWM_CurrentValues_Corrected;

#if 0
	CALC_PWM_DIFF( tPWM_DiffValues, tPWM_Values, m_tPWM_Values, u16FrontRightVal );
	CALC_PWM_DIFF( tPWM_DiffValues, tPWM_Values, m_tPWM_Values, u16FrontLeftVal );
	CALC_PWM_DIFF( tPWM_DiffValues, tPWM_Values, m_tPWM_Values, u16BackRightVal );
	CALC_PWM_DIFF( tPWM_DiffValues, tPWM_Values, m_tPWM_Values, u16BackLeftVal );
	CALC_PWM_DIFF( tPWM_DiffValues, tPWM_Values, m_tPWM_Values, u16TailVal );
#endif

	tPWM_DiffValues.i16FrontRightVal = tPWM_Values.i16FrontRightVal - m_tPWM_Values.i16FrontRightVal;
	tPWM_DiffValues.i16FrontLeftVal = tPWM_Values.i16FrontLeftVal - m_tPWM_Values.i16FrontLeftVal;
	tPWM_DiffValues.i16BackRightVal = tPWM_Values.i16BackRightVal - m_tPWM_Values.i16BackRightVal;
	tPWM_DiffValues.i16BackLeftVal = tPWM_Values.i16BackLeftVal - m_tPWM_Values.i16BackLeftVal;
	tPWM_DiffValues.i16TailVal = tPWM_Values.i16TailVal - m_tPWM_Values.i16TailVal;

	tPWM_IncremnetValues.i16FrontRightVal = tPWM_DiffValues.i16FrontRightVal / POSITION_STEPS;
	tPWM_IncremnetValues.i16FrontLeftVal = tPWM_DiffValues.i16FrontLeftVal / POSITION_STEPS;
	tPWM_IncremnetValues.i16BackRightVal = tPWM_DiffValues.i16BackRightVal / POSITION_STEPS;
	tPWM_IncremnetValues.i16BackLeftVal = tPWM_DiffValues.i16BackLeftVal / POSITION_STEPS;
	tPWM_IncremnetValues.i16TailVal = tPWM_DiffValues.i16TailVal / POSITION_STEPS;

	if(m_bAllInitialized){

		// POSITION_STEPS

		for(u8StepIdx = 0; u8StepIdx < POSITION_STEPS; u8StepIdx++){

			m_tPWM_Values.i16FrontRightVal += tPWM_IncremnetValues.i16FrontRightVal;
			m_tPWM_Values.i16FrontLeftVal += tPWM_IncremnetValues.i16FrontLeftVal;
			m_tPWM_Values.i16BackRightVal += tPWM_IncremnetValues.i16BackRightVal;
			m_tPWM_Values.i16BackLeftVal += tPWM_IncremnetValues.i16BackLeftVal;
			m_tPWM_Values.i16TailVal += tPWM_IncremnetValues.i16TailVal;

			tPWM_CurrentValues_Corrected = m_tPWM_Values;
			// Right Side needs correction
			// if Left is 1000, then Right is 5000
			tPWM_CurrentValues_Corrected.i16FrontRightVal = m_i16MaxServoValue - (tPWM_CurrentValues_Corrected.i16FrontRightVal - m_i16MinServoValue);
			tPWM_CurrentValues_Corrected.i16BackRightVal = m_i16MaxServoValue - (tPWM_CurrentValues_Corrected.i16BackRightVal - m_i16MinServoValue);

			eTimerRet &= ePWM_Write(m_tPWM_Indicies.tFrontLeftIdx, tPWM_CurrentValues_Corrected.i16FrontLeftVal);
			eTimerRet &= ePWM_Write(m_tPWM_Indicies.tFrontRightIdx, tPWM_CurrentValues_Corrected.i16FrontRightVal);

			eTimerRet &= ePWM_Write(m_tPWM_Indicies.tBackLeftIdx, tPWM_CurrentValues_Corrected.i16BackLeftVal);
			eTimerRet &= ePWM_Write(m_tPWM_Indicies.tBackRightIdx, tPWM_CurrentValues_Corrected.i16BackRightVal);

			eTimerRet &= ePWM_Write(m_tPWM_Indicies.tTailIdx, tPWM_CurrentValues_Corrected.i16TailVal);

			eDelay(SERVO_POSITION_DELAY/POSITION_STEPS);

		}

		if(Timer_Success == eTimerRet){
			eRetVal = Walking_Success;
		}

#if 0
		// Right Side needs correction
		// if Left is 1000, then Right is 5000
		tPWM_Values.u16FrontRightVal = m_u16MaxServoValue - (tPWM_Values.u16FrontRightVal - m_u16MinServoValue);
		tPWM_Values.u16BackRightVal = m_u16MaxServoValue - (tPWM_Values.u16BackRightVal - m_u16MinServoValue);

		eTimerRet &= ePWM_Write(m_tPWM_Indicies.tFrontLeftIdx, tPWM_Values.u16FrontLeftVal);
		eTimerRet &= ePWM_Write(m_tPWM_Indicies.tFrontRightIdx, tPWM_Values.u16FrontRightVal);

		eTimerRet &= ePWM_Write(m_tPWM_Indicies.tBackLeftIdx, tPWM_Values.u16BackLeftVal);
		eTimerRet &= ePWM_Write(m_tPWM_Indicies.tBackRightIdx, tPWM_Values.u16BackRightVal);

		eTimerRet &= ePWM_Write(m_tPWM_Indicies.tTailIdx, tPWM_Values.u16TailVal);

		if(Timer_Success == eTimerRet){
			eDelay(SERVO_POSITION_DELAY);

			m_tPWM_Values = tPWM_Values;
			eRetVal = Walking_Success;
		}
#endif
	}

	return eRetVal;
}


// Functions--------------------------------

Walking_Result_e eWlk_Legs_Init(PWM_Index_t tFrontLeft, PWM_Index_t tFrontRight, PWM_Index_t tBackLeft, PWM_Index_t tBackRight, PWM_Index_t tTail){

	m_i16MinServoValue = (m_cu16MaxPWMValue * 25) / 1000;	// 2,5%
	m_i16MaxServoValue = (m_cu16MaxPWMValue * 125) / 1000;	// 12,5%

	PWM_Values_t tPWM_Values = {
		.i16FrontLeftVal = m_i16MinServoValue,
		.i16FrontRightVal = m_i16MinServoValue,
		.i16BackLeftVal = m_i16MinServoValue,
		.i16BackRightVal = m_i16MinServoValue,
		.i16TailVal = m_i16MinServoValue
	};
	//---

	if(-1 != tFrontLeft && -1 != tFrontRight && -1 != tBackLeft && -1 != tBackRight && -1 != tTail){
		m_tPWM_Indicies.tFrontLeftIdx = tFrontLeft;
		m_tPWM_Indicies.tFrontRightIdx = tFrontRight;
		m_tPWM_Indicies.tBackLeftIdx = tBackLeft;
		m_tPWM_Indicies.tBackRightIdx = tBackRight;
		m_tPWM_Indicies.tTailIdx = tTail;

		m_bAllInitialized = true;
	}

	return m_eWriteServos(tPWM_Values);
}



Walking_Result_e eWlk_LayDown(void){

	PWM_Values_t tPWM_Values = {
		.i16FrontLeftVal = m_i16MinServoValue,
		.i16FrontRightVal = m_i16MinServoValue,
		.i16BackLeftVal = m_i16MinServoValue,
		.i16BackRightVal = m_i16MinServoValue,
		.i16TailVal = m_i16MinServoValue
	};

	return m_eWriteServos(tPWM_Values);
}


Walking_Result_e eWlk_Sit(void){

	uint16_t u16RelativeDistance = m_i16MaxServoValue - m_i16MinServoValue;
	uint16_t u16RelativeDistanceFront = u16RelativeDistance/2;
	uint16_t u16RelativeDistanceBack = (uint16_t)((u16RelativeDistance*20)/100);

	PWM_Values_t tPWM_Values = {
		.i16FrontLeftVal = m_i16MinServoValue + u16RelativeDistanceFront,
		.i16FrontRightVal = m_i16MinServoValue + u16RelativeDistanceFront,
		.i16BackLeftVal = m_i16MinServoValue + u16RelativeDistanceBack,
		.i16BackRightVal = m_i16MinServoValue + u16RelativeDistanceBack,
		.i16TailVal = u16RelativeDistanceFront
	};

	return m_eWriteServos(tPWM_Values);
}

Walking_Result_e eWlk_Stand(void){

	uint16_t u16RelativeDistance = (m_i16MaxServoValue - m_i16MinServoValue)/2;

	PWM_Values_t tPWM_Values = {
		.i16FrontLeftVal = m_i16MinServoValue + u16RelativeDistance,
		.i16FrontRightVal = m_i16MinServoValue + u16RelativeDistance,
		.i16BackLeftVal = m_i16MinServoValue + u16RelativeDistance,
		.i16BackRightVal = m_i16MinServoValue + u16RelativeDistance,
		.i16TailVal = m_i16MaxServoValue
	};

	return m_eWriteServos(tPWM_Values);
}



Walking_Result_e eWlk_StepForward(void){
	Walking_Result_e eRetVal = Walking_Failed;

	return eRetVal;
}

Walking_Result_e eWlk_StepBackward(void){
	Walking_Result_e eRetVal = Walking_Failed;

	return eRetVal;
}



Walking_Result_e eWlk_Happy(void){
#if 0
	Walking_Result_e eRetVal = Walking_Failed;

	return eRetVal;
#else
	uint16_t u16RelativeDistance = m_i16MaxServoValue - m_i16MinServoValue;
	uint16_t u16RelativeDistanceFront = u16RelativeDistance/2;
	uint16_t u16RelativeDistanceBack = (uint16_t)((u16RelativeDistance*20)/100);

	PWM_Values_t tPWM_Values = {
		.i16FrontLeftVal = m_i16MinServoValue,
		.i16FrontRightVal = m_i16MinServoValue,
		.i16BackLeftVal = m_i16MinServoValue + u16RelativeDistanceBack,
		.i16BackRightVal = m_i16MinServoValue + u16RelativeDistanceBack,
		.i16TailVal = u16RelativeDistanceFront
	};

	return m_eWriteServos(tPWM_Values);
#endif
}

Walking_Result_e eWlk_Dance(void){
	Walking_Result_e eRetVal = Walking_Failed;

	return eRetVal;
}


// EOF
