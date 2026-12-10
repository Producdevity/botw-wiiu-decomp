// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTargetMoveDynAs : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xf0);
    sead::SafeString mDynASKeyName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCTargetMoveDynAs, mDynASKeyName_d, 0x100); }
};
BOTW_CHECK_SIZE(NPCTargetMoveDynAs, 0x108);

} // namespace uking::action
