// file:    i2c_abstraction.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    April 2026
// license: MIT
// brief:

#ifndef I2C_ABSTRACTION_H_
#define I2C_ABSTRACTION_H_

// Includes----------------------------------
#include "abstraction_config.h"

#include "bus_utils.h"

// Defines-----------------------------------
#define INVALID_I2C_ADDR 0xffff


// Typedefs----------------------------------
typedef enum{
	I2C_Failed = 0,
	I2C_Success = 1,
	I2C_Busy,
	I2C_Timeout
}I2C_Result_e;


typedef enum{
	I2C_StartContinue,
	I2C_End
}I2C_Flow_e;


typedef enum{
	I2C_Tx,
	I2C_Rx
}I2C_Direction_e;

typedef enum{
	I2C_NoType,
	I2C_7BitAddr,
	I2C_10BitAddr
}I2C_AddrType_e;

typedef BusIdx_t I2C_Index_t;

typedef enum{
	I2C_Controller,
	I2C_Target
}I2C_DeviceType_e;

// Makros------------------------------------


// Functions---------------------------------


#endif /* I2C_ABSTRACTION_H_ */

// EOF
