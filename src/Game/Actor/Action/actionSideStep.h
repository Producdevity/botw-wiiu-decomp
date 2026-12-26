// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SideStep : public ksys::act::ai::Action {
  public:
    static SideStep* construct(SideStep* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<f32>> mRotSpeedRatio_s{};
    gptr<const be<f32>> mStopSpeedRatio_s{};
    gptr<const be<f32>> mStopRotSpeedRatio_s{};
    gptr<const be<f32>> mGravity_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mPad28[0x74]{};
    s8 mState{};
    u8 mPad9d[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SideStep, mRotSpeedRatio_s, 0x10);
        BOTW_CHECK_OFFSET(SideStep, mStopSpeedRatio_s, 0x14);
        BOTW_CHECK_OFFSET(SideStep, mStopRotSpeedRatio_s, 0x18);
        BOTW_CHECK_OFFSET(SideStep, mGravity_s, 0x1c);
        BOTW_CHECK_OFFSET(SideStep, mJumpHeight_s, 0x20);
        BOTW_CHECK_OFFSET(SideStep, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(SideStep, mState, 0x9c);
    }
};
BOTW_CHECK_SIZE(SideStep, 0xa0);

} // namespace uking::action
