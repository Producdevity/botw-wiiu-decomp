#include "Game/Actor/AI/aiFork3AI.h"

namespace uking::ai {

bool Fork3AI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901a8u, 0x10492670u, 0x10287b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1e4u, 0x1048b1e8u, 0x10287b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10287b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10287b3cu>>(type);
}

BOTW_EXPORT(0x031596f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0315a098u>);
BOTW_EXPORT(0x031597b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x031597f4, &aiPostLeave);
BOTW_EXPORT(0x03159800, &Fork3AI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
