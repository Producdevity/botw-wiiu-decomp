#include "Game/Actor/AI/aiArrowStickAndPick.h"

namespace uking::ai {

void ArrowStickAndPick::loadParams_() {
    botw::abi::call<void>(0x0255124cu, this);
    getDynamicParam(&mStickPos_d, "StickPos");
    getDynamicParam(&mStickPosDiv_d, "StickPosDiv");
    getDynamicParam(&mStickActor_d, "StickActor");
    getDynamicParam(&mStickBodyName_d, "StickBodyName");
}

bool ArrowStickAndPick::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3c0u, 0x1048b3c4u, 0x100ccb5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3b8u, 0x1048b3bcu, 0x100ccb4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ccb3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ccb2cu>>(type);
}

BOTW_EXPORT(0x024e5b4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02550514u>);
BOTW_EXPORT(0x024e5bac, &ArrowStickAndPick::loadParams_);
BOTW_EXPORT(0x024e68a4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e68e0, &aiPostLeave);
BOTW_EXPORT(0x024e68f4, &ArrowStickAndPick::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
