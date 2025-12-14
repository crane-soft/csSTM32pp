#pragma once
#include "SFR/rgRcc.hpp"
#include "SFR/rgUsart.hpp"

using namespace csSFRegs;
namespace csSTMlib {
	
	class csRCC : private rgRCC
	{
	public:
		void Init() const;
		bool Std_HSI8_ClockConfig() const;
		bool Std_HSI48_ClockConfig() const;
		bool Std_System_ClockConfig(rgRCC::enSysClkSrc ClkSrc) const;

		void HSE_ON() const;
		void HSI_ON(uint32_t TrimValue) const;
		void HSI14_ON(uint32_t TrimValue) const;
		void HSI48_ON() const;
		void HSE_Off() const;
		void HSI_Off() const;
		void HCLK_Config(HCLK_Prescale PreScale) const;
		bool SysClock_Config(enSysClkSrc ClkSource) const;
		void PCLK1_Config(PCLK_Prescale APB1Divider) const;

		uint32_t SystemCoreClock() const;
		void SetUsartClockSource(USART::enNo UsartNo, enUSART_ClkSrc ClkSrc) const;
		enUSART_ClkSrc GetUsartClockSource(USART::enNo UsartNo) const;
		uint32_t UsartClock(USART::enNo UsartNo) const;
		void Enable_Usart_Clock(USART::enNo UsartNo) const;

		class ClockFrequency {
		public:
			static const uint32_t LSE = 32768;
			static const uint32_t HSE_Default = 8000000;
			static const uint32_t HSI = 8000000;
			static const uint32_t HSI48 = 48000000;
		};

	private:
		static uint32_t mSystemCoreClock;

		bool IsSysClock(enSysClkSrc NewClock) const;

		uint32_t GetSysClockFreq(uint32_t HSE_Frequency = ClockFrequency::HSE_Default) const;
		uint32_t PLL_Freqency(uint32_t HSE_Frequency) const;
		uint32_t Get_PClk1() const;
	};
}

