#include "Game/Actor/AI/aiEnemyNoticeSoundWithUI.h"

namespace uking::ai {

bool EnemyNoticeSoundWithUI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bdacu, 0x1048bdb0u, 0x100eedd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bda4u, 0x1048bda8u, 0x100eedb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eeda4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eed94u>>(type);
}

BOTW_EXPORT(0x025d13f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025d1434, &aiPostLeave);
BOTW_EXPORT(0x025d14e8, &EnemyNoticeSoundWithUI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
