// file:    bus_utils.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    April 2026
// license: MIT
// brief:

#ifndef BUS_UTILS_H_
#define BUS_UTILS_H_

// Includes----------------------------------
#include <inttypes.h>

#include "abstraction_config.h"

// Defines-----------------------------------


// Typedefs----------------------------------
typedef enum{
	Bus_NoType,
	Bus_Blocking,
	Bus_Interrupt,
	Bus_DMA
}Bus_Type_e;

typedef enum{
	Bus_Failed = 0,
	Bus_Success,
	Bus_Timeout
}Bus_Result_e;

typedef int16_t BusIdx_t;


// indicate where the Section for the specific Bus Protocol starts
typedef enum{
	Bus_NoProtocoll = -1,
	Bus_I2C_Ctrl = 0,
	Bus_I2C_Trgt = Bus_I2C_Ctrl + I2C_CTRL_CNT,
	Bus_Uart = Bus_I2C_Trgt + I2C_TRGT_CNT,
	Bus_SPI_Main = Bus_Uart + UART_CNT,
	Bus_SPI_Sub = Bus_SPI_Main + SPI_MAIN_CNT,
	Bus_ADC = Bus_SPI_Sub + SPI_SUB_CNT,
}Bus_Protocoll_e;

// Makros------------------------------------
#define CHECK_ARRAY_HDL_SIZE( BUS_CNT, HDL_ARRAY ) \
	do{ (void)sizeof(uint8_t [ BUS_CNT <= (sizeof(HDL_ARRAY) / sizeof(HDL_ARRAY[0])) ? 1 : -1 ]); }while(0)


// Functions---------------------------------
BusIdx_t tBus_Register(Bus_Protocoll_e eBusProtocoll, BusIdx_t tBusSrcIdx);

Bus_Result_e eBus_SetBusy(BusIdx_t tBusDstIdx);
Bus_Result_e eBus_HandleINT(BusIdx_t tBusDstIdx);


Bus_Result_e eBus_Hold(BusIdx_t tBusDstIdx);


#endif /* BUS_UTILS_H_ */

// EOF
