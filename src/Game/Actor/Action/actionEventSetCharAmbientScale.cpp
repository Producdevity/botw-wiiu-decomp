// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetCharAmbientScale.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetCharAmbientScale::loadParams_() {
    getDynamicParam(&mRscale_d, "Rscale");
    getDynamicParam(&mGscale_d, "Gscale");
    getDynamicParam(&mBscale_d, "Bscale");
}

bool EventSetCharAmbientScale::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884e8u, 0x104884ecu, 0x10042034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042014u>>(type);
}

BOTW_EXPORT(0x021bafa8, &constructAction<EventSetCharAmbientScale, 0x10042068u>);
BOTW_EXPORT(0x021bb034, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bb170, &EventSetCharAmbientScale::loadParams_);
BOTW_EXPORT(0x021bb79c, &EventSetCharAmbientScale::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
