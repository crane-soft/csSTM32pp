#pragma once
#include <stdint.h>
#include "RegFields/SFReg.hpp"
#include "MCU/F0_MemMap.h"

namespace csSFRegs {

	class rgRCC {
	private:
		static constexpr uintptr_t CR_Addr = RCC_BASE + 0x0;
		static constexpr uintptr_t CFGR_Addr = RCC_BASE + 0x4;
		static constexpr uintptr_t CIR_Addr = RCC_BASE + 0x8;
		static constexpr uintptr_t APB2RSTR_Addr = RCC_BASE + 0xC;
		static constexpr uintptr_t APB1RSTR_Addr = RCC_BASE + 0x10;
		static constexpr uintptr_t AHBENR_Addr = RCC_BASE + 0x14;
		static constexpr uintptr_t APB2ENR_Addr = RCC_BASE + 0x18;
		static constexpr uintptr_t APB1ENR_Addr = RCC_BASE + 0x1C;
		static constexpr uintptr_t BDCR_Addr = RCC_BASE + 0x20;
		static constexpr uintptr_t CSR_Addr = RCC_BASE + 0x24;
		static constexpr uintptr_t AHBRSTR_Addr = RCC_BASE + 0x28;
		static constexpr uintptr_t CFGR2_Addr = RCC_BASE + 0x2C;
		static constexpr uintptr_t CFGR3_Addr = RCC_BASE + 0x30;
		static constexpr uintptr_t CR2_Addr = RCC_BASE + 0x34;

	public:
		enum class enSysClkSrc {
			HSI = 0,    // Internal High Speed oscillator(HSI) 
			HSE = 1,    // External High Speed oscillator   
			PLL = 2,    // PLL clock  
			HSI48 = 3,  // Internal 48 MHz RC oscillator clock 
						// (available on STM32F04x, STM32F07x and STM32F09x devices only)
		};

		enum class enPllClkSrc {
			HSI_Div2 = 0,  // HSI/2 selected as PLL input clock (PREDIV forced to divide by 2 )
			HSI = 1,    // Internal High Speed oscillator(HSI)  Pll Input
			HSE = 2,    // External High Speed oscillator  Pll Input 
			HSI48 = 3,  // Internal 48 MHz RC oscillator clock Pll Input
		};

		enum class PCLK_Prescale {
			Div1 = 0,
			Div2 = 4,
			Div4 = 5,
			Div8 = 6,
			Div16 = 7
		};

		enum class HCLK_Prescale {
			Div1 = 0,
			Div2 = 8,
			Div4 = 9,
			Div8 = 10,
			Div16 = 11,
			Div64 = 12,
			Div128 = 13,
			Div256 = 14,
			Div512 = 15
		};

		enum class enUSART_ClkSrc {
			PCLK = 0,
			SYSCLK = 1,
			LSE = 2,
			HSI = 3

		};

		enum class enUSB_ClkSrc {
			HSI48 = 0,
			PLLCLK = 1
		};

		enum class enCECSW_ClkSrc {
			HSI_DIV244 = 0,
			LSE = 1
		};

		enum class enI2C1_ClkSrc {
			HSI = 0,
			SYSCLK = 1,
		};

		enum class enRTC_ClkSrc {
			NoClock = 0, LSE, LSI, HSE
		};


		class CR_REG : public SFRegT<CR_Addr> {
		public:
			RO_BIT(PLLRDY, 25)          // PLL clock ready flag
			RW_BIT(PLLON, 24)    // PLL enable 
			RW_BIT(CSSON, 19)    // Clock security system enable 
			RW_BIT(HSEBYP, 18)         // External High Speed clock Bypass
			RO_BIT(HSERDY, 17)          // External High Speed clock ready flag
			RW_BIT(HSEON, 16)          // External High Speed clock enable
			RO_FIELD(HSICAL, 8, 8)      // Internal High Speed clock Calibration
			RW_FIELD(HSITRIM, 3, 5)    // Internal High Speed clock trimming
			RO_BIT(HSIRDY, 1)           // Internal High Speed clock ready flag
			RW_BIT(HSION, 0)           // Internal High Speed clock enable
		};

		class CFGR_REG : public SFRegT<CFGR_Addr> {
		public:
			RW_BIT(PLLNODIV, 31)       // PLL clock not divided for MCO
			RW_FIELD(MCOPRE, 28, 3) // Microcontroller clock output prescaler 
			RW_FIELD(MCO, 24, 4)    // Microcontroller clock output 
			RW_FIELD(PLLMUL, 18, 4) // PLL multiplication factor 
			RW_BIT(PLLXTPRE, 17)       // HSE divider for PLL entry
			RW_FIELD(PLLSRC, 15, 2) // PLL input clock source 
			RW_BIT(ADCPRE, 14)         // ADC prescaler
			RW_FIELD(PPRE, 8, 3)       // APB Low speed prescaler (APB1)
			RW_FIELD(HPRE, 4, 4)       // AHB prescaler
			RO_FIELD(SWS, 2, 2)     // System clock switch status 
			RW_FIELD(SW, 0, 2)     // System clock switch 
		};

