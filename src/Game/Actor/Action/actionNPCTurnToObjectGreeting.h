// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTurnToObjectGreeting : public ksys::act::ai::Action {
  public:
    void enter_();
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    sead::SafeString mGreetingType_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTurnToObjectGreeting, mGreetingType_d, 0x40);
    }
};
BOTW_CHECK_SIZE(NPCTurnToObjectGreeting, 0x48);

} // namespace uking::action
