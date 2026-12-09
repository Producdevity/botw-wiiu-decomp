#include "Game/Actor/AI/aiFork5AI.h"

namespace uking::ai {

bool Fork5AI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901b0u, 0x10492678u, 0x10287e1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1e4u, 0x1048b1e8u, 0x10287e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10287dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10287decu>>(type);
}

BOTW_EXPORT(0x03159bc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0315a098u>);
BOTW_EXPORT(0x03159c88, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03159cc4, &aiPostLeave);
BOTW_EXPORT(0x03159cd0, &Fork5AI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
