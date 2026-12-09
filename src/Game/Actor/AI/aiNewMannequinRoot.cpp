#include "Game/Actor/AI/aiNewMannequinRoot.h"

namespace uking::ai {

bool NewMannequinRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdc8u, 0x1048cdccu, 0x1012c5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012c5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012c5a4u>>(type);
}

BOTW_EXPORT(0x02787a40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02787a7c, &aiPostLeave);
BOTW_EXPORT(0x02787aa0, &NewMannequinRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
