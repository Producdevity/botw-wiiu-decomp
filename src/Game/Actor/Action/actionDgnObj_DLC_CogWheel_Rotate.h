// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadQuat.h"
#include "math/seadVector.h"

namespace uking::action {

class DgnObj_DLC_CogWheel_Rotate : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mTargetAngularDisplPerSec_s{};
    gptr<be<bool>> mIsRegisteredFrame_d{};
    gptr<const be<f32>> mGearRatio_m{};
    gptr<const be<bool>> mIsClockWiseRotation_m{};
    gptr<be<f32>> mRotationOffset_a{};
    be<s32> mFrameCount{};
    be<f32> mStartTime{};
    be<f32> mUnk2c{};
    be<f32> mDirSign{};
    be<f32> mInvGearRatio{};
    be<f32> mUnk38{};
    sead::Vector3f mInitAxis{};
    sead::Quatf mInitQuat{};
    sead::Quatf mInvInitQuat{};
    sead::Quatf mPrevRelQuat{};
    be<u32> mBodyGroup{};
    u8 mHasDynamicMotionFlag{};
    u8 mPad7d[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mTargetAngularDisplPerSec_s, 0x10);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mIsRegisteredFrame_d, 0x14);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mGearRatio_m, 0x18);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mIsClockWiseRotation_m, 0x1c);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mRotationOffset_a, 0x20);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mFrameCount, 0x24);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mStartTime, 0x28);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mDirSign, 0x30);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mInvGearRatio, 0x34);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mInitAxis, 0x3c);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mInitQuat, 0x48);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mInvInitQuat, 0x58);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mPrevRelQuat, 0x68);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mBodyGroup, 0x78);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mHasDynamicMotionFlag, 0x7c);
    }
};
BOTW_CHECK_SIZE(DgnObj_DLC_CogWheel_Rotate, 0x80);

} // namespace uking::action
