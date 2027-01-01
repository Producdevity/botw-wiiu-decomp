#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

/// Stack allocator for temporary memory. Each thread has its own.
class hkLifoAllocator {
  public:
    /// Access to the allocator of the current thread.
    class ThreadLocal {
      public:
        ThreadLocal() {
#if BOTW_GUEST_LAYOUT
            constexpr u32 cTlsGetAddr = 0x04005288u;
            constexpr u32 cTlsIndexAddr = 0x1045cc14u;
            mSlot = botw::abi::call<gptr<hkLifoAllocator>*>(cTlsGetAddr, cTlsIndexAddr);
#endif
        }
        hkLifoAllocator* operator->() const { return *mSlot; }

      private:
        gptr<hkLifoAllocator>* mSlot = nullptr;
    };

    /// Blocks have a multiple of 128 bytes.
    static constexpr u32 roundSize(u32 size) { return (size + 127u) & ~127u; }

    u8* allocate(u32 size) {
        constexpr u32 cAllocateFromNewSlabAddr = 0x03f8aca4u;
        u8* block = mCurrent;
        if (static_cast<s32>(size) <= mSlabSize && offset(block, size) <= static_cast<u8*>(mEnd)) {
            mCurrent = offset(block, size);
            return block;
        }
        return botw::abi::call<u8*>(cAllocateFromNewSlabAddr, this, size);
    }

    void free(u8* block, u32 size) {
        constexpr u32 cSlowFreeAddr = 0x03f8b108u;
        if (static_cast<s32>(size) <= mSlabSize &&
            offset(block, size) == static_cast<u8*>(mCurrent) &&
            static_cast<u8*>(mFirstNonLifoEnd) != block) {
            mCurrent = block;
            return;
        }
        botw::abi::call<void>(cSlowFreeAddr, this, block, size);
    }

    BOTW_PAD(0x00, 0x08);
    be<s32> mSlabSize;
    gptr<u8> mCurrent;
    gptr<u8> mEnd;
    gptr<u8> mFirstNonLifoEnd;

  private:
    static u8* offset(u8* block, u32 size) {
#if BOTW_GUEST_LAYOUT
        return botw::guest_to_host<u8>(botw::host_to_guest(block) + size);
#else
        return block + size;
#endif
    }
};
