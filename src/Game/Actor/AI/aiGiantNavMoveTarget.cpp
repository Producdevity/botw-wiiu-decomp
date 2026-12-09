#include "Game/Actor/AI/aiGiantNavMoveTarget.h"

namespace uking::ai {

bool GiantNavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c204u, 0x1048c200u, 0x10100f8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10100f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10100f6cu>>(type);
}

BOTW_EXPORT(0x026546dc, (&constructAiZero<GiantNavMoveTarget, kAiCtor, 0x101010b4u>));
BOTW_EXPORT(0x026547ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0265671c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02656758, &aiPostLeave);
BOTW_EXPORT(0x02656764, &GiantNavMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
