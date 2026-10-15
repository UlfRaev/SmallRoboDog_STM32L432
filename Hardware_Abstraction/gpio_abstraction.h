// file:    gpio_abstraction.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef GPIO_ABSTRACTION_H_
#define GPIO_ABSTRACTION_H_
// Includes----------------------------------

#include <inttypes.h>

#include "abstraction_config.h"
#include "bus_utils.h"

// Defines-----------------------------------


// Typedefs----------------------------------
typedef enum{
	GPIO_Error = -1,
	GPIO_LOW = 0,
	GPIO_HIGH = 1
}GPIO_State_e;

typedef enum{
	GPIO_Failed = 0,
	GPIO_Success = 1
}GPIO_Result_e;


typedef enum{
	INT_NoINT = 0,
	INT_Change = 1,
	INT_Rising = 2,
	INT_Falling = 3
}GPIO_InteruptType_e;

typedef struct GPIO_Config_str{
	uint8_t bIsInput :1;
	uint8_t bHasPullUp :1;

	GPIO_InteruptType_e eINTtype :2;
	GPIO_State_e eState;
}GPIO_Config_t;


typedef BusIdx_t Port_Index_t;
typedef BusIdx_t Pin_Index_t;

// Makros------------------------------------


// Functions---------------------------------

// Interrupt Callback
typedef void vGPIO_INT_CB_tf(Pin_Index_t tPinIdx);


#endif /* GPIO_ABSTRACTION_H_ */

// EOF
