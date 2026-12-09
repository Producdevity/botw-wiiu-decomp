// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RandomSelectTwoAction : public ksys::act::ai::Action {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mTransitionRateToA_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RandomSelectTwoAction, mTransitionRateToA_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(RandomSelectTwoAction, 0x30);

} // namespace uking::ai
