// file:    i2c_ctrl_abstraction.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    April 2026
// license: MIT
// brief:

#ifndef I2C_CTRL_ABSTRACTION_H_
#define I2C_CTRL_ABSTRACTION_H_

// Includes----------------------------------
#include <stdlib.h>
#include <inttypes.h>

#include "i2c_abstraction.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Functions---------------------------------

I2C_Index_t tI2C_Ctrl_Init(void * pvI2C_Hdl, Bus_Type_e eBusType);

I2C_Result_e eI2C_Ctrl_Tx(I2C_Index_t tI2Cidx, uint8_t * pu8DataSrc, size_t tDataSize, I2C_Flow_e eFlow);
I2C_Result_e eI2C_Ctrl_Rx(I2C_Index_t tI2Cidx, uint8_t * pu8DataDst, size_t tDataSize, I2C_Flow_e eFlow);

I2C_Result_e eI2C_Ctrl_Flush(I2C_Index_t tI2Cidx);

I2C_Result_e eI2C_Ctrl_TrgtAddr_Set(I2C_Index_t tI2Cidx, uint16_t u16TrgtAddr, I2C_AddrType_e eAddrType);

#endif /* I2C_CTRL_ABSTRACTION_H_ */

// EOF
