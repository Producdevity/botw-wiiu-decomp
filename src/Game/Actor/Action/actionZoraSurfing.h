// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ZoraSurfing : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x78]{};
    gptr<const be<f32>> mRotRadPerSec_s{};
    gptr<const be<f32>> mWallHitTime_s{};
    gptr<const be<f32>> mFinRadius_s{};
    gptr<const be<f32>> mFinHeight_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mFloatDepth_s{};
    gptr<const be<f32>> mFloatRadius_s{};
    gptr<const be<f32>> mFloatCycleTime_s{};
    gptr<const be<f32>> mChangeDepthSpeed_s{};
    gptr<const be<f32>> mOnRailDistance_s{};
    gptr<const be<f32>> mFarDistance_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<bool>> mIsClampRotVel_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mASNameJump_s{};
    gptr<const sead::Vector3f> mAddCalcStickX_s{};
    sead::SafeString mUniqueName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ZoraSurfing, mRotRadPerSec_s, 0x88);
        BOTW_CHECK_OFFSET(ZoraSurfing, mWallHitTime_s, 0x8c);
        BOTW_CHECK_OFFSET(ZoraSurfing, mFinRadius_s, 0x90);
        BOTW_CHECK_OFFSET(ZoraSurfing, mFinHeight_s, 0x94);
        BOTW_CHECK_OFFSET(ZoraSurfing, mFinRotate_s, 0x98);
        BOTW_CHECK_OFFSET(ZoraSurfing, mInWaterDepth_s, 0x9c);
        BOTW_CHECK_OFFSET(ZoraSurfing, mFloatDepth_s, 0xa0);
        BOTW_CHECK_OFFSET(ZoraSurfing, mFloatRadius_s, 0xa4);
        BOTW_CHECK_OFFSET(ZoraSurfing, mFloatCycleTime_s, 0xa8);
        BOTW_CHECK_OFFSET(ZoraSurfing, mChangeDepthSpeed_s, 0xac);
        BOTW_CHECK_OFFSET(ZoraSurfing, mOnRailDistance_s, 0xb0);
        BOTW_CHECK_OFFSET(ZoraSurfing, mFarDistance_s, 0xb4);
        BOTW_CHECK_OFFSET(ZoraSurfing, mSpeed_s, 0xb8);
        BOTW_CHECK_OFFSET(ZoraSurfing, mIsClampRotVel_s, 0xbc);
        BOTW_CHECK_OFFSET(ZoraSurfing, mASName_s, 0xc0);
        BOTW_CHECK_OFFSET(ZoraSurfing, mASNameJump_s, 0xc8);
        BOTW_CHECK_OFFSET(ZoraSurfing, mAddCalcStickX_s, 0xd0);
        BOTW_CHECK_OFFSET(ZoraSurfing, mUniqueName_d, 0xd4);
    }
};
BOTW_CHECK_SIZE(ZoraSurfing, 0xdc);

} // namespace uking::action
