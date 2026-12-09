// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordTornadoEnd.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossLswordTornadoEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a744u, 0x1048a748u, 0x100a2a3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2a2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2a1cu>>(type);
}

bool SiteBossLswordTornadoEnd::init_(sead::Heap* heap) { return true; }

void SiteBossLswordTornadoEnd::leave_() {}

void SiteBossLswordTornadoEnd::loadParams_() {
    getStaticParam(&mIsUseTornadoAttack_s, "IsUseTornadoAttack");
    getDynamicParam(&mAttackActor_d, "AttackActor");
}

BOTW_EXPORT(0x023cea0c, &SiteBossLswordTornadoEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023ce26c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ce2c0, &SiteBossLswordTornadoEnd::init_);
BOTW_EXPORT(0x023ce3e8, &SiteBossLswordTornadoEnd::leave_);
BOTW_EXPORT(0x023ce3ec, &SiteBossLswordTornadoEnd::loadParams_);

BOTW_EXPORT(0x023ce1fc, &constructAction<SiteBossLswordTornadoEnd, 0x100a2ae4u>);

} // namespace uking::action
