// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EscapeOppositeToTargetInWater : public ksys::act::ai::Ai {
  public:
    static EscapeOppositeToTargetInWater* construct(EscapeOppositeToTargetInWater* self,
                                                    const InitArg* arg);

    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRunAwayDistanceMax_s{};
    gptr<const be<f32>> mAllowRandAngleVertical_s{};
    gptr<const be<f32>> mAllowRandAngleHorizontal_s{};
    gptr<const be<f32>> mDivePercent_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EscapeOppositeToTargetInWater, mRunAwayDistanceMax_s, 0x20);
        BOTW_CHECK_OFFSET(EscapeOppositeToTargetInWater, mAllowRandAngleVertical_s, 0x24);
        BOTW_CHECK_OFFSET(EscapeOppositeToTargetInWater, mAllowRandAngleHorizontal_s, 0x28);
        BOTW_CHECK_OFFSET(EscapeOppositeToTargetInWater, mDivePercent_s, 0x2c);
        BOTW_CHECK_OFFSET(EscapeOppositeToTargetInWater, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(EscapeOppositeToTargetInWater, 0x34);

} // namespace uking::ai
