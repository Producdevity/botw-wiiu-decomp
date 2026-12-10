// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "xlink2/xlink2UserInstance.h"

namespace xlink2 {

struct EventForAlloc {
    BOTW_PAD(0x00, 0x10);
    gptr<UserInstance> mpUserInstance;
};
BOTW_CHECK_OFFSET(EventForAlloc, mpUserInstance, 0x10);

struct AssetExecutorELink {
    gptr<void> mPrev;
    gptr<void> mNext;
    gptr<EventForAlloc> mpEvent;
    gptr<UserInstance> mpUserInstance;
    gptr<const void> mpAssetCallTable;
    be<u32> mUnk14;
    be<f32> mDelay;
    gptr<const void> mpOverwriteParam;
    gptr<const void> mpBoneMtx;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
    be<u8> mFlags;
    BOTW_PAD(0x29, 0x03);
    be<u32> mUnk2c;
    be<u8> mUnk30;
    BOTW_PAD(0x31, 0x03);
    be<u32> mUnk34;
    BOTW_PAD(0x38, 0x04);
    be<f32> mColorR;
    be<f32> mColorG;
    be<f32> mColorB;
    be<f32> mColorA;
};
BOTW_CHECK_SIZE(AssetExecutorELink, 0x4c);
BOTW_CHECK_OFFSET(AssetExecutorELink, mDelay, 0x18);
BOTW_CHECK_OFFSET(AssetExecutorELink, mColorR, 0x3c);

class SystemELink {
  public:
    static constexpr u32 kSystemAddError = 0x03b9cb08u;

    AssetExecutorELink* allocAssetExecutor(EventForAlloc* event);

    BOTW_PAD(0x00, 0x80);
    gptr<u8> mpAssetExecutorHeap;
};
BOTW_CHECK_OFFSET(SystemELink, mpAssetExecutorHeap, 0x80);

} // namespace xlink2
