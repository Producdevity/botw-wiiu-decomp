#include "Game/Actor/AI/aiGetItemNormal.h"

namespace uking::ai {

bool GetItemNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1ccu, 0x1048c1d0u, 0x10100490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10100480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10100470u>>(type);
}

BOTW_EXPORT(0x02651630, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0265166c, &aiPostLeave);
BOTW_EXPORT(0x02651678, &GetItemNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0265173c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
