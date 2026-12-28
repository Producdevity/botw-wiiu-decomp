// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TowingPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x68]{};
    gptr<const be<f32>> mInterruptDef_s{};
    gptr<const be<f32>> mCheckPlayerStateDef_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TowingPlayer, mInterruptDef_s, 0x88);
        BOTW_CHECK_OFFSET(TowingPlayer, mCheckPlayerStateDef_s, 0x8c);
    }
};
BOTW_CHECK_SIZE(TowingPlayer, 0x90);

} // namespace uking::ai
