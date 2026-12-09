#include "Game/Actor/AI/aiMetalObjectFixed.h"

namespace uking::ai {

bool MetalObjectFixed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc50u, 0x1048cc54u, 0x101278f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101278e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101278d4u>>(type);
}

BOTW_EXPORT(0x02763b2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02763ebc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02763ef8, &aiPostLeave);
BOTW_EXPORT(0x02763f04, &MetalObjectFixed::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
