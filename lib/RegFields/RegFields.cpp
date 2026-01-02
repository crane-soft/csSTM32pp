#include <stdint.h>
#include "RegFields.hpp"
namespace csSFRegs {

	void SetArrayField(volatile uint32_t Reg[], const uint32_t FieldNo, const enFieldWidth FieldWidth, const uint32_t Value)
	{
		uint32_t BitPos = FieldNo << (int)FieldWidth;
		
		volatile uint32_t* rPtr = &Reg[BitPos >> 5];
		BitPos &= 0x1f;

		uint32_t mMask = 0xffffffff >> (32 - (1<<(int)FieldWidth));
		mMask = mMask << BitPos;
		*rPtr = (*rPtr & ~mMask) | ((Value << BitPos) & mMask) ;
	}

	uint32_t ArrayField(volatile uint32_t Reg[], const uint32_t FieldNo, const enFieldWidth FieldWidth) {
		uint32_t BitPos = FieldNo << (int)FieldWidth;

		volatile uint32_t* rPtr = &Reg[BitPos >> 5];
		BitPos &= 0x1f;

		uint32_t mMask = 0xffffffff >> (32 - (1 << (int)FieldWidth));
		mMask = mMask << BitPos;
		return  *rPtr & mMask;
	}

}

