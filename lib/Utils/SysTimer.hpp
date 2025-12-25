#pragma once
#include <stdint.h>
#include "Cortex-M0/Systick.hpp"
#include "Utils/ISRtable.hpp"
#define __WFI()    continue; //                         __asm volatile ("wfi")

namespace csSTMlib {
	class csSysTimer : private csIRQVector
	{
	public:
		csSysTimer (csISRTable & isrTable)
		{ 
			isrTable.SysTick = this;
			mSystemCoreClock =  8000000;
		}

		void Init(uint32_t SystemCoreClock, uint32_t Hertz)
		{
			mSystemCoreClock = SystemCoreClock;
			Init(Hertz);
		}

		void Init(uint32_t Hertz)
		{
			if (Hertz <=0)
				Hertz = 1;
			uint32_t ticks = mSystemCoreClock / Hertz;
			mSystick.Config(ticks);
			mSystick.Enable_INT();
		}

		void EnableIRQ(enIrqPriority priority) {
			NVIC::EnableIRQ(enIrqNo::SysTick, priority);
		}

		void Delay(uint32_t CntValue)
		{
			uint32_t DelTime = mTickCounter + CntValue;
			while (mTickCounter < DelTime) {
                __WFI();
			}
		}
		void StartTimer(uint32_t &Timer, uint32_t Timeout)
		{
			Timer = mTickCounter + Timeout;
		}

		bool Elapsed(uint32_t &Timer) const
		{
			return (mTickCounter > Timer);
		}

		uint32_t Counter()
		{
			//mSystick.SYST_CSR.COUNTFLAG.Get();
			//return mSystick.CounterValue();
			return 0;
		}

	private:
		void ISRHandler() override
		{
			++mTickCounter;
		}

		uint32_t mSystemCoreClock;
		uint32_t mTickCounter = 0;
		SysTick_Ifc mSystick;
	};
}
