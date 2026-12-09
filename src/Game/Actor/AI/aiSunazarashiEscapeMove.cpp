#include "Game/Actor/AI/aiSunazarashiEscapeMove.h"

namespace uking::ai {

bool SunazarashiEscapeMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd10u, 0x1048dd0cu, 0x10160ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160ac0u>>(type);
}

BOTW_EXPORT(0x02906a50, (&constructAiZero<SunazarashiEscapeMove, kAiCtor, 0x10160b54u>));
BOTW_EXPORT(0x02906abc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02907614, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02907650, &aiPostLeave);
BOTW_EXPORT(0x0290765c, &SunazarashiEscapeMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
