// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCBuyHorse : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x34);
    gptr<void> mEventBindUnit_a{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCBuyHorse, mEventBindUnit_a, 0x44); }
};
BOTW_CHECK_SIZE(NPCBuyHorse, 0x48);

} // namespace uking::action
