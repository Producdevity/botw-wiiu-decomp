#include "Game/Actor/AI/aiEnemyLifted.h"

namespace uking::ai {

bool EnemyLifted::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd38u, 0x1048bd34u, 0x100ec4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec48cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec47cu>>(type);
}

BOTW_EXPORT(0x025b895c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b8998, &aiPostLeave);
BOTW_EXPORT(0x025b89a4, &EnemyLifted::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
