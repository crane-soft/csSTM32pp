#include "csUsartIt.hpp"

namespace csSTMlib {

    void csUsartIt::SetRxFifo(UsartFifo* fifo) {
        RxFifo = fifo;
        Usart.CR1.setRXNEIE(1);
    }

    void csUsartIt::Transmit(const uint8_t* data, int length) {
        TxDataPtr = data;
        TxDataLength = length;
        Usart.CR1.setTXEIE(1);
    }

    void csUsartIt::EnableIRQ(enIrqPriority priority) {
        switch (mUsartNo) {
        case USART::enNo::USART1:
            NVIC::EnableIRQ(enIrqNo::USART1_IRQn, priority);
            break;

        case USART::enNo::USART2:
            NVIC::EnableIRQ(enIrqNo::USART2_IRQn, priority);
            break;
        default:
        	break;
        }
    }

#define __WFI() continue


    int csUsartIt::BytesToRead() {
        if (RxFifo != 0) {
            return RxFifo->Available();
        }
        return DataReceived();
    }

    uint16_t csUsartIt::ReadByte() {
        if (RxFifo != 0) {
            while (RxFifo->Available() == 0) {
                __WFI();
            }
            return RxFifo->Get();
        }
        return GetData();
    }

    void csUsartIt::ISRHandler() {
        if (Usart.ISR.AnyError()) {
            Usart.ICR.ClearAllErrorFlags();
        } else {
            if (Usart.ISR.RXNE()) {
                RxHandler((uint16_t)Usart.RDR.Get());
            }
            if (Usart.ISR.TXE()) {
                uint16_t txData;
                if (TxHandler(txData)) {
                    Usart.TDR.Set(txData);
                } else {
                    // disable tx interrupt if no more data
                    Usart.CR1.setTXEIE(0);
                }
            }
        }
    }

    bool csUsartIt::TxHandler(uint16_t& txData) {
        if (TxDataLength > 0) {
            txData = *TxDataPtr++;
            --TxDataLength;
            return true;
        } else {
            return false;
        }
    }

    void csUsartIt::RxHandler(uint16_t rxData) {
        if (RxFifo != 0) {
            if (RxFifo->FreeLeft() > 0) {
                RxFifo->Put((uint8_t)rxData);
            }
        }
    }
}
