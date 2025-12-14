#include <stdint.h>
#include "RegFields.hpp"
namespace csSFRegs {

	void SetFieldArray(volatile uint32_t Reg[], const uint32_t FieldNo, const enFieldWidth FieldWidth, const uint32_t Value)
	{
		uint32_t BitPos = FieldNo << (int)FieldWidth;
		
		volatile uint32_t* rPtr;
		if (BitPos < 32) {
			rPtr = Reg;
		} else {
			rPtr = &Reg[BitPos >> 5];
			BitPos &= 0x1f;
		}

		uint32_t mMask = 0xffffffff >> (32 - (1<<(int)FieldWidth));
		mMask = mMask << BitPos;
		*rPtr = (*rPtr & ~mMask) | ((Value << BitPos) & mMask) ;
	}
}
