// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordFirstCreateFBall : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mCreateNum_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    gptr<const be<f32>> mFireBallScale_s{};
    sead::SafeString mThrowActorName_s{};
    sead::SafeString mASName_s{};
    gptr<const sead::Vector3f> mBindPosOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordFirstCreateFBall, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossLswordFirstCreateFBall, mAttackPower_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossLswordFirstCreateFBall, mCreateNum_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossLswordFirstCreateFBall, mAddAttackPower_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossLswordFirstCreateFBall, mFireBallScale_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossLswordFirstCreateFBall, mThrowActorName_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossLswordFirstCreateFBall, mASName_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossLswordFirstCreateFBall, mBindPosOffset_s, 0x34);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordFirstCreateFBall, 0x38);

} // namespace uking::action
