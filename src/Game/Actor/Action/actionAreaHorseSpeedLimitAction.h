// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaHorseSpeedLimitAction : public ksys::act::ai::Action {
  public:
    static void destroy(AreaHorseSpeedLimitAction* self, u32 flags);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::action
