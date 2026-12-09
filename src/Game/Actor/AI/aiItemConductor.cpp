#include "Game/Actor/AI/aiItemConductor.h"

namespace uking::ai {

bool ItemConductor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c740u, 0x1048c744u, 0x1011519cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011518cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011517cu>>(type);
}

BOTW_EXPORT(0x026db9a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026db9dc, &aiPostLeave);
BOTW_EXPORT(0x026db9e8, &ItemConductor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
