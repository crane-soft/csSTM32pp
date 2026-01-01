#pragma once
#include <stdint.h>
#include "MCU/F0_Resources.hpp"
#include "Cortex-M0\NVIC.hpp"
#include "SFR/rgUsart.hpp"

using namespace MCU;
using namespace csSFRegs;

#define IRQ_SetHandler(IRQ,CLASS) extern "C" void IRQ ## _IRQHandler(void) { CLASS ##.ISRHandler();}

namespace csSTMlib {

	class csIRQVector {
	public:
		virtual void ISRHandler() {}
	};

	class csISRTable {
	public:
		// STM32F0 specific interrupt vectors
		csIRQVector* NMI = &DfHandler;
		csIRQVector* HardFault = &DfHandler;
		csIRQVector* SVCall = &DfHandler;
		csIRQVector* PendSV = &DfHandler;
		csIRQVector* SysTick = &DfHandler;

		// STM32F0 specific Interrupt Vectors
		csIRQVector* USART_IRQ_Vector[(int)USART::enNo::MAX_USART] = { &DfHandler };

		csIRQVector* EXTI0_1_IRQ_Vector = &DfHandler;
		csIRQVector* EXTI2_3_IRQ_Vector = &DfHandler;
		csIRQVector* EXTI4_15_IRQ_Vector = &DfHandler;

		void SetEXTIvector(enIrqNo IrqNo, csIRQVector* IRQVecto) {
			switch (IrqNo) {
			case enIrqNo::EXTI0_1:
				EXTI0_1_IRQ_Vector = IRQVecto;
				break;
			case enIrqNo::EXTI2_3:
				EXTI2_3_IRQ_Vector = IRQVecto;
				break;
			default:
				EXTI4_15_IRQ_Vector = IRQVecto;
			}
		}
	private:
		csIRQVector DfHandler;

	};
}
