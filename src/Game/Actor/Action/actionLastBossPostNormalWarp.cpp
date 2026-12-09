// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossPostNormalWarp.h"

namespace uking::action {

void LastBossPostNormalWarp::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoCryAnime_s, "NoCryAnime");
    getStaticParam(&mIsTurnToTarget_s, "IsTurnToTarget");
    getStaticParam(&mIsCheckDistFromTarget_s, "IsCheckDistFromTarget");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsKeepDisableDraw_d, "IsKeepDisableDraw");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossPostNormalWarp::init_(sead::Heap* heap) { return true; }

bool LastBossPostNormalWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898f8u, 0x104898f4u, 0x10077ddcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077dccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077dbcu>>(type);
}

BOTW_EXPORT(0x022d931c, &LastBossPostNormalWarp::loadParams_);

BOTW_EXPORT(0x022d8930, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022d8b48, &LastBossPostNormalWarp::init_);
BOTW_EXPORT(0x022da0bc, &LastBossPostNormalWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
