#include "Game/Actor/AI/aiEnemyNoticeSound.h"

namespace uking::ai {

bool EnemyNoticeSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bda4u, 0x1048bda8u, 0x100ee898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ee878u>>(type);
}

BOTW_EXPORT(0x025cfd48, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025cfd84, &aiPostLeave);
BOTW_EXPORT(0x025cfd90, &EnemyNoticeSound::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025cfe4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
