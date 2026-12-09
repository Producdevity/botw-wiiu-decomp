// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoldArrowTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HoldArrowTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893fcu, 0x104893f8u, 0x1006b364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x1006b354u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006b344u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b334u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b324u>>(type);
}

BOTW_EXPORT(0x0227cc50, &HoldArrowTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0227c7ac, &constructActionWithPad<HoldArrowTurn, 0x1006b3a4u, 0x02437f54u, 0x50u>);

} // namespace uking::action
