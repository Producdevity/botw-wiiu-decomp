// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ReloadArrow : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mStopSpeedRatio_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReloadArrow, mRotSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(ReloadArrow, mStopSpeedRatio_s, 0x14);
        BOTW_CHECK_OFFSET(ReloadArrow, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(ReloadArrow, mTargetPos_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(ReloadArrow, 0x20);

} // namespace uking::action
