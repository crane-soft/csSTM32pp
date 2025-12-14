#pragma once
#include <stdint.h>
#include "RegFields/SFReg.hpp"
#include "MCU/F0_MemMap.h"

namespace csSFRegs {

	class USART {
	public:
		enum class enNo {
			USART1,
			USART2,
			USART3,
			MAX_USART = 3
		};

		enum class enWorldLength {
			n8Bits = 0,
			n9Bits = 1,
			n7Bits = 2,
		};

		enum class enOversampleMode {
			OversAuto = -1,
			Overs16Bit = 0,
			Overs8Bit = 1
		};

		enum class enStopBits {
			Stop_1,		//  1 stop bit
			Stop_0p5,	// 0.5 stop bit
			Stop_2,		// 2 stop bits
			Stop_1p5,	// 1.5 stop bits
		};

		static const uint32_t BRR_MinValue = 0x0f;
		static const uint32_t BRR_MaxValue = 0x0ffff;
		static const uint32_t BRR_16B_MinValue = BRR_MaxValue/8;

	};

	class rgUSART : public USART {
	private:
		static constexpr uintptr_t USART_BaseAddr[] = {
			USART1_BASE,
			USART2_BASE,
			0
		};

		constexpr uintptr_t UsartRegAddr(const USART::enNo UsartNo, const uint32_t offs) {
			return (USART_BaseAddr[(int)UsartNo] + offs);
		} 

		static constexpr uint32_t AllErrorBits = FieldMask(0, 4) | BitMask(11);

	public:
		constexpr rgUSART(const USART::enNo UsartNo) :
			CR1(UsartRegAddr(UsartNo,0x00)),
			CR2(UsartRegAddr(UsartNo, 0x04)),
			CR3(UsartRegAddr(UsartNo,0x08)),
			BRR(UsartRegAddr(UsartNo, 0x0C)),
			GTPR(UsartRegAddr(UsartNo, 0x10)),
			RTOR(UsartRegAddr(UsartNo, 0x14)),
			RQR(UsartRegAddr(UsartNo, 0x18)),
			ISR(UsartRegAddr(UsartNo, 0x1C)),
			ICR(UsartRegAddr(UsartNo, 0x20)),
			RDR(UsartRegAddr(UsartNo, 0x24)),
			TDR(UsartRegAddr(UsartNo, 0x28))
		{}

	public:
		class CR1_REG : public SFReg {
		public:
			constexpr CR1_REG(uintptr_t RegAddr) :
				SFReg(RegAddr)
			{}

			SFR_BIT(M1, 28)
			SFR_BIT(EOBIE, 27) 		// End of Block interrupt enable
			SFR_BIT(RTOIE, 26) 		// Receiver timeout interrupt enable
			SFR_FIELD(DEAT, 21, 5)	// Driver Enable assertion time
			SFR_FIELD(DEDT, 16, 5)  // Driver Enable de-assertion time
			SFR_BIT(OVER8, 15)      // Oversampling mode
			SFR_BIT(CMIE, 14)       // Character match interrupt enable
			SFR_BIT(MME, 13)        // Mute mode enable
			SFR_BIT(M0, 12)
			SFR_BIT(WAKE, 11)       // Receiver wake-up method
			SFR_BIT(PCE, 10)        // Parity control enable
			SFR_BIT(PS, 9)          // Parity selection
			SFR_BIT(PEIE, 8)        // PE interrupt enable
			SFR_BIT(TXEIE, 7)       // Tx interrupt enable
			SFR_BIT(TCIE, 6)        // Transmission complete interrupt enable
			SFR_BIT(RXNEIE, 5)      // RXNE interrupt enable
			SFR_BIT(IDLEIE, 4)      // IDLE interrupt enable
			SFR_BIT(TE, 3)          // Transmitter enable
			SFR_BIT(RE, 2)          // Receiver enable
			SFR_BIT(UESM, 1)		// USART enable in Stop mode 
			SFR_BIT(UE,0)
		
			void WorldLength(USART::enWorldLength wlength) const {
				uint8_t lenField = (uint8_t)wlength;
				setM0 ( lenField & 0x01);
				setM1 ((lenField & 0x02) >> 1);
			}
		};

