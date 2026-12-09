// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordFirstCreateFBall.h"

namespace uking::action {

void SiteBossLswordFirstCreateFBall::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mCreateNum_s, "CreateNum");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mFireBallScale_s, "FireBallScale");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mBindPosOffset_s, "BindPosOffset");
}

bool SiteBossLswordFirstCreateFBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a71cu, 0x1048a720u, 0x100a1ffcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a1fecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a1fdcu>>(type);
}

BOTW_EXPORT(0x023c95a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c9a90, &SiteBossLswordFirstCreateFBall::loadParams_);
BOTW_EXPORT(0x023c9e8c, &SiteBossLswordFirstCreateFBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
