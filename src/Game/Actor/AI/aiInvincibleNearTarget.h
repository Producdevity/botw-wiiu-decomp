// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InvincibleNearTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mGuardEndTime_s{};
    gptr<const be<f32>> mGuardStartAngle_s{};
    gptr<const be<f32>> mGuardEndAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InvincibleNearTarget, mGuardEndTime_s, 0x4c);
        BOTW_CHECK_OFFSET(InvincibleNearTarget, mGuardStartAngle_s, 0x50);
        BOTW_CHECK_OFFSET(InvincibleNearTarget, mGuardEndAngle_s, 0x54);
    }
};
BOTW_CHECK_SIZE(InvincibleNearTarget, 0x58);

} // namespace uking::ai
