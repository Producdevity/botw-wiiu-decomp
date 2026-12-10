// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossFlyWaitTurnToTarget : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<f32>> mTurnStartDiffAng_s{};
    gptr<const be<f32>> mTurnRate_s{};
    sead::SafeString mTurnASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x74, 0x24);
    be<f32> mInitialAngle{};
    be<f32> mCurrentAngle{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mTurnStartDiffAng_s, 0x60);
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mTurnRate_s, 0x64);
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mTurnASName_s, 0x68);
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mTargetPos_d, 0x70);
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mInitialAngle, 0x98);
        BOTW_CHECK_OFFSET(LastBossFlyWaitTurnToTarget, mCurrentAngle, 0x9c);
    }
};
BOTW_CHECK_SIZE(LastBossFlyWaitTurnToTarget, 0xa0);

} // namespace uking::action
