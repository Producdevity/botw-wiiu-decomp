// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetDirectionalLightYang.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetDirectionalLightYang::loadParams_() { getDynamicParam(&mangleY_d, "angleY"); }

bool EventSetDirectionalLightYang::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488510u, 0x10488514u, 0x100426acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004269cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004268cu>>(type);
}

BOTW_EXPORT(0x021bd2f0, &constructAction<EventSetDirectionalLightYang, 0x100426c4u>);
BOTW_EXPORT(0x021bd35c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bd444, &EventSetDirectionalLightYang::loadParams_);
BOTW_EXPORT(0x021bd820, &EventSetDirectionalLightYang::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
