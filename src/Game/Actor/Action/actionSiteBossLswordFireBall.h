// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordFireBall : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mAppearInterval_s{};
    gptr<const be<f32>> mBallAppearOffset_s{};
    gptr<const be<f32>> mFireBallScale_s{};
    gptr<const be<bool>> mIsShowChildDevice_s{};
    sead::SafeString mWaitASName_s{};
    sead::SafeString mPartsName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordFireBall, mAppearInterval_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBall, mBallAppearOffset_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBall, mFireBallScale_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBall, mIsShowChildDevice_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBall, mWaitASName_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBall, mPartsName_d, 0x28);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordFireBall, 0x30);

} // namespace uking::action
