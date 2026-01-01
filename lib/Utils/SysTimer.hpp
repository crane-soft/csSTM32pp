#pragma once
#include <stdint.h>
#include "Cortex-M0/Systick.hpp"
#include "Utils/ISRtable.hpp"

namespace csSTMlib {
	class csTimerTask {
	public:
		csTimerTask() {
			next = 0;
		}
		void AddTask(csTimerTask* Task) {
			if (next == 0) {
				next = Task;
			} else {
				next->AddTask(Task);
			}
		}
		void ExeTask() {
			TimerTask();
			if (next != 0) {
				next->ExeTask();
			}
		}
	protected:
		virtual void TimerTask() {}
	private:
		csTimerTask* next;
	};

	class csSysTimer : private csIRQVector
	{
	public:
		csSysTimer (csISRTable & isrTable)
		{ 
			isrTable.SysTick = this;
			mSystemCoreClock =  8000000;
			TaskList = 0;
		}

		void Init(uint32_t SystemCoreClock, uint32_t Hertz)
		{
			mSystemCoreClock = SystemCoreClock;
			Init(Hertz);
		}

		void AddTask(csTimerTask *TimerTask) {
			if (TaskList == 0) {
				TaskList = TimerTask;
			} else {
				TaskList->AddTask(TimerTask);
			}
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
                continue; //__WFI();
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
			mSystick.SYST_CSR.COUNTFLAG();
			return mSystick.CounterValue();
		}

	private:
		void ISRHandler() override
		{
			mTickCounter +=1;
			if (TaskList != 0) {
				TaskList->ExeTask();
			}
		}

		csTimerTask *TaskList;
		uint32_t mSystemCoreClock;
		volatile uint32_t mTickCounter = 0;
		SysTick_Ifc mSystick;
	};
}
