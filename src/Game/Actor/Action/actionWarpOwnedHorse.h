// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpOwnedHorse : public ksys::act::ai::Action {
  public:
    static WarpOwnedHorse* construct(WarpOwnedHorse* self, const InitArg* arg);
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(WarpOwnedHorse, 0x10);

} // namespace uking::action
