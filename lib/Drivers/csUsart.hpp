#pragma once
#include <stdint.h>
#include "SFR/rgUsart.hpp"
#include "csRcc.hpp"
#include "MCU/F0_Resources.hpp"
using namespace MCU;
namespace csSTMlib {

    class csUsart : protected USART {
    public:
        constexpr csUsart(const USART::enNo UsartNo , const rgUSART& rgUsart) :
            mUsartNo(UsartNo),
            mRcc(),
            Usart(rgUsart)
        {  }
 
        void Config_IOPorts(AlFuncPort TxPort, AlFuncPort RxPort) const;

        bool Config_AsyncN81(const uint32_t Baudrate);
        bool SetBaudrate(uint32_t Baudrate,  OversampleMode OversMode = OversampleMode::OversAuto);
        int GetBaudError() const;

        virtual bool DataReceived() const;
        virtual bool TransmitReady() const;
        virtual uint16_t ReadChar();
        virtual void WriteChar(uint16_t ch);

        virtual int Read(uint8_t* data, int length);
        virtual int Write (uint8_t* data, int length);
        virtual int Write (char* data, int length);
        virtual int WriteStr(const char* str);

    protected:
        const USART::enNo mUsartNo;
        const csRCC mRcc;
        const rgUSART& Usart;

    private:
        uint32_t mBRR_value = 0;    // calculated baurate value fpr BBR
        uint32_t mBaudrate = 0;
        uint32_t mClockSource = 0;
    };

    
    template<const USART::enNo UsartNo>
    class csUSARTn : public csUsart {
    public:
        constexpr csUSARTn() :
            csUsart(UsartNo , UsartRegs)
        { }

    private:
        static constexpr rgUSART UsartRegs = rgUSART(UsartNo);
    }; 
 }
