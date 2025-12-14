#pragma once
#include <stdint.h>
#include "RegFields/SFReg.hpp"
#include "MCU/F0_MemMap.h"

namespace csSFRegs {

    class rgRCC {
    private:        
        static constexpr uintptr_t RCC_BaseAddr = RCC_BASE;

        static constexpr uintptr_t CR_Addr = RCC_BaseAddr + 0x00;
        static constexpr uintptr_t CFGR_Addr = RCC_BaseAddr + 0x04;
        static constexpr uintptr_t AHBENR_Addr = RCC_BaseAddr + 0x14;
        static constexpr uintptr_t APB2ENR_Addr = RCC_BaseAddr + 0x18;
        static constexpr uintptr_t APB1ENR_Addr = RCC_BaseAddr + 0x1C;
        static constexpr uintptr_t CFGR2_Addr = RCC_BaseAddr + 0x2C;
        static constexpr uintptr_t CFGR3_Addr = RCC_BaseAddr + 0x30;
        static constexpr uintptr_t CR2_Addr = RCC_BaseAddr + 0x34;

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
            NoClock = 0,  LSE ,LSI,HSE
        };


        class CR_REG : public SFRegT<CR_Addr> {
        public:
            RO_BIT(PLLRDY, 25)    // brief PLL clock ready flag 
            SFR_BIT(PLLON, 24)    // PLL enable 
            SFR_BIT(CSSON, 19)    // Clock security system enable 
            SFR_BIT(HSEBYP, 18)   // HSE crystal oscillator bypass 
            RO_BIT(HSERDY, 17)   // HSE clock ready flag 
            SFR_BIT(HSEON, 16)    // HSE clock enable 
            RO_FIELD(HSICAL, 8, 8)  // HSI factory clock calibration 
            SFR_FIELD(HSITRIM, 3, 5)  // HSI clock trimming 
            RO_BIT(HSIRDY, 1)    // HSI clock ready flag 
            SFR_BIT(HSION,0)     // HSI clock enable 
        };

        class CFGR_REG : public SFRegT<CFGR_Addr> {
        public:
            SFR_BIT(PLLNODIV, 31)   // PLLNODIV: PLL clock not divided for MCO (not available on STM32F05x devices) 
            SFR_FIELD(MCOPRE, 28, 3) // Microcontroller clock output prescaler 
            SFR_FIELD(MCO, 24, 4)    // Microcontroller clock output 
            SFR_FIELD(PLLMUL, 18, 4) // PLL multiplication factor 
            SFR_BIT(PLLXTPRE, 17)    // HSE divider for PLL input clock 
            SFR_FIELD(PLLSRC, 15, 2) // PLL input clock source 
            SFR_BIT(ADCPRE, 14)     // ADC prescaler (obsolete) 
            SFR_FIELD(PPRE, 8, 3)   // PCLK prescaler  
            SFR_FIELD(HPRE, 4, 4)   // HCLK prescaler 
            RO_FIELD(SWS, 2, 2)     // System clock switch status 
            SFR_FIELD(SW, 0, 2)     // System clock switch 
        };

        class AHBENR_REG : public SFRegT<AHBENR_Addr> {
        public:
            CLOCK_BIT(TSCEN, 24)    // Touch sensing controller clock enable 
            SFR_FIELD(IOPEN, 17, 6) // I/O ports A-F clock enable 
            CLOCK_BIT(CRCEN, 6)     // CRC clock enable 
            CLOCK_BIT(FLITFEN, 4)   // FLITF clock enable 
            CLOCK_BIT(SRAMEN, 2)    // SRAM interface clock enable 
            CLOCK_BIT(DMA2EN, 1)    // DMA2 clock enable 
            CLOCK_BIT(DMAEN, 0)      // DMA clock enable

		    void Enable_GPIO_Clock(const int GPIONo)  const {
                EnaClock((uint16_t)(17 + GPIONo), 1);
		    }
        };

        class APB2ENR_REG : public SFRegT <APB2ENR_Addr> {
        public:
            CLOCK_BIT(DBGMCUEN, 22)
            CLOCK_BIT(TIM17EN, 18)
            CLOCK_BIT(TIM16EN, 17)
            CLOCK_BIT(TIM15EN, 16)
            CLOCK_BIT(USART1EN, 14)
            CLOCK_BIT(SPI1EN, 12)
            CLOCK_BIT(TIM1EN, 11)
            CLOCK_BIT(ADCEN, 9)
            CLOCK_BIT(USART8EN, 7)
            CLOCK_BIT(USART7EN, 6)
            CLOCK_BIT(USART6EN, 5)
            CLOCK_BIT(SYSCFGEN, 0)
        };

