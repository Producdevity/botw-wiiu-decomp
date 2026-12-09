// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaNoticeTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AirOctaNoticeTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872fcu, 0x10487300u, 0x10015cacu>,
        sead::RuntimeTypeInfo::TypeNode<0x104872f4u, 0x104872f8u, 0x10015c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x10015c8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015c7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015c6cu>>(type);
}

BOTW_EXPORT(0x020bbedc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230ba64u>);
BOTW_EXPORT(0x020bc024, &AirOctaNoticeTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020bbe78,
            &constructActionWithPad<AirOctaNoticeTurn, 0x10015cc4u, 0x0230b9f8u, 0x40u>);

} // namespace uking::action
