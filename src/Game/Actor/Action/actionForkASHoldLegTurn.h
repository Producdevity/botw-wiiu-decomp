// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASHoldLegTurn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mStopSpeedRatio_s{};
    gptr<const be<f32>> mStopRotSpeedRatio_s{};
    gptr<const be<f32>> mTargetPosNoUpdateArea_s{};
    gptr<const be<bool>> mIsFixBoneWithGround_s{};
    sead::SafeString mRotBaseBoneName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASHoldLegTurn, mRotSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASHoldLegTurn, mStopSpeedRatio_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASHoldLegTurn, mStopRotSpeedRatio_s, 0x18);
        BOTW_CHECK_OFFSET(ForkASHoldLegTurn, mTargetPosNoUpdateArea_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkASHoldLegTurn, mIsFixBoneWithGround_s, 0x20);
        BOTW_CHECK_OFFSET(ForkASHoldLegTurn, mRotBaseBoneName_s, 0x24);
        BOTW_CHECK_OFFSET(ForkASHoldLegTurn, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(ForkASHoldLegTurn, 0x30);

} // namespace uking::action
