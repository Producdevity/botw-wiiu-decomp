// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaRecreateActorAction : public ksys::act::ai::Action {
  public:
    static void destroy(AreaRecreateActorAction* self, u32 delete_flags);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x14);
};
BOTW_CHECK_SIZE(AreaRecreateActorAction, 0x24);

} // namespace uking::action
