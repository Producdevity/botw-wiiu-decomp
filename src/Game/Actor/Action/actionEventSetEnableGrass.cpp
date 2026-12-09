// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetEnableGrass.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetEnableGrass::loadParams_() { getDynamicParam(&mEnable_d, "Enable"); }

bool EventSetEnableGrass::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488520u, 0x10488524u, 0x10042934u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042924u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042914u>>(type);
}

BOTW_EXPORT(0x021bdc20, &constructAction<EventSetEnableGrass, 0x1004294cu>);
BOTW_EXPORT(0x021bdc8c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bdd40, &EventSetEnableGrass::loadParams_);
BOTW_EXPORT(0x021be120, &EventSetEnableGrass::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
