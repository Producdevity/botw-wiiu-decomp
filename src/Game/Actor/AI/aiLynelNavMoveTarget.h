// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelNavMoveTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x20]{};
    gptr<const be<s32>> mStopGear_s{};
    gptr<const be<f32>> mCliffCheckDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelNavMoveTarget, mStopGear_s, 0x40);
        BOTW_CHECK_OFFSET(LynelNavMoveTarget, mCliffCheckDist_s, 0x44);
    }
};
BOTW_CHECK_SIZE(LynelNavMoveTarget, 0x48);

} // namespace uking::ai
