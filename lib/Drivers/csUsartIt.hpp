#pragma once
#include <stdint.h>
#include "csUsart.hpp"
#include "Utils/ISRtable.hpp"
#include "Utils/csFifo.h"

namespace csSTMlib {

    typedef csTypFifo<uint8_t> UsartFifo;

    class csUsartIt : public csUsart, protected csIRQVector {
    public:
        csUsartIt(const USART::enNo UsartNo, const rgUSART& usart) :
            csUsart(UsartNo /*, usart */)
        { }

        void SetRxFifo(UsartFifo* fifo);
        virtual void Transmit(const uint8_t* data, int length) override;
        int TxStatus() {return TxDataLength;}
        int BytesToRead();
        uint16_t ReadByte();
        void EnableIRQ(enIrqPriority priority);
    protected:
        void ISRHandler() override;
        virtual void RxHandler(uint16_t rxData);
        virtual bool TxHandler(uint16_t &txData);

    private:
        UsartFifo* RxFifo = 0;
        const uint8_t* TxDataPtr = 0;
        int TxDataLength = 0;
    };

    template<const USART::enNo UsartNo>
    class csUsartItn : public csUsartIt  {
    public:
        csUsartItn(csISRTable& isrTable) :
            csUsartIt(UsartNo, UsartRegs)
        {
            isrTable.USART_IRQ_Vector[(int)UsartNo] = this;
        }

    private:
        static constexpr rgUSART UsartRegs = rgUSART(UsartNo);
    };
}
