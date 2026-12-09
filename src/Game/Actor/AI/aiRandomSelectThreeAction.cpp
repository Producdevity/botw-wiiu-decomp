// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectThreeAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RandomSelectThreeAction::loadParams_() {
    botw::abi::call<void>(0x0284ccecu, this); // uking::ai::RandomSelectThreeActionBase::loadParams_
    getStaticParam(&mRateActionA_s, "RateActionA");
    getStaticParam(&mRateActionB_s, "RateActionB");
    getStaticParam(&mRateActionC_s, "RateActionC");
}

bool RandomSelectThreeAction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0284c9a0u, this, heap);
}

void RandomSelectThreeAction::leave_() { botw::abi::call<void>(0x0284cce8u, this); }

bool RandomSelectThreeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d630u, 0x1048d634u, 0x10145208u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d628u, 0x1048d62cu, 0x101451f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101451e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101451d8u>>(type);
}

BOTW_EXPORT(0x0284c5c0, &RandomSelectThreeAction::loadParams_);

BOTW_EXPORT(0x0284c55c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0284c94cu>);
BOTW_EXPORT(0x0284c5b0, &RandomSelectThreeAction::init_);
BOTW_EXPORT(0x0284c5bc, &RandomSelectThreeAction::leave_);
BOTW_EXPORT(0x0284c690, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284c7a0, &RandomSelectThreeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
