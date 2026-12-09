// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPullSwordFirstFail.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerPullSwordFirstFail::loadParams_() {
    getStaticParam(&mFirstFailureWait_s, "FirstFailureWait");
}

bool PlayerPullSwordFirstFail::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffd4u, 0x10491074u, 0x101d5e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d5e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d5e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5e4cu>>(type);
}

bool PlayerPullSwordFirstFail::isChangeable() const { return false; }

BOTW_EXPORT(0x02cc0108, &PlayerPullSwordFirstFail::loadParams_);

BOTW_EXPORT(0x02cc040c, &PlayerPullSwordFirstFail::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cc054c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cc05a0, &PlayerPullSwordFirstFail::isChangeable);

BOTW_EXPORT(0x02cbfe8c,
            &constructActionWithPad<PlayerPullSwordFirstFail, 0x101d5ee4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
