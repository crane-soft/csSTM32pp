#include <stdint.h>

#include "Drivers\csRCC.hpp"
#include "Drivers\csGPIO.hpp"
#include "Drivers\csUsartIt.hpp"
#include "Cortex-M0\NVIC.hpp"
#include "Utils\SysTimer.hpp"
#include "SFR\rgFlash.hpp"
#include "SFR\rgUsart.hpp"

using namespace csSTMlib;

rgFlash Flash;
csISRTable ISRTable;
csUsartItt<USART::enNo::USART2>	Usart2(ISRTable);
csSysTimer SysTimer(ISRTable);

const csGPIO_Output LED3(GPIONo::PB, 3);
const csGPIO_Input Button(GPIONo::PB, 4);

void Application_Init() {
	csRCC Rcc;
	Flash.MaxLatency();
	Rcc.Init();
	Rcc.Std_HSI48_ClockConfig();

	Flash.AdaptLatenacy(Rcc.SystemCoreClock());
	Flash.PrefetchEnable(true);

	SysTimer.Init(Rcc.SystemCoreClock(), 1000);
	SysTimer.EnableIRQ(enIrqPriority::Lowest);
}

void Ini_Usart() {

	static csFifoBuff<uint8_t, 100> RxFifo;

	Usart2.Config_IOPorts(AlFuncPort::USART2_TX_PA2, AlFuncPort::USART2_RX_PA15);
	Usart2.SetRxFifo(&RxFifo);
	Usart2.Config_AsyncN81(19200);
	Usart2.EnableIRQ(enIrqPriority::MiddleHigh);
}


int main(void) {
	Application_Init();

	Ini_Usart();
	LED3.Init();
	Button.Init();
	LED3.SetPin();

	Usart2.TransmitStr("Hello World");

	/* Loop forever */
	LED3 = Button();
	for (;;) {
		SysTimer.Delay(500);
		LED3.SetPin();
		SysTimer.Delay(500);
		LED3.ResetPin();

	}
}
