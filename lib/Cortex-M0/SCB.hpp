#pragma once
#include <stdint.h>
#include "CortexM0.h"
#include "MCU/F0_Resources.hpp"
#include "RegFields/SFReg.hpp"
#include "RegFields/RegFields.hpp"

using namespace MCU;
using namespace csSFRegs;

namespace csSTMlib {
    constexpr uintptr_t SCB_BaseAddr = SCB_BASE;

    class SCB {
    private:

        static constexpr uintptr_t CPUID_Addr = SCB_BaseAddr + 0x00;    // (R/ )  CPUID Base Register
        static constexpr uintptr_t ICSR_Addr = SCB_BaseAddr + 0x04;     // (R/W)  Interrupt Control and State Register
        static constexpr uintptr_t AIRCR_Addr = SCB_BaseAddr + 0x0C;    // (R/W)  Application Interrupt and Reset Control Register
        static constexpr uintptr_t SCR_Addr = SCB_BaseAddr + 0x10;      // (R/W)  System Control Register
        static constexpr uintptr_t CCR_Addr = SCB_BaseAddr + 0x14;      // (R/W)  Configuration Control Register
        static constexpr uintptr_t SHP1_Addr = SCB_BaseAddr + 0x20;     // (R/W)  System Handlers Priority Registers. [0] is RESERVED
        static constexpr uintptr_t SHCSR_Addr = SCB_BaseAddr + 0x24;    // (R/W)  System Handler Control and State Register

    public:
        class CPUID_Reg : public SFRegT<CPUID_Addr> {
        public:
            RO_FIELD(Implementer, 24, 8)    // Implementer code: 0x41 = ARM
            RO_FIELD(Variant, 20, 4)        // Variant number, the r value in the rnpn product revision identifier :   0x0 = Revision 0
            RO_FIELD(Constant, 16, 4)       // Constant that defines the architecture of the processor: 0xC = ARMv6-M architecture
            RO_FIELD(Partno, 4, 12)         // Part number of the processor: 0xC60 = Cortex-M0+
            RO_FIELD(Revision, 0, 4)        // Revision number, the p value in the rnpn product revision identifier: 0x0 = Patch 0
        };

    private:
        static constexpr CPUID_Reg CPUID = CPUID_Reg();    // CPUID Register

    public:        
        static void SetSysPriority(enIrqNo  IRQn, enIrqPriority priority) 
        {
            int iIRQn = (int)IRQn;
            if (iIRQn < 0) {
                iIRQn = iIRQn+16;
                if (iIRQn < 16) {
                    SetPriorityField(iIRQn-8, priority, (uint32_t*) SHP1_Addr);
                }
            }
        }

        static void SetPriorityField(int IRQn, enIrqPriority priority, volatile uint32_t* IPregs)
        {
            uint32_t priorBits = (uint32_t)priority << (8 - PriorityLevelBits);
            SetFieldArray(IPregs, IRQn, enFieldWidth::f8bits, priorBits);
        }
    };
}
