// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantChanceWait : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mChanceRate_s{};
    gptr<const be<s32>> mCorrectRate_s{};
    gptr<const be<f32>> mTurnStartAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantChanceWait, mChanceRate_s, 0x20);
        BOTW_CHECK_OFFSET(ForestGiantChanceWait, mCorrectRate_s, 0x24);
        BOTW_CHECK_OFFSET(ForestGiantChanceWait, mTurnStartAngle_s, 0x28);
        BOTW_CHECK_OFFSET(ForestGiantChanceWait, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(ForestGiantChanceWait, 0x30);

} // namespace uking::ai
