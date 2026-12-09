// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLinearFlyAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LinearFlyAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048998cu, 0x10489990u, 0x10079d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489984u, 0x10489988u, 0x10079d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079d38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079d28u>>(type);
}

BOTW_EXPORT(0x022e5eb4, &LinearFlyAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022e5fb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e6184u>);

BOTW_EXPORT(0x022e5d3c, &constructActionWithPad<LinearFlyAttack, 0x10079d78u, 0x022e6004u, 0x8cu>);

} // namespace uking::action
