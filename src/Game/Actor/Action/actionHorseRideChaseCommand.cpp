// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideChaseCommand.h"

namespace uking::action {

void HorseRideChaseCommand::loadParams_() {
    botw::abi::call<void>(0x0229ae48u, this); // base::loadParams_
    getStaticParam(&mChaseKeepDist_s, "ChaseKeepDist");
}

bool HorseRideChaseCommand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489538u, 0x1048953cu, 0x1006df0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489528u, 0x1048952cu, 0x1006defcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006ded4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006dec4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006deb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006dea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006de94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006de84u>>(type);
}

BOTW_EXPORT(0x022977e8, &HorseRideChaseCommand::loadParams_);

BOTW_EXPORT(0x022979fc, &HorseRideChaseCommand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
