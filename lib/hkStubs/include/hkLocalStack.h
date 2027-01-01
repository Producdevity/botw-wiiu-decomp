#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "hkLifoMemory.h"

/// hkArray that starts with 64 elements of temporary memory, and is used as a stack.
template <typename T> class hkLocalStack {
  public:
    explicit hkLocalStack(const hkLifoAllocator::ThreadLocal& lifo) : mLifo(lifo) {
        mBlock = mLifo->allocate(cBlockSize);
        mArray->mData = reinterpret_cast<T*>(mBlock);
        mArray->mSize = 0;
        mArray->mCapacityAndFlags = cIsNotOwned | cNumLocal;
    }

    ~hkLocalStack() {
        constexpr u32 cDeallocateVtableOffset = 0x2c;
        mLifo->free(mBlock, cBlockSize);
        const u32 capacity = mArray->mCapacityAndFlags;
        if ((capacity & cIsNotOwned) != 0)
            return;
        const u32 vtable = botw::global_at<be<u32>, cHeapAllocatorAddr>();
        botw::abi::call<void>(readWord(vtable + cDeallocateVtableOffset), cHeapAllocatorAddr,
                              static_cast<T*>(mArray->mData),
                              (capacity & cCapacityMask) * static_cast<u32>(sizeof(T)));
    }

    hkLocalStack(const hkLocalStack&) = delete;
    hkLocalStack& operator=(const hkLocalStack&) = delete;

    bool isEmpty() const { return mArray->mSize <= 0; }

    /// The new element is not initialized.
    T& push() {
        constexpr u32 cReserveMoreAddr = 0x03f76650u;
        if (static_cast<u32>(static_cast<s32>(mArray->mSize)) ==
            (mArray->mCapacityAndFlags & cCapacityMask)) {
            botw::abi::call<void>(cReserveMoreAddr, cHeapAllocatorAddr, mArray.ptr(),
                                  static_cast<u32>(sizeof(T)));
        }
        const s32 index = mArray->mSize;
        mArray->mSize = index + 1;
        return mArray->mData[index];
    }

    /// The element stays valid until the next one is added.
    const T& pop() {
        mArray->mSize -= 1;
        return mArray->mData[mArray->mSize];
    }

  private:
    static constexpr u32 cHeapAllocatorAddr = 0x105baf54u;
    static constexpr u32 cIsNotOwned = 0x80000000u;
    static constexpr u32 cCapacityMask = 0x3fffffffu;
    static constexpr u32 cNumLocal = 64;
    static constexpr u32 cBlockSize =
        hkLifoAllocator::roundSize(cNumLocal * static_cast<u32>(sizeof(T)));

    struct Array {
        gptr<T> mData;
        be<s32> mSize;
        be<u32> mCapacityAndFlags;
    };

    static u32 readWord(u32 address) {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<be<u32>>(address);
#else
        (void)address;
        return 0;
#endif
    }

    const hkLifoAllocator::ThreadLocal& mLifo;
    u8* mBlock;
    mutable botw::GuestLocal<Array> mArray;
};
