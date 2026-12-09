// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSitWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerSitWait::loadParams_() {
    getStaticParam(&mAutoRecoverRate_s, "AutoRecoverRate");
    getStaticParam(&mEnergyAutoRecover_s, "EnergyAutoRecover");
}

bool PlayerSitWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490014u, 0x104910b4u, 0x101d8204u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d81f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d81e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d81d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d81c4u>>(type);
}

bool PlayerSitWait::isChangeable() const { return false; }

BOTW_EXPORT(0x02cd392c, &PlayerSitWait::loadParams_);

BOTW_EXPORT(0x02cd3c64, &PlayerSitWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd3da4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cd3df8, &PlayerSitWait::isChangeable);

BOTW_EXPORT(0x02cd3738, &constructActionWithPad<PlayerSitWait, 0x101d824cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
