// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/linkHandle.h"

namespace uking::action {

class GearRotate : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mStopCheckSpdRate_s{};
    gptr<const be<f32>> mCheckSpdIdlingRate_s{};
    gptr<const be<bool>> mIsReverse_s{};
    gptr<const be<bool>> mIsTwoWayGear_s{};
    gptr<const be<s32>> mDgnRotDir_m{};
    gptr<const be<f32>> mRotateSpeed_m{};
    sead::Vector3f mAxis{};
    be<f32> mStopCheckSpd{};
    be<f32> mSpeed{};
    be<f32> mPrevSpeed{};
    be<f32> mMoveAngle{};
    be<f32> mTargetSpeed{};
    gptr<actor::LinkHandle> mSound{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GearRotate, mStopCheckSpdRate_s, 0x10);
        BOTW_CHECK_OFFSET(GearRotate, mCheckSpdIdlingRate_s, 0x14);
        BOTW_CHECK_OFFSET(GearRotate, mIsReverse_s, 0x18);
        BOTW_CHECK_OFFSET(GearRotate, mIsTwoWayGear_s, 0x1c);
        BOTW_CHECK_OFFSET(GearRotate, mDgnRotDir_m, 0x20);
        BOTW_CHECK_OFFSET(GearRotate, mRotateSpeed_m, 0x24);
        BOTW_CHECK_OFFSET(GearRotate, mAxis, 0x28);
        BOTW_CHECK_OFFSET(GearRotate, mStopCheckSpd, 0x34);
        BOTW_CHECK_OFFSET(GearRotate, mSpeed, 0x38);
        BOTW_CHECK_OFFSET(GearRotate, mPrevSpeed, 0x3c);
        BOTW_CHECK_OFFSET(GearRotate, mMoveAngle, 0x40);
        BOTW_CHECK_OFFSET(GearRotate, mTargetSpeed, 0x44);
        BOTW_CHECK_OFFSET(GearRotate, mSound, 0x48);
    }
};
BOTW_CHECK_SIZE(GearRotate, 0x4c);

} // namespace uking::action
