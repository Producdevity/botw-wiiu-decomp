#include "Game/Actor/AI/aiSeqDynamicTimeredTwoAction.h"

namespace uking::ai {

bool SeqDynamicTimeredTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d920u, 0x1048d924u, 0x1014f3f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d918u, 0x1048d91cu, 0x1014f3e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014f3d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014f3c4u>>(type);
}

void SeqDynamicTimeredTwoAction::loadParams_() {
    botw::abi::call<void>(0x289783cu, this);
    getDynamicParam(&mDynFirstActionTime_d, "DynFirstActionTime");
    getDynamicParam(&mDynSecondActionTime_d, "DynSecondActionTime");
    getDynamicParam(&mDynAllActionTime_d, "DynAllActionTime");
}

BOTW_EXPORT(0x0288fadc, &SeqDynamicTimeredTwoAction::loadParams_);
BOTW_EXPORT(0x0288fa88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028900b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028900f4, &aiPostLeave);
BOTW_EXPORT(0x02890100, &SeqDynamicTimeredTwoAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
