#include "Game/Actor/AI/aiLastBossRailWarpRoot.h"

namespace uking::ai {

bool LastBossRailWarpRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8ccu, 0x1048c8d0u, 0x1011cf9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c8c4u, 0x1048c8c8u, 0x1011cf8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011cf7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011cf6cu>>(type);
}

BOTW_EXPORT(0x0271cf20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0271b528u>);
BOTW_EXPORT(0x0271d34c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0271d388, &aiPostLeave);
BOTW_EXPORT(0x0271d39c, &LastBossRailWarpRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
