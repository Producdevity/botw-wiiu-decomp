// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqTimeredTwoAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SeqTimeredTwoAction::loadParams_() {
    getStaticParam(&mFirstActionTime_s, "FirstActionTime");
    getStaticParam(&mSecondActionTime_s, "SecondActionTime");
    getStaticParam(&mAllActionTime_s, "AllActionTime");
}

bool SeqTimeredTwoAction::init_(sead::Heap* heap) { return true; }

void SeqTimeredTwoAction::leave_() {}

bool SeqTimeredTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d918u, 0x1048d91cu, 0x101510e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101510d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101510c8u>>(type);
}

BOTW_EXPORT(0x0289783c, &SeqTimeredTwoAction::loadParams_);

BOTW_EXPORT(0x02897504, &SeqTimeredTwoAction::init_);
BOTW_EXPORT(0x02897838, &SeqTimeredTwoAction::leave_);
BOTW_EXPORT(0x0289791c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02897964, &SeqTimeredTwoAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02897a44, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
