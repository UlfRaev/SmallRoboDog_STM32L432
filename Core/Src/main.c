/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "gpio_mcu_abstraction.h"
#include "timer_abstraction.h"
#include "i2c_ctrl_abstraction.h"
#include "adc_mcu_abstraction.h"

#include "ssd1306.h"

#include "walking.h"

#include "dogface.h"
#include "batteryindicator.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

typedef enum{
	Dog_Default,
	Dog_Excted,
	Dog_Pet,
	Dog_PetFinish,
	Dog_PetDisapointed,

	Dog_EmptyBattery
}Dog_State_e;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

static Pin_Index_t m_tBttRight;
static Pin_Index_t m_tBttMiddle;
static Pin_Index_t m_tBttLeft;

static Pin_Index_t m_tInterrupt;

OLED_Index_t m_tSSD1306;
static uint8_t m_au8ScreenBuffer[SSD1306_BUFFERSIZE_128x64];

volatile Dog_State_e m_eDogState = Dog_Default;
static bool m_bDogBlink = false;
volatile bool m_bFaceDrawn = false;

static bool m_bEmptyBattery = false;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

vGPIO_INT_CB_tf tfGPIO_CB;

static void m_vDogFaceHandler(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void tfGPIO_CB(Pin_Index_t tPinIdx){

	Dog_State_e m_eDogStateOld = m_eDogState;

	if(tPinIdx == m_tInterrupt){
		if( GPIO_LOW == eGPIO_PinRead(tPinIdx) ) {
		__NOP();
		}
	}
	if(Dog_EmptyBattery != m_eDogState){
		if(GPIO_LOW == eGPIO_PinRead(m_tBttRight) ){
			m_eDogState = Dog_Excted;
		}

		if(GPIO_LOW == eGPIO_PinRead(m_tBttMiddle) ){
			m_eDogState = Dog_Default;
		}

		if(GPIO_LOW == eGPIO_PinRead(m_tBttLeft) ){
			m_eDogState = Dog_Pet;
		}
	}

	if(m_eDogStateOld != m_eDogState){
		m_bFaceDrawn = false;
	}
}


static void m_vDogFaceHandler(void){

	/*
	Dog_Default,
	Dog_Excted,
	Dog_Pet,
	Dog_PetFinish,
	Dog_PetDisapointed
	 */
	OLED_Result_e eOLEDret = OLED_Failed;

	if(!m_bFaceDrawn){

		switch(m_eDogState){

		case Dog_Default:
			if(m_bDogBlink){
				eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogDefaultBlink);
			}
			else{
				eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogDefault);
			}
			break;

		case Dog_Excted:
			if(m_bDogBlink){
				eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogExcitedBlink);
			}
			else{
				eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogExcited);
			}
			break;

		case Dog_Pet:
			eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPet);
			break;

		case Dog_PetFinish:
			eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPetFinish);
			break;

		case Dog_PetDisapointed:
			eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_DogPetStop);
			break;

		case Dog_EmptyBattery:
			eOLEDret = eOLED_SSD1306_DrawBitMap(m_tSSD1306, &g_tBM_BatteryLow);
			break;

		} // end switch
	} // end if (!m_bFaceDrawn)

	if(OLED_Success == eOLEDret){
		m_bFaceDrawn = true;
	}
} // end m_vDogFaceHandler

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_TIM1_Init();
  MX_TIM16_Init();
  /* USER CODE BEGIN 2 */

  	// Set up I2C and Display
  	I2C_Index_t tI2Cidx = tI2C_Ctrl_Init(&hi2c1, Bus_Interrupt);

  	m_tSSD1306 = tOLED_SSD1306_I2C_Init(tI2Cidx, 0x3C, OLED_SSD1306_128x64, m_au8ScreenBuffer, 2);

  	OLED_config_t tOLEDconfig = {	.eOLED_ColourInvert = OLED_InvertNone,
  								.eOLED_MirrorHorizontal = OLED_Mirror_None,
  								.eOLED_MirrorVertical = OLED_Mirror_None,
  								.u8Contrast = 0x01,
  								.ptFont = NULL };
  	eOLED_SSD1306_Config(m_tSSD1306, tOLEDconfig);

  	// Setup ADC
  	// ADC In ADC 1 Chl 12
  	ADC_Index_t tADC_Pin = tADC_Channel_Init(&hadc1, 12, Bus_Interrupt);

  	ADC_Value_t tADC_Value;

  	const float cfV_Ref = 3.3;
  	const uint32_t cu32MaxVal = (1 << (12) )-1;

  	eADC_RequestValue(tADC_Pin);
  	eADC_GetValue(tADC_Pin, &tADC_Value);
  	float fBattVoltage;

  	// Setup Timer, PWM and Legs
  	Timer_Index_t tTIMER_1 = tTimer_Init(&htim1, Bus_Blocking);
  	Timer_Index_t tTIMER_16 = tTimer_Init(&htim16, Bus_Blocking);

  	TimerConfig_t tTimerConfig_ServoPWM = {
  			.tfTimer_INT_CB = NULL,
  			.eTimerCountType = TIM_COUNTERMODE_UP,
  			.u32Prescaler = WALKING_PSC_VAL,
  			.u32AutoReloadRegister = WALKING_ARR_VAL
  	};

  	eTimer_Config(tTIMER_1, tTimerConfig_ServoPWM);
  	eTimer_Config(tTIMER_16, tTimerConfig_ServoPWM);

  	PWM_Index_t tFrontRight = tPWM_Init(tTIMER_1, 4, PWM_DefaultPin);
  	PWM_Index_t tBackRight = tPWM_Init(tTIMER_1, 1, PWM_DefaultPin);
  	PWM_Index_t tFrontLeft = tPWM_Init(tTIMER_1, 3, PWM_ComplimenteryPin);
  	PWM_Index_t tTail = tPWM_Init(tTIMER_1, 2, PWM_ComplimenteryPin);
  	PWM_Index_t tBackLeft = tPWM_Init(tTIMER_16, 1, PWM_ComplimenteryPin);

  	while(-1 == tFrontRight || -1 == tBackRight || -1 == tFrontLeft || -1 == tBackLeft || -1 == tTail){
  		;
  	}

  	while(Walking_Failed == eWlk_Legs_Init(tFrontLeft, tFrontRight, tBackLeft, tBackRight, tTail)){
  		;
  	}

  	// Setup GPIOs
	Port_Index_t tGPIO_A = tGPIO_Port_Init(GPIOA);
	Port_Index_t tGPIO_B = tGPIO_Port_Init(GPIOB);

	Pin_Index_t tLED_Pin = tGPIO_Pin_Init(tGPIO_B, 3);
	GPIO_Config_t tLedPinConfig = { .bIsInput = 0, .bHasPullUp = 0, .eState = GPIO_LOW };
	eGPIO_PinConfig(tLED_Pin, tLedPinConfig );

	// Button Right PB7
  	// Button Middle PA3
  	// Button Left PA2
	// Interrupt PA12

	m_tBttRight = tGPIO_Pin_Init(tGPIO_A, 2);
	GPIO_Config_t tBttRightPinConfig = { .bIsInput = 1, .bHasPullUp = 0, .eINTtype = INT_NoINT};
  	eGPIO_PinConfig(m_tBttRight, tBttRightPinConfig);

  	m_tBttMiddle = tGPIO_Pin_Init(tGPIO_A, 3);
  	GPIO_Config_t tBttMiddlePinConfig = { .bIsInput = 1, .bHasPullUp = 0, .eINTtype = INT_NoINT };
  	eGPIO_PinConfig(m_tBttMiddle, tBttMiddlePinConfig);

  	m_tBttLeft = tGPIO_Pin_Init(tGPIO_B, 7);
  	GPIO_Config_t tBttLeftPinConfig = { .bIsInput = 1, .bHasPullUp = 0, .eINTtype = INT_NoINT };
  	eGPIO_PinConfig(m_tBttLeft, tBttLeftPinConfig);

  	m_tInterrupt = tGPIO_Pin_Init(tGPIO_A, 12);
  	GPIO_Config_t tINTconfig = { .bIsInput = 1, .bHasPullUp = 0, .eINTtype = INT_Falling};
  	eGPIO_PinConfig(m_tInterrupt, tINTconfig);
  	eGPIO_INT_Register(m_tInterrupt, tfGPIO_CB);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  	uint32_t u32Tick = 0;
	uint32_t u32Delay = 1;

	HAL_TickFreqTypeDef tTickFreq = HAL_GetTickFreq();

	if(HAL_TICK_FREQ_1KHZ == tTickFreq){
	  u32Delay *= 1000;
	}
	else if(HAL_TICK_FREQ_10HZ == tTickFreq){
	  u32Delay *= 10;
	}
	else if(HAL_TICK_FREQ_100HZ == tTickFreq){
	  u32Delay *= 100;
	}

	uint32_t u32TickMatch = HAL_GetTick() + u32Delay;

  while (1)
  {

	  u32Tick = HAL_GetTick();
	  if(u32TickMatch == u32Tick){

			eADC_RequestValue(tADC_Pin);
			eADC_GetValue(tADC_Pin, &tADC_Value);

			fBattVoltage = (cfV_Ref/cu32MaxVal) * tADC_Value.Data_u.u16;

			if(1.9 <= fBattVoltage && fBattVoltage <= 3.3 ){
				__NOP();
			}
			else{
				m_bEmptyBattery = true;
			}

			// a Measured Value of 1.9 - 2.1 means fully operational


		  m_vDogFaceHandler();

		  /*
			Dog_Default, 	used
			Dog_Excted,  	used
			Dog_Pet,		used
			Dog_PetFinish,
			Dog_PetDisapointed
		  */

		  switch(m_eDogState){

		  case Dog_Default:
			  eWlk_LayDown();
			  break;

		  case Dog_Excted:
			  eWlk_Sit();
			  break;

		  case Dog_Pet:
			  eWlk_Happy();
			  // eWlk_Stand();
			  break;

		  case Dog_PetFinish:

			  break;

		  case Dog_PetDisapointed:

			  break;

		  case Dog_EmptyBattery:
			  // Do Nothing
			  __NOP();
			  break;
		  }

		  u32TickMatch = HAL_GetTick() + u32Delay;
	  } // end if (u32TickMatch == u32Tick)

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSE|RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 16;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enable MSI Auto calibration
  */
  HAL_RCCEx_EnableMSIPLLMode();
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

#if 0
/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}
#endif

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
