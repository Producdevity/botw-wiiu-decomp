// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FishGoToAndNibble : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mNumTimeNibbleMin_s{};
    gptr<const be<s32>> mNumTimeNibbleRand_s{};
    gptr<const be<f32>> mDistStartNibble_s{};
    gptr<const be<f32>> mDistBackward_s{};
    gptr<const be<f32>> mDepthGiveUp_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mNumTimeNibbleMin_s, 0x20);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mNumTimeNibbleRand_s, 0x24);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mDistStartNibble_s, 0x28);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mDistBackward_s, 0x2c);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mDepthGiveUp_s, 0x30);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mTargetActor_d, 0x38);
    }
};
BOTW_CHECK_SIZE(FishGoToAndNibble, 0x3c);

} // namespace uking::ai
