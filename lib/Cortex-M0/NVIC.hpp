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
                SCB::SetPriorityField((uint32_t*)IPR_ADDR, (int)IRQn, priority);
            } else {
                SCB::SetSysPriority(IRQn, priority);
            }
        }

        static uint32_t Priority(enIrqNo IRQn) {
            if (((int)IRQn >= 0) && (IRQn < enIrqNo::Max_IQs)) {
                return SCB::PriorityField((uint32_t*)IPR_ADDR, (int)IRQn);
            } else {
                return SCB::SysPriority(IRQn);
            }
        }
        static void EnableIRQ(enIrqNo IRQn) {
            if ((int)IRQn >= 0) {
                setw1SFRBit(ISER_ADDR, (uint16_t)IRQn);
            }
        }

        static void EnableIRQ(enIrqNo IRQn, enIrqPriority priority)  {
            SetPriority(IRQn, priority);
            EnableIRQ(IRQn);
        }

        static bool IRQEnabled(enIrqNo IRQn) {
            if ((int)IRQn >= 0) {
                return getSFRBit(ISER_ADDR, (uint16_t)IRQn);
            }
            return false;
        }

        static int ReadandDisableIRQ(enIrqNo IRQn) {
            int IRQenabled = 0;
            if ((int)IRQn >= 0) {
                IRQenabled = getSFRBit(ISER_ADDR,(uint16_t)IRQn);
                setw1SFRBit(ICER_ADDR, (uint16_t)IRQn);
            }
            return IRQenabled;
        }

        static void DisableIRQ(enIrqNo IRQn) {
            if ((int)IRQn >= 0) {
                setw1SFRBit(ICER_ADDR, (uint16_t)IRQn);
            }
        }

        static void SetPendingIRQ(enIrqNo IRQn) {
            if ((int)IRQn >= 0) {
                setw1SFRBit(ISPR_addr, (uint16_t)IRQn);
            }
        }

        static void ClearPendingIRQ(enIrqNo IRQn) {
            if ((int)IRQn >= 0) {
                setw1SFRBit(ICPR_ADDR, (uint16_t)IRQn);
            }
        }

        static bool PendingIRQ(enIrqNo IRQn) {
            if ((int)IRQn >= 0) {
                return getSFRBit(ISPR_addr, (uint16_t)IRQn);
            }
            return false;
        }

    };
}
