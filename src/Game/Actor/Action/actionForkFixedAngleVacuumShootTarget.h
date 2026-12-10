// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkFixedAngleVacuumShootTarget : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mShootSpeedMin_s{};
    gptr<const be<f32>> mShootSpeedMax_s{};
    gptr<const be<f32>> mAngle_s{};
    gptr<const be<f32>> mMaxNoiseDist_s{};
    gptr<const be<f32>> mOffsetHeight_s{};
    gptr<const be<bool>> mIsReuseBullet_s{};
    sead::SafeString mBaseNode_s{};
    sead::SafeString mPartsKey_s{};
    gptr<const sead::Vector3f> mShootOffset_s{};
    gptr<const sead::Vector3f> mShootRotate_s{};
    gptr<const sead::Vector3f> mShootRotSpeed_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mShootSpeedMin_s, 0x10);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mShootSpeedMax_s, 0x14);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mAngle_s, 0x18);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mMaxNoiseDist_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mOffsetHeight_s, 0x20);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mIsReuseBullet_s, 0x24);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mBaseNode_s, 0x28);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mPartsKey_s, 0x30);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mShootOffset_s, 0x38);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mShootRotate_s, 0x3c);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mShootRotSpeed_s, 0x40);
        BOTW_CHECK_OFFSET(ForkFixedAngleVacuumShootTarget, mTargetPos_d, 0x44);
    }
};
BOTW_CHECK_SIZE(ForkFixedAngleVacuumShootTarget, 0x48);

} // namespace uking::action
