#include "Game/Actor/AI/aiTerminalEnduranceWarpRoot.h"

namespace uking::ai {

bool TerminalEnduranceWarpRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dfc8u, 0x1048dfccu, 0x10169d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10169cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10169ce4u>>(type);
}

BOTW_EXPORT(0x02934434, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02934470, &aiPostLeave);
BOTW_EXPORT(0x029344c0, &TerminalEnduranceWarpRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
