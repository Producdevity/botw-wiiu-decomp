// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseSwimToTargetActor.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseSwimToTargetActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895a8u, 0x104895acu, 0x1006fa64u>,
        sead::RuntimeTypeInfo::TypeNode<0x104895a0u, 0x104895a4u, 0x1006fa54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fa44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fa34u>>(type);
}

BOTW_EXPORT(0x0229deb4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d17a0u>);
BOTW_EXPORT(0x0229e504, &HorseSwimToTargetActor::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0229de48,
            &constructActionWithPad<HorseSwimToTargetActor, 0x1006fa98u, 0x032d173cu, 0x0u>);

} // namespace uking::action
