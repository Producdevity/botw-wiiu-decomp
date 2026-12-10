// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCWaitDynAS : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x10);
    sead::SafeString mDynASName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCWaitDynAS, mDynASName_d, 0x20); }
};
BOTW_CHECK_SIZE(NPCWaitDynAS, 0x28);

} // namespace uking::action
