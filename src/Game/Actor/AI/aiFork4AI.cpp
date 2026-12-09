#include "Game/Actor/AI/aiFork4AI.h"

namespace uking::ai {

bool Fork4AI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901acu, 0x10492674u, 0x10287cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1e4u, 0x1048b1e8u, 0x10287cb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10287ca4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10287c94u>>(type);
}

BOTW_EXPORT(0x03159960, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0315a098u>);
BOTW_EXPORT(0x03159a20, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03159a5c, &aiPostLeave);
BOTW_EXPORT(0x03159a68, &Fork4AI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
