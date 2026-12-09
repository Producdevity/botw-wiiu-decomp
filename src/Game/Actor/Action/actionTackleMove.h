// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TackleMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mFailAngle_s{};
    gptr<const be<f32>> mBaseRotRatio_s{};
    gptr<const be<f32>> mFinRadius_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TackleMove, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(TackleMove, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(TackleMove, mRotSpd_s, 0x18);
        BOTW_CHECK_OFFSET(TackleMove, mFailAngle_s, 0x1c);
        BOTW_CHECK_OFFSET(TackleMove, mBaseRotRatio_s, 0x20);
        BOTW_CHECK_OFFSET(TackleMove, mFinRadius_s, 0x24);
        BOTW_CHECK_OFFSET(TackleMove, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(TackleMove, 0x2c);

} // namespace uking::action
