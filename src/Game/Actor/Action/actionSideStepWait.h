// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SideStepWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mFirstStepDist_s{};
    gptr<const be<f32>> mSecondStepDist_s{};
    gptr<const be<f32>> mThirdStepDist_s{};
    gptr<const be<f32>> mFourthStepDist_s{};
    gptr<const be<f32>> mGravity_s{};
    gptr<const be<f32>> mFirstStepHeight_s{};
    gptr<const be<f32>> mSecondStepHeight_s{};
    gptr<const be<f32>> mThirdStepHeight_s{};
    gptr<const be<f32>> mFourthStepHeight_s{};
    gptr<const be<f32>> mStopSpeedRatio_s{};
    gptr<const be<f32>> mStopRotSpeedRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SideStepWait, mFirstStepDist_s, 0x10);
        BOTW_CHECK_OFFSET(SideStepWait, mSecondStepDist_s, 0x14);
        BOTW_CHECK_OFFSET(SideStepWait, mThirdStepDist_s, 0x18);
        BOTW_CHECK_OFFSET(SideStepWait, mFourthStepDist_s, 0x1c);
        BOTW_CHECK_OFFSET(SideStepWait, mGravity_s, 0x20);
        BOTW_CHECK_OFFSET(SideStepWait, mFirstStepHeight_s, 0x24);
        BOTW_CHECK_OFFSET(SideStepWait, mSecondStepHeight_s, 0x28);
        BOTW_CHECK_OFFSET(SideStepWait, mThirdStepHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(SideStepWait, mFourthStepHeight_s, 0x30);
        BOTW_CHECK_OFFSET(SideStepWait, mStopSpeedRatio_s, 0x34);
        BOTW_CHECK_OFFSET(SideStepWait, mStopRotSpeedRatio_s, 0x38);
    }
};
BOTW_CHECK_SIZE(SideStepWait, 0x3c);

} // namespace uking::action
