// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetFogDirect.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetFogDirect::loadParams_() {
    getDynamicParam(&mFogRatio_d, "FogRatio");
    getDynamicParam(&mNear_d, "Near");
    getDynamicParam(&mFar_d, "Far");
    getDynamicParam(&mNearUse_d, "NearUse");
    getDynamicParam(&mInstantSW_d, "InstantSW");
    getDynamicParam(&mFarUse_d, "FarUse");
}

bool EventSetFogDirect::init_(sead::Heap* heap) { return true; }

void EventSetFogDirect::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetFogDirect::leave_() {}

bool EventSetFogDirect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488538u, 0x1048853cu, 0x10042d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042ce0u>>(type);
}

BOTW_EXPORT(0x021bed24, &EventSetFogDirect::loadParams_);

BOTW_EXPORT(0x021beb8c, &constructAction<EventSetFogDirect, 0x10042d4cu>);
BOTW_EXPORT(0x021bec24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bec78, &EventSetFogDirect::init_);
BOTW_EXPORT(0x021bec80, &EventSetFogDirect::enter_);
BOTW_EXPORT(0x021bed20, &EventSetFogDirect::leave_);
BOTW_EXPORT(0x021bf868, &EventSetFogDirect::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
