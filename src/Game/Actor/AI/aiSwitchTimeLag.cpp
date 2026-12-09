#include "Game/Actor/AI/aiSwitchTimeLag.h"

namespace uking::ai {

bool SwitchTimeLag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddb4u, 0x1048ddb8u, 0x101638e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101638d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101638c0u>>(type);
}

BOTW_EXPORT(0x02915598, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02915874, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029158b0, &aiPostLeave);
BOTW_EXPORT(0x029158bc, &SwitchTimeLag::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
