// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmArmorBindAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnmArmorBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc4u, 0x104928fcu, 0x1029952cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc0u, 0x104928f8u, 0x1029951cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029950cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102994fcu>>(type);
}

BOTW_EXPORT(0x0325f014, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0325f420u>);
BOTW_EXPORT(0x0325f21c, &AnmArmorBindAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0325efb0,
            &constructActionWithPad<AnmArmorBindAction, 0x10299560u, 0x0325f3b0u, 0x8u>);

} // namespace uking::action
