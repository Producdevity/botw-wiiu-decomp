// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossApproachRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mCheckWallDist_s{};
    gptr<const be<f32>> mApproachTime_s{};
    gptr<const be<f32>> mEndDist_s{};
    gptr<const be<f32>> mEndFarDist_s{};
    gptr<const be<f32>> mAttackStartDist_s{};
    gptr<const be<bool>> mDoAttack_s{};
    gptr<be<bool>> mIsMoveSide_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mCheckWallDist_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mApproachTime_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mEndDist_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mEndFarDist_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mAttackStartDist_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mDoAttack_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mIsMoveSide_d, 0x38);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mTargetPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(SiteBossApproachRoot, 0x40);

} // namespace uking::ai
