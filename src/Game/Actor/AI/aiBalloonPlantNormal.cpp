#include "Game/Actor/AI/aiBalloonPlantNormal.h"

namespace uking::ai {

bool BalloonPlantNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b580u, 0x1048b584u, 0x100d2e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d2dc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d2db4u>>(type);
}

BOTW_EXPORT(0x0250c0ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250c128, &aiPostLeave);
BOTW_EXPORT(0x0250c134, &BalloonPlantNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
