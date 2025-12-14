#pragma once
#include <stdint.h>
#include <functional>

#include "MCU/F0_Resources.hpp"
#include "csGPIO.hpp"
#include "Cortex-M0/NVIC.hpp"
#include "Utils/ISRtable.hpp"
#include "SFR/rgEXTI.hpp"

using namespace csSFRegs;

namespace csSTMlib {

	class csEXTI : public csGPIO_Input,  protected csIRQVector {
		using EventCallback_t = typename std::function<int(int)>;

	public:
		csEXTI(const GPIONo PortNo, const uint16_t PinNo) :
			csGPIO_Input(PortNo, PinNo),
			EventNo(PinNo),
			ExtiRegs()
		{
			IrqNo = EXTI_IrqNo(PinNo);
		}

		csEXTI(const GPIONo PortNo, const uint16_t PinNo, csISRTable& isrTable) :
			csGPIO_Input(PortNo, PinNo),
			EventNo(PinNo),
			ExtiRegs()
		{
			IrqNo = EXTI_IrqNo(PinNo);
			isrTable.SetEXTIvector(IrqNo,this);
		}
	
		enIrqNo getIrqNo() const {
			return IrqNo;
		}

		void SetRisingTrigger(bool Enable) const {
			if (Enable) {
				ExtiRegs.setRTSR(EventNo);
			} else {
				ExtiRegs.clrRTSR(EventNo);
			}
		}

		void SetFallingTrigger(bool Enable) const {
			if (Enable) {
				ExtiRegs.setFTSR(EventNo);
			} else {
				ExtiRegs.clrFTSR(EventNo);
			}
		}

		bool Event() const {
			return ExtiRegs.PR(EventNo);
		}

		void clrEvent() const {
			ExtiRegs.clrPR(EventNo);
		}
		void Enable(enIrqPriority IrqPriority) const {
			ExtiRegs.setIMR(EventNo);
			NVIC::EnableIRQ(IrqNo, IrqPriority);
		}

		void Disable() const {
			ExtiRegs.clrIMR(EventNo);
			ExtiRegs.clrEMR(EventNo);
			NVIC::DisableIRQ(IrqNo);
		}

		void AddEvent() {

		}
		void setCallback(EventCallback_t callBack) {
			EventCallback = callBack;
			//Init();
		}


		void RaisEvent() const {
			ExtiRegs.setSWIER(EventNo);
		} 

	protected:
		void ISRHandler() override {
			int result = 0;
			EventCallback(result);
		}

	private:
		enIrqNo EXTI_IrqNo(int EXTIno) const {
			if (EXTIno < 2) {
				return enIrqNo::EXTI0_1;
			} else if (EXTIno < 4) {
				return enIrqNo::EXTI2_3;
			} else {
				return enIrqNo::EXTI4_15;
			}
		}

		uint16_t EventNo;
		enIrqNo IrqNo;
		const rgEXTI ExtiRegs;
		EventCallback_t EventCallback;
	};
}
