// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetDirectionalLight.h"

#include "Game/Actor/Action/actionCommon.h"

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

void EventSetDirectionalLight::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_1 != 0) {
        return;
    }
    auto* gval_2 = detail::readGlobalPtr(0x1047be88u);
    if (gval_2 == nullptr) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    f32 fval_4 = detail::readField<f32>(detail::ptrOf(mangleX_d), 0x0);
    f32 fval_5 = detail::readField<f32>(detail::ptrOf(mangleY_d), 0x0);
    botw::abi::call<void>(0x03679338u, gval_2, fval_4, fval_5);
}

BOTW_EXPORT(0x021bcccc, &EventSetDirectionalLight::calc_);
BOTW_EXPORT(0x021bcd5c, &EventSetDirectionalLight::loadParams_);

BOTW_EXPORT(0x021bcbfc, &constructAction<EventSetDirectionalLight, 0x1004258cu>);
BOTW_EXPORT(0x021bcc6c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bccc0, &EventSetDirectionalLight::init_);
BOTW_EXPORT(0x021bccc8, &EventSetDirectionalLight::enter_);
BOTW_EXPORT(0x021bcd58, &EventSetDirectionalLight::leave_);
BOTW_EXPORT(0x021bd234, &EventSetDirectionalLight::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
