// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordFireBall.h"

namespace uking::action {

void SiteBossLswordFireBall::loadParams_() {
    getStaticParam(&mAppearInterval_s, "AppearInterval");
    getStaticParam(&mBallAppearOffset_s, "BallAppearOffset");
    getStaticParam(&mFireBallScale_s, "FireBallScale");
    getStaticParam(&mIsShowChildDevice_s, "IsShowChildDevice");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getDynamicParam(&mPartsName_d, "PartsName");
}

bool SiteBossLswordFireBall::init_(sead::Heap* heap) { return true; }

void SiteBossLswordFireBall::leave_() {}

bool SiteBossLswordFireBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a714u, 0x1048a718u, 0x100a1decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a1ddcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a1dccu>>(type);
}

BOTW_EXPORT(0x023c8d50, &SiteBossLswordFireBall::loadParams_);

BOTW_EXPORT(0x023c8690, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c86e4, &SiteBossLswordFireBall::init_);
BOTW_EXPORT(0x023c8d4c, &SiteBossLswordFireBall::leave_);
BOTW_EXPORT(0x023c93d4, &SiteBossLswordFireBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
