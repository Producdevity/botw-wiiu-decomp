// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordThrowFireBall : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mInitVelocity_s{};
    gptr<const be<f32>> mFireBallAng_s{};
    gptr<const be<bool>> mIsThrowAll_s{};
    sead::SafeString mThrowASName_s{};
    sead::SafeString mBindNodeName_s{};
    gptr<be<bool>> mIsThrowChildDevice_d{};
    sead::SafeString mPartsName_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mInitVelocity_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mFireBallAng_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mIsThrowAll_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mThrowASName_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mBindNodeName_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mIsThrowChildDevice_d, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mPartsName_d, 0x30);
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mTargetPos_d, 0x38);
        BOTW_CHECK_OFFSET(SiteBossLswordThrowFireBall, mTargetActor_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordThrowFireBall, 0x40);

} // namespace uking::action
