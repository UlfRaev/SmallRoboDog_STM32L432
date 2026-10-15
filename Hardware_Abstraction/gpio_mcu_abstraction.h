// file:    gpio_mcu_abstraction.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef GPIO_MCU_ABSTRACTION_H_
#define GPIO_MCU_ABSTRACTION_H_

// Includes----------------------------------

#include "gpio_abstraction.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Functions---------------------------------

// Port Functions
Port_Index_t tGPIO_Port_Init(void * pvGPIO_Port_Hdl);

GPIO_Result_e eGPIO_PortRead(Port_Index_t tPortIdx, GPIO_State_e * eaPinStatesDst);

GPIO_Result_e eGPIO_PortWrite(Port_Index_t tPortIdx, GPIO_State_e * eaPinStatesSrc);

// Pin Functions
Pin_Index_t tGPIO_Pin_Init(Port_Index_t tPortIdx, uint16_t u16PinNbr);

GPIO_State_e eGPIO_PinRead(Pin_Index_t tPinIdxn);

GPIO_Result_e eGPIO_PinWrite(Pin_Index_t tPinIdx, GPIO_State_e ePinState);

GPIO_Result_e eGPIO_PinToggle(Pin_Index_t tPinIdx);

GPIO_Result_e eGPIO_PinConfig(Pin_Index_t tPinIdx, GPIO_Config_t tPinConfig);

GPIO_Result_e eGPIO_INT_Register(Pin_Index_t tPinIdx, vGPIO_INT_CB_tf * tfGPIO_INT_CB);

GPIO_Result_e eGPIO_INT_Deregister(Pin_Index_t tPinIdx, vGPIO_INT_CB_tf * tfGPIO_INT_CB);


#endif /* GPIO_MCU_ABSTRACTION_H_ */

// EOF
