// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CreateActorWithTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mCreateNewActorInterval_s{};
    gptr<const be<s32>> mCreateBasePosNum_s{};
    gptr<const be<f32>> mCreateContinueTime_s{};
    gptr<const be<f32>> mAfterWaitTime_s{};
    gptr<const be<bool>> mIsAllowCreateNoSafeArea_s{};
    gptr<const be<bool>> mIsRotateTargetDir_s{};
    sead::SafeString mCreateActorName_s{};
    gptr<const sead::Vector3f> mBaseOffset_s{};
    gptr<const sead::Vector3f> mCreateRandArea_s{};
    gptr<const sead::Vector3f> mProhibitedCreateArea_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mCreateNewActorInterval_s, 0x20);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mCreateBasePosNum_s, 0x24);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mCreateContinueTime_s, 0x28);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mAfterWaitTime_s, 0x2c);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mIsAllowCreateNoSafeArea_s, 0x30);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mIsRotateTargetDir_s, 0x34);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mCreateActorName_s, 0x38);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mBaseOffset_s, 0x40);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mCreateRandArea_s, 0x44);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mProhibitedCreateArea_s, 0x48);
        BOTW_CHECK_OFFSET(CreateActorWithTarget, mTargetPos_d, 0x4c);
    }
};
BOTW_CHECK_SIZE(CreateActorWithTarget, 0x50);

} // namespace uking::ai