		class CIR_REG : public SFRegT<CIR_Addr> {
		public:
			WO_BIT(CSSC, 23)			// Clock security system interrupt clear
			WO_BIT(HSI48RDYC, 22)		// HSI48 Ready Interrupt Clear
			WO_BIT(HSI14RDYC, 21)       // HSI 14 MHz Ready Interrupt Clear
			WO_BIT(PLLRDYC, 20)         // PLL Ready Interrupt Clear
			WO_BIT(HSERDYC, 19)         // HSE Ready Interrupt Clear
			WO_BIT(HSIRDYC, 18)         // HSI Ready Interrupt Clear
			WO_BIT(LSERDYC, 17)         // LSE Ready Interrupt Clear
			WO_BIT(LSIRDYC, 16)         // LSI Ready Interrupt Clear
			RW_BIT(HSI48RDYIE, 14)		// HSI48 ready interrupt enable
			RW_BIT(HSI14RDYE, 13)		// HSI14 ready interrupt enable
			RW_BIT(PLLRDYIE, 12)		// PLL Ready Interrupt Enable
			RW_BIT(HSERDYIE, 11)		// HSE Ready Interrupt Enable
			RW_BIT(HSIRDYIE, 10)		// HSI Ready Interrupt Enable
			RW_BIT(LSERDYIE, 9)			// LSE Ready Interrupt Enable
			RW_BIT(LSIRDYIE, 8)			// LSI Ready Interrupt Enable
			RO_BIT(CSSF, 7)             // Clock Security System Interrupt flag
			RO_BIT(HSI48RDYF, 6)        // HSI48 ready interrupt flag
			RO_BIT(HSI14RDYF, 5)        // HSI14 ready interrupt flag
			RO_BIT(PLLRDYF, 4)          // PLL Ready Interrupt flag
			RO_BIT(HSERDYF, 3)          // HSE Ready Interrupt flag
			RO_BIT(HSIRDYF, 2)          // HSI Ready Interrupt flag
			RO_BIT(LSERDYF, 1)          // LSE Ready Interrupt flag
			RO_BIT(LSIRDYF, 0)          // LSI Ready Interrupt flag
		};

		class APB2RSTR_REG : public SFRegT<APB2RSTR_Addr> {
		public:
			RW_BIT(DBGMCURST, 22)      // Debug MCU reset
			RW_BIT(TIM17RST, 18)       // TIM17 timer reset
			RW_BIT(TIM16RST, 17)       // TIM16 timer reset
			RW_BIT(TIM15RST, 16)       // TIM15 timer reset
			RW_BIT(USART1RST, 14)      // USART1 reset
			RW_BIT(SPI1RST, 12)        // SPI 1 reset
			RW_BIT(TIM1RST, 11)        // TIM1 timer reset
			RW_BIT(ADCRST, 9)          // ADC interface reset
			RW_BIT(SYSCFGRST, 0)       // SYSCFG and COMP reset
		};

		class APB1RSTR_REG : public SFRegT<APB1RSTR_Addr> {
		public:
			RW_BIT(CECRST, 30)         // HDMI CEC reset
			RW_BIT(DACRST, 29)         // DAC interface reset
			RW_BIT(PWRRST, 28)         // Power interface reset
			RW_BIT(CRSRST, 27)         // Clock Recovery System interface reset
			RW_BIT(CANRST, 25)         // CAN interface reset
			RW_BIT(USBRST, 23)         // USB interface reset
			RW_BIT(I2C2RST, 22)        // I2C2 reset
			RW_BIT(I2C1RST, 21)        // I2C1 reset
			RW_BIT(USART4RST, 19)      // USART4 reset
			RW_BIT(USART3RST, 18)      // USART3 reset
			RW_BIT(USART2RST, 17)      // USART 2 reset
			RW_BIT(SPI2RST, 14)        // SPI2 reset
			RW_BIT(WWDGRST, 11)        // Window watchdog reset
			RW_BIT(TIM14RST, 8)        // Timer 14 reset
			RW_BIT(TIM7RST, 5)         // TIM7 timer reset
			RW_BIT(TIM6RST, 4)         // Timer 6 reset
			RW_BIT(TIM3RST, 1)         // Timer 3 reset
			RW_BIT(TIM2RST, 0)         // Timer 2 reset
		};

