// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossShieldBashAttack.h"

namespace uking::action {

void SiteBossShieldBashAttack::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mKeepDist_s, "KeepDist");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossShieldBashAttack::init_(sead::Heap* heap) { return true; }

bool SiteBossShieldBashAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a770u, 0x1048a76cu, 0x100a31acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a319cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a318cu>>(type);
}

BOTW_EXPORT(0x023d1a1c, &SiteBossShieldBashAttack::loadParams_);

BOTW_EXPORT(0x023d11b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d1208, &SiteBossShieldBashAttack::init_);
BOTW_EXPORT(0x023d253c, &SiteBossShieldBashAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
