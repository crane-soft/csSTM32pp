#include "csUsartIt.hpp"

namespace csSTMlib {

    csUsartIt::csUsartIt(const USART::enNo UsartNo, const rgUSART& usart, UsartFifo& rxFifo, UsartFifo& txFifo) :
        csUsart(UsartNo, usart),
        RxFifo(rxFifo),
        TxFifo(txFifo) 
    {
        switch (UsartNo) {
        case USART::enNo::USART1:
            UartIrqNo = enIrqNo::USART1_IRQn;
            break;

        case USART::enNo::USART2:
            UartIrqNo = enIrqNo::USART2_IRQn;
            break;
        default:
            UartIrqNo = enIrqNo::USARTx_IRQn;
            break;
        }
    }

    void csUsartIt::EnableIRQ(enIrqPriority priority) {
        Usart.CR1.setRXNEIE();
        NVIC::EnableIRQ(UartIrqNo, priority);
    }

    void csUsartIt::ConnctTimer(csSysTimer &Timer)
    {
        Timer.AddTask(this);
    }

    void csUsartIt::set_atomic_TXEIE() 
    {
        int IRQenabled = NVIC::ReadandDisableIRQ(UartIrqNo);
        Usart.CR1.setTXEIE(); 
        if (IRQenabled)
           NVIC::EnableIRQ(UartIrqNo);
    }

    bool csUsartIt::DataReceived() const {
        return RxFifo.Available() > 0;
    }
    bool csUsartIt::TransmitReady() const {
        return TxFifo.FreeLeft() > 0;
    }

    int csUsartIt::BytesToRead() const {
        return RxFifo.Available();
    }

    int csUsartIt::BytesToWrite() const {
        return TxFifo.FreeLeft();
    }

    uint16_t csUsartIt::ReadChar() {
        while (RxFifo.Available() == 0) {
            __WFI();
        }
        return RxFifo.Get();
    }
    
    void csUsartIt::WriteChar(uint16_t ch) {
        while (RxFifo.FreeLeft() == 0) {
            __WFI();
        }
        TxFifo.Put((uint8_t)ch);
        set_atomic_TXEIE();
    }

    int csUsartIt::Write(uint8_t* data, int length) {
        int TxBuffLeft = TxFifo.FreeLeft();

        if (TxBuffLeft < length) {
            length = TxBuffLeft;
        }
        int count = length;
        while (count > 0) {
            TxFifo.Put(*data++);
            --count;
        }
        set_atomic_TXEIE();
        return length;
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
                    Usart.CR1.clrTXEIE();
                }
            }
        }
    }

    bool csUsartIt::TxHandler(uint16_t& txData) {
        if (TxFifo.Available()) {
            txData = TxFifo.Get();
            return true;
        } else {
            return false;
        }
    }

    void csUsartIt::RxHandler(uint16_t rxData) {
        if (RxFifo.FreeLeft() > 0) {
            RxFifo.Put((uint8_t)rxData);
        } // TODO else overflow
    }
}
