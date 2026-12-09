#include "Game/Actor/AI/aiEnemyCalledAppear.h"

namespace uking::ai {

bool EnemyCalledAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b460u, 0x1048b464u, 0x100e879cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e878cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e877cu>>(type);
}

BOTW_EXPORT(0x025986f4, (&constructAiZero<EnemyCalledAppear, kAiCtor, 0x100e87c4u>));
BOTW_EXPORT(0x02598758, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02598a58, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02598a94, &aiPostLeave);
BOTW_EXPORT(0x02598aa0, &EnemyCalledAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
