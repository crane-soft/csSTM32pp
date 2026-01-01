#pragma once
#include <stdint.h>
#include "csUsart.hpp"
#include "Utils/ISRtable.hpp"
#include "Utils/csFifo.h"
#include "Utils/SysTimer.hpp"

namespace csSTMlib {
    typedef csTypFifo<uint8_t> UsartFifo;

    class csUsartIt : public csUsart, protected csIRQVector, protected csTimerTask {
    public:
        csUsartIt(const USART::enNo UsartNo, const rgUSART& usart, UsartFifo& rxFifo, UsartFifo& txFifo);

        bool DataReceived() const override;
        bool TransmitReady() const override;

        int BytesToRead() const;
        uint16_t ReadChar() override;
        void WriteChar(uint16_t ch) override;
        virtual int Write(uint8_t* data, int length) override;

        void EnableIRQ(enIrqPriority priority);
        void ConnctTimer(csSysTimer &Timer);
    protected:
        void ISRHandler() override;
        void TimerTask()override {} ;
        virtual void RxHandler(uint16_t rxData);
        virtual bool TxHandler(uint16_t &txData);

    private:
        enIrqNo UartIrqNo;
        UsartFifo & RxFifo;
        UsartFifo & TxFifo;
        void set_atomic_TXEIE();
    };


    template<const USART::enNo UsartNo, const int RxFifoSize = 16, const int TxFifoSize = 16 >
    class csUsartItn : public csUsartIt  {
    public:
        csUsartItn(csISRTable& isrTable) :
            csUsartIt(UsartNo, UsartRegs, RxFifoBuff,TxFifoBuff) 
        {
            isrTable.USART_IRQ_Vector[(int)UsartNo] = this;
        }

    private:
        static constexpr rgUSART UsartRegs = rgUSART(UsartNo);
        csFifoBuff<uint8_t, RxFifoSize> RxFifoBuff;
        csFifoBuff<uint8_t, TxFifoSize> TxFifoBuff;
    };
}
