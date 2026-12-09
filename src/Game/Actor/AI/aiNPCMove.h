// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mTerritoryRange_s{};
    sead::SafeString mDestination_s{};
    sead::SafeString mMoveEndASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCMove, mTerritoryRange_s, 0x20);
        BOTW_CHECK_OFFSET(NPCMove, mDestination_s, 0x24);
        BOTW_CHECK_OFFSET(NPCMove, mMoveEndASName_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(NPCMove, 0x34);

} // namespace uking::ai
