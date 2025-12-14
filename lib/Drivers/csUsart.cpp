#include "SFR/rgUsart.hpp"
#include "csUsart.hpp"
#include "csGPIO.hpp"
#include <string.h>

namespace csSTMlib {

    void csUsart::Config_IOPorts(AlFuncPort TxPort, AlFuncPort  RxPort) const
    {
        csAltFunc::SetAlternate_Func((uint32_t)TxPort);
        csAltFunc::SetAlternate_Func((uint32_t)RxPort);
    }

    bool csUsart::Config_AsyncN81(const uint32_t Baudrate) 
    {
        // lock resourec ??
        mRcc.Enable_Usart_Clock(mUsartNo);

        // Disable Usart + Reset all Bits
        // That is per default 8-bit no parity
        Usart.CR1.Reset();
        Usart.CR1.setTE(1);
        Usart.CR1.setRE(1);

        Usart.CR2.Reset();
        Usart.CR2.setSTOP((int)enStopBits::Stop_1);
        Usart.CR3.Reset();
        if (SetBaudrate(Baudrate) == false)
            return false;

        Usart.CR1.setUE(1); // Enable Usart
        return true;
    }

    bool csUsart:: SetBaudrate(uint32_t Baudrate, enOversampleMode OversMode) 
    {
        uint32_t ClockSource = mRcc.UsartClock(mUsartNo);
        if (ClockSource == 0)
            return false;

        if (OversMode == enOversampleMode::OversAuto) {
            uint32_t divisor = ClockSource / Baudrate;
            if (divisor < BRR_16B_MinValue) {
                OversMode = enOversampleMode::Overs8Bit;
            }
        }

        if (OversMode == enOversampleMode::Overs8Bit) {
            ClockSource *= 2;
        }
        uint32_t BRR_value;
        BRR_value = (ClockSource + Baudrate / 2) / Baudrate;
        if ((BRR_value < BRR_MinValue) || (BRR_value > BRR_MaxValue)) {
            mBRR_value = 0;
            return false;
        }
        mBRR_value = BRR_value;
        mBaudrate = Baudrate;
        mClockSource = ClockSource;

        if (OversMode == enOversampleMode::Overs8Bit) {
            BRR_value = (BRR_value & 0xFFF0) | ((BRR_value & 0x0F) >> 1);
        }
        Usart.CR1.setOVER8 (OversMode == enOversampleMode::Overs8Bit);
        Usart.BRR.Set (BRR_value);
        return true;
    }

    int csUsart::GetBaudError() const {
        // Baudrate error [1/10%]
        if (mBRR_value == 0) {
            return 1000;    // 100% error
        }
        uint32_t RealBaudrate = mClockSource / mBRR_value;
        uint32_t BaudError = 1000 - (1000 * mBaudrate / RealBaudrate);
        return BaudError;
    }

    bool csUsart::DataReceived() const {
    	return Usart.ISR.RXNE() != 0;
    }

    uint16_t csUsart::GetData() const {
        return (uint16_t)Usart.RDR();
    }

    void csUsart::SendData(uint16_t ch) const {
        Usart.TDR.Set(ch);
    }

    void csUsart::Transmit(const uint8_t* data, int length) {
        while (length > 0) {
            while (Usart.ISR.TXE() == false)
                continue;
            SendData(*data++);
            --length;
        }
    }

    void csUsart::Transmit(const char* data, int length) {
        Transmit((uint8_t*)data, length);
    }

    void csUsart::TransmitStr(const char* str) {
        Transmit((uint8_t*)str, strlen(str));
    }

    void csUsart::Transmit(const uint16_t* data, int length) const {
        //Transmit<uint16_t>(data, length);
    }
}
