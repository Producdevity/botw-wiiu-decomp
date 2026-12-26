// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossBeamMove : public ksys::act::ai::Action {
  public:
    bool isFinished();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mShieldDamage_s{};
    gptr<const be<s32>> mContactWaitFrame_s{};
    gptr<const be<f32>> mReflectDeccel_s{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackPowerForPlayer_m{};
    gptr<const sead::Vector3f> mPosOffset_m{};
    u8 mPad2c[0x60]{};
    gptr<void> mBeamBody{};
    u8 mPad90[0x4]{};
    gptr<void> mAttackBody{};
    u8 mIsHit{};
    u8 mPad99[0x2]{};
    u8 mIsAttackOver{};
    u8 mIsStopped{};
    u8 mPad9d[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mShieldDamage_s, 0x14);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mContactWaitFrame_s, 0x18);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mReflectDeccel_s, 0x1c);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mAttackPower_m, 0x20);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mAttackPowerForPlayer_m, 0x24);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mPosOffset_m, 0x28);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mBeamBody, 0x8c);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mAttackBody, 0x94);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mIsHit, 0x98);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mIsAttackOver, 0x9b);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mIsStopped, 0x9c);
    }
};
BOTW_CHECK_SIZE(PriestBossBeamMove, 0xa0);

} // namespace uking::action
