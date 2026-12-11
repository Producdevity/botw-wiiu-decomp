// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::act {

class SweepCollision : public ksys::act::ai::Action {
  public:
    static SweepCollision* construct(SweepCollision* self, const InitArg& arg);
    static void destroy(ksys::act::ai::ActionBase* self, u32 flags);

    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(SweepCollision, 0x10);

} // namespace uking::act
