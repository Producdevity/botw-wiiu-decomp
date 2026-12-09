// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWolfLinkEvent.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WolfLinkEvent::loadParams_() { getDynamicParam(&mAction_d, "Action"); }

bool WolfLinkEvent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b098u, 0x1048b09cu, 0x100becb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100beca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bec90u>>(type);
}

BOTW_EXPORT(0x02473b70, &constructAction<WolfLinkEvent, 0x100becd0u>);
BOTW_EXPORT(0x02473bdc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02473cd4, &WolfLinkEvent::loadParams_);
BOTW_EXPORT(0x024740f0, &WolfLinkEvent::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
