// file:    spi_abstraction.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef SPI_ABSTRACTION_H_
#define SPI_ABSTRACTION_H_

// Includes----------------------------------
#include "abstraction_config.h"

#include "bus_utils.h"

// Defines-----------------------------------


// Typedefs----------------------------------
typedef enum{
	SPI_Failed = 0,
	SPI_Success = 1,
	SPI_Busy,
	SPI_Timeout
}SPI_Result_e;

typedef BusIdx_t SPI_Index_t;

typedef enum{
	SPI_Main,
	SPI_Sub
}SPI_DeviceType_e;

// Makros------------------------------------


// Functions---------------------------------


#endif /* SPI_ABSTRACTION_H_ */

// EOF

