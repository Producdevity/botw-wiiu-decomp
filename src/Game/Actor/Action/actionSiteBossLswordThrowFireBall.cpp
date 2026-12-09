// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordThrowFireBall.h"

namespace uking::action {

bool SiteBossLswordThrowFireBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a734u, 0x1048a738u, 0x100a2604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a258cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a257cu>>(type);
}

bool SiteBossLswordThrowFireBall::init_(sead::Heap* heap) { return true; }

void SiteBossLswordThrowFireBall::loadParams_() {
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mFireBallAng_s, "FireBallAng");
    getStaticParam(&mIsThrowAll_s, "IsThrowAll");
    getStaticParam(&mThrowASName_s, "ThrowASName");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getDynamicParam(&mIsThrowChildDevice_d, "IsThrowChildDevice");
    getDynamicParam(&mPartsName_d, "PartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x023cd238, &SiteBossLswordThrowFireBall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023caf58, &SiteBossLswordThrowFireBall::init_);
BOTW_EXPORT(0x023cbf4c, &SiteBossLswordThrowFireBall::loadParams_);

} // namespace uking::action
