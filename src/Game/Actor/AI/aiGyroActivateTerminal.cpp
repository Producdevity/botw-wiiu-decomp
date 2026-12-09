#include "Game/Actor/AI/aiGyroActivateTerminal.h"

namespace uking::ai {

bool GyroActivateTerminal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c544u, 0x1048c548u, 0x1010d464u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010d454u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010d444u>>(type);
}

BOTW_EXPORT(0x026a628c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a62c8, &aiPostLeave);
BOTW_EXPORT(0x026a62e4, &GyroActivateTerminal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
