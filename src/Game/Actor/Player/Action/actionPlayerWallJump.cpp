// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWallJump.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerWallJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900bcu, 0x10491160u, 0x101dd018u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dcff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dcfe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dcfd8u>>(type);
}

void PlayerWallJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
}

BOTW_EXPORT(0x02cf70a8, &PlayerWallJump::loadParams_);
BOTW_EXPORT(0x02cf73d4, &PlayerWallJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf7514, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cf6b84, &constructActionWithPad<PlayerWallJump, 0x101dd078u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
