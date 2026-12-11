// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TimeredViewWait : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x1c);
    gptr<const be<s32>> mBaseTime_s{};
    gptr<const be<u32>> mRandTime_s{};
    be<f32> mTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TimeredViewWait, mBaseTime_s, 0x3c);
        BOTW_CHECK_OFFSET(TimeredViewWait, mRandTime_s, 0x40);
        BOTW_CHECK_OFFSET(TimeredViewWait, mTimer, 0x44);
    }
};

} // namespace uking::ai
