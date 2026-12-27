// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ChaseSound : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<f32>> mNearDist_s{};
    gptr<const be<f32>> mTurnDir_s{};
    gptr<const be<s32>> mTargetUpdateIntervalMin_s{};
    gptr<const be<s32>> mTargetUpdateIntervalMax_s{};
    gptr<const be<bool>> mUseViewPointSimpleOffset_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChaseSound, mNearDist_s, 0x20);
        BOTW_CHECK_OFFSET(ChaseSound, mTurnDir_s, 0x24);
        BOTW_CHECK_OFFSET(ChaseSound, mTargetUpdateIntervalMin_s, 0x28);
        BOTW_CHECK_OFFSET(ChaseSound, mTargetUpdateIntervalMax_s, 0x2c);
        BOTW_CHECK_OFFSET(ChaseSound, mUseViewPointSimpleOffset_s, 0x30);
        BOTW_CHECK_OFFSET(ChaseSound, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(ChaseSound, 0x38);

} // namespace uking::ai
