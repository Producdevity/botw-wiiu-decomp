// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossNormalWarp.h"

namespace uking::action {

void LastBossNormalWarp::loadParams_() {
    getStaticParam(&mOffsetLength_s, "OffsetLength");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mCheckShapeRadius_s, "CheckShapeRadius");
    getStaticParam(&mIsUseChangePos_s, "IsUseChangePos");
    getStaticParam(&mIsEscapeFromPlayer_s, "IsEscapeFromPlayer");
    getStaticParam(&mIsWarpAtGround_s, "IsWarpAtGround");
    getStaticParam(&mIsChasePlayer_s, "IsChasePlayer");
    getStaticParam(&mDisableGroundHit_s, "DisableGroundHit");
    getStaticParam(&mDisableAirWallHit_s, "DisableAirWallHit");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getStaticParam(&mHomePosOffset_s, "HomePosOffset");
    getDynamicParam(&mIsReturnHome_d, "IsReturnHome");
    getDynamicParam(&mIsForceWarp_d, "IsForceWarp");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsKeepDisableDraw_d, "IsKeepDisableDraw");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossNormalWarp::init_(sead::Heap* heap) { return true; }

bool LastBossNormalWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898f0u, 0x104898ecu, 0x10077ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077a90u>>(type);
}

BOTW_EXPORT(0x022d78fc, &LastBossNormalWarp::loadParams_);

BOTW_EXPORT(0x022d2fcc, &LastBossNormalWarp::init_);
BOTW_EXPORT(0x022d86fc, &LastBossNormalWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
