// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimeDrivenTurn : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAllowChangeableFrame_s{};
    gptr<const be<f32>> mAnimPlayRate_s{};
    gptr<const be<f32>> mFinishAngleRange_s{};
    gptr<const be<f32>> mRotateAngleMax_s{};
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    gptr<const be<bool>> mIsAllowAnimeDrivenNoChangeAS_s{};
    sead::SafeString mASKeyName_s{};
    sead::SafeString mTargetBone_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mAllowChangeableFrame_s, 0x10);
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mAnimPlayRate_s, 0x14);
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mFinishAngleRange_s, 0x18);
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mRotateAngleMax_s, 0x1c);
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mIsIgnoreSameAS_s, 0x20);
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mIsAllowAnimeDrivenNoChangeAS_s, 0x24);
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mASKeyName_s, 0x28);
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mTargetBone_s, 0x30);
        BOTW_CHECK_OFFSET(AnimeDrivenTurn, mTargetPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(AnimeDrivenTurn, 0x3c);

} // namespace uking::action
