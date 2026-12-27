// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SunazarashiRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x12c]{};
    gptr<const be<f32>> mStunNoiseLevel_s{};
    gptr<const be<f32>> mClashSpeed_s{};
    gptr<const be<f32>> mClashAngle_s{};
    gptr<const be<bool>> mEnableHangAlways_s{};
    gptr<const be<bool>> mForbidSystemDeleteDistance_m{};
    gptr<sead::Vector3f> mSunazarashiReturnPos_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SunazarashiRoot, mStunNoiseLevel_s, 0x14c);
        BOTW_CHECK_OFFSET(SunazarashiRoot, mClashSpeed_s, 0x150);
        BOTW_CHECK_OFFSET(SunazarashiRoot, mClashAngle_s, 0x154);
        BOTW_CHECK_OFFSET(SunazarashiRoot, mEnableHangAlways_s, 0x158);
        BOTW_CHECK_OFFSET(SunazarashiRoot, mForbidSystemDeleteDistance_m, 0x15c);
        BOTW_CHECK_OFFSET(SunazarashiRoot, mSunazarashiReturnPos_a, 0x160);
    }
};
BOTW_CHECK_SIZE(SunazarashiRoot, 0x164);

} // namespace uking::ai
