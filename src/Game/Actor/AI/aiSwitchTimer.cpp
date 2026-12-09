#include "Game/Actor/AI/aiSwitchTimer.h"

namespace uking::ai {

bool SwitchTimer::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddc4u, 0x1048ddc8u, 0x10163bd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163bb0u>>(type);
}

BOTW_EXPORT(0x02915e4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02916258, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02916294, &aiPostLeave);
BOTW_EXPORT(0x029162a0, &SwitchTimer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
