// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventChangeFadeColor.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventChangeFadeColor::loadParams_() {
    getDynamicParam(&mFrame_d, "Frame");
    getDynamicParam(&mColor_d, "Color");
}

bool EventChangeFadeColor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488304u, 0x10488308u, 0x1003cbb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003cba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003cb94u>>(type);
}

BOTW_EXPORT(0x0219d988, &constructAction<EventChangeFadeColor, 0x1003cc0cu>);
BOTW_EXPORT(0x0219d9f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0219dbb0, &EventChangeFadeColor::loadParams_);
BOTW_EXPORT(0x0219e0c8, &EventChangeFadeColor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
