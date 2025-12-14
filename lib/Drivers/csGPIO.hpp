#pragma once
#include "SFR/rgGPIO.hpp"

namespace csSTMlib {

	class csAltFunc {
	public:
		static void SetAlternate_Func(uint32_t  AlFuncPort) {
			const rgGPIO	 UartPort(AlFuncPort & 0xffff);
			UartPort.SetAltFunc(AlFuncPort >>16, rgGPIO::IO_Speed::HIGH_SPEED);
		}
	};

	class csGPIO_Output : protected  rgGPIO {
	public:
		 constexpr csGPIO_Output(const GPIONo PortNo, const uint16_t GPIO_PinNo)
			: rgGPIO(PortNo, 1<<GPIO_PinNo)
		{
		}

		void Init(const uint16_t PinState = 0) const
		{
			EnableClock();
			WritePin(PinState);
			SetGpioMode(rgGPIO::IO_Mode::OUTPUT);
			SetPull(rgGPIO::IO_Pull::NO_PULL);
		}

		void SetSpeed(const rgGPIO::IO_Speed Speed) const
		{
			SetSpeed(Speed);
		}

		inline void SetPin() const
		{
			SetOutputs();
		}

		inline void ResetPin() const
		{
			ResetOutputs();
		}

		void TogglePin() const
		{
			if (ReadOutputs()) {
				ResetPin();
			} else {
				SetPin();
			}
		}

		inline void WritePin(uint16_t PinState) const
		{
			if (PinState != 0) {
				SetOutputs();
			} else {
				ResetOutputs();
			}
		}

		inline void operator =(uint16_t PinState) const
		{
			WritePin(PinState);
		}
	};

	class csGPIO_Input : private  rgGPIO {
	public:
		constexpr csGPIO_Input(const GPIONo PortNo, const uint16_t GPIO_PinNo)
			: rgGPIO(PortNo, 1<<GPIO_PinNo)
		{}

		void Init(const rgGPIO::IO_Pull Pull = rgGPIO::IO_Pull::NO_PULL) const
		{
			EnableClock();
			SetGpioMode(rgGPIO::IO_Mode::INPUT);
			SetPull(Pull);
		}

		inline uint16_t ReadPin() const
		{
			return ReadInputs() != 0;
		}

		inline uint16_t operator ()()  const
		{
			return ReadPin();
		}
	};

}
