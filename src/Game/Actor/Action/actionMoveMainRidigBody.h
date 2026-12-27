// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class MoveMainRidigBody : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mFinLength_s{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mVibrateStopCheck_s{};
    gptr<const be<f32>> mVibrateCheckFrame_s{};
    gptr<const be<f32>> mVibrateMemoryStep_s{};
    gptr<const sead::Vector3f> mTargetPosOffset_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<void> mRefPosVibrateChecker_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveMainRidigBody, mFinLength_s, 0x10);
        BOTW_CHECK_OFFSET(MoveMainRidigBody, mMaxSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(MoveMainRidigBody, mVibrateStopCheck_s, 0x18);
        BOTW_CHECK_OFFSET(MoveMainRidigBody, mVibrateCheckFrame_s, 0x1c);
        BOTW_CHECK_OFFSET(MoveMainRidigBody, mVibrateMemoryStep_s, 0x20);
        BOTW_CHECK_OFFSET(MoveMainRidigBody, mTargetPosOffset_s, 0x24);
        BOTW_CHECK_OFFSET(MoveMainRidigBody, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(MoveMainRidigBody, mRefPosVibrateChecker_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(MoveMainRidigBody, 0x30);

} // namespace uking::action
