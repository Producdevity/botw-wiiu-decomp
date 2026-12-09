// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonThrowTornado.h"

namespace uking::action {

void GanonThrowTornado::loadParams_() {
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mCreateHeight_s, "CreateHeight");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAppearOffset_s, "AppearOffset");
    getDynamicParam(&mThrowPartsName_d, "ThrowPartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool GanonThrowTornado::init_(sead::Heap* heap) { return true; }

void GanonThrowTornado::leave_() {}

bool GanonThrowTornado::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fd4u, 0x10488fd8u, 0x10060c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10060be8u>>(type);
}

BOTW_EXPORT(0x0224aa50, &GanonThrowTornado::loadParams_);

BOTW_EXPORT(0x0224a294, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0224a2e8, &GanonThrowTornado::init_);
BOTW_EXPORT(0x0224aa4c, &GanonThrowTornado::leave_);
BOTW_EXPORT(0x0224b768, &GanonThrowTornado::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
