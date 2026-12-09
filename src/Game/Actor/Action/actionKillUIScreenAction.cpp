// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKillUIScreenAction.h"

namespace uking::action {

void KillUIScreenAction::loadParams_() { getDynamicParam(&mScreenName_d, "ScreenName"); }

bool KillUIScreenAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe0cu, 0x10492924u, 0x1029afc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029afb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029afa4u>>(type);
}

BOTW_EXPORT(0x0326a15c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326a248, &KillUIScreenAction::loadParams_);
BOTW_EXPORT(0x0326a64c, &KillUIScreenAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
