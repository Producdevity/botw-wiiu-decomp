// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetDirectionalLight.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetDirectionalLight::loadParams_() {
    getDynamicParam(&mangleX_d, "angleX");
    getDynamicParam(&mangleY_d, "angleY");
}

bool EventSetDirectionalLight::init_(sead::Heap* heap) { return true; }

void EventSetDirectionalLight::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetDirectionalLight::leave_() {}

bool EventSetDirectionalLight::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488508u, 0x1048850cu, 0x1004256cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004255cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004254cu>>(type);
}

BOTW_EXPORT(0x021bcd5c, &EventSetDirectionalLight::loadParams_);

BOTW_EXPORT(0x021bcbfc, &constructAction<EventSetDirectionalLight, 0x1004258cu>);
BOTW_EXPORT(0x021bcc6c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bccc0, &EventSetDirectionalLight::init_);
BOTW_EXPORT(0x021bccc8, &EventSetDirectionalLight::enter_);
BOTW_EXPORT(0x021bcd58, &EventSetDirectionalLight::leave_);
BOTW_EXPORT(0x021bd234, &EventSetDirectionalLight::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
