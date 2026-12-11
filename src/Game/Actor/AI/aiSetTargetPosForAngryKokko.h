// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SetTargetPosForAngryKokko : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    gptr<const be<s32>> mUpdateTargetInterval_s{};
    gptr<const be<s32>> mMaxUpdateNum_s{};
    gptr<const be<f32>> mAddLength_s{};
    gptr<const be<f32>> mHeightOffset_s{};
    gptr<const be<f32>> mRandRange_s{};
    gptr<const be<f32>> mRandRate_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    BOTW_PAD(0x3c, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetTargetPosForAngryKokko, mUpdateTargetInterval_s, 0x20);
        BOTW_CHECK_OFFSET(SetTargetPosForAngryKokko, mMaxUpdateNum_s, 0x24);
        BOTW_CHECK_OFFSET(SetTargetPosForAngryKokko, mAddLength_s, 0x28);
        BOTW_CHECK_OFFSET(SetTargetPosForAngryKokko, mHeightOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(SetTargetPosForAngryKokko, mRandRange_s, 0x30);
        BOTW_CHECK_OFFSET(SetTargetPosForAngryKokko, mRandRate_s, 0x34);
        BOTW_CHECK_OFFSET(SetTargetPosForAngryKokko, mTargetActor_d, 0x38);
    }
};
BOTW_CHECK_SIZE(SetTargetPosForAngryKokko, 0x4c);

} // namespace uking::ai
