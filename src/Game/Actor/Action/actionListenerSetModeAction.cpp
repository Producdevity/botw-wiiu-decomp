#include "Game/Actor/Action/actionListenerSetModeAction.h"

namespace uking::action {

bool ListenerSetModeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe14u, 0x10494058u, 0x102d227cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d226cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d225cu>>(type);
}

void ListenerSetModeAction::loadParams_() { getDynamicParam(&mMode_d, "Mode"); }

BOTW_EXPORT(0x03504320, &ListenerSetModeAction::loadParams_);
BOTW_EXPORT(0x03504080, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03504764, &ListenerSetModeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
