// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkBombIgniteCarriedByPlayer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkBombIgniteCarriedByPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889a8u, 0x104889acu, 0x1004f644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004f634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004f624u>>(type);
}

void ForkBombIgniteCarriedByPlayer::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    if (val_1 != 0) {
        detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
        botw::abi::call<void>(0x021f763cu, this, 0u);
        botw::abi::call<void>(0x021f76fcu, this, 0u);
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    if ((val_2 & 0x20u) != 0u) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x030ea310u, this);
    if (res_3 != 0) {
        return;
    }
    botw::abi::call<void>(0x021f75c4u, this);
}

BOTW_EXPORT(0x021f7d1c, &ForkBombIgniteCarriedByPlayer::leave_);
BOTW_EXPORT(0x021f7568, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f7f3c, &ForkBombIgniteCarriedByPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
