// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseManeCollarSyncAction : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<s32> mSyncSlot{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HorseManeCollarSyncAction, mSyncSlot, 0x10); }
};
BOTW_CHECK_SIZE(HorseManeCollarSyncAction, 0x14);

} // namespace uking::action
