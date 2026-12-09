// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GuardTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489388u, 0x10489384u, 0x1006a508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x1006a4f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006a4e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006a4d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006a4c8u>>(type);
}

BOTW_EXPORT(0x022799b0, &GuardTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022797e8, &constructActionWithPad<GuardTurn, 0x1006a534u, 0x02437f54u, 0x50u>);

} // namespace uking::action
