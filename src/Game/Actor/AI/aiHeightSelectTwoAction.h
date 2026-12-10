// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HeightSelectTwoAction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mSelectCheckInterval_s{};
    gptr<const be<f32>> mHeightMin_s{};
    gptr<const be<f32>> mHeightMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mIntervalTimer{};
    be<f32> mIntervalMax{};
    be<f32> mIntervalState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HeightSelectTwoAction, mSelectCheckInterval_s, 0x20);
        BOTW_CHECK_OFFSET(HeightSelectTwoAction, mHeightMin_s, 0x24);
        BOTW_CHECK_OFFSET(HeightSelectTwoAction, mHeightMax_s, 0x28);
        BOTW_CHECK_OFFSET(HeightSelectTwoAction, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(HeightSelectTwoAction, mIntervalTimer, 0x30);
        BOTW_CHECK_OFFSET(HeightSelectTwoAction, mIntervalMax, 0x34);
        BOTW_CHECK_OFFSET(HeightSelectTwoAction, mIntervalState, 0x38);
    }
};
BOTW_CHECK_SIZE(HeightSelectTwoAction, 0x3c);

} // namespace uking::ai
