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
        static constexpr uintptr_t SHP1_Addr = SCB_BaseAddr + 0x20;     // (R/W)  System Handlers Priority Registers. [0] is RESERVED

    public:
        class CPUID_Reg : public SFRegT<CPUID_Addr> {
        public:
            RO_FIELD(Implementer, 24, 8)    // Implementer code: 0x41 = ARM
            RO_FIELD(Variant, 20, 4)        // Variant number, the r value in the rnpn product revision identifier :   0x0 = Revision 0
            RO_FIELD(Constant, 16, 4)       // Constant that defines the architecture of the processor: 0xC = ARMv6-M architecture
            RO_FIELD(Partno, 4, 12)         // Part number of the processor: 0xC60 = Cortex-M0+
            RO_FIELD(Revision, 0, 4)        // Revision number, the p value in the rnpn product revision identifier: 0x0 = Patch 0
        };
        class ICSR_Reg : public SFRegT<ICSR_Addr> {
            RW_BIT(NMIPENDSET,31)       // NMI set-pending bit
            RW_BIT(PENDSVSET,28)        // PendSV set-pending bit
            WO_BIT(PENDSVCLR,27)        // PendSV clear-pending bit
            RW_BIT(PENDSTSET, 26)       // SysTick exception set-pending bit.
            WO_BIT(PENDSTCLR, 25)       // SysTick exception clear-pending bit
            RO_BIT(ISRPENDING,22)       // Interrupt pending flag, excluding NMI and Faults
            RO_FIELD(VECTPENDING,12,6)  // Indicates the exception number of the highest priority pending enabled exception
            RO_FIELD(VECTACTIVE,0,6)    // Contains the active exception number
        };
        class AIRCR_Reg : public SFRegT<AIRCR_Addr> {
            RW_FIELD (VECTKEY,16,16)    // On writes, write 0x05FA to VECTKEY, otherwise the write is ignored.
            RO_BIT (ENDIANNESS,15)      // Data endianness implemented: 0 = little - endian, 1 = big - endian.
            WO_BIT (SYSRESETREQ,2)      // System reset request: 1 = requests a system level reset. 
            WO_BIT (VECTCLRACTIVE,1)    // Reserved for debug use. This bit reads as 0. When writing to the register 
                                        // you must write 0 to this bit, otherwise behavior is Unpredictable.
        };
        class SCR_Reg : public SFRegT<SCR_Addr> {
            RW_BIT(SEVONPEND,4)         // Send Event on Pending bit
            RW_BIT(SLEEPDEEP,2)         // Controls whether the processor uses sleep or deep sleep as its low power mode
            RW_BIT(SLEEPONEXIT,1)       // Indicates sleep-on-exit when returning from Handler mode to Thread mode
        };
     
    private:
        static constexpr CPUID_Reg CPUID = CPUID_Reg();   // CPUID Register
        static constexpr ICSR_Reg ICSR = ICSR_Reg();      // Interrupt Control and State Register
        static constexpr AIRCR_Reg  AIRCR = AIRCR_Reg();  // Application Interrupt and Reset Control Register
        static constexpr SCR_Reg  SCR_ = SCR_Reg();       // System Control Register 

    public:        
        static void SetSysPriority(enIrqNo  IRQn, enIrqPriority priority) 
        {
            int iIRQn = (int)IRQn;
            if (iIRQn < 0) {
                iIRQn = iIRQn+16;
                if (iIRQn < 16) {
                    SetPriorityField((uint32_t*)SHP1_Addr, iIRQn-8, priority );
                }
            }
        }

        static uint32_t SysPriority(enIrqNo  IRQn) {
            int iIRQn = (int)IRQn;
            if (iIRQn < 0) {
                iIRQn = iIRQn + 16;
                if (iIRQn < 16) {
                    return PriorityField((uint32_t*)SHP1_Addr, iIRQn - 8);
                }
            }
            return 0;
        }

        static void SetPriorityField(volatile uint32_t* IPregs, int IRQn, enIrqPriority priority)
        {
            uint32_t priorBits = (uint32_t)priority << (8 - PriorityLevelBits);
            SetArrayField(IPregs, IRQn, enFieldWidth::f8bits, priorBits);
        }

        static uint32_t PriorityField(volatile uint32_t* IPregs, int IRQn) {
            return ArrayField(IPregs, IRQn, enFieldWidth::f8bits);
        }

    };
}
