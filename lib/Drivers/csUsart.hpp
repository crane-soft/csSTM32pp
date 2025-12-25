#pragma once
#include <stdint.h>
#include "SFR/rgUsart.hpp"
#include "csRcc.hpp"
#include "MCU/F0_Resources.hpp"
using namespace MCU;
namespace csSTMlib {

    class csUsart : protected USART {
    public:
        constexpr csUsart(const USART::enNo UsartNo /*, const rgUSART& usart*/) :
            mUsartNo(UsartNo),
            mRcc(),
            //Usart(usart)
            Usart(UsartNo)
        {  }
 
        void Config_IOPorts(AlFuncPort TxPort, AlFuncPort RxPort) const;

        bool Config_AsyncN81(const uint32_t Baudrate) ;
        bool SetBaudrate(uint32_t Baudrate,  OversampleMode OversMode = OversampleMode::OversAuto) ;
        int GetBaudError() const;
        bool DataReceived() const;
        uint16_t GetData() const;
        void SendData(uint16_t ch) const;

        virtual void Transmit(const uint8_t* data, int length);
        void Transmit(const uint16_t* data, int length) const;
        void Transmit(const char* data, int length);
        void TransmitStr(const char* str);

    protected:
        const USART::enNo mUsartNo;
        const csRCC mRcc;
        //const rgUSART& Usart;
        const rgUSART Usart;

    private:
        uint32_t mBRR_value = 0;    // calculated baurate value fpr BBR
        uint32_t mBaudrate = 0;
        uint32_t mClockSource = 0;
    };

    
    template<const USART::enNo UsartNo>
    class csUSARTn : public csUsart {
    public:
        constexpr csUSARTn() :
            csUsart(UsartNo /*, UsartRegs */)
        { }

    private:
        //static constexpr rgUSART UsartRegs = rgUSART(UsartNo);
    }; 

    class csUSART1 : public csUSARTn<USART::enNo::USART1> {
    public:
        void Config_IOPorts(Usart1_TxPorts TxPort, Usart1_RxPorts RxPort) const {
            csUsart::Config_IOPorts((AlFuncPort)TxPort, (AlFuncPort)RxPort);
        }
    };

    class csUSART2 : public csUSARTn<USART::enNo::USART2> {
    public:
        void Config_IOPorts(Usart2_TxPorts TxPort, Usart2_RxPorts RxPort) const {
            csUsart::Config_IOPorts((AlFuncPort)TxPort, (AlFuncPort)RxPort);
        }
    };
 }
