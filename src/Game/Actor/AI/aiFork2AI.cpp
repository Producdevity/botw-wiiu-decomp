#include "Game/Actor/AI/aiFork2AI.h"

namespace uking::ai {

bool Fork2AI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1ecu, 0x1048b1f0u, 0x10287a14u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1e4u, 0x1048b1e8u, 0x10287a04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102879f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102879e4u>>(type);
}

BOTW_EXPORT(0x03159490, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0315a098u>);
BOTW_EXPORT(0x03159550, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0315958c, &aiPostLeave);
BOTW_EXPORT(0x03159598, &Fork2AI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
