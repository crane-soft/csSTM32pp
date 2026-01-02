#include "I2Csniffer.hpp"

I2Csniffer::I2Csniffer(const csGPIO_Output &TP) :
	TP_Isr(TP),
	SCL(GPIONo::PA, 0),
	SDA(GPIONo::PA, 1)
{
	BuffPtr = 0;
}

void I2Csniffer::Start() {

	SCL.Init(rgGPIO::IO_Pull::PULL_UP);
	SDA.Init(rgGPIO::IO_Pull::PULL_UP);
	SCL.SetRisingTrigger(true);		// Data acquisition at SLC rising edge

	Reset();

	SCL.Enable(enIrqPriority::Highest);
	SDA.Enable(enIrqPriority::Highest);
}

bool I2Csniffer::Busy() const
{
	return I2Cstate != enI2Cstate::Idle;
}

void I2Csniffer::Reset()
{
	I2Cstate = enI2Cstate::Idle;
	SDA.SetRisingTrigger(false);
	SDA.SetFallingTrigger(true);	// Start bit detection at SDA falling edge

}

void I2Csniffer::ISRHandler() {
	if (SDA.Event()) {
		if (SCL() == 1) { 				// Start or Stop occurs only if SCL = 1
			TP_Isr = 1;
			if (I2Cstate == enI2Cstate::Idle) {
				I2Cstate = enI2Cstate::RcvData;
				BitCount = 0;
				ByteCount = 2;
				BuffPtr = I2CBuffer[BuffIdx];
				if (++BuffIdx >= NUM_BUFFERS)
					BuffIdx = 0;
				SDA.SetFallingTrigger(false);
				SDA.SetRisingTrigger(true);		// Stop bit detection at SDA rising edge

			} else {
				// Stop detected
				Reset();
				BuffPtr[0] = LOG_START;
				BuffPtr[1] = ByteCount;
				if (++TxCnt >= (NUM_BUFFERS-1)) {
					++ErrorCnt;
				}

			}
		}
		SDA.clrEvent();
	}
	if (SCL.Event()) {	// SLC event only at rising edge
		TP_Isr = 1;
		if (I2Cstate == enI2Cstate::RcvData) {
			DataByte = (DataByte << 1) | (uint8_t)SDA();	// MSB first -> left shift
			if (++BitCount == 8) {
				if (ByteCount < MAX_I2CBYTE) {
					BuffPtr[ByteCount] = DataByte;
					++ByteCount;
				}
			} else {
				if (BitCount == 9)
					BitCount = 0;
			}
		}
		SCL.clrEvent();
	}
	TP_Isr = 0;
}

void I2Csniffer::I2Clog(csUsartIt &Usart) {
	if (TxCnt > 0) {
		uint8_t* TxBuff = I2CBuffer[TxIdx];
		int txLength = TxBuff[1];
		if (Usart.BytesToWrite() >= txLength) {
			Usart.Write (TxBuff ,txLength);
			if (++TxIdx >= NUM_BUFFERS )
				TxIdx = 0;
			--TxCnt;
		}
	}
}
