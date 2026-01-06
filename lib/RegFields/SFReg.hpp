#pragma once
#include <stdint.h>
#include "RegFields.hpp"

namespace csSFRegs {


#define RO_BIT(NAME,BIT) \
			uint32_t NAME() const { return getBit(BIT);}

#define W1_BIT(NAME,BIT) \
			void setw1 ## NAME() const { setw1Bit(BIT); } 

#define WO_BIT(NAME,BIT) \
			void set ## NAME() const { setBit(BIT); } \
			void clr ## NAME() const { clrBit(BIT); } \
            void set ## NAME(uint16_t Value) const { setBit(BIT, Value); }

#define RW_BIT(NAME,BIT) \
            RO_BIT(NAME,BIT) \
            WO_BIT(NAME,BIT) 

#define CLOCK_BIT(NAME,BIT) \
            RO_BIT(NAME,BIT) \
			void set ## NAME() const { setClock(BIT); } \
			void clr ## NAME() const { clrBit(BIT); } \
			void set ## NAME(uint16_t Value) const { setClock(BIT, Value); } 

#define RO_FIELD(NAME,BIT,WIDTH) \
			uint32_t NAME() const { return getField(BIT,WIDTH); }

#define RW_FIELD(NAME,BIT,WIDTH) \
			void set ## NAME(uint32_t Value) const { setField(BIT,WIDTH, Value); } \
			uint32_t NAME() const { return getField(BIT,WIDTH); }

#define UNUSED(X) (void)X      /* To avoid gcc/g++ warnings */

    template<uintptr_t... RegAddr>
    struct SFRegTAddressHolder;

    template<>
    struct SFRegTAddressHolder<> {
        const uintptr_t mRegAddr;
        constexpr SFRegTAddressHolder(uintptr_t RegAddr) noexcept : mRegAddr(RegAddr) {}
    };

    template<uintptr_t RegAddr>
    struct SFRegTAddressHolder<RegAddr> {
        static constexpr uintptr_t mRegAddr = RegAddr;
    };


    template<uintptr_t... RegAddr>
    class SFRegT : private SFRegTAddressHolder<RegAddr...> {
    public:
        static_assert(sizeof...(RegAddr) <= 1u, "Expected no template arguments or one template argument");
        using SFRegTAddressHolder<RegAddr...>::SFRegTAddressHolder;
    private:
        using SFRegTAddressHolder<RegAddr...>::mRegAddr;

        constexpr volatile uint32_t& Register() const noexcept {
            return *reinterpret_cast<volatile uint32_t*>(mRegAddr);
        }
    public:

        void Reset() const {
            Register() = 0;
        }

        void Set(uint32_t  Value) const {
            Register() = Value;
        }

        uint32_t Get() const {
            return Register();
        }

        uint32_t  operator()() const { return Get(); }

        void setBit(const uint16_t BitPos) const {
            setSFRBit(mRegAddr, BitPos);
        }

        void clrBit(const uint16_t BitPos) const {
            clrSFRBit(mRegAddr, BitPos);
        }

        void setw1Bit(const uint16_t BitPos) const {
            setw1SFRBit(mRegAddr, BitPos);
        }

        void setBit(const uint16_t BitPos, uint32_t Value) const {
            setSFRBit(mRegAddr, BitPos, Value);
        }

        uint32_t getBit(const uint16_t BitPos) const {
            return getSFRBit(mRegAddr, BitPos);
        }

        uint32_t getField(const uint16_t BitPos, const uint16_t BitWidth) const {
            return getSFRField(mRegAddr, BitPos, BitWidth);
        }

        void setField(const uint16_t BitPos, const uint16_t BitWidth, uint32_t Value) const {
            setSFRField(mRegAddr, BitPos, BitWidth, Value);
        }

        void setClock(const uint16_t BitPos, uint32_t Value = 1) const {
            setBit(BitPos, Value);
            // The ST HAL reads the individual enable bit that was just written, this guaranteeing to be the correct clock :
            // The read will not complete until the clock is active, so a single read is sufficient I think.
            volatile uint32_t tmpreg = getSFRBit(mRegAddr, BitPos);
            UNUSED(tmpreg);
        }

        void setMask(const uint32_t BitMask) const {
            setSFRMask(mRegAddr, BitMask);
        }


    };
}
