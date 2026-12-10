// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderUpStart.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLadderUpStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff94u, 0x10491034u, 0x101d2d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2d34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2d14u>>(type);
}

void PlayerLadderUpStart::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

BOTW_EXPORT(0x02ca7ec0, &PlayerLadderUpStart::loadParams_);
BOTW_EXPORT(0x02ca81c4, &PlayerLadderUpStart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca8304, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca7980,
            &constructActionWithPad<PlayerLadderUpStart, 0x101d2da4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
