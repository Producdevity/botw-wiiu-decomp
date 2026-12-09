// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRangeCheckSeqTwoAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool RangeCheckSeqTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d660u, 0x1048d664u, 0x10145a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d658u, 0x1048d65cu, 0x10145a78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10145a68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10145a58u>>(type);
}

bool RangeCheckSeqTwoAction::init_(sead::Heap* heap) { return true; }

void RangeCheckSeqTwoAction::leave_() {}

void RangeCheckSeqTwoAction::loadParams_() {
    botw::abi::call<void>(0x02895bccu, this); // base::loadParams_
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mCheckFar_s, "CheckFar");
}

BOTW_EXPORT(0x0284ebf4, &RangeCheckSeqTwoAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0284e744, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0284e798, &RangeCheckSeqTwoAction::init_);
BOTW_EXPORT(0x0284e994, &RangeCheckSeqTwoAction::leave_);
BOTW_EXPORT(0x0284e998, &RangeCheckSeqTwoAction::loadParams_);

BOTW_EXPORT(0x0284e6d4, (&constructAiZero<RangeCheckSeqTwoAction, 0x02895838u, 0x10145ad8u, 0x8u>));

} // namespace uking::ai
