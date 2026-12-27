// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTravelerRest : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsWarpHorse_d{};
    u8 mFlag14{};
    u8 mFlag15{};
    BOTW_PAD(0x16, 0x32);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTravelerRest, mIsWarpHorse_d, 0x10);
        BOTW_CHECK_OFFSET(NPCTravelerRest, mFlag14, 0x14);
        BOTW_CHECK_OFFSET(NPCTravelerRest, mFlag15, 0x15);
    }
};
BOTW_CHECK_SIZE(NPCTravelerRest, 0x48);

} // namespace uking::action
