#include "Game/Actor/AI/aiForestGiantRoot.h"

namespace uking::ai {

bool ForestGiantRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c048u, 0x1048c044u, 0x100f9e68u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100f9e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f9e38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f9d58u>>(type);
}

BOTW_EXPORT(0x0262766c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0262781c, &ForestGiantRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