		class CR2_REG : public SFReg {
		public:
			constexpr CR2_REG(uintptr_t RegAddr) :
				SFReg(RegAddr) {
			}

			SFR_FIELD(ADD, 24, 8)   // Address of the USART node 
			SFR_BIT(RTOEN, 23)		// Receiver timeout enable
			SFR_FIELD(ABRMOD, 21, 2)// Auto baud rate mode
			SFR_BIT(ABREN, 20)      // Auto baud rate enable
			SFR_BIT(MSBFIRST, 19)   // Most significant bit first
			SFR_BIT(DATAINV, 18)    // Binary data inversion
			SFR_BIT(TXINV, 17)      // TX pin active level inversion
			SFR_BIT(RXINV, 16)      // RX pin active level inversion
			SFR_BIT(SWAP, 15)       // Swap TX/RX pins
			SFR_BIT(LINEN, 14)      // LIN mode enable
			SFR_FIELD(STOP, 12, 2)  // STOP bits
			SFR_BIT(CLKEN, 11)		// Clock enable
			SFR_BIT(CPOL, 10)       // Clock polarity
			SFR_BIT(CPHA, 9)        // Clock phase
			SFR_BIT(LBCL, 8)        // Last bit clock pulse
			SFR_BIT(LBDIE, 6)       // LIN break detection interrupt enable
			SFR_BIT(LBDL, 5)        // LIN break detection length
			SFR_BIT(ADDM7, 4)       // 7-bit Address Detection/4-bit Address Detection
		};

		class CR3_REG : public SFReg {
		public:
			constexpr CR3_REG(uintptr_t RegAddr) :
				SFReg(RegAddr) {
			}

			SFR_BIT(WUFIE, 22)		// Wake-up from Stop mode interrupt enable
			SFR_FIELD(WUS, 20, 2)    // Wake-up from Stop mode interrupt flag selection
			SFR_FIELD(SCARCNT, 17, 3) // Smartcard auto-retry count
			SFR_BIT(DEP, 15)        // Driver enable polarity selection
			SFR_BIT(DEM, 14)        // Driver enable mode 
			SFR_BIT(DDRE, 13)       // DMA Disable on Reception Error
			SFR_BIT(OVRDIS, 12)     // Overrun Disable
			SFR_BIT(ONEBIT, 11)     // One sample bit method enable
			SFR_BIT(CTSIE, 10)      // CTS interrupt enable
			SFR_BIT(CTSE, 9)        // CTS enable
			SFR_BIT(RTSE, 8)        // RTS enable
			SFR_BIT(DMAT, 7)        // DMA enable transmitter
			SFR_BIT(DMAR, 6)        // DMA enable receiver
			SFR_BIT(SCEN, 5)        // Smartcard mode enable
			SFR_BIT(NACK, 4)        // Smartcard NACK enable
			SFR_BIT(HDSEL, 3)		// Half-duplex selection
			SFR_BIT(IRLP, 2)        // IrDA low-power
			SFR_BIT(IREN, 1)        // IrDA mode enable
			SFR_BIT(EIE, 0)         // Error interrupt enable
		};

		class BRR_REG : public SFReg {
		public:
			constexpr BRR_REG(uintptr_t RegAddr) :
				SFReg(RegAddr) {
			}
		};

		class GTPR_REG : public SFReg {
		public:
			constexpr GTPR_REG(uintptr_t RegAddr) :
				SFReg(RegAddr) {
			}

			SFR_FIELD(GT, 8, 8)    // Guard time value
			SFR_FIELD(PSC, 0, 8)   // Prescaler value
		};

		class RTOR_REG : public SFReg {
		public:
			constexpr RTOR_REG(uintptr_t RegAddr) :
				SFReg(RegAddr) {
			}
			SFR_FIELD(BLEN, 24, 8) //  Block Length
			SFR_FIELD(RTO, 0, 24)
		};

