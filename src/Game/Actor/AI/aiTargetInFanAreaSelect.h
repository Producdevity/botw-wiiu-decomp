// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TargetInFanAreaSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFinished() const;
    bool isFailed() const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mNearYMax_s{};
    gptr<const be<f32>> mNearYMin_s{};
    gptr<const be<f32>> mFarYMax_s{};
    gptr<const be<f32>> mFarYMin_s{};
    gptr<const be<f32>> mXZRange_s{};
    gptr<const be<f32>> mAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetInFanAreaSelect, mNearYMax_s, 0x24);
        BOTW_CHECK_OFFSET(TargetInFanAreaSelect, mNearYMin_s, 0x28);
        BOTW_CHECK_OFFSET(TargetInFanAreaSelect, mFarYMax_s, 0x2c);
        BOTW_CHECK_OFFSET(TargetInFanAreaSelect, mFarYMin_s, 0x30);
        BOTW_CHECK_OFFSET(TargetInFanAreaSelect, mXZRange_s, 0x34);
        BOTW_CHECK_OFFSET(TargetInFanAreaSelect, mAngle_s, 0x38);
        BOTW_CHECK_OFFSET(TargetInFanAreaSelect, mTargetPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(TargetInFanAreaSelect, 0x40);

} // namespace uking::ai
