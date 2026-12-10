// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossFlyWaitTurnToTarget : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<f32>> mTurnStartDiffAng_s{};
    gptr<const be<f32>> mTurnRate_s{};
    sead::SafeString mTurnASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mTurnStartDiffAng_s, 0x60);
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mTurnRate_s, 0x64);
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mTurnASName_s, 0x68);
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mTargetPos_d, 0x70);
    }
};
BOTW_CHECK_SIZE(LastBossFlyWaitTurnToTarget, 0x74);

} // namespace uking::action
