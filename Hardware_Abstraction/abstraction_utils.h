// file:    abstraction_utils.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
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

// Makros------------------------------------


// Functions---------------------------------


Utility_Result_e eDelay(uint32_t u32Milliseconds);



#endif /* ABSTRACTION_UTILS_H_ */

// EOF
