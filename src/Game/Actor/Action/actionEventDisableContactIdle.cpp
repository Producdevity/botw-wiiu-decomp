// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDisableContactIdle.h"

namespace uking::action {

void EventDisableContactIdle::loadParams_() { getDynamicParam(&mContactType_d, "ContactType"); }

bool EventDisableContactIdle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488330u, 0x10488334u, 0x1003d3f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003d3e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003d3d8u>>(type);
}

BOTW_EXPORT(0x021a1578, &EventDisableContactIdle::loadParams_);
BOTW_EXPORT(0x021a1a14, &EventDisableContactIdle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
