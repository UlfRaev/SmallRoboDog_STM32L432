// file:    adc_abstraction.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

#ifndef ADC_ABSTRACTION_H_
#define ADC_ABSTRACTION_H_
// Includes----------------------------------

#include <inttypes.h>

#include "abstraction_config.h"
#include "bus_utils.h"

// Defines-----------------------------------


// Typedefs----------------------------------

typedef enum{
	ADC_Failed = 0,
	ADC_Success = 1,
	ADC_Timeout,
	ADC_Busy
}ADC_Result_e;

typedef BusIdx_t ADC_Index_t;

// Interrupt Callback
typedef void vADC_INT_CB_tf(ADC_Index_t ADC_Channel_Index_t);

typedef struct ADC_Config_str{
	vADC_INT_CB_tf * tfADC_INT_CB;
}ADC_Config_t;


typedef struct ADC_Value_str {
    uint8_t u8CntSignificantBit;
    union ADC_Data_u {
        uint8_t  u8;
        uint16_t u16;
        uint32_t u32;
    } Data_u;
}ADC_Value_t;


// Makros------------------------------------


// Functions---------------------------------


#endif /* ADC_ABSTRACTION_H_ */

// EOF