        class APB1ENR_REG : public SFRegT <APB1ENR_Addr> {
        public:
            CLOCK_BIT(CECEN, 30)
            CLOCK_BIT(DACEN, 29)
            CLOCK_BIT(PWREN, 28)
            CLOCK_BIT(CRSEN, 27)
            CLOCK_BIT(CANEN, 25)
            CLOCK_BIT(USBEN, 23)
            CLOCK_BIT(I2C2EN, 22)
            CLOCK_BIT(I2C1EN, 21)
            CLOCK_BIT(USART5EN, 20)
            CLOCK_BIT(USART4EN, 19)
            CLOCK_BIT(USART3EN, 18)
            CLOCK_BIT(USART2EN, 17)
            CLOCK_BIT(SPI2EN, 14)
            CLOCK_BIT(WWDGEN, 11)
            CLOCK_BIT(TIM14EN, 8)
            CLOCK_BIT(TIM7EN, 5)
            CLOCK_BIT(TIM6EN, 4)
            CLOCK_BIT(TIM3EN, 1)
            CLOCK_BIT(TIM2EM, 0)
        };

        class CFGR2_REG : public SFRegT <CFGR2_Addr> {
        public:
            SFR_FIELD(PREDIV, 0, 4)       // Pll PREDIV division factor 
        };

        class CFGR3_REG : public SFRegT <CFGR3_Addr> {
        public:
            SFR_FIELD(USART3SW, 18, 2)  // USART3 clock source selection(available only on STM32F09x devices) 
            SFR_FIELD(USART2SW, 16, 2)  // USART2 clock source selection (available only on STM32F07x and STM32F09x devices) 
            SFR_BIT(ADCSW, 8)           // ADC clock source selection 
            SFR_BIT(USBSW, 7)           // USB clock source selection 
            SFR_BIT(CECSW, 6)           // HDMI CEC  clock source selection 
            SFR_BIT(I2C1SW, 4)          // I2C1 clock source selection 
            SFR_FIELD(USART1SW, 0, 2)   // USART1 clock source selection  
        };

        class CR2_REG : public SFRegT <CR2_Addr> {
        public:
            RO_FIELD(HSI48CAL, 24, 8)
            RO_BIT(HSI48RDY, 17)
            SFR_BIT(HSI48ON, 16)
            RO_FIELD(HSI14CAL, 8, 8)
            SFR_FIELD(HSI14TRIM, 3, 5)
            SFR_BIT(HSI14DIS, 2)
            RO_BIT(HSI14RDY, 1)
            SFR_BIT(HSI14ON, 0)
        };

	    static void Enable_GPIO_Clock(int GPIONo)  {
	    	AHBENR.Enable_GPIO_Clock(GPIONo);
	    }

    protected:
        static constexpr CR_REG CR = CR_REG();            // Clock control register
        static constexpr CFGR_REG CFGR = CFGR_REG();        // Clock configuration register 

        // CIR_Addr = (RCC_BaseAddr + 0x08);
        // APB2RSTR_Addr = (RCC_BaseAddr + 0x0C);
        // APB1RSTR_Addr = (RCC_BaseAddr + 0x10);

        static constexpr AHBENR_REG AHBENR = AHBENR_REG();    // AHB peripheral clock enable register 
        static constexpr APB2ENR_REG APB2ENR = APB2ENR_REG();  // APB peripheral clock enable register 2  
        static constexpr APB1ENR_REG APB1ENR = APB1ENR_REG();  // APB peripheral clock enable register 1  

        // BDCRAddr = ( RCC_BaseAddr + 0x20);
        // CSR_Addr = ( RCC_BaseAddr + 0x24),
        // AHBRSTR_Addr = ( RCC_BaseAddr + 0x28),

        static constexpr CFGR2_REG CFGR2 = CFGR2_REG();      // Clock configuration register 2 
        static constexpr CFGR3_REG CFGR3 = CFGR3_REG();      // Clock configuration register 3 
        static constexpr CR2_REG CR2 = CR2_REG();          // Clock control register 2 
    };
}
