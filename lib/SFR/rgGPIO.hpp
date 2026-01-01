#pragma once
#include <stdint.h>
#include "MCU/F0_MemMap.h"
#include "MCU/F0_Resources.hpp"
#include "RegFields/RegFields.hpp"
#include "Drivers/csRCC.hpp"

using namespace MCU;
namespace csSFRegs {

	class rgGPIO {

	private:
		struct GPIO_TypeDef
		{
			volatile uint32_t MODER;        // GPIO port mode register,                     Address offset: 0x00
			volatile uint32_t OTYPER;       // GPIO port output type register,              Address offset: 0x04
			volatile uint32_t OSPEEDR;      // GPIO port output speed register,             Address offset: 0x08
			volatile uint32_t PUPDR;        // GPIO port pull-up/pull-down register,        Address offset: 0x0C
			volatile uint32_t IDR;          // GPIO port input data register,               Address offset: 0x10
			volatile uint32_t ODR;          // GPIO port output data register,              Address offset: 0x14
			volatile uint32_t BSRR;         // GPIO port bit set/reset register,			Address offset: 0x18 
			volatile uint32_t LCKR;         // GPIO port configuration lock register,       Address offset: 0x1C
			volatile uint32_t AFR[2];       // GPIO alternate function low register,		Address offset: 0x20-0x24 
			volatile uint32_t BRR;          // GPIO bit reset register,                     Address offset: 0x28
		};

		GPIO_TypeDef* getGPIOx() const {
			// casted register pointer should not be an initialized private member,
			// this would prevent storing all mebers to .rodata (Flash)
			return reinterpret_cast<GPIO_TypeDef*> (mBaseAddr);
		}

	public:
		enum class IO_Mode {
			INPUT = 0, 			// Input Mode
			OUTPUT = 1,			// Output Push Pull Mode
			ALTERNATE = 2,		// Alternate Function
			ANALOG = 3,			// Analog Mode 
			OPEN_DRAIN = 0x10,
			OUTPUT_OD = 0x11,	// Output Open Drain
			ALTERNATE_OD = 0x12	// Alternate Function Open Drain Mode
		};

		enum class IO_Pull {
			NO_PULL = 0,
			PULL_UP = 1,
			PULL_DOWN = 2,
		};

		enum class IO_Speed {
			LOW_SPEED = 0,
			MEDIUM_SPEED = 1,
			HIGH_SPEED = 2,
			VERY_HIGH_SPEED = 3,
		};

		// PinMask may have more than one bit (pin) enabled
		constexpr rgGPIO(const GPIONo PortNo, const uint16_t PinMask) :
			mPortNo((uint16_t)PortNo),
			mPinMask (PinMask),
			mBaseAddr(GPIOA_BASE + (int)mPortNo * 0x0400UL)
		{}

		constexpr rgGPIO(const uint32_t PortPin) :
			mPortNo((uint16_t)(PortPin>>8)),
			mPinMask(1<<(PortPin&0xff)),
			mBaseAddr(GPIOA_BASE + (int)mPortNo * 0x0400UL)
		{}

		void EnableClock() const
		{
			rgRCC::Enable_GPIO_Clock(mPortNo);
		}

		void SetGpioMode(const IO_Mode Mode) const
		{
			SetOpenDrain(((uint32_t)Mode & (uint32_t)IO_Mode::OPEN_DRAIN) != 0);
			ConfigMaskBits( &getGPIOx()->MODER, enFieldWidth::f2bits, (uint32_t)Mode & 0x0f);
		}
		
		void SetAltFunc(const uint32_t AltFuncNo, const IO_Speed Speed = IO_Speed::LOW_SPEED) const
		{
			EnableClock();
			ConfigMaskBits(getGPIOx()->AFR, enFieldWidth::f4bits, AltFuncNo);
			SetPull(IO_Pull::NO_PULL);
			SetSpeed(Speed);
			SetGpioMode(IO_Mode::ALTERNATE);
		}

		void SetAnlMode() const
		{
			SetPull(IO_Pull::NO_PULL);
			SetGpioMode(IO_Mode::ANALOG);
		}

		void SetOpenDrain(const bool OpenDrain) const
		{
			volatile uint32_t* OTYPER_REG = &getGPIOx()->OTYPER;
			if (OpenDrain) {
				*OTYPER_REG |= mPinMask;
			} else {
				*OTYPER_REG &= ~mPinMask;
			}
		}

		void SetPull(const IO_Pull Pull) const
		{
			ConfigMaskBits(&getGPIOx()->PUPDR, enFieldWidth::f2bits, (uint32_t)Pull);
		}

		void SetSpeed(const IO_Speed Speed) const
		{
			ConfigMaskBits(&getGPIOx()->OSPEEDR, enFieldWidth::f2bits, (uint32_t)Speed );
		}

		inline void SetOutputs() const
		{
			getGPIOx()->BSRR = mPinMask;
		}

		inline void  ResetOutputs() const
		{
			getGPIOx()->BSRR = (uint32_t)mPinMask << 16;
		}

		inline int ReadOutputs() const
		{
			return getGPIOx()->ODR & mPinMask;
		}

		inline int ReadInputs() const
		{
			return getGPIOx()->IDR & mPinMask;
		}


	private:
		void ConfigMaskBits(volatile uint32_t* CfgReg, enFieldWidth Width , uint32_t Value ) const
		{
			int FieldNo = 0;
			uint32_t GPIO_PinMask = mPinMask;
			while (GPIO_PinMask != 0) {
				if (GPIO_PinMask & 1) {
					SetFieldArray(CfgReg, FieldNo, Width, Value);
				}
				++FieldNo;
				GPIO_PinMask >>= 1;
			}
		}
		uint16_t mPortNo;
		uint16_t mPinMask;
		uintptr_t mBaseAddr;
	};
}
