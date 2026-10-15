// file:    spi_main_abstraction.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef SPI_MAIN_ABSTRACTION_H_
#define SPI_MAIN_ABSTRACTION_H_
// Includes----------------------------------
#include <stdlib.h>
#include <inttypes.h>

#include "spi_abstraction.h"

// Defines-----------------------------------


// Typedefs----------------------------------


// Makros------------------------------------


// Functions---------------------------------

SPI_Index_t tSPI_Main_Init(void * pvSPI_Hdl, Bus_Type_e eBusType);

SPI_Result_e eSPI_Main_Tx(SPI_Index_t tSPIidx, void * pvDataSrc, size_t tDataSize);
SPI_Result_e eSPI_Main_Rx(SPI_Index_t tSPIidx, void * pvDataDst, size_t tDataSize);
SPI_Result_e eSPI_Main_TxRx(SPI_Index_t tSPIidx, void * pvDataSrc, void * pvDataDst, size_t tDataSize);

SPI_Result_e eSPI_Main_Flush(SPI_Index_t tSPIidx);


#endif /* SPI_MAIN_ABSTRACTION_H_ */

// EOF
