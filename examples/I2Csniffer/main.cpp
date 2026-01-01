#include <stdint.h>

#include "Drivers\csRCC.hpp"
#include "Drivers\csGPIO.hpp"
#include "Drivers\csUsartIt.hpp"
#include "Utils\SysTimer.hpp"
#include "SFR\rgFlash.hpp"
#include "I2Csniffer.hpp"

using namespace csSTMlib;


const csGPIO_Output LED3(GPIONo::PB, 3);
const csGPIO_Output P1(GPIONo::PB, 4);

const csGPIO_Output Out_TP1(GPIONo::PA, 4);
const csGPIO_Output Out_TP2(GPIONo::PA, 5);


csISRTable ISRTable;
csUsartItn<USART::enNo::USART2, 16, 64>	Usart2(ISRTable);
csSysTimer SysTimer(ISRTable);

I2Csniffer Sniffer(Out_TP1);
IRQ_SetHandler(EXTI0_1,Sniffer)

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

	LED3.Init(1);
	P1.Init();
	Out_TP1.Init();
	Out_TP2.Init();
}

void Ini_Uasrt()
{
	Usart2.Config_IOPorts((AlFuncPort)Usart2_TxPorts::TX_PA2, (AlFuncPort)Usart2_RxPorts::RX_PA15);
	Usart2.Config_AsyncN81(115200);
	Usart2.EnableIRQ(enIrqPriority::MiddleHigh);
}


int main(void)
{
	Application_Init();
	Ini_Uasrt();

	uint32_t BlinkTimer;
	uint32_t TimeOut;
	SysTimer.StartTimer(TimeOut, 100);
	SysTimer.StartTimer(BlinkTimer, 500);
	Sniffer.Start();
	for (;;) {
		if (Sniffer.Busy()) {
			LED3 = 1;
			if (SysTimer.Elapsed(TimeOut)) {
				Sniffer.Reset();
			}
		} else {
			LED3 = 0;
			SysTimer.StartTimer(TimeOut, 100);
			/*if (SysTimer.Elapsed(BlinkTimer)) {
				SysTimer.StartTimer(BlinkTimer, 500);
				LED3.TogglePin();
			}*/
		}
		Sniffer.I2Clog(Usart2);
	}
}

