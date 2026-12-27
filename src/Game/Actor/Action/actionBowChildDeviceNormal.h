// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BowChildDeviceNormal : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mWaitTime_s{};
    gptr<const be<f32>> mAccelRate_s{};
    gptr<const be<f32>> mBrakeStartDist_s{};
    gptr<const be<f32>> mVibrationSpeed_s{};
    gptr<const be<f32>> mStopDist_s{};
    gptr<const be<f32>> mVibrationLength_s{};
    gptr<const be<f32>> mMoveTime_s{};
    gptr<const be<bool>> mIsMoveAccel_s{};
    gptr<be<s32>> mID_d{};
    gptr<be<f32>> mXRotateAngle_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mParentActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mMoveSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mWaitTime_s, 0x14);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mAccelRate_s, 0x18);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mBrakeStartDist_s, 0x1c);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mVibrationSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mStopDist_s, 0x24);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mVibrationLength_s, 0x28);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mMoveTime_s, 0x2c);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mIsMoveAccel_s, 0x30);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mID_d, 0x34);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mXRotateAngle_d, 0x38);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(BowChildDeviceNormal, mParentActor_d, 0x40);
    }
};
BOTW_CHECK_SIZE(BowChildDeviceNormal, 0x44);

} // namespace uking::action
