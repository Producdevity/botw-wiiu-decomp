// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSuperJump.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSuperJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049005cu, 0x104910f8u, 0x101d9f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9f20u>>(type);
}

void PlayerSuperJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mWindScale_s, "WindScale");
}

BOTW_EXPORT(0x02ce0628, &PlayerSuperJump::loadParams_);
BOTW_EXPORT(0x02ce0960, &PlayerSuperJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce0aa0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce0118, &constructActionWithPad<PlayerSuperJump, 0x101d9fe0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
