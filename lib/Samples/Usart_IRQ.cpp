#include <stdint.h>

#include "Drivers\csRCC.hpp"
#include "Drivers\csGPIO.hpp"
#include "Drivers\csUsartIt.hpp"
#include "Utils\SysTimer.hpp"
#include "SFR\rgFlash.hpp"

using namespace csSTMlib;

csISRTable ISRTable;
csUsartItn<USART::enNo::USART2,16,64>	Usart2(ISRTable);
csSysTimer SysTimer(ISRTable);

const csGPIO_Output LED3(GPIONo::PB, 3);
const csGPIO_Input Button(GPIONo::PB, 4);

void Application_Init()
{
	csUsartItn<USART::enNo::USART1>	Usartx(ISRTable);

	csRCC Rcc;
	rgFlash::MaxLatency();
	Rcc.Init();
	Rcc.Std_HSI48_ClockConfig();

	rgFlash::AdaptLatenacy(Rcc.SystemCoreClock());
	rgFlash::PrefetchEnable(true);

	SysTimer.Init(Rcc.SystemCoreClock(), 1000);
	SysTimer.EnableIRQ(enIrqPriority::Lowest);
}

void Ini_Usart() {

	Usart2.Config_IOPorts((AlFuncPort)Usart2_TxPorts::TX_PA2, (AlFuncPort)Usart2_RxPorts::RX_PA15);
	Usart2.Config_AsyncN81(19200);
	Usart2.EnableIRQ(enIrqPriority::MiddleHigh);

	Usart2.ConnctTimer(SysTimer);
}

int main(void) {
	Application_Init();

	Ini_Usart();
	LED3.Init(1);
	Button.Init();
	Usart2.WriteStr("Usrtt2 Hello World");

	/* Loop forever */
	LED3 = Button();
	for (;;) {
		SysTimer.Delay(500);
		LED3.TogglePin();
		while (Usart2.BytesToRead() > 0) {
			Usart2.WriteChar(Usart2.ReadChar());
		}
	}
}
