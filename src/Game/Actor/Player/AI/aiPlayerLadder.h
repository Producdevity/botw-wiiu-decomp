// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PlayerLadder : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mLadderToClimbTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerLadder, mLadderToClimbTime_s, 0x34); }
};
BOTW_CHECK_SIZE(PlayerLadder, 0x38);

} // namespace uking::ai
