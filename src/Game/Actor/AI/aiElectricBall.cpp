#include "Game/Actor/AI/aiElectricBall.h"

namespace uking::ai {

bool ElectricBall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bbf8u, 0x1048bbfcu, 0x100e73b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x100e73a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e7390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e7380u>>(type);
}

BOTW_EXPORT(0x0258d984, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258d9c0, &aiPostLeave);
BOTW_EXPORT(0x0258d9d0, &ElectricBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
