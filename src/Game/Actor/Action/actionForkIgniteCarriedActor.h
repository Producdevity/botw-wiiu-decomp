// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkIgniteCarriedActor : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x08);
    u8 mSubObject[0x14]{};
    be<s32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkIgniteCarriedActor, mSubObject, 0x18);
        BOTW_CHECK_OFFSET(ForkIgniteCarriedActor, mState, 0x2c);
    }
};
BOTW_CHECK_SIZE(ForkIgniteCarriedActor, 0x30);

} // namespace uking::action
