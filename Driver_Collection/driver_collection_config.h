// file:    driver_collection_config.h
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

#ifndef DRIVER_COLLECTION_CONFIG_H_
#define DRIVER_COLLECTION_CONFIG_H_
// Includes----------------------------------


// Defines-----------------------------------
#define PWM_IC_CNT 0


#define ADC_IC_CNT 0


#define GPIO_MCP23x17_IC_CNT 1

#define GPIO_IC_CNT ( GPIO_MCP23x17_IC_CNT )


#define EERPOM_FRAM_I2C_CNT 1

#define EERPOM_FRAM_SPI_CNT 0

#define EEPROM_FRAM_CNT (EERPOM_FRAM_I2C_CNT + EERPOM_FRAM_SPI_CNT)


#define OLED_IC_SPI_CNT 0

#define OLED_IC_I2C_CNT 1

#define OLED_IC_CNT (OLED_IC_SPI_CNT + OLED_IC_I2C_CNT)


#define DISPLAY_CNT (OLED_IC_CNT)

#define SERVO_CNT 5

// Typedefs----------------------------------


// Makros------------------------------------


// Functions---------------------------------

#endif /* DRIVER_COLLECTION_CONFIG_H_ */
