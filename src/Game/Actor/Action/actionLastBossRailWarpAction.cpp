// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossRailWarpAction.h"

namespace uking::action {

bool LastBossRailWarpAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489908u, 0x10489904u, 0x10078294u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078284u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078274u>>(type);
}

bool LastBossRailWarpAction::init_(sead::Heap* heap) { return true; }

void LastBossRailWarpAction::loadParams_() {
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mYOffset_s, "YOffset");
    getStaticParam(&mIsUpdateHomePos_s, "IsUpdateHomePos");
    getStaticParam(&mIsTurnToPlayer_s, "IsTurnToPlayer");
    getDynamicParam(&mRailIndex_d, "RailIndex");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x022dd710, &LastBossRailWarpAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022db448, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022db49c, &LastBossRailWarpAction::init_);
BOTW_EXPORT(0x022dcac8, &LastBossRailWarpAction::loadParams_);

} // namespace uking::action