		class RQR_REG : public SFReg {
		public:
			constexpr RQR_REG(uintptr_t RegAddr) :
				SFReg(RegAddr) {
			}
			WO_BIT(TXFRQ, 4)   // Transmit data flush request
			WO_BIT(RXFRQ, 3)   // Receive data flush request
			WO_BIT(MMRQ, 2)    // Mute mode request
			WO_BIT(SBKRQ, 1)   // Send break request
			WO_BIT(ABRRQ, 0)   // Auto baud rate request
		};

		class ISR_REG : public SFReg {
		public:
			constexpr ISR_REG(uintptr_t RegAddr) :
				SFReg(RegAddr) {
			}

			RO_BIT(REACK, 22)     // Receive enable acknowledge flag
			RO_BIT(TEACK, 21)     // Transmit enable acknowledge flag
			RO_BIT(WUF, 20)       // Wake-up from Stop mode flag 
			RO_BIT(RWU, 19)       // Receiver wake-up from Mute mode
			RO_BIT(SBKF, 18)      // Send break flag
			RO_BIT(CMF, 17)       // Character match flag
			RO_BIT(BUSY, 16)      // Busy flag
			RO_BIT(ABRF, 15)      // Auto baud rate flag
			RO_BIT(ABRE, 14)      // Auto baud rate error
			RO_BIT(EOBF, 12)      // End of block flag
			RO_BIT(RTOF, 11)      // Receiver timeout
			RO_BIT(CTS, 10)       // CTS flag
			RO_BIT(CTSIF, 9)      // CTS interrupt flag
			RO_BIT(LBDF, 8)       // LIN break detection flag
			RO_BIT(TXE, 7)        // Transmit data register empty
			RO_BIT(TC, 6)         // Transmission complete
			RO_BIT(RXNE, 5)       // Read data register not empty
			RO_BIT(IDLE, 4)       // Idle line detected
			RO_BIT(ORE, 3)        // Overrun error
			RO_BIT(NF, 2)         // START bit Noise detection flag
			RO_BIT(FE, 1)         // Framing error
			RO_BIT(PE, 0)         // Parity error

			uint32_t AnyError() const {
				return Get() & AllErrorBits;
			}
		};

		class ICR_REG : public SFReg {
		public:
			constexpr ICR_REG(uintptr_t RegAddr) :
				SFReg(RegAddr) {
			}
			SFR_BIT(WUCF, 20)   // Wake-up from Stop mode clear flag  
			SFR_BIT(CMCF, 17)   // Character match clear flag
			SFR_BIT(EOBCF, 12)  // End of block clear flag
			SFR_BIT(RTOCF, 11)	// Receiver timeout clear flag
			SFR_BIT(CTSCF, 9)   // CTS clear flag
			SFR_BIT(LBDCF, 8)   // LIN break detection clear flag
			SFR_BIT(TCCF, 6)    // Transmission complete clear flag
			SFR_BIT(IDLECF, 4)  // Idle line detected clear flag
			SFR_BIT(ORECF, 3)   // Overrun error clear flag
			SFR_BIT(NCF, 2)     // Noise detected clear flag
			SFR_BIT(FECF, 1)    // Framing error clear flag
			SFR_BIT(xPECF, 0)   // Parity error clear flag

			void ClearAllErrorFlags() const {
				setMask (AllErrorBits);
			}
		};

		class RDR_REG : public SFReg {
		public:
			constexpr RDR_REG(uintptr_t RegAddr) :
				SFReg(RegAddr)
			{}
		};

		class TDR_REG : public SFReg {	// Transmit data value 
		public:
			constexpr TDR_REG(uintptr_t RegAddr) :
				SFReg(RegAddr)
			{}
		};

		const CR1_REG CR1;    // Control register 1
		const CR2_REG CR2;    // Control register 2
		const CR3_REG CR3;    // Control register 3
		const BRR_REG BRR;    // baud rate register
		const GTPR_REG GTPR;  // guard time and prescaler register
		const RTOR_REG RTOR;  // receiver timeout register
		const RQR_REG RQR;    // request register
		const ISR_REG ISR;    // interrupt and status register
		const ICR_REG ICR;	 // interrupt flag clear register
		const RDR_REG RDR;	 // receive data register
		const TDR_REG TDR;	 // transmit data register
	};
}
