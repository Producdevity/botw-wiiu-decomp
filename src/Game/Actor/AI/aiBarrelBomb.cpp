#include "Game/Actor/AI/aiBarrelBomb.h"

namespace uking::ai {

bool BarrelBomb::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b588u, 0x1048b58cu, 0x100d3078u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x100d3068u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d3058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d3048u>>(type);
}

BOTW_EXPORT(0x0250c504, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250c540, &aiPostLeave);
BOTW_EXPORT(0x0250c550, &BarrelBomb::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
