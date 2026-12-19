// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GolemRepairParts : public ksys::act::ai::Action {
  public:
    static GolemRepairParts* construct(GolemRepairParts* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::action
