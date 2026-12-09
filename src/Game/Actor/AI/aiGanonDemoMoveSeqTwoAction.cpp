#include "Game/Actor/AI/aiGanonDemoMoveSeqTwoAction.h"

namespace uking::ai {

bool GanonDemoMoveSeqTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c134u, 0x1048c138u, 0x100fd570u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fd560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fd550u>>(type);
}

BOTW_EXPORT(0x0263b908, (&constructAiZero<GanonDemoMoveSeqTwoAction, kAiCtor, 0x100fd5c4u>));
BOTW_EXPORT(0x0263b96c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0263be70, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0263beac, &aiPostLeave);
BOTW_EXPORT(0x0263beb8, &GanonDemoMoveSeqTwoAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
