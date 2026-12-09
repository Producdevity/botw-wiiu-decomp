#include "Game/Actor/AI/aiFork6AI.h"

namespace uking::ai {

bool Fork6AI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901b4u, 0x1049267cu, 0x10287f74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1e4u, 0x1048b1e8u, 0x10287f64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10287f54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10287f44u>>(type);
}

BOTW_EXPORT(0x03159e30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0315a098u>);
BOTW_EXPORT(0x03159ef0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03159f2c, &aiPostLeave);
BOTW_EXPORT(0x03159f38, &Fork6AI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
