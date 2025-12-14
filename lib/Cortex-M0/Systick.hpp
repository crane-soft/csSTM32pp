#pragma once
#include <stdint.h>
#include "CortexM0.h"
#include "RegFields/SFReg.hpp"

using namespace csSFRegs;
namespace csSTMlib {

	constexpr uintptr_t SysTick_BaseAddr = SysTick_BASE;

	class SysTick_Ifc {
	private:
		struct SysTick_Type
		{
			volatile uint32_t CTRL;			// (R/W)  SysTick Control and Status Register
			volatile uint32_t LOAD;         // (R/W)  SysTick Reload Value Register
			volatile uint32_t VAL;          // (R/W)  SysTick Current Value Register 
			volatile uint32_t CALIB;       // (R/ )  SysTick Calibration Register 
		};

		volatile SysTick_Type* mSyst = reinterpret_cast<SysTick_Type*>(SysTick_BaseAddr);

		static constexpr uintptr_t CTRL_Addr = SysTick_BaseAddr + 0x00;
		static constexpr uintptr_t LOAD_Addr = SysTick_BaseAddr + 0x04;
		static constexpr uintptr_t VAL_Addr = SysTick_BaseAddr + 0x08;
		static constexpr uintptr_t CALIB_Addr = SysTick_BaseAddr + 0x0C;

	public:
		class CTRL_REG : public SFRegT<CTRL_Addr> {
		public:
			RO_BIT(COUNTFLAG, 16)	//  Returns 1 if timer counted to 0 since the last read of this register 
			SFR_BIT(CLKSOURCE, 2)	// Selects the SysTick timer clock source : 0 = external, 1 = processor clock	
			SFR_BIT(TICKINT, 1)		// Enables SysTick exception request: 
			SFR_BIT(ENABLE, 0)		// Enables the counter 
		};

		class  CALIB_REG : public SFRegT<CALIB_Addr> {
		public:
			RO_BIT(NOREF, 31)		// IMPLEMENTATION DEFINED.Indicates whether a separate reference clock is provided.	
			RO_BIT(SKEW, 30)		// IMPLEMENTATION DEFINED. Indicates whether the TENMS integer value is rounded from a non-integer ratio. 
									// This can affect the suitability of SysTick as a software real time clock. 
			RO_FIELD(TENMS, 0, 24)	// IMPLEMENTATION DEFINED. Indicates the reload counter value to generate a 10ms interval using the external 
									// reference clock, or if NOREF=1, using the processor clock. Zero if this clock has unknown or variable 
									// frequency such as would prevent a reliable approximation to 10ms. 
		};

		static constexpr CTRL_REG SYST_CSR = CTRL_REG();	// SysTick Control and Status Register	
		static constexpr CALIB_REG CALIB = CALIB_REG();		// Calibration Value Register

		static constexpr uint32_t MaxTicks = 0xFFFFFF;

		uint32_t TENMS()
		{
			return mSyst->CALIB & MaxTicks;
		}

		void Config(uint32_t ticks) const
		{
			--ticks;
			if (ticks > MaxTicks)
				ticks = MaxTicks;

			mSyst->LOAD = ticks;
			mSyst->VAL = 0;
			SYST_CSR.setCLKSOURCE(1);
			SYST_CSR.setENABLE(1);
		}

		void Enable_INT()
		{
			SYST_CSR.setTICKINT(1);
		}
		uint32_t CounterValue()
		{
			return mSyst->VAL;
		}
	};
}
