// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AirOctaReactionKorog : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mEndState_s{};
    gptr<const be<f32>> mSpeed_s{};
    sead::SafeString mAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaReactionKorog, mEndState_s, 0x10);
        BOTW_CHECK_OFFSET(AirOctaReactionKorog, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(AirOctaReactionKorog, mAS_s, 0x18);
    }
};
BOTW_CHECK_SIZE(AirOctaReactionKorog, 0x20);

} // namespace uking::action
