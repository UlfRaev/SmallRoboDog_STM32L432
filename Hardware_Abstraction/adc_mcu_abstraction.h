// file:    adc_mcu_abstraction.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    October 2026
// license: MIT
// brief:

#ifndef ADC_MCU_ABSTRACTION_H_
#define ADC_MCU_ABSTRACTION_H_
// Includes----------------------------------

#include "adc_abstraction.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Functions---------------------------------

ADC_Index_t tADC_Channel_Init(void * pvTimerHdl, uint8_t u8ADC_Chl, Bus_Type_e eBusType);
ADC_Result_e eADC_Channel_Config(ADC_Index_t tADC_Idx, ADC_Config_t tADC_config);

ADC_Result_e eADC_RequestValue(ADC_Index_t tADC_Idx);
ADC_Result_e eADC_Flush(ADC_Index_t tADC_Idx);
ADC_Result_e eADC_GetValue(ADC_Index_t tADC_Idx, ADC_Value_t * tADC_Value);


#endif /* ADC_MCU_ABSTRACTION_H_ */

// EOF
