#include "Game/Actor/AI/aiSimpleLiftable.h"

namespace uking::ai {

bool SimpleLiftable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x10153b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10153b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153b3cu>>(type);
}

BOTW_EXPORT(0x028a5354, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a5390, &aiPostLeave);
BOTW_EXPORT(0x028a53a0, &SimpleLiftable::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
