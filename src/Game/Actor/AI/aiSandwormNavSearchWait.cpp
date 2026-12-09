#include "Game/Actor/AI/aiSandwormNavSearchWait.h"

namespace uking::ai {

bool SandwormNavSearchWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d854u, 0x1048d850u, 0x1014d2e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014d2d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014d2c4u>>(type);
}

BOTW_EXPORT(0x02883e80, (&constructAiZero<SandwormNavSearchWait, kAiCtor, 0x1014d3a0u>));
BOTW_EXPORT(0x02883eec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02884a38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02884a74, &aiPostLeave);
BOTW_EXPORT(0x02884a80, &SandwormNavSearchWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
