#include "Game/Actor/AI/aiGanonBeastWait.h"

namespace uking::ai {

bool GanonBeastWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0e4u, 0x1048c0e8u, 0x100fd340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fd330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fd320u>>(type);
}

BOTW_EXPORT(0x0263af4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0263b7f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0263b834, &aiPostLeave);
BOTW_EXPORT(0x0263b840, &GanonBeastWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
