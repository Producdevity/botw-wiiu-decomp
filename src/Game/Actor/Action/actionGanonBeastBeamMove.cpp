// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastBeamMove.h"

namespace uking::action {

void GanonBeastBeamMove::loadParams_() {
    botw::abi::call<void>(0x023ba6f0u, this); // uking::action::SimpleLineBeam::loadParams_
    getStaticParam(&mRestDistTime_s, "RestDistTime");
    getStaticParam(&mRestDistTimeAdd_s, "RestDistTimeAdd");
    getStaticParam(&mRestNumMax_s, "RestNumMax");
    getStaticParam(&mRestDistLimit_s, "RestDistLimit");
    getStaticParam(&mRestDistMinLimit_s, "RestDistMinLimit");
    getStaticParam(&mRestDistInterval_s, "RestDistInterval");
    getStaticParam(&mRestActor_s, "RestActor");
}

bool GanonBeastBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f78u, 0x10488f74u, 0x1005f250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488f70u, 0x10488f6cu, 0x1005f200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005f1f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005f1e0u>>(type);
}

void GanonBeastBeamMove::leave_() { botw::abi::tail_call<void>(0x023ba638u, this); }

BOTW_EXPORT(0x0223e180, &GanonBeastBeamMove::leave_);
BOTW_EXPORT(0x0223e184, &GanonBeastBeamMove::loadParams_);

BOTW_EXPORT(0x0223d82c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023ba32cu>);
BOTW_EXPORT(0x0223e3b4, &GanonBeastBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
