// file:    gpio_abstraction.c
// author:  Ulf Raevson (ulf.raevson@raev.org)
// year:    May 2026
// license: MIT
// brief:

// Includes----------------------------------

#include <stdlib.h>
#include <inttypes.h>

#include "stm32l4xx_hal.h"

#include "gpio_mcu_abstraction.h"
#include "mcu_int.h"

// Defines-----------------------------------
#define GPIO_INT_MAX_CNT 16

#define DEFAULT_INT_HDL {.tPortIdx = -1, .tPinIdx = -1, .tfGPIO_INT_CB = NULL}

#define DEFAULT_PIN_HDL { .tPortIdx = -1, .u16PinNbr = -1, .tPinConfig = { 			\
															.bIsInput = 1, 			\
															.bHasPullUp = 0, 		\
															.eINTtype = INT_NoINT, 	\
															.eState = GPIO_Error } }

// Typedefs----------------------------------

typedef struct PinHdl_str{
	Port_Index_t tPortIdx;
	GPIO_Config_t tPinConfig;
	uint16_t u16PinNbr;
}PinHdl_t;

typedef struct PortHdl_str{
	GPIO_TypeDef * ptHAL_Port;
	uint8_t u8PinPerPort;
}PortHdl_t;

typedef struct InterruptHdl_str{
	Port_Index_t tPortIdx;
	Pin_Index_t tPinIdx;
	vGPIO_INT_CB_tf * tfGPIO_INT_CB;
}InterruptHdl_t;

typedef struct InterruptIRQn_str{
	int16_t i16ExtiTblIdx;
	IRQn_Type eIRQtype;
}InterruptIRQn_t;

// Makros------------------------------------


// Static Function Prototypes----------------
static InterruptIRQn_t m_tGetExtiTblIdx(uint16_t u16PinBbr);


// Static Global Variables-------------------

static PortHdl_t m_atPortHdlTbl[] = {
#ifdef GPIOA
		{.ptHAL_Port = GPIOA, .u8PinPerPort = 16},
#endif
#ifdef GPIOB
		{.ptHAL_Port = GPIOB, .u8PinPerPort = 16},
#endif
#ifdef GPIOC
		{.ptHAL_Port = GPIOC, .u8PinPerPort = 16},
#endif
#ifdef GPIOD
		{.ptHAL_Port = GPIOD, .u8PinPerPort = 16},
#endif
#ifdef GPIOE
		{.ptHAL_Port = GPIOE, .u8PinPerPort = 16},
#endif
#ifdef GPIOF
		{.ptHAL_Port = GPIOF, .u8PinPerPort = 16},
#endif
#ifdef GPIOG
		{.ptHAL_Port = GPIOG, .u8PinPerPort = 16},
#endif
#ifdef GPIOH
		{.ptHAL_Port = GPIOH, .u8PinPerPort = 2},
#endif
};


static PinHdl_t m_atPinHdlTbl[GPIO_CNT] = {
#if 1 <= GPIO_CNT
		DEFAULT_PIN_HDL,
#endif
#if 2 <= GPIO_CNT
		DEFAULT_PIN_HDL,
#endif
#if 3 <= GPIO_CNT
		DEFAULT_PIN_HDL,
#endif
#if 4 <= GPIO_CNT
		DEFAULT_PIN_HDL,
#endif
#if 5 <= GPIO_CNT
		DEFAULT_PIN_HDL,
#endif
#if 6 <= GPIO_CNT
		DEFAULT_PIN_HDL,
#endif
#if 7 <= GPIO_CNT
		DEFAULT_PIN_HDL,
#endif
#if 8 <= GPIO_CNT
		DEFAULT_PIN_HDL,
#endif
};


// 0, 1, 2, 3, 4 -> each on a separate EXTI Line
// 5 - 9 			on a common EXTI Line
// 10 -15			on a common EXTI Line

static InterruptHdl_t m_atRegisteredCallbacks[EXTI_GPIO_CNT] = {
	DEFAULT_INT_HDL,	// 0
	DEFAULT_INT_HDL,	// 1
	DEFAULT_INT_HDL,	// 2
	DEFAULT_INT_HDL,	// 3
	DEFAULT_INT_HDL,	// 4
	DEFAULT_INT_HDL,	// 5-9
	DEFAULT_INT_HDL,	// 10-15
};