		class AHBENR_REG : public SFRegT<AHBENR_Addr> {
		public:
			CLOCK_BIT(TSCEN, 24)    // Touch sensing controller clock enable 
			RW_FIELD(IOPEN, 17, 6)     // I/O port A-F clock enable
			CLOCK_BIT(CRCEN, 6)     // CRC clock enable 
			CLOCK_BIT(FLITFEN, 4)   // FLITF clock enable 
			CLOCK_BIT(SRAMEN, 2)    // SRAM interface clock enable 
			CLOCK_BIT(DMA2EN, 1)    // DMA2 clock enable 
			CLOCK_BIT(DMA1EN, 0)    // DMA1 clock enable

			void Enable_GPIO_Clock(const int GPIONo)  const {
				setClock((uint16_t)(17 + GPIONo), 1);
			}
		};

		class APB2ENR_REG : public SFRegT <APB2ENR_Addr> {
		public:
			CLOCK_BIT(DBGMCUEN, 22)     // MCU debug module clock enable
			CLOCK_BIT(TIM17EN, 18)      // TIM17 timer clock enable
			CLOCK_BIT(TIM16EN, 17)      // TIM16 timer clock enable
			CLOCK_BIT(TIM15EN, 16)      // TIM15 timer clock enable
			CLOCK_BIT(USART1EN, 14)     // USART1 clock enable
			CLOCK_BIT(SPI1EN, 12)       // SPI 1 clock enable
			CLOCK_BIT(TIM1EN, 11)       // TIM1 Timer clock enable
			CLOCK_BIT(ADCEN, 9)         // ADC 1 interface clock enable
			CLOCK_BIT(USART8EN, 7)      // USART 7 clock enable
			CLOCK_BIT(USART7EN, 6)      // USART 8 clock enable
			CLOCK_BIT(USART6EN, 5)      // USART 6 clock enable
			CLOCK_BIT(SYSCFGEN, 0)      // SYSCFG clock enable
		};

		class APB1ENR_REG : public SFRegT <APB1ENR_Addr> {
		public:
			CLOCK_BIT(CECEN, 30)        // HDMI CEC interface clock enable
			CLOCK_BIT(DACEN, 29)        // DAC interface clock enable
			CLOCK_BIT(PWREN, 28)        // Power interface clock enable
			CLOCK_BIT(CRSEN, 27)        // Clock Recovery System interface clock enable
			CLOCK_BIT(CANEN, 25)        // CAN interface clock enable
			CLOCK_BIT(USBEN, 23)        // USB interface clock enable
			CLOCK_BIT(I2C2EN, 22)       // I2C 2 clock enable
			CLOCK_BIT(I2C1EN, 21)       // I2C 1 clock enable
			CLOCK_BIT(USART5EN, 20)     // USART5 clock enable
			CLOCK_BIT(USART4EN, 19)     // USART4 clock enable
			CLOCK_BIT(USART3EN, 18)     // USART3 clock enable
			CLOCK_BIT(USART2EN, 17)     // USART 2 clock enable
			CLOCK_BIT(SPI2EN, 14)       // SPI 2 clock enable
			CLOCK_BIT(WWDGEN, 11)       // Window watchdog clock enable
			CLOCK_BIT(TIM14EN, 8)       // Timer 14 clock enable
			CLOCK_BIT(TIM7EN, 5)        // TIM7 timer clock enable
			CLOCK_BIT(TIM6EN, 4)        // Timer 6 clock enable
			CLOCK_BIT(TIM3EN, 1)        // Timer 3 clock enable
			CLOCK_BIT(TIM2EN, 0)        // Timer 2 clock enable
		};

