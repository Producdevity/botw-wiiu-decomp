// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetExtraEnergyOfPlayer.h"

#include <cmath>

#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetExtraEnergyOfPlayer::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mProcessingMode_d, "ProcessingMode");
}

bool SetExtraEnergyOfPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4bcu, 0x1048a4c0u, 0x1009a928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a908u>>(type);
}

bool SetExtraEnergyOfPlayer::oneShot_() {
    constexpr s32 kAdd = 1;
    constexpr u32 kGetExtraEnergy = 0x02d3dc30u;
    constexpr f32 kEnergyPerUnit = 200.0f;
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    if (player.hasProc()) {
        const s32 old_energy = botw::abi::call<s32>(kGetExtraEnergy, player.ptr());
        botw::abi::call<void>(0x02e857f4u, static_cast<f32>(old_energy));
        const s32 base =
            *mProcessingMode_d == kAdd ? botw::abi::call<s32>(kGetExtraEnergy, player.ptr()) : 0;
        const f32 energy = std::fma(static_cast<f32>(static_cast<s32>(*mValue_d)), kEnergyPerUnit,
                                    static_cast<f32>(base));
        botw::abi::call<void>(0x02d38c7cu, player.ptr(), energy);
        botw::abi::call<void>(0x02d41350u, player.ptr());
        botw::abi::call<void>(0x02d41460u, player.ptr());
    }
    return true;
}

BOTW_EXPORT(0x023a28cc, &constructAction<SetExtraEnergyOfPlayer, 0x1009a970u>);
BOTW_EXPORT(0x023a293c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a2aa4, &SetExtraEnergyOfPlayer::loadParams_);
BOTW_EXPORT(0x023a31a8, &SetExtraEnergyOfPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023a2990, &SetExtraEnergyOfPlayer::oneShot_);

} // namespace uking::action
