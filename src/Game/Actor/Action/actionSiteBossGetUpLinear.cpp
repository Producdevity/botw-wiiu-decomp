// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossGetUpLinear.h"

namespace uking::action {

void SiteBossGetUpLinear::loadParams_() {
    botw::abi::call<void>(0x022566f0u, this); // base::loadParams_
    getStaticParam(&mIsRestoreRigidBody_s, "IsRestoreRigidBody");
    getStaticParam(&mForceRecoverOffset_s, "ForceRecoverOffset");
    getStaticParam(&mForceRecoverDist_s, "ForceRecoverDist");
}

bool SiteBossGetUpLinear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6fcu, 0x1048a700u, 0x100a148cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048909cu, 0x10489098u, 0x100a147cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x100a146cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a144cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a143cu>>(type);
}

bool SiteBossGetUpLinear::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022565acu, this, heap);
}
void SiteBossGetUpLinear::calc_() { botw::abi::tail_call<void>(0x022565e8u, this); }

BOTW_EXPORT(0x023c3a44, &SiteBossGetUpLinear::init_);
BOTW_EXPORT(0x023c3f0c, &SiteBossGetUpLinear::calc_);
BOTW_EXPORT(0x023c4074, &SiteBossGetUpLinear::loadParams_);

BOTW_EXPORT(0x023c39f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02256558u>);
BOTW_EXPORT(0x023c43e0, &SiteBossGetUpLinear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
