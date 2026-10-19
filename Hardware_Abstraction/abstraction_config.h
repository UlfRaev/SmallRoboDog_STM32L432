// file:    abstraction_config.h
// author:  Ulf Raevson (ulf.raevson@gmx.de)
// year:    April 2026
// license: MIT
// brief:

#ifndef ABSTRACTION_CONFIG_H_
#define ABSTRACTION_CONFIG_H_

// Includes----------------------------------


// Defines-----------------------------------
#define FREERTOS 1

#define THREADX 0

#if FREERTOS | THREADX
#define RTOS 1
#else
#define RTOS 0
#endif

#if	(!RTOS )
#define BAREMETAL 1
#endif


#define I2C_CTRL_CNT 1

#define I2C_TRGT_CNT 0

#define I2C_CNT ( I2C_CTRL_CNT + I2C_TRGT_CNT )

#define UART_CNT 0

#define SPI_MAIN_CNT 0

#define SPI_SUB_CNT 0

#define SPI_CNT ( SPI_MAIN_CNT + SPI_SUB_CNT )


#define PWM_PIN_CNT 5

#define ADC_CNT 2

#define GPIO_CNT 5


#define BUS_CNT (I2C_CNT + UART_CNT + SPI_CNT + ADC_CNT)

#define PERIPHERAL_CNT (PWM_PIN_CNT + GPIO_CNT + BUS_CNT)

// Typedefs----------------------------------


// Makros------------------------------------


// Functions---------------------------------


#endif /* ABSTRACTION_CONFIG_H_ */

// EOF
