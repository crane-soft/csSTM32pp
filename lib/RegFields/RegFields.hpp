#pragma once
#include <stdint.h>

namespace csSFRegs {

    static constexpr uint32_t BitMask(const uint16_t BitPos) {
        return (1 << BitPos);
    }

    static constexpr uint32_t FieldMask(const uint16_t BitPos, const uint16_t BitWidth) {
        return ((0xffffffff >> (32 - BitWidth)) << BitPos);
    }

    inline uint32_t getSFRBit(const uintptr_t mRegAddr, const uint16_t BitPos) {
        return (*(volatile uint32_t*)mRegAddr & BitMask(BitPos)) != 0;
    }

    inline void setSFRBit(const uintptr_t mRegAddr, const uint16_t BitPos) {
        volatile uint32_t* rPtr = (uint32_t*)mRegAddr;
        *rPtr = (*rPtr | BitMask(BitPos));
    }

    inline void clrSFRBit(const uintptr_t mRegAddr, const uint16_t BitPos) {
        volatile uint32_t* rPtr = (uint32_t*)mRegAddr;
        *rPtr = (*rPtr & ~BitMask(BitPos));
    }

    inline void setw1SFRBit(const uintptr_t mRegAddr, const uint16_t BitPos) {
        volatile uint32_t* rPtr = (uint32_t*)mRegAddr;
        *rPtr = BitMask(BitPos);
    }

    inline void setSFRMask(const uintptr_t mRegAddr, const uint32_t BitMask) {
        volatile uint32_t* rPtr = (uint32_t*)mRegAddr;
        *rPtr = (*rPtr | BitMask);
    }

    inline void setSFRBit(const uintptr_t mRegAddr, const uint16_t BitPos, uint32_t Value)  {
        const uint32_t mMask = BitMask(BitPos);
        volatile uint32_t* rPtr = (uint32_t*)mRegAddr;
        if (Value != 0)
            *rPtr = (*rPtr | mMask);
        else
            *rPtr = (*rPtr & ~mMask);
    }


    inline uint32_t getSFRField(const uintptr_t mRegAddr, const uint16_t BitPos, const uint16_t BitWidth) {
        const uint32_t mMask = FieldMask(BitPos, BitWidth);
        return (*(volatile uint32_t*)mRegAddr & mMask) >> BitPos;
    }

    inline void setSFRField(const uintptr_t mRegAddr, const uint16_t BitPos, const uint16_t BitWidth, uint32_t Value) {
        const uint32_t mMask = FieldMask(BitPos, BitWidth);
        volatile uint32_t* rPtr = (uint32_t*)mRegAddr;
        *rPtr = (*rPtr & ~mMask) | ((Value << BitPos) & mMask);
    }

    enum class enFieldWidth {
        f2bits = 1,	// 2^1
        f4bits = 2,	// 2^2
        f8bits = 3	// 2^3
    };

    void SetArrayField(volatile uint32_t Reg[], const uint32_t FieldNo, const enFieldWidth FieldWidth, const uint32_t Value);
    uint32_t ArrayField(volatile uint32_t Reg[], const uint32_t FieldNo, const enFieldWidth FieldWidth);
}
