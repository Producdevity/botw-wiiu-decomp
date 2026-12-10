// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CreateActorInAreaBasic : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mCreateBasePosNum_s{};
    gptr<const be<f32>> mCreateNewActorIntervalFirst_s{};
    gptr<const be<f32>> mCreateNewActorInterval_s{};
    gptr<const be<f32>> mCreateContinueTime_s{};
    gptr<const be<f32>> mAfterWaitTime_s{};
    gptr<const be<bool>> mIsAllowCreateNoSafeArea_s{};
    sead::SafeString mCreateActorName_s{};
    gptr<const sead::Vector3f> mBaseOffset_s{};
    gptr<const sead::Vector3f> mCreateRandArea_s{};
    gptr<const sead::Vector3f> mProhibitedCreateArea_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mCreateBasePosNum_s, 0x10);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mCreateNewActorIntervalFirst_s, 0x14);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mCreateNewActorInterval_s, 0x18);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mCreateContinueTime_s, 0x1c);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mAfterWaitTime_s, 0x20);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mIsAllowCreateNoSafeArea_s, 0x24);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mCreateActorName_s, 0x28);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mBaseOffset_s, 0x30);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mCreateRandArea_s, 0x34);
        BOTW_CHECK_OFFSET(CreateActorInAreaBasic, mProhibitedCreateArea_s, 0x38);
    }
};
BOTW_CHECK_SIZE(CreateActorInAreaBasic, 0x3c);

} // namespace uking::action