// Static Functions--------------------------
static InterruptIRQn_t m_tGetExtiTblIdx(uint16_t u16PinBbr){
	InterruptIRQn_t tRetVal = {.i16ExtiTblIdx = -1};
	switch(u16PinBbr){
	case 0:
		tRetVal.i16ExtiTblIdx = EXTI_0_IDX;
		tRetVal.eIRQtype = EXTI0_IRQn;
		break;
	case 1:
		tRetVal.i16ExtiTblIdx = EXTI_1_IDX;
		tRetVal.eIRQtype = EXTI1_IRQn;
		break;
	case 2:
		tRetVal.i16ExtiTblIdx = EXTI_2_IDX;
		tRetVal.eIRQtype = EXTI2_IRQn;
		break;
	case 3:
		tRetVal.i16ExtiTblIdx = EXTI_3_IDX;
		tRetVal.eIRQtype = EXTI3_IRQn;
		break;
	case 4:
		tRetVal.i16ExtiTblIdx = EXTI_4_IDX;
		tRetVal.eIRQtype = EXTI4_IRQn;
		break;
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
		tRetVal.i16ExtiTblIdx = EXTI_5_9_IDX;
		tRetVal.eIRQtype = EXTI9_5_IRQn;
		break;
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		tRetVal.i16ExtiTblIdx = EXTI_10_15_IDX;
		tRetVal.eIRQtype = EXTI15_10_IRQn;
		break;
	}

	return tRetVal;
}

// Functions---------------------------------

// Port Functions
Port_Index_t tGPIO_Port_Init(void * pvGPIO_Port_Hdl){
	Port_Index_t tRetVal = -1;
	Port_Index_t tForIdx = 0;
	GPIO_TypeDef * ptHAL_Port = (GPIO_TypeDef *)pvGPIO_Port_Hdl;

	for(tForIdx = 0; tForIdx < (sizeof(m_atPortHdlTbl)/sizeof(m_atPortHdlTbl[0])); tForIdx++){
		if( ptHAL_Port == m_atPortHdlTbl[tForIdx].ptHAL_Port ){
			tRetVal = tForIdx;
			break;
		}
	}
	return tRetVal;
}

GPIO_Result_e eGPIO_PortRead(Port_Index_t tPortIdx, GPIO_State_e * eaPinStatesDst){
	GPIO_Result_e eRetVal = GPIO_Success;
	uint8_t u8ForIdx = 0;

	uint32_t u32MODERreg = m_atPortHdlTbl[tPortIdx].ptHAL_Port->MODER;
	uint32_t u32IDRreg = m_atPortHdlTbl[tPortIdx].ptHAL_Port->IDR;

	for(u8ForIdx = 0; u8ForIdx < m_atPortHdlTbl[tPortIdx].u8PinPerPort; u8ForIdx++){

		// Check MODER -> 00 is Input
		if( 0 == ((u32MODERreg & ~(3 << (u8ForIdx *2))) >> (u8ForIdx *2) ) ){
			// It is an Input
			if( ( u32IDRreg & (0x01 << u8ForIdx) ) >> u8ForIdx ){
				eaPinStatesDst[u8ForIdx] = GPIO_HIGH;
			}
			else{
				eaPinStatesDst[u8ForIdx] = GPIO_LOW;
			}
		}
		else{
			eaPinStatesDst[u8ForIdx] = GPIO_Error;
		}
	}

	return eRetVal;
}

GPIO_Result_e eGPIO_PortWrite(Port_Index_t tPortIdx, GPIO_State_e * eaPinStatesSrc){
	GPIO_Result_e eRetVal = GPIO_Success;

	uint8_t u8ForIdx = 0;
	uint32_t u32MODERreg = m_atPortHdlTbl[tPortIdx].ptHAL_Port->MODER;

	for(u8ForIdx = 0; u8ForIdx < m_atPortHdlTbl[tPortIdx].u8PinPerPort; u8ForIdx++){
		// Check MODER -> 01 is Output
		if( 1 == ((u32MODERreg & ~(3 << (u8ForIdx *2))) >> (u8ForIdx *2) ) ){
			// It is an Output
			if(GPIO_HIGH == eaPinStatesSrc[u8ForIdx]){
				m_atPortHdlTbl[tPortIdx].ptHAL_Port->BSRR |= (0x01UL << u8ForIdx);
			}
			else if(GPIO_LOW == eaPinStatesSrc[u8ForIdx]){
				m_atPortHdlTbl[tPortIdx].ptHAL_Port->BRR |= (0x01UL << u8ForIdx);
			}
		}
	}

	return eRetVal;
}

// Pin Functions

