// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWallSlip.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerWallSlip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900c0u, 0x10491164u, 0x101dd1c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd1b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd180u>>(type);
}

void PlayerWallSlip::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

BOTW_EXPORT(0x02cf7998, &PlayerWallSlip::loadParams_);
BOTW_EXPORT(0x02cf7c90, &PlayerWallSlip::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf7dd0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cf7574, &constructActionWithPad<PlayerWallSlip, 0x101dd1fcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
