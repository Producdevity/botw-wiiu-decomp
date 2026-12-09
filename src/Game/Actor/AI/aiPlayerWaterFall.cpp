#include "Game/Actor/AI/aiPlayerWaterFall.h"

namespace uking::ai {

bool PlayerWaterFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490238u, 0x10491280u, 0x101e2440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e2430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e23b8u>>(type);
}

BOTW_EXPORT(0x02d308e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d3091c, &aiPostLeave);
BOTW_EXPORT(0x02d30928, &PlayerWaterFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d309e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
