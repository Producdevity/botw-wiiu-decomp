#include "Game/Actor/AI/aiOctarockOptionRoot.h"

namespace uking::ai {

bool OctarockOptionRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf30u, 0x1048cf34u, 0x10134318u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x101342f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101342e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101342c8u>>(type);
}

BOTW_EXPORT(0x027dade8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027dae24, &aiPostLeave);
BOTW_EXPORT(0x027dae34, &OctarockOptionRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
