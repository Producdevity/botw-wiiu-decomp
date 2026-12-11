// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ChuchuRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x114]{};
    gptr<const be<s32>> mScaleTime_s{};
    gptr<const be<f32>> mParam138{};
    gptr<const be<f32>> mParam13c{};
    u8 mPad140[0x8]{};
    u8 mSub148[0x20]{};
    be<u8> mFlag168{};
    u8 mPad169[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChuchuRoot, mScaleTime_s, 0x134);
        BOTW_CHECK_OFFSET(ChuchuRoot, mParam138, 0x138);
        BOTW_CHECK_OFFSET(ChuchuRoot, mParam13c, 0x13c);
        BOTW_CHECK_OFFSET(ChuchuRoot, mSub148, 0x148);
        BOTW_CHECK_OFFSET(ChuchuRoot, mFlag168, 0x168);
    }
};
BOTW_CHECK_SIZE(ChuchuRoot, 0x16c);

} // namespace uking::ai
