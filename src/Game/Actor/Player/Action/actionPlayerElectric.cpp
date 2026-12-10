// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerElectric.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerElectric::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fef0u, 0x10490f94u, 0x101cdf94u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cdf84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cdf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cdf34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cdf24u>>(type);
}

void PlayerElectric::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

BOTW_EXPORT(0x02c89e48, &PlayerElectric::loadParams_);
BOTW_EXPORT(0x02c8a914, &PlayerElectric::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8aa54, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c894e0, &constructActionWithPad<PlayerElectric, 0x101ce214u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
