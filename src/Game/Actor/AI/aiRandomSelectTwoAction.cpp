// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectTwoAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RandomSelectTwoAction::loadParams_() {
    botw::abi::call<void>(0x0284d5a4u, this); // uking::ai::RandomSelectTwoActionBase::loadParams_
    getStaticParam(&mTransitionRateToA_s, "TransitionRateToA");
}

bool RandomSelectTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d640u, 0x1048d644u, 0x10145550u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d638u, 0x1048d63cu, 0x10145540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10145530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10145520u>>(type);
}

BOTW_EXPORT(0x0284d064, &RandomSelectTwoAction::loadParams_);

BOTW_EXPORT(0x0284d010, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0284d378u>);
BOTW_EXPORT(0x0284d0ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284d1fc, &RandomSelectTwoAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0284cfa4, (&constructAiZero<RandomSelectTwoAction, 0x0284d304u, 0x10145574u, 0x4u>));

} // namespace uking::ai
