#pragma once
#include <stdint.h>
#include "Cortex-M0/CortexM0.h"
#include "MCU/F0_Resources.hpp"
#include "SCB.hpp"
using namespace MCU;
namespace csSTMlib {

    class NVIC {
    private:

        static constexpr uintptr_t ISER_ADDR = NVIC_BASE + 0x000;     // (R/W)  Interrupt Set Enable Register 
        static constexpr uintptr_t ICER_ADDR = NVIC_BASE + 0x080;     // (R/W)  Interrupt Clear Enable Register
        static constexpr uintptr_t ISPR_addr = NVIC_BASE + 0x100;     // (R/W)  Interrupt Set Pending Register
        static constexpr uintptr_t ICPR_ADDR = NVIC_BASE + 0x180;     // (R/W)  Interrupt Clear Pending Register 
        static constexpr uintptr_t IPR_ADDR = NVIC_BASE + 0x300;       // (R/W)  Interrupt Priority Register

    public:
        static void SetPriority(enIrqNo IRQn, enIrqPriority priority)  {
            if (((int)IRQn >= 0) && (IRQn < enIrqNo::Max_IQs)) {
                SCB::SetPriorityField((int)IRQn, priority, (uint32_t*)IPR_ADDR);
            } else {
                SCB::SetSysPriority(IRQn, priority);
            }
        }

        static void EnableIRQ(enIrqNo IRQn) {
            if ((int)IRQn >= 0) {
                setSFRBit(ISER_ADDR, (uint16_t)IRQn, 1);
            }
        }

        static void EnableIRQ(enIrqNo IRQn, enIrqPriority priority)  {
            SetPriority(IRQn, priority);
            EnableIRQ(IRQn);
        }

        static int ReadDisableIRQ(enIrqNo IRQn) {
            int IRQenabled = 0;
            if ((int)IRQn >= 0) {
                IRQenabled = getSFRBit(ICER_ADDR,(uint16_t)IRQn);
                setSFRBit(ICER_ADDR, (uint16_t)IRQn, 1);
            }
            return IRQenabled;
        }

        static void DisableIRQ(enIrqNo IRQn) {
            if ((int)IRQn >= 0) {
                setSFRBit(ICER_ADDR, (uint16_t)IRQn, 1);
            }
        }
    };
}