Pin_Index_t tGPIO_Pin_Init(Port_Index_t tPortIdx, uint16_t u16PinNbr){
	Pin_Index_t tRetVal = -1;
	uint16_t u16ForIdx = 0;
	uint32_t u32WriteReg = 0x00000001;

	for(u16ForIdx = 0; u16ForIdx < GPIO_CNT; u16ForIdx++){
		if(-1 == m_atPinHdlTbl[u16ForIdx].tPortIdx){
			m_atPinHdlTbl[u16ForIdx].tPortIdx = tPortIdx;
			m_atPinHdlTbl[u16ForIdx].u16PinNbr = u16PinNbr;
			tRetVal = u16ForIdx;

			switch( (uint32_t)m_atPortHdlTbl[tPortIdx].ptHAL_Port ){
#ifdef GPIOA
			case ((uint32_t)GPIOA):
				u32WriteReg <<= 0;
				break;
#endif
#ifdef GPIOB
			case ((uint32_t)GPIOB):
				u32WriteReg <<= 1;
				break;
#endif
#ifdef GPIOC
			case ((uint32_t)GPIOC):
				u32WriteReg <<= 2;
				break;
#endif
#ifdef GPIOD
			case ((uint32_t)GPIOD):
				u32WriteReg <<= 3;
				break;
#endif
#ifdef GPIOE
			case ((uint32_t)GPIOE):
				u32WriteReg <<= 4;
				break;
#endif
#ifdef GPIOF
			case ((uint32_t)GPIOF):
				u32WriteReg <<= 5;
				break;
#endif
#ifdef GPIOG
			case ((uint32_t)GPIOG):
				u32WriteReg <<= 6;
				break;
#endif
#ifdef GPIOH
			case ((uint32_t)GPIOH):
				u32WriteReg <<= 7;
				break;
#endif
			} // end switch
			RCC->AHB2ENR |= u32WriteReg;

			break; // to leave the for loop
		}
	}

	return tRetVal;
}

GPIO_State_e eGPIO_PinRead(Pin_Index_t tPinIdx){
	GPIO_State_e eRetVal = GPIO_Error;
	uint32_t u32BitMask = 0x01UL << m_atPinHdlTbl[tPinIdx].u16PinNbr;

	if(GPIO_Error != m_atPinHdlTbl[tPinIdx].tPinConfig.eState){
		if( ( m_atPortHdlTbl[m_atPinHdlTbl[tPinIdx].tPortIdx].ptHAL_Port->IDR & u32BitMask) >> m_atPinHdlTbl[tPinIdx].u16PinNbr ){
			eRetVal = GPIO_HIGH;
		}
		else{
			eRetVal = GPIO_LOW;
		}
		m_atPinHdlTbl[tPinIdx].tPinConfig.eState = eRetVal;
	}

	return eRetVal;
}

GPIO_Result_e eGPIO_PinWrite(Pin_Index_t tPinIdx, GPIO_State_e ePinState){
	GPIO_Result_e eRetVal = GPIO_Failed;
	Port_Index_t tPortIdx = m_atPinHdlTbl[tPinIdx].tPortIdx;

	if( (GPIO_Error != m_atPinHdlTbl[tPinIdx].tPinConfig.eState)
		&& (0 == m_atPinHdlTbl[tPinIdx].tPinConfig.bIsInput) ){
		if( GPIO_HIGH == ePinState ){
			m_atPortHdlTbl[tPortIdx].ptHAL_Port->BSRR |= (0x01UL << m_atPinHdlTbl[tPinIdx].u16PinNbr);
			m_atPinHdlTbl[tPinIdx].tPinConfig.eState = GPIO_HIGH;
			eRetVal = GPIO_Success;
		}
		else if(GPIO_LOW == ePinState){
			m_atPortHdlTbl[tPortIdx].ptHAL_Port->BRR |= (0x01UL << m_atPinHdlTbl[tPinIdx].u16PinNbr);
			m_atPinHdlTbl[tPinIdx].tPinConfig.eState = GPIO_LOW;
			eRetVal = GPIO_Success;
		}
	}

	return eRetVal;
}

