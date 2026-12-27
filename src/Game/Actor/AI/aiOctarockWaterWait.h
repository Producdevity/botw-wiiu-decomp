// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OctarockWaterWait : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mNoRiseTime_s{};
    gptr<const be<s32>> mRiseDelayTimeMin_s{};
    gptr<const be<s32>> mRiseDelayTimeMax_s{};
    gptr<const be<s32>> mFinishFloatDelayTimeMin_s{};
    gptr<const be<s32>> mFinishFloatDelayTimeMax_s{};
    gptr<const be<f32>> mMinHeightFromWater_s{};
    gptr<void> mOctarockFormChangeUnit_a{};
    be<f32> mFloat3C{};
    be<f32> mRiseTimer40{};
    be<s32> mRiseMin44{};
    be<s32> mRiseMax48{};
    be<f32> mFloatTimer4C{};
    be<s32> mFloatMin50{};
    be<s32> mFloatMax54{};
    be<f32> mFloat58{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockWaterWait, mNoRiseTime_s, 0x20);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mRiseDelayTimeMin_s, 0x24);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mRiseDelayTimeMax_s, 0x28);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mFinishFloatDelayTimeMin_s, 0x2c);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mFinishFloatDelayTimeMax_s, 0x30);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mMinHeightFromWater_s, 0x34);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mOctarockFormChangeUnit_a, 0x38);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mFloat3C, 0x3c);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mRiseTimer40, 0x40);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mFloatTimer4C, 0x4c);
        BOTW_CHECK_OFFSET(OctarockWaterWait, mFloat58, 0x58);
    }
};
BOTW_CHECK_SIZE(OctarockWaterWait, 0x5c);

} // namespace uking::ai
