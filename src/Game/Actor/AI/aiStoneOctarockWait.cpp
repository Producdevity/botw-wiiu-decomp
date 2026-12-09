#include "Game/Actor/AI/aiStoneOctarockWait.h"

namespace uking::ai {

bool StoneOctarockWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcc4u, 0x1048dcc8u, 0x1015fa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015fa00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015f9f0u>>(type);
}

BOTW_EXPORT(0x0290210c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02902148, &aiPostLeave);
BOTW_EXPORT(0x02902154, &StoneOctarockWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
