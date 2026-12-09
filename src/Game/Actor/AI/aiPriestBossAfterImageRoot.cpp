#include "Game/Actor/AI/aiPriestBossAfterImageRoot.h"

namespace uking::ai {

bool PriestBossAfterImageRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2b0u, 0x1048d2b4u, 0x1013b888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013b878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013b868u>>(type);
}

BOTW_EXPORT(0x0280c670, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0280c874, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280c8b0, &aiPostLeave);
BOTW_EXPORT(0x0280c8bc, &PriestBossAfterImageRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
