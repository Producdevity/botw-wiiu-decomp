// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SimpleEscapeFromTarget : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x10]{};
    be<f32> mTimer{};
    be<s32> mMinFrames{};
    be<s32> mMaxFrames{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mTimer, 0x30);
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mMinFrames, 0x34);
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mMaxFrames, 0x38);
    }
};
BOTW_CHECK_SIZE(SimpleEscapeFromTarget, 0x3c);

} // namespace uking::ai
