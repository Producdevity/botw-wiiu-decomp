// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCTravelerRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool hasPreDeleteCb();

  protected:
    u8 mStatePad[0x180]{};
    gptr<const be<bool>> mIsRiderChangableAction_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTravelerRoot, mIsRiderChangableAction_s, 0x1a0);
    }
};
BOTW_CHECK_SIZE(NPCTravelerRoot, 0x1a4);

} // namespace uking::ai
