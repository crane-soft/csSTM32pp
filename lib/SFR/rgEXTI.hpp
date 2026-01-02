#pragma once
#include <stdint.h>
#include "RegFields/SFReg.hpp"
#include "MCU/F0_MemMap.h"

namespace csSFRegs {
	class rgEXTI {
	private:
		static constexpr uintptr_t EXTI_BaseAddr = EXTI_BASE;

		static constexpr uintptr_t IMR_Addr = EXTI_BaseAddr + 0x00;		// Interrupt mask register
		static constexpr uintptr_t EMR_Addr = EXTI_BaseAddr + 0x04;		// Event mask register
		static constexpr uintptr_t RTSR_Addr = EXTI_BaseAddr + 0x08;	// Rising trigger selection register
		static constexpr uintptr_t FTSR_Addr = EXTI_BaseAddr + 0x0C;	// Falling trigger selection register
		static constexpr uintptr_t SWIER_Addr = EXTI_BaseAddr + 0x10;	// Software interrupt event register
		static constexpr uintptr_t PR_Addr = EXTI_BaseAddr + 0x14;		// Pending register

	#define REG_RW_BIT(REG) \
		static uint32_t REG(uint16_t Bit)  { return getSFRBit(REG ## _Addr, Bit);} \
		static void set ## REG(uint16_t Bit)  { setSFRBit(REG ## _Addr, Bit,1); } \
		static void clr ## REG(uint16_t Bit)  { setSFRBit(REG ## _Addr, Bit,0); } \

	public:
		REG_RW_BIT(IMR);	// Interrupt mask register
		REG_RW_BIT(EMR);	// Event mask register
		REG_RW_BIT(RTSR);	// Rising trigger selection register
		REG_RW_BIT(FTSR);	// Falling trigger selection register
		REG_RW_BIT(SWIER);	// Software interrupt event register

		// Special Function for read and clear pending bits
		static uint32_t PR(uint16_t Bit) { return getSFRBit(PR_Addr, Bit); }	// Read pending bit
		static void clrPR(uint16_t Bit)  { setw1SFRBit(PR_Addr, Bit); }		// clear pending bit
	};
}
