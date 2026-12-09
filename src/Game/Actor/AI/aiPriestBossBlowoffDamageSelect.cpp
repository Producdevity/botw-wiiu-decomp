#include "Game/Actor/AI/aiPriestBossBlowoffDamageSelect.h"

namespace uking::ai {

bool PriestBossBlowoffDamageSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2e0u, 0x1048d2e4u, 0x1013c0acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013c09cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013c08cu>>(type);
}

BOTW_EXPORT(0x0280eee8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0280f458, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280f494, &aiPostLeave);
BOTW_EXPORT(0x0280f4a0, &PriestBossBlowoffDamageSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
