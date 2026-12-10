// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkBombIgniteCarriedByPlayer : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mASName_s{};
    gptr<be<bool>> mIsIgniteCarriedBomb_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkBombIgniteCarriedByPlayer, mASName_s, 0x10);
        BOTW_CHECK_OFFSET(ForkBombIgniteCarriedByPlayer, mIsIgniteCarriedBomb_a, 0x18);
    }
};
BOTW_CHECK_SIZE(ForkBombIgniteCarriedByPlayer, 0x1c);

} // namespace uking::action
