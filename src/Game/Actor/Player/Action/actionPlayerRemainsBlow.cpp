// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerRemainsBlow.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerRemainsBlow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffe0u, 0x10491080u, 0x101d6358u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d6348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d6338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d6328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d6318u>>(type);
}

void PlayerRemainsBlow::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

BOTW_EXPORT(0x02cc1bcc, &PlayerRemainsBlow::loadParams_);
BOTW_EXPORT(0x02cc1f04, &PlayerRemainsBlow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cc2044, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cc16b4, &constructActionWithPad<PlayerRemainsBlow, 0x101d63a8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
