#pragma once
#include <stdint.h>
#include "RegFields/SFReg.hpp"
#include "MCU/F0_MemMap.h"

namespace csSFRegs {

	class rgFlash {
	private:
		static constexpr uintptr_t FLASH_BaseAddr = FLASH_R_BASE;

		static constexpr uintptr_t ACR_Addr = FLASH_BaseAddr + 0x00;		// FLASH access control register
		static constexpr uintptr_t KEYR_Addr = FLASH_BaseAddr + 0x04;       // FLASH key register
		static constexpr uintptr_t OPTKEYR_Addr = FLASH_BaseAddr + 0x08;    // FLASH OPT key register
		static constexpr uintptr_t SR_Addr = FLASH_BaseAddr + 0x0C;         // FLASH status register
		static constexpr uintptr_t CR_Addr = FLASH_BaseAddr + 0x10;         // FLASH control register
		static constexpr uintptr_t AR_Addr = FLASH_BaseAddr + 0x14;         // FLASH address register
		static constexpr uintptr_t OBR_Addr = FLASH_BaseAddr + 0x1C;        // FLASH option bytes register
		static constexpr uintptr_t WRPR_Addr = FLASH_BaseAddr + 0x20;       // FLASH option bytes register

		static const uint32_t ZeroWaits_Frequency = 24000000;

	public:

		class ACR_REG : public SFRegT<ACR_Addr> {
		public:
			RO_BIT(PRFTBS,5)		// Prefetch buffer status
			RW_BIT(PRFTBE,4)		// Prefetch buffer enable
			RW_FIELD(LATENCY,0,3)	// Wait states
		};

		static constexpr ACR_REG ACR = ACR_REG();	// Flash access control register

		enum class enWaitStates {
			Zero = 0,
			One = 1,
			Max = 1
		};

		static void MaxLatency()
		{
			Latency(enWaitStates::Max);
		}

		static void Latency(enWaitStates waitStates)
		{
			ACR.setLATENCY ((int)waitStates);
		}

		static void AdaptLatenacy(uint32_t SystemCoreClock)
		{
			if (SystemCoreClock < ZeroWaits_Frequency) {
				Latency(enWaitStates::Zero);
			} else {
				Latency(enWaitStates::One);
			}
		}

		static void PrefetchEnable(bool enable)
		{
			if (enable)
				ACR.setPRFTBE(1);
			else
				ACR.setPRFTBE(0);
		}

	};
}
