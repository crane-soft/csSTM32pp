#pragma once
namespace MCU {

	enum class GPIONo {
		PA= 0, PB, PC, PD, PE, PF
	};
	
	// coding ALternate Function Infos in one 32-Bit value
	constexpr uint32_t AF_PORT_PIN(int AlFuncNo, GPIONo PortNo, int PinNo)  {
		return ((AlFuncNo << 16) + ((int)PortNo << 8) + PinNo);
	}

	enum class AlFuncPort {
		// Port A, AF0
		EVENTOUT_PA1	= AF_PORT_PIN(0, GPIONo::PA, 1),
		SPI1_NSS_PA4	= AF_PORT_PIN(0, GPIONo::PA, 4),
		I2S1_WS_PA4		= AF_PORT_PIN(0, GPIONo::PA, 4),
		SPI1_SCK_PA5	= AF_PORT_PIN(0, GPIONo::PA, 5),
		I2S1_CK_PA5		= AF_PORT_PIN(0, GPIONo::PA, 5),
		SPI1_MISO_PA6	= AF_PORT_PIN(0, GPIONo::PA, 6),
		I2S1_MCK_PA6	= AF_PORT_PIN(0, GPIONo::PA, 6),
		SPI1_MOSI_PA7	= AF_PORT_PIN(0, GPIONo::PA, 7),
		I2S1_SD_PA7		= AF_PORT_PIN(0, GPIONo::PA, 7),
		MCO_PA8			= AF_PORT_PIN(0, GPIONo::PA, 8),
		TIM17_BKIN_PA10 = AF_PORT_PIN(0, GPIONo::PA, 10),
		EVENTOUT_PA11	= AF_PORT_PIN(0, GPIONo::PA, 11),
		EVENTOUT_PA12	= AF_PORT_PIN(0, GPIONo::PA, 12),
		SWDIO_PA13		= AF_PORT_PIN(0, GPIONo::PA, 13),
		SWCLK_PA14		= AF_PORT_PIN(0, GPIONo::PA, 14),
		SPI1_NSS_PA15	= AF_PORT_PIN(0, GPIONo::PA, 15),
		I2S1_WS_PA15	= AF_PORT_PIN(0, GPIONo::PA, 15),

		// Port A, AF1
		USART2_CTS_PA0  = AF_PORT_PIN(1, GPIONo::PA, 0),
		USART2_RTS_PA1	= AF_PORT_PIN(1, GPIONo::PA, 1),
		USART2_TX_PA2	= AF_PORT_PIN(1, GPIONo::PA, 2),
		USART2_RX_PA3	= AF_PORT_PIN(1, GPIONo::PA, 3),
		USART2_CK_PA4	= AF_PORT_PIN(1, GPIONo::PA, 4),
		CEC_PA5			= AF_PORT_PIN(1, GPIONo::PA, 5),
		TIM3_CH1_PA6	= AF_PORT_PIN(1, GPIONo::PA, 6),
		TIM3_CH2_PA7	= AF_PORT_PIN(1, GPIONo::PA, 7),
		USART1_CK_PA8	= AF_PORT_PIN(1, GPIONo::PA, 8),
		USART1_TX_PA9	= AF_PORT_PIN(1, GPIONo::PA, 9),
		USART1_RX_PA10	= AF_PORT_PIN(1, GPIONo::PA, 10),
		USART1_CTS_PA11 = AF_PORT_PIN(1, GPIONo::PA, 11),
		USART1_RTS_PA12 = AF_PORT_PIN(1, GPIONo::PA, 12),
		IR_OUT_PA13		= AF_PORT_PIN(1, GPIONo::PA, 13),
		USART2_TX_PA14	= AF_PORT_PIN(1, GPIONo::PA, 14),
		USART2_RX_PA15	= AF_PORT_PIN(1, GPIONo::PA, 15),

		// Port A, AF2
		TIM2_CH1_ETR_PA0	= AF_PORT_PIN(2, GPIONo::PA, 0),
		TIM2_CH2_PA1		= AF_PORT_PIN(2, GPIONo::PA, 1),
		TIM2_CH3_PA2		= AF_PORT_PIN(2, GPIONo::PA, 2),
		TIM2_CH4_PA3		= AF_PORT_PIN(2, GPIONo::PA, 3),
		USB_NOE_PA4			= AF_PORT_PIN(2, GPIONo::PA, 4),
		TIM2_CH1_ETR_PA5	= AF_PORT_PIN(2, GPIONo::PA, 5),
		TIM1_BKIN_PA6		= AF_PORT_PIN(2, GPIONo::PA, 6),
		TIM1_CH1N_PA7		= AF_PORT_PIN(2, GPIONo::PA, 7),
		TIM1_CH1_PA8		= AF_PORT_PIN(2, GPIONo::PA, 8),
		TIM1_CH2_PA9		= AF_PORT_PIN(2, GPIONo::PA, 9),
		TIM1_CH3_PA10		= AF_PORT_PIN(2, GPIONo::PA, 10),
		TIM1_CH4_PA11		= AF_PORT_PIN(2, GPIONo::PA, 11),
		TIM1_ETR_PA12		= AF_PORT_PIN(2, GPIONo::PA, 12),
		USB_NOE_PA13		= AF_PORT_PIN(2, GPIONo::PA, 13),
		TIM2_CH1_ETR_PA15	= AF_PORT_PIN(2, GPIONo::PA, 15),

