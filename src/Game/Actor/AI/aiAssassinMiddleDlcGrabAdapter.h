// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AssassinMiddleDlcGrabAdapter : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool isFailed() const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x4]{};
    gptr<void> mTargetLink{};
    be<u8> mIsMatched{};
    u8 mPad29[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinMiddleDlcGrabAdapter, mTargetLink, 0x24);
        BOTW_CHECK_OFFSET(AssassinMiddleDlcGrabAdapter, mIsMatched, 0x28);
    }
};
BOTW_CHECK_SIZE(AssassinMiddleDlcGrabAdapter, 0x2c);

} // namespace uking::ai