GPIO_Result_e eGPIO_PinToggle(Pin_Index_t tPinIdx){
	GPIO_State_e eRetVal = GPIO_Failed;
	uint32_t u32BitMaskSingle = 0x03UL << (m_atPinHdlTbl[tPinIdx].u16PinNbr);
	Port_Index_t tPortIdx = m_atPinHdlTbl[tPinIdx].tPortIdx;

	if( (GPIO_Error != m_atPinHdlTbl[tPinIdx].tPinConfig.eState)
			&& (0 == m_atPinHdlTbl[tPinIdx].tPinConfig.bIsInput) ){
		if( (m_atPortHdlTbl[tPortIdx].ptHAL_Port->ODR & u32BitMaskSingle) >> m_atPinHdlTbl[tPinIdx].u16PinNbr){
			// Write LOW
			m_atPortHdlTbl[tPortIdx].ptHAL_Port->BRR |= (0x01UL << m_atPinHdlTbl[tPinIdx].u16PinNbr);
			eRetVal = GPIO_Success;
		}
		else{
			// Write HIGH
			m_atPortHdlTbl[tPortIdx].ptHAL_Port->BSRR |= (0x01UL << m_atPinHdlTbl[tPinIdx].u16PinNbr);
			eRetVal = GPIO_Success;
		}
	}
	return eRetVal;
}

GPIO_Result_e eGPIO_PinConfig(Pin_Index_t tPinIdx, GPIO_Config_t tPinConfig){
	GPIO_Result_e eRetVal = GPIO_Success;
	uint32_t u32BitMask = 0x03UL << (m_atPinHdlTbl[tPinIdx].u16PinNbr *2);
	uint32_t u32WriteReg = 0;

	Port_Index_t tPortIdx = m_atPinHdlTbl[tPinIdx].tPortIdx;
	InterruptIRQn_t tInterruptIRQn;
	uint16_t u16PinNbr = m_atPinHdlTbl[tPinIdx].u16PinNbr;

	// Mode
	// 0b00 is already Input
	m_atPortHdlTbl[tPortIdx].ptHAL_Port->MODER &= (~u32BitMask);
	if(!tPinConfig.bIsInput){
		// Set Output
		m_atPortHdlTbl[tPortIdx].ptHAL_Port->MODER |= 0x01UL << (u16PinNbr *2);
	}

	// Push Pull or Open Drain, default is push pull
	m_atPortHdlTbl[tPortIdx].ptHAL_Port->OTYPER &= (~(0x01UL << u16PinNbr ));

	// Output Speed, default Medium
	m_atPortHdlTbl[tPortIdx].ptHAL_Port->OSPEEDR &= (~u32BitMask);
	m_atPortHdlTbl[tPortIdx].ptHAL_Port->OSPEEDR |= 0x01UL << (u16PinNbr *2);

	// Pull-Up
	// 0b00 is already no PullUp
	m_atPortHdlTbl[tPortIdx].ptHAL_Port->PUPDR &= (~u32BitMask);
	if(tPinConfig.bHasPullUp){
		m_atPortHdlTbl[tPortIdx].ptHAL_Port->PUPDR |= 0x01UL << (u16PinNbr *2);
	}

	if(!tPinConfig.bIsInput){
		if( GPIO_HIGH == tPinConfig.eState ){
			m_atPortHdlTbl[tPortIdx].ptHAL_Port->BSRR |= (0x01UL << u16PinNbr );
			eRetVal = GPIO_Success;
		}
		else{
			m_atPortHdlTbl[tPortIdx].ptHAL_Port->BRR |= (0x01UL << u16PinNbr );
			eRetVal = GPIO_Success;
		}
	}
	else{
		if(INT_NoINT != tPinConfig.eINTtype){

			// Enable SYSCFG + COMP + VREFBUF clock
			RCC->APB2ENR |= 0x01;

			switch( (uint32_t)m_atPortHdlTbl[tPortIdx].ptHAL_Port ){
#ifdef GPIOA
			case ((uint32_t)GPIOA):
				u32WriteReg = 0x00;
				break;
#endif
#ifdef GPIOB
			case ((uint32_t)GPIOB):
				u32WriteReg = 0x01;
				break;
#endif
#ifdef GPIOC
			case ((uint32_t)GPIOC):
				u32WriteReg = 0x02;
				break;
#endif
#ifdef GPIOD
			case ((uint32_t)GPIOD):
				u32WriteReg = 0x03;
				break;
#endif
#ifdef GPIOE
			case ((uint32_t)GPIOE):
				u32WriteReg = 0x04;
				break;
#endif
// #ifdef GPIOH
//			case ((uint32_t)GPIOH):
//				u32WriteReg = 0x05;
//				break;
// #endif
			} // end switch

			tInterruptIRQn = m_tGetExtiTblIdx(m_atPinHdlTbl[tPinIdx].u16PinNbr);

			if( (-1 != tInterruptIRQn.i16ExtiTblIdx) && (-1 == m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tPinIdx) ){

				// PinNbr -> EXTICR-Idx
				// 0, 1, 2, 3 -> 0
				// 4, 5, 6, 7 -> 1
				// 8, 9, 10, 11 -> 2
				// 12, 13, 14, 15 -> 3

				// PinNbr -> Bitshift
				// 0, 4, 8, 12 -> 0
				// 1, 5, 9, 13 -> 4
				// 2, 6, 10, 14 -> 8
				// 3, 7, 11, 15 -> 12

				// u32WriteReg contains the Information about the source Port
				// EXTICR-Idx and Bitshift contain the information about the PinNbr

				SYSCFG->EXTICR[ u16PinNbr /4 ] |= (u32WriteReg << ((u16PinNbr % 4) * 4) );

				if(INT_Rising == tPinConfig.eINTtype ){
					EXTI->FTSR1 &= ~(0x01 << u16PinNbr);	// Diasable Falling Edge detection
					EXTI->RTSR1 |= 0x01 << u16PinNbr;		// Enable Risng Edge detection
				}
				else if(INT_Falling == tPinConfig.eINTtype ){
					EXTI->FTSR1 |= 0x01 << u16PinNbr;
					EXTI->RTSR1 &= ~(0x01 << u16PinNbr);
				}
				else{
					// INT_Change == tPinConfig.eINTtype
					EXTI->RTSR1 |= 0x01 << u16PinNbr;
					EXTI->FTSR1 |= 0x01 << u16PinNbr;
				}

				// disable the Interrupt Mask for a specific Exti Line
				EXTI->IMR1 |= 0x01 << u16PinNbr;

				m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tPinIdx = tPinIdx;
				m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tPortIdx = tPortIdx;
			}

			eRetVal = GPIO_Success;
		}
	}
	m_atPinHdlTbl[tPinIdx].tPinConfig = tPinConfig;

	return eRetVal;
}

