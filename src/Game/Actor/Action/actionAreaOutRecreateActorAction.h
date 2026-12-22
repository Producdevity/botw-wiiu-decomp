// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaOutRecreateActorAction : public ksys::act::ai::Action {
  public:
    static void destroy(AreaOutRecreateActorAction* self, u32 flags);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x28);
};
BOTW_CHECK_SIZE(AreaOutRecreateActorAction, 0x38);

} // namespace uking::action
