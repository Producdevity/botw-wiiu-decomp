// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStepGuardJust.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerStepGuardJust::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490048u, 0x104910e4u, 0x101d9764u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9734u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9724u>>(type);
}

void PlayerStepGuardJust::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

BOTW_EXPORT(0x02cdcb7c, &PlayerStepGuardJust::loadParams_);
BOTW_EXPORT(0x02cdce74, &PlayerStepGuardJust::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdcfb4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cdca20,
            &constructActionWithPad<PlayerStepGuardJust, 0x101d97a4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
