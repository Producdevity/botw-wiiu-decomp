// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetDynamic.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetDynamic::loadParams_() {
    getAITreeVariable(&mIsChangeToFixedInDemo_a, "IsChangeToFixedInDemo");
}

bool EventSetDynamic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488518u, 0x1048851cu, 0x100427e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100427d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100427c4u>>(type);
}

BOTW_EXPORT(0x021bd8dc, &constructAction<EventSetDynamic, 0x10042814u>);
BOTW_EXPORT(0x021bd948, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bda40, &EventSetDynamic::loadParams_);
BOTW_EXPORT(0x021bdb64, &EventSetDynamic::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
