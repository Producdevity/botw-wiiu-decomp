// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCGiveReward : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<s32> mRupeeAmount10{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCGiveReward, mRupeeAmount10, 0x10); }
};
BOTW_CHECK_SIZE(NPCGiveReward, 0x14);

} // namespace uking::action
