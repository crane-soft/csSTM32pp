#include "Utils\ISRtable.hpp"
#include "SFR\rgUsart.hpp"
using namespace csSTMlib;

extern csISRTable ISRTable;

extern "C" {
	void SysTick_Handler(void)	{
		ISRTable.SysTick->ISRHandler();
	}

	void USART1_IRQHandler(void) {
		ISRTable.USART_IRQ_Vector[(int)USART::enNo::USART1]->ISRHandler();
	}

	void USART2_IRQHandler(void)	{
		ISRTable.USART_IRQ_Vector[(int)USART::enNo::USART2]->ISRHandler();
	}

	void EXTI2_3_IRQHandler(void) {
		ISRTable.EXTI2_3_IRQ_Vector->ISRHandler();
	}

	void EXTI4_15_IRQHandler(void)	{
		ISRTable.EXTI4_15_IRQ_Vector->ISRHandler();
	}
}

