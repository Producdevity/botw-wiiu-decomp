// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerAtnWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerAtnWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe50u, 0x10490ec4u, 0x101c869cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c868cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c867cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c866cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c865cu>>(type);
}

void PlayerAtnWait::loadParams_() { getStaticParam(&mAtnTurnDiffAng_s, "AtnTurnDiffAng"); }

BOTW_EXPORT(0x02c61d1c, &PlayerAtnWait::loadParams_);
BOTW_EXPORT(0x02c62020, &PlayerAtnWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c62160, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c615b0, &constructActionWithPad<PlayerAtnWait, 0x101c86f0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
