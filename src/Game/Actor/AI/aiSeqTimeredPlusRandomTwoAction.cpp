// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqTimeredPlusRandomTwoAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SeqTimeredPlusRandomTwoAction::loadParams_() {
    botw::abi::call<void>(0x0289783cu, this); // uking::ai::SeqTimeredTwoAction::loadParams_
    getStaticParam(&mFirstActionRandMax_s, "FirstActionRandMax");
    getStaticParam(&mSecondActionRandMax_s, "SecondActionRandMax");
}

bool SeqTimeredPlusRandomTwoAction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02897504u, this, heap);
}

void SeqTimeredPlusRandomTwoAction::leave_() { botw::abi::call<void>(0x02897838u, this); }

bool SeqTimeredPlusRandomTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d9b8u, 0x1048d9bcu, 0x10150f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d918u, 0x1048d91cu, 0x10150f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10150f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10150f20u>>(type);
}

BOTW_EXPORT(0x02897000, &SeqTimeredPlusRandomTwoAction::loadParams_);

BOTW_EXPORT(0x02896f9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02896ff0, &SeqTimeredPlusRandomTwoAction::init_);
BOTW_EXPORT(0x02896ffc, &SeqTimeredPlusRandomTwoAction::leave_);
BOTW_EXPORT(0x028972b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0289730c, &SeqTimeredPlusRandomTwoAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
