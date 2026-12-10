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

bool AirOctaNoticeTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0230bab8u, this, heap);
}
void AirOctaNoticeTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0230babcu, this, params);
}
void AirOctaNoticeTurn::calc_() { botw::abi::tail_call<void>(0x0230bac0u, this); }
void AirOctaNoticeTurn::leave_() { botw::abi::tail_call<void>(0x0230bac4u, this); }
void AirOctaNoticeTurn::loadParams_() { botw::abi::tail_call<void>(0x0230bb84u, this); }

BOTW_EXPORT(0x020bbf30, &AirOctaNoticeTurn::init_);
BOTW_EXPORT(0x020bbf34, &AirOctaNoticeTurn::enter_);
BOTW_EXPORT(0x020bbf38, &AirOctaNoticeTurn::calc_);
BOTW_EXPORT(0x020bbf3c, &AirOctaNoticeTurn::leave_);
BOTW_EXPORT(0x020bbf40, &AirOctaNoticeTurn::loadParams_);
BOTW_EXPORT(0x020bbedc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230ba64u>);
BOTW_EXPORT(0x020bc024, &AirOctaNoticeTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020bbe78,
            &constructActionWithPad<AirOctaNoticeTurn, 0x10015cc4u, 0x0230b9f8u, 0x40u>);

} // namespace uking::action
