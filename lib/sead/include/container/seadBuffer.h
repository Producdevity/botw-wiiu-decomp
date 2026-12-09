// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"

namespace sead {

template <typename T> class Buffer {
  public:
    s32 size() const { return mSize; }
    bool isRangeValid(u32 idx) const { return idx < static_cast<u32>(static_cast<s32>(mSize)); }

    T& operator[](u32 idx) const {
        T* entry = mBuffer;
        if (isRangeValid(idx))
            entry = mBuffer + idx;
        return *entry;
    }

    be<s32> mSize;
    gptr<T> mBuffer;
};

BOTW_CHECK_SIZE(Buffer<be<u32>>, 8);

class PtrArrayImpl {
  public:
    s32 size() const { return mPtrNum; }
    s32 capacity() const { return mPtrNumMax; }
    bool isEmpty() const { return static_cast<s32>(mPtrNum) == 0; }

    be<s32> mPtrNum;
    be<s32> mPtrNumMax;
    gptr<gptr<void>> mPtrs;
};
BOTW_CHECK_SIZE(PtrArrayImpl, 12);

template <typename T> class PtrArray : public PtrArrayImpl {
  public:
    T* at(s32 idx) const {
        auto* arr = reinterpret_cast<gptr<T>*>(static_cast<gptr<void>*>(mPtrs));
        return arr[idx];
    }
};

} // namespace sead
