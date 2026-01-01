#include "Drivers\csEXTI.hpp"
#include "Drivers\csUsartIt.hpp"
#include "Drivers\csGPIO.hpp"

using namespace csSTMlib;

#define MAX_I2CBYTE 14
#define NUM_BUFFERS	5
#define LOG_START 0xC7;

class I2Csniffer : private csIRQVector {
public:
	I2Csniffer(const csGPIO_Output &TP);
	void Start();
	void Reset();

	void ISRHandler();
	void I2Clog(csUsartIt &Usart);
	bool Busy() const;
private:
	enum class enI2Cstate {
		Idle = 0,
		RcvData
	};

	const csGPIO_Output &TP_Isr;
	const csEXTI SCL;	// PA,0  CN3-12
	const csEXTI SDA;	// PA,1  CN3-11


	enI2Cstate I2Cstate = enI2Cstate::Idle;
	int BitCount = 0;
	int ByteCount = 0;
	int BuffIdx = 0;
	int TxIdx = 0;
	int TxCnt;
	int ErrorCnt = 0;
	uint8_t DataByte = 0;
	uint8_t *BuffPtr;
	uint8_t I2CBuffer[NUM_BUFFERS][MAX_I2CBYTE];
};
