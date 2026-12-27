// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraEventMove : public ksys::act::ai::Action {
  public:
    static CameraEventMove* construct(CameraEventMove* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool handleMessage_(const ksys::Message* message);
};

} // namespace uking::action
