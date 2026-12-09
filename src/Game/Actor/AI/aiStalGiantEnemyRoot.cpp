#include "Game/Actor/AI/aiStalGiantEnemyRoot.h"

namespace uking::ai {

bool StalGiantEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc58u, 0x1048dc5cu, 0x1015e104u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dc38u, 0x1048dc3cu, 0x1015e014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015e004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015dff4u>>(type);
}

BOTW_EXPORT(0x028f94cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f9514, &StalGiantEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
