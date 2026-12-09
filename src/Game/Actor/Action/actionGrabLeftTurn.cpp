// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabLeftTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GrabLeftTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489218u, 0x10489214u, 0x10066c8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x10066c7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10066c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066c4cu>>(type);
}

BOTW_EXPORT(0x02269744, &GrabLeftTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0226957c, &constructActionWithPad<GrabLeftTurn, 0x10066cbcu, 0x02437f54u, 0x50u>);

} // namespace uking::action
