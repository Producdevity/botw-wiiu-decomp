// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"

namespace sead {

class Random;

class PtrArrayImpl {
  public:
    void setBuffer(s32 ptrNumMax, void* buf);
    void erase(s32 pos, s32 num);
    void shuffle(Random* random);
    void insert(s32 pos, void* ptr);

    be<s32> mPtrNum;
    be<s32> mPtrNumMax;
    gptr<gptr<void>> mPtrs;
};
BOTW_CHECK_SIZE(PtrArrayImpl, 0x0c);
BOTW_CHECK_OFFSET(PtrArrayImpl, mPtrNum, 0x00);
BOTW_CHECK_OFFSET(PtrArrayImpl, mPtrNumMax, 0x04);
BOTW_CHECK_OFFSET(PtrArrayImpl, mPtrs, 0x08);

} // namespace sead
