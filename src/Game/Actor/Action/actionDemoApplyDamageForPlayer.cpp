// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoApplyDamageForPlayer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoApplyDamageForPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487df0u, 0x10487df4u, 0x1002f6fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487de8u, 0x10487decu, 0x1002f6ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f6ccu>>(type);
}

BOTW_EXPORT(0x02153788, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215314cu>);
BOTW_EXPORT(0x02153bac, &DemoApplyDamageForPlayer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02153724,
            &constructActionWithPad<DemoApplyDamageForPlayer, 0x1002f720u, 0x021530e0u, 0x4u>);

} // namespace uking::action
