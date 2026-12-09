// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EscapeFromTargetFront : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mMaxTime_s{};
    gptr<const be<s32>> mMinTime_s{};
    gptr<const be<f32>> mFrontAngle_s{};
    gptr<const be<bool>> mUseCameraFrontByTargetPlayer_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EscapeFromTargetFront, mMaxTime_s, 0x20);
        BOTW_CHECK_OFFSET(EscapeFromTargetFront, mMinTime_s, 0x24);
        BOTW_CHECK_OFFSET(EscapeFromTargetFront, mFrontAngle_s, 0x28);
        BOTW_CHECK_OFFSET(EscapeFromTargetFront, mUseCameraFrontByTargetPlayer_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(EscapeFromTargetFront, 0x30);

} // namespace uking::ai
