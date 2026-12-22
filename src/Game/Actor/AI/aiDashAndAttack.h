// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DashAndAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mAttackFrame_s{};
    gptr<const be<f32>> mOffsetLR_s{};
    gptr<const be<f32>> mAttackRange_s{};
    gptr<const be<f32>> mTiredAngle_s{};
    gptr<const be<f32>> mTargetSpeedClampMax_s{};
    gptr<const be<bool>> mIsAbleSkipNear_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DashAndAttack, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(DashAndAttack, mAttackFrame_s, 0x24);
        BOTW_CHECK_OFFSET(DashAndAttack, mOffsetLR_s, 0x28);
        BOTW_CHECK_OFFSET(DashAndAttack, mAttackRange_s, 0x2c);
        BOTW_CHECK_OFFSET(DashAndAttack, mTiredAngle_s, 0x30);
        BOTW_CHECK_OFFSET(DashAndAttack, mTargetSpeedClampMax_s, 0x34);
        BOTW_CHECK_OFFSET(DashAndAttack, mIsAbleSkipNear_s, 0x38);
        BOTW_CHECK_OFFSET(DashAndAttack, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(DashAndAttack, mTargetVel_d, 0x40);
    }
};
BOTW_CHECK_SIZE(DashAndAttack, 0x44);

} // namespace uking::ai
