// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerClimbRest.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerClimbRest::loadParams_() { getStaticParam(&mEnergyClimb_s, "EnergyClimb"); }

bool PlayerClimbRest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe7cu, 0x10490ef0u, 0x101c9904u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c98f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c98b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c98a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9894u>>(type);
}

bool PlayerClimbRest::isChangeable() const { return false; }

bool PlayerClimbRest::handleMessage_(const ksys::Message& message) {
    u32 res_1 = detail::vcallAt<u32>(&message, 0x0, 0x24, &message);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    return (((val_2 ^ 0x7800005u) == 0 ? 1u : 0u)) != 0;
}

BOTW_EXPORT(0x02c69910, &PlayerClimbRest::handleMessage_);
BOTW_EXPORT(0x02c698d0, &PlayerClimbRest::loadParams_);

BOTW_EXPORT(0x02c69c14, &PlayerClimbRest::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c69db0, &PlayerClimbRest::isChangeable);

} // namespace uking::action
