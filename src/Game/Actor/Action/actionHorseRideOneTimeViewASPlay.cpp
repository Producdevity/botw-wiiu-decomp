// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideOneTimeViewASPlay.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseRideOneTimeViewASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489568u, 0x1048956cu, 0x1006eba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489560u, 0x10489564u, 0x1006eb90u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006eb80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006eb70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006eb60u>>(type);
}

BOTW_EXPORT(0x0229a56c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0229cb74u>);
BOTW_EXPORT(0x0229a6e8, &HorseRideOneTimeViewASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0229a508,
            &constructActionWithPad<HorseRideOneTimeViewASPlay, 0x1006ebb0u, 0x0229cab4u, 0x18u>);

} // namespace uking::action
