#include "csRCC.hpp"
#include "SFR/rgFlash.hpp"
namespace csSTMlib 
{
    void csRCC::Init() const
    {
        APB2ENR.EnaSYSCFGEN(1); // SYSCFG & COMP clock enable
        APB1ENR.EnaPWREN(1);    // Power interface clock enable
    }

    bool csRCC::Std_HSI8_ClockConfig() const
    {
        HSI_ON(16);
        return Std_System_ClockConfig(rgRCC::enSysClkSrc::HSI);
    }

    bool csRCC::Std_HSI48_ClockConfig() const
    {
        HSI48_ON();
        return Std_System_ClockConfig(rgRCC::enSysClkSrc::HSI48);
    }

    bool csRCC::Std_System_ClockConfig(rgRCC::enSysClkSrc ClkSrc) const
    {
        HCLK_Config(rgRCC::HCLK_Prescale::Div1);
        SysClock_Config(ClkSrc);
        PCLK1_Config(rgRCC::PCLK_Prescale::Div1);
        mSystemCoreClock = GetSysClockFreq();
        return true;
    }

    void csRCC::HSE_ON() const
    {
    }

    void csRCC::HSI_ON(uint32_t TrimValue) const
    {
        CR.setHSITRIM (TrimValue);
        if (IsSysClock(rgRCC::enSysClkSrc::HSI) == false) {
            CR.setHSION( 1);
            while (CR.HSIRDY() == 0) {
                continue;
            }
        }
    }

    void csRCC::HSI14_ON(uint32_t TrimValue) const
    {
        CR2.setHSI14DIS(1);   // disable HSI14 clock request from ADC 
        CR2.setHSI14ON(1);
        while (CR2.HSI14RDY() == 0) {
            continue;
        }
        CR2.setHSI14TRIM(TrimValue);
    }

    void csRCC::HSI48_ON() const
    {
        CR2.setHSI48ON(1);
        while (CR2.HSI48RDY() == 0) {
            continue;
        }
    }

    void csRCC::HSE_Off() const
    {
        if (CR.HSERDY() != 0) {
            // When the HSE is used as system clock or clock source for PLL in these cases it is not allowed to be disabled 
            if (IsSysClock(enSysClkSrc::HSE) == false)
                CR.setHSEON(0);
        }

    }

    void csRCC::HSI_Off()  const
    {
        if (CR.HSIRDY() != 0) {
            // When the HSI is used as system clock or clock source for PLL in these cases it is not allowed to be disabled 
            if (IsSysClock(enSysClkSrc::HSI) == false)
                CR.setHSION(0);
        }
    }

    void csRCC::HCLK_Config(HCLK_Prescale PreScale) const
    {
        /* Set the highest APB divider in order to ensure that we do not go through
            a non-spec phase whatever we decrease or increase HCLK. */
        CFGR.setPPRE ((uint32_t)PCLK_Prescale::Div16);
        CFGR.setHPRE ((uint32_t)PreScale);
    }

    bool csRCC::SysClock_Config(enSysClkSrc ClkSource) const
    {
        if (ClkSource == enSysClkSrc::HSE) {
            if (CR.HSERDY() == 0)
                return false;
        } else if (ClkSource == enSysClkSrc::PLL) {
            if (CR.PLLRDY() == 0)
                return false;
        } else if (ClkSource == enSysClkSrc::HSI48) {
            if (CR2.HSI48RDY() == 0)
                return false;
        } else if (ClkSource == enSysClkSrc::HSI) {
            if (CR.HSIRDY() == 0)
                return false;
        }

        CFGR.setSW ((uint32_t)ClkSource);
        while (CFGR.SWS() != (uint32_t)ClkSource) {
            continue;
        }
        return true;
    }

    void csRCC::PCLK1_Config(PCLK_Prescale APB1Divider) const
    {
        CFGR.setPPRE((uint32_t)APB1Divider);
    }

    uint32_t csRCC::SystemCoreClock() const
    {
        return mSystemCoreClock;
    }

    void csRCC::SetUsartClockSource(USART::enNo UsartNo, enUSART_ClkSrc ClkSrc) const
    {
        switch (UsartNo) {
        case USART::enNo::USART1:
            CFGR3.setUSART1SW((uint32_t)ClkSrc);
            break;

        case USART::enNo::USART2:
            CFGR3.setUSART2SW((uint32_t)ClkSrc);
            break;

        case USART::enNo::USART3:
            CFGR3.setUSART3SW((uint32_t)ClkSrc);
            break;
        default:
        	return;
        }
    }

