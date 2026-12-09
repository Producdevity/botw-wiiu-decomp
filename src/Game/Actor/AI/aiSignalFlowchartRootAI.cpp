#include "Game/Actor/AI/aiSignalFlowchartRootAI.h"

namespace uking::ai {

bool SignalFlowchartRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490244u, 0x1049295cu, 0x1029d14cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029d13cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029d12cu>>(type);
}

BOTW_EXPORT(0x03276390, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032763cc, &aiPostLeave);
BOTW_EXPORT(0x032763d8, &SignalFlowchartRootAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
