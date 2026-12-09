// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHorseGetOffInDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerHorseGetOffInDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff54u, 0x10490ff4u, 0x101d116cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d115cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d114cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d113cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d112cu>>(type);
}

BOTW_EXPORT(0x02c9cd58, &PlayerHorseGetOffInDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9ce98, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c9c980,
            &constructActionWithPad<PlayerHorseGetOffInDemo, 0x101d1190u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
