#include "Game/Actor/AI/aiRemainsWindBatteryRoot.h"

namespace uking::ai {

bool RemainsWindBatteryRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7a4u, 0x1048d7a0u, 0x1014a198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014a188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014a178u>>(type);
}

BOTW_EXPORT(0x02870774, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028707b0, &aiPostLeave);
BOTW_EXPORT(0x02870834, &RemainsWindBatteryRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
