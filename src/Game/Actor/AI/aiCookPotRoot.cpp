#include "Game/Actor/AI/aiCookPotRoot.h"

namespace uking::ai {

bool CookPotRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8e4u, 0x1048b8e0u, 0x100dda9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dda24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dda14u>>(type);
}

BOTW_EXPORT(0x02557160, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255719c, &aiPostLeave);
BOTW_EXPORT(0x02557648, &CookPotRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
