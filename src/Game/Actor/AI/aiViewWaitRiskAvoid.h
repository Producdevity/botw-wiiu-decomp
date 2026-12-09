// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ViewWaitRiskAvoid : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mAvoidFrame_s{};
    gptr<const be<f32>> mFrontAngle_s{};
    gptr<const be<f32>> mSpaceAngle_s{};
    gptr<const be<f32>> mSpaceDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ViewWaitRiskAvoid, mAvoidFrame_s, 0x3c);
        BOTW_CHECK_OFFSET(ViewWaitRiskAvoid, mFrontAngle_s, 0x40);
        BOTW_CHECK_OFFSET(ViewWaitRiskAvoid, mSpaceAngle_s, 0x44);
        BOTW_CHECK_OFFSET(ViewWaitRiskAvoid, mSpaceDist_s, 0x48);
    }
};
BOTW_CHECK_SIZE(ViewWaitRiskAvoid, 0x4c);

} // namespace uking::ai