		// Port B, AF0
		USART1_TX_PB6	= AF_PORT_PIN(0, GPIONo::PB, 6),
		USART1_RX_PB7	= AF_PORT_PIN(0, GPIONo::PB, 7),
	};

	/*
	enum class Usart1_TxPorts {
		TX_PA9 = (int)AlFuncPort::USART1_TX_PA9,
		TX_PB6 = (int)AlFuncPort::USART1_TX_PB6
	};

	enum class Usart1_RxPorts {
		RX_PA10 = (int)AlFuncPort::USART1_RX_PA10,
		RX_PB7 = (int)AlFuncPort::USART1_RX_PB7
	};

	enum class Usart2_TxPorts {
		TX_PA14 = (int)AlFuncPort::USART2_TX_PA14,
		TX_PA2 = (int)AlFuncPort::USART2_TX_PA2,
	};*/

	enum class Usart2_RxPorts {
		RX_PA3 = (int)AlFuncPort::USART2_RX_PA3,
		RX_PA15 = (int)AlFuncPort::USART2_RX_PA15,
	};

	enum class Usart2_CtrlPorts {
		CTS_PA0 = (int)AlFuncPort::USART2_CTS_PA0,
		RTS_PA1 = (int)AlFuncPort::USART2_RTS_PA1,
		CK_PA4 = (int)AlFuncPort::USART2_CK_PA4,
	};

	enum class enIrqPriority {
		Level_0 = 0,	// Highest
		Level_1,		// Middle-High
		Level_2,		// Middel-Low
		Level_3,		// Lowest

		Highest = 0,
		MiddleHigh = 1,
		MiddleLow = 2,
		Lowest = 3
	};

	const int PriorityLevelBits = 2;

	enum class enIrqNo {

		/******  Cortex-M0 Processor Exceptions Numbers **************************************************************/
		NonMaskableInt = -14,    // 2 Non Maskable Interrupt
		HardFault = -13,    // 3 Cortex-M0 Hard Fault Interrupt              
		SVCall = -5,     // 11 Cortex-M0 SV Call Interrupt                
		PendSV = -2,     // 14 Cortex-M0 Pend SV Interrupt                
		SysTick = -1,     // 15 Cortex-M0 System Tick Interrupt            

	  /******  STM32F0 specific Interrupt Numbers ******************************************************************/
	  WWDG_IRQn = 0,			// Window WatchDog Interrupt             
	  PVD_VDDIO2 = 1,			// PVD & VDDIO2 Interrupt through EXTI Lines 16 and 31             
	  RTC_IRQn = 2,				// RTC Interrupt through EXTI Lines 17, 19 and 20
	  FLASH_IRQn = 3,			// FLASH global Interrupt      
	  RCC_CRS_IRQn = 4,			// RCC & CRS global Interrupt  
	  EXTI0_1 = 5,				// EXTI Line 0 and 1 Interrupt 
	  EXTI2_3 = 6,				// EXTI Line 2 and 3 Interrupt 
	  EXTI4_15 = 7,				// EXTI Line 4 to 15 Interrupt 
	  TSC_IRQn = 8,				// Touch Sensing Controller Interrupts           
	  DMA1_Channel1_IRQn = 9,   // DMA1 Channel 1 Interrupt    
	  DMA1_Channel2_3 = 10,		// DMA1 Channel 2 and Channel 3 Interrupt        
	  DMA1_Channel4_5 = 11,		// DMA1 Channel 4 and Channel 5 Interrupt        
	  ADC1_IRQn = 12,			// ADC1 Interrupt              
	  TIM1_BRK_UP_TRG_COM = 13, // TIM1 Break, Update, Trigger and Commutation Interrupt           
	  TIM1_CC = 14,				// TIM1 Capture Compare Interrupt                
	  TIM2_IRQn = 15,			// TIM2 global Interrupt       
	  TIM3_IRQn = 16,			// TIM3 global Interrupt       
	  TIM14_IRQn = 19,			// TIM14 global Interrupt      
	  TIM16_IRQn = 21,			// TIM16 global Interrupt      
	  TIM17_IRQn = 22,			// TIM17 global Interrupt      
	  I2C1_IRQn = 23,			// I2C1 Event Interrupt & EXTI Line23 Interrupt (I2C1 wakeup)      
	  SPI1_IRQn = 25,			// SPI1 global Interrupt       
	  SPI2_IRQn = 26,			// SPI2 global Interrupt       
	  USART1_IRQn = 27,			// USART1 global Interrupt & EXTI Line25 Interrupt (USART1 wakeup) 
	  USART2_IRQn = 28,			// USART2 global Interrupt     
	  USARTx_IRQn = 29,			// other USART Interrupts     
	  CEC_CAN = 30,				// CEC and CAN global Interrupts & EXTI Line27 Interrupt           
	  USB_IRQn = 31,			// USB global Interrupt  & EXTI Line18 Interrupt 
	  Max_IQs = 32
	};

#define IRQ_SetHandler(IRQ,CLASS) extern "C" {void IRQ (void) { CLASS.ISRHandler();}}
#define Set_SysTick_Handler(class)	IRQ_SetHandler(SysTick_Handler,class)
#define Set_USART2_Handler(class)	IRQ_SetHandler(USART2_IRQHandler,class)
#define Set_EXTI0_1_Handler(class)	IRQ_SetHandler(EXTI0_1_IRQHandler,class)
}
