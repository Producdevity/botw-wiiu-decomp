// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormCircleMoveTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mDirection_s{};
    gptr<const be<f32>> mRadius_s{};
    gptr<const be<f32>> mRadiusMargin_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mFrontCheckLength_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormCircleMoveTarget, mDirection_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormCircleMoveTarget, mRadius_s, 0x24);
        BOTW_CHECK_OFFSET(SandwormCircleMoveTarget, mRadiusMargin_s, 0x28);
        BOTW_CHECK_OFFSET(SandwormCircleMoveTarget, mSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(SandwormCircleMoveTarget, mFrontCheckLength_s, 0x30);
        BOTW_CHECK_OFFSET(SandwormCircleMoveTarget, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(SandwormCircleMoveTarget, 0x38);

} // namespace uking::ai
