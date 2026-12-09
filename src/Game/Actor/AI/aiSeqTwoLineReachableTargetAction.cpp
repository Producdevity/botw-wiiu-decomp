#include "Game/Actor/AI/aiSeqTwoLineReachableTargetAction.h"

namespace uking::ai {

bool SeqTwoLineReachableTargetAction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02898cb0u, this, heap);
}

void SeqTwoLineReachableTargetAction::leave_() { botw::abi::call<void>(0x02898f48u, this); }

bool SeqTwoLineReachableTargetAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d9d8u, 0x1048d9dcu, 0x10151890u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d9c8u, 0x1048d9ccu, 0x10151880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10151870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10151860u>>(type);
}

void SeqTwoLineReachableTargetAction::loadParams_() { botw::abi::call<void>(0x02898f4cu, this); }

BOTW_EXPORT(0x028991e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02898c5cu>);
BOTW_EXPORT(0x0289923c, &SeqTwoLineReachableTargetAction::init_);
BOTW_EXPORT(0x02899248, &SeqTwoLineReachableTargetAction::leave_);
BOTW_EXPORT(0x028992f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02899334, &aiPostLeave);
BOTW_EXPORT(0x02899340, &SeqTwoLineReachableTargetAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0289924c, &SeqTwoLineReachableTargetAction::loadParams_);

} // namespace uking::ai
