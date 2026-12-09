// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mJumpTimerBase_s{};
    gptr<const be<f32>> mJumpTimerRand_s{};
    gptr<const be<f32>> mJumpDistanceXZ_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormRoam, mJumpTimerBase_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormRoam, mJumpTimerRand_s, 0x24);
        BOTW_CHECK_OFFSET(SandwormRoam, mJumpDistanceXZ_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SandwormRoam, 0x2c);

} // namespace uking::ai
