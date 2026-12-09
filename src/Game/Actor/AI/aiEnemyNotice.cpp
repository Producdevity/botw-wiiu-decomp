#include "Game/Actor/AI/aiEnemyNotice.h"

namespace uking::ai {

bool EnemyNotice::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd74u, 0x1048bd78u, 0x100ee018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100edff8u>>(type);
}

BOTW_EXPORT(0x025cba50, (&constructAiZero<EnemyNotice, kAiCtor, 0x100ee090u>));
BOTW_EXPORT(0x025cc5a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025cc5dc, &aiPostLeave);
BOTW_EXPORT(0x025cc5e8, &EnemyNotice::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025cc6a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