    rgRCC::enUSART_ClkSrc csRCC::GetUsartClockSource(USART::enNo UsartNo) const
    {
        switch (UsartNo) {
        case USART::enNo::USART1:
            return (enUSART_ClkSrc)CFGR3.USART1SW();
            break;

        case USART::enNo::USART2:
            return (enUSART_ClkSrc)CFGR3.USART2SW();
            break;

        case USART::enNo::USART3:
            return (enUSART_ClkSrc)CFGR3.USART3SW();
            break;
        default:
            return enUSART_ClkSrc::PCLK;
        }
    }

    uint32_t csRCC::UsartClock(USART::enNo UsartNo) const
    {
        enUSART_ClkSrc ClkSrc = GetUsartClockSource(UsartNo);
        switch (ClkSrc) {
        case enUSART_ClkSrc::HSI:
            return ClockFrequency::HSI;

        case enUSART_ClkSrc::LSE:
            return ClockFrequency::LSE;

        case enUSART_ClkSrc::SYSCLK:
            return SystemCoreClock();

        case enUSART_ClkSrc::PCLK:
            return Get_PClk1();
        }
        return 0;
    }

    void csRCC::Enable_Usart_Clock(USART::enNo UsartNo) const
    {
        switch (UsartNo) {
        case USART::enNo::USART1:
            APB2ENR.EnaUSART1EN();
            break;
        case USART::enNo::USART2:
            APB1ENR.EnaUSART2EN();
            break;
        case USART::enNo::USART3:
            APB1ENR.EnaUSART3EN();
            break;
        default:
        	return;
        }
    }

    bool csRCC::IsSysClock(enSysClkSrc NewClock) const
    {
        /* When the Clock Source is used as system clock or clock source for PLL in these cases it is not allowed to be disabled */
        enSysClkSrc SysClock = (enSysClkSrc)CFGR.SWS();
        if ((SysClock == NewClock)
            || ((SysClock == enSysClkSrc::PLL) && ((enSysClkSrc)CFGR.PLLSRC() == NewClock))) {
            return true;
        }
        return false;
    }

    uint32_t csRCC::GetSysClockFreq(uint32_t ExternClock) const
    {
        uint32_t SysClock;
        enSysClkSrc SysClkClock = (enSysClkSrc)CFGR.SWS();
        switch (SysClkClock) {
        case enSysClkSrc::HSE:
            SysClock = ExternClock;
            break;
        case enSysClkSrc::HSI:
            SysClock = ClockFrequency::HSI;
            break;

        case enSysClkSrc::PLL:
            SysClock = PLL_Freqency(ExternClock);
            break;

        case enSysClkSrc::HSI48:
        default:
            SysClock = ClockFrequency::HSI48;
            break;
        }
        // Compute HCLK clock frequency 
        static constexpr uint8_t AHBPrescTable[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9 };
        return SysClock >> AHBPrescTable[CFGR.HPRE()];
    }

    uint32_t csRCC::PLL_Freqency(uint32_t ExternClock) const
    {
        static constexpr uint8_t aPLLMULFactorTable[16U] = { 2U,  3U,  4U,  5U,  6U,  7U,  8U,  9U,
                                                         10U, 11U, 12U, 13U, 14U, 15U, 16U, 16U };
        static constexpr uint8_t aPredivFactorTable[16U] = { 1U, 2U,  3U,  4U,  5U,  6U,  7U,  8U,
                                                         9U,10U, 11U, 12U, 13U, 14U, 15U, 16U };

        uint32_t pllmul = aPLLMULFactorTable[CFGR.PLLMUL()];
        uint32_t prediv = aPredivFactorTable[CFGR2.PREDIV()];

        uint32_t SrcFrequency;

        enPllClkSrc PllClkClock = (enPllClkSrc)CFGR.PLLSRC();
        switch (PllClkClock) {
        case enPllClkSrc::HSE:
            SrcFrequency = ExternClock;
            break;
        case enPllClkSrc::HSI48:
            SrcFrequency = ClockFrequency::HSI48;
            break;
        case enPllClkSrc::HSI:
            SrcFrequency = ClockFrequency::HSI;
            break;
        case enPllClkSrc::HSI_Div2:
        default:
            SrcFrequency = ClockFrequency::HSI;
            prediv = 2;
            break;
        }
        return  (SrcFrequency * pllmul) / prediv;
    }

    uint32_t csRCC::Get_PClk1() const
    {
        static constexpr uint8_t APBPrescTable[8] = { 0, 0, 0, 0, 1, 2, 3, 4 };
        return mSystemCoreClock >> APBPrescTable[CFGR.PPRE()];
    }

    uint32_t csRCC::mSystemCoreClock;
}
