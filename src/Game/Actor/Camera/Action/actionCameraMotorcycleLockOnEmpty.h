// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraMotorcycleLockOnEmpty : public ksys::act::ai::Action {
  public:
    static CameraMotorcycleLockOnEmpty* construct(CameraMotorcycleLockOnEmpty* self,
                                                  const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::action
