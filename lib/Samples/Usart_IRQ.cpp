#include <stdint.h>

#include "Drivers\csRCC.hpp"
#include "Drivers\csGPIO.hpp"
#include "Drivers\csUsartIt.hpp"
#include "Utils\SysTimer.hpp"
#include "SFR\rgFlash.hpp"

using namespace csSTMlib;

csISRTable ISRTable;
csUSART2	Usart2;
csSysTimer SysTimer(ISRTable);

const csGPIO_Output LED3(GPIONo::PB, 3);
const csGPIO_Input Button(GPIONo::PB, 4);

void Application_Init()
{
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

	static csFifoBuff<uint8_t, 100> RxFifo;

	Usart2.Config_IOPorts(Usart2_TxPorts::TX_PA2, Usart2_RxPorts::RX_PA15);
	//Usart2.SetRxFifo(&RxFifo);
	Usart2.Config_AsyncN81(19200);
	//Usart2.EnableIRQ(enIrqPriority::MiddleHigh);
}


int main(void) {
	Application_Init();

	Ini_Usart();
	LED3.Init(1);
	Button.Init();

	Usart2.TransmitStr("Hello World");

	/* Loop forever */
	LED3 = Button();
	for (;;) {
		SysTimer.Delay(500);
		LED3 = 1;
		SysTimer.Delay(500);
		LED3 = 0;
	}
}