		class BDCR_REG : public SFRegT<BDCR_Addr> {
		public:
			RW_BIT(BDRST, 16)          // Backup domain software reset
			RW_BIT(RTCEN, 15)          // RTC clock enable
			RW_FIELD(RTCSEL, 8, 2)     // RTC clock source selection
			RW_FIELD(LSEDRV, 3, 2)     // LSE oscillator drive capability
			RW_BIT(LSEBYP, 2)          // External Low Speed oscillator bypass
			RO_BIT(LSERDY, 1)           // External Low Speed oscillator ready
			RW_BIT(LSEON, 0)           // External Low Speed oscillator enable
		};
		class CSR_REG : public SFRegT<CSR_Addr> {
		public:
			RO_BIT(LPWRRSTF, 31)       // Low-power reset flag
			RO_BIT(WWDGRSTF, 30)       // Window watchdog reset flag
			RO_BIT(IWDGRSTF, 29)       // Independent watchdog reset flag
			RO_BIT(SFTRSTF, 28)        // Software reset flag
			RO_BIT(PORRSTF, 27)        // POR/PDR reset flag
			RO_BIT(PINRSTF, 26)        // PIN reset flag
			RO_BIT(OBLRSTF, 25)        // Option byte loader reset flag
			RW_BIT(RMVF, 24)           // Remove reset flag
			RO_BIT(V18PWRRSTF,23)		// Reset flag of the 1.8 V domain.
			RO_BIT(LSIRDY, 1)           // Internal low speed oscillator ready
			RW_BIT(LSION, 0)           // Internal low speed oscillator enable
		};
		class AHBRSTR_REG : public SFRegT<AHBRSTR_Addr> {
		public:
			RW_BIT(TSCRST, 24)         // Touch sensing controller reset
			RW_BIT(IOPFRST, 22)        // I/O port F reset
			RW_BIT(IOPDRST, 20)        // I/O port D reset
			RW_BIT(IOPCRST, 19)        // I/O port C reset
			RW_BIT(IOPBRST, 18)        // I/O port B reset
			RW_BIT(IOPARST, 17)        // I/O port A reset
		};

		class CFGR2_REG : public SFRegT <CFGR2_Addr> {
		public:
			RW_FIELD(PREDIV, 0, 4)     // PREDIV division factor
		};

		class CFGR3_REG : public SFRegT <CFGR3_Addr> {
		public:
			RW_FIELD(USART3SW, 18, 2)  // USART3 clock source selection
			RW_FIELD(USART2SW, 16, 2)  // USART2 clock source selection
			RW_BIT(ADCSW, 8)           // ADC clock source selection 
			RW_BIT(USBSW, 7)           // USB clock source selection 
			RW_BIT(CECSW, 6)           // HDMI CEC  clock source selection 
			RW_BIT(I2C1SW, 4)          // I2C1 clock source selection 
			RW_FIELD(USART1SW, 0, 2)   // USART1 clock source selection  
		};

		class CR2_REG : public SFRegT <CR2_Addr> {
		public:
			RO_FIELD(HSI48CAL, 24, 8)   // HSI48 factory clock calibration
			RO_BIT(HSI48RDY, 17)        // HSI48 clock ready flag
			RW_BIT(HSI48ON, 16)        // HSI48 clock enable
			RO_FIELD(HSI14CAL, 8, 8)    // HSI14 clock calibration
			RW_FIELD(HSI14TRIM, 3, 5)  // HSI14 clock trimming
			RW_BIT(HSI14DIS, 2)        // HSI14 clock request from ADC disable
			RO_BIT(HSI14RDY, 1)         // HR14 clock ready flag
			RW_BIT(HSI14ON, 0)         // HSI14 clock enable
		};

		static void Enable_GPIO_Clock(int GPIONo) {
			AHBENR.Enable_GPIO_Clock(GPIONo);
		}

	public:
		static constexpr CR_REG CR = CR_REG();            // Clock control register
		static constexpr CFGR_REG CFGR = CFGR_REG();      // Clock configuration register (RCC_CFGR)
		static constexpr CIR_REG CIR = CIR_REG();         // Clock interrupt register (RCC_CIR)
		static constexpr APB2RSTR_REG APB2RSTR = APB2RSTR_REG(); // APB2 peripheral reset register (RCC_APB2RSTR)
		static constexpr APB1RSTR_REG APB1RSTR = APB1RSTR_REG(); // APB1 peripheral reset register (RCC_APB1RSTR)
		static constexpr AHBENR_REG AHBENR = AHBENR_REG();      // AHB Peripheral Clock enable register (RCC_AHBENR)
		static constexpr APB2ENR_REG APB2ENR = APB2ENR_REG();   // APB2 peripheral clock enable register (RCC_APB2ENR)
		static constexpr APB1ENR_REG APB1ENR = APB1ENR_REG();   // APB1 peripheral clock enable register (RCC_APB1ENR)
		static constexpr BDCR_REG BDCR = BDCR_REG();            // Backup domain control register (RCC_BDCR)
		static constexpr CSR_REG CSR = CSR_REG();               // Control/status register (RCC_CSR)
		static constexpr AHBRSTR_REG AHBRSTR = AHBRSTR_REG();   // AHB peripheral reset register
		static constexpr CFGR2_REG CFGR2 = CFGR2_REG();      // Clock configuration register 2 
		static constexpr CFGR3_REG CFGR3 = CFGR3_REG();      // Clock configuration register 3 
		static constexpr CR2_REG CR2 = CR2_REG();          // Clock control register 2 
	};
}