GPIO_Result_e eGPIO_INT_Register(Pin_Index_t tPinIdx, vGPIO_INT_CB_tf * tfGPIO_INT_CB){
	GPIO_Result_e eRetVal = GPIO_Failed;
	InterruptIRQn_t tInterruptIRQn;

	tInterruptIRQn = m_tGetExtiTblIdx(m_atPinHdlTbl[tPinIdx].u16PinNbr);

	if( (-1 != tInterruptIRQn.i16ExtiTblIdx) &&
		(-1 != m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tPinIdx) &&
		(NULL == m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tfGPIO_INT_CB) ){

		m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tfGPIO_INT_CB = tfGPIO_INT_CB;

		NVIC_SetPriority (tInterruptIRQn.eIRQtype, 1);  // Set Priority
		NVIC_EnableIRQ (tInterruptIRQn.eIRQtype);  // Enable Interrupt
		eRetVal = GPIO_Success;
	}

	return eRetVal;
}

GPIO_Result_e eGPIO_INT_Deregister(Pin_Index_t tPinIdx, vGPIO_INT_CB_tf * tfGPIO_INT_CB){
	GPIO_Result_e eRetVal = GPIO_Failed;
	InterruptIRQn_t tInterruptIRQn;

	tInterruptIRQn = m_tGetExtiTblIdx(m_atPinHdlTbl[tPinIdx].u16PinNbr);

	if( (-1 != tInterruptIRQn.i16ExtiTblIdx) &&
		(-1 != m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tPinIdx) &&
		(tfGPIO_INT_CB == m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tfGPIO_INT_CB) ){

		m_atRegisteredCallbacks[tInterruptIRQn.i16ExtiTblIdx].tfGPIO_INT_CB = NULL;

		NVIC_DisableIRQ (tInterruptIRQn.eIRQtype);  // Enable Interrupt
		eRetVal = GPIO_Success;
	}

	return eRetVal;
}


// Interrupt Callbacks-----------------------

void vGPIO_INT_Handler(int16_t i16ExtiIdx){

	Pin_Index_t tPinIdx = m_atRegisteredCallbacks[i16ExtiIdx].tPinIdx;
	uint16_t u16PinNbr = m_atPinHdlTbl[tPinIdx].u16PinNbr;

	if( 1 == ((EXTI->PR1 & (0x01<<u16PinNbr)) >> u16PinNbr) ){
		// Clear the Bit by writing a 1 to it
		EXTI->PR1 |= 0x01<<u16PinNbr;

		if(NULL != m_atRegisteredCallbacks[i16ExtiIdx].tfGPIO_INT_CB){
			m_atRegisteredCallbacks[i16ExtiIdx].tfGPIO_INT_CB(tPinIdx);
		}

	}
}


// EOF
