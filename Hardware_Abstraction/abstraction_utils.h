// file:    abstraction_utils.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    April 2026
// license: MIT
// brief:

#ifndef ABSTRACTION_UTILS_H_
#define ABSTRACTION_UTILS_H_

// Includes----------------------------------
#include <inttypes.h>

#include "abstraction_config.h"

// Defines-----------------------------------


// Typedefs----------------------------------
typedef enum{
	Utility_Failed = 0,
	Utility_Success = 1
}Utility_Result_e;

typedef enum{
	Tick_Freq_10HZ,
	Tick_Freq_100HZ,
	Tick_Freq_1KHZ,
	Tick_Freq_Undefined
}TickFrequncy_e;

// Makros------------------------------------


// Functions---------------------------------


Utility_Result_e eDelay(uint32_t u32Milliseconds);
Utility_Result_e eBlockingDelay(uint32_t u32Milliseconds);

uint32_t u32TickGet(void);
TickFrequncy_e eTickFrequencyGet(void);


#endif /* ABSTRACTION_UTILS_H_ */

// EOF
