#include "Game/Actor/AI/aiForkActionAndJoin.h"

namespace uking::ai {

bool ForkActionAndJoin::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c05cu, 0x1048c060u, 0x100fa4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fa4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fa4a0u>>(type);
}

BOTW_EXPORT(0x02628568, (&constructAiZero<ForkActionAndJoin, kAiCtor, 0x100fa508u>));
BOTW_EXPORT(0x026285d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02628938, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02628974, &aiPostLeave);
BOTW_EXPORT(0x02628980, &ForkActionAndJoin::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
