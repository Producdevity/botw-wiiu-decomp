// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTravelerRest : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsWarpHorse_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCTravelerRest, mIsWarpHorse_d, 0x10); }
};
BOTW_CHECK_SIZE(NPCTravelerRest, 0x14);

} // namespace uking::action
