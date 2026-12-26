// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetExtraLifeOfPlayer.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetExtraLifeOfPlayer::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mProcessingMode_d, "ProcessingMode");
}

bool SetExtraLifeOfPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4c4u, 0x1048a4c8u, 0x1009aa90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009aa80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009aa70u>>(type);
}

bool SetExtraLifeOfPlayer::oneShot_() {
    constexpr s32 kAdd = 1;
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    if (player.hasProc()) {
        u32 life = static_cast<u32>(*mValue_d);
        if (*mProcessingMode_d == kAdd)
            life += botw::abi::call<u32>(0x02d3dd34u, player.ptr());
        botw::abi::call<void>(0x02d38d84u, player.ptr(), static_cast<f32>(static_cast<s32>(life)));
        botw::abi::call<void>(0x02d41350u, player.ptr());
        botw::abi::call<void>(0x02d41574u, player.ptr());
        botw::abi::call<void>(0x0307256cu);
    }
    return true;
}

BOTW_EXPORT(0x023a3264, &constructAction<SetExtraLifeOfPlayer, 0x1009aad4u>);
BOTW_EXPORT(0x023a32d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a33f0, &SetExtraLifeOfPlayer::loadParams_);
BOTW_EXPORT(0x023a3af4, &SetExtraLifeOfPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023a3328, &SetExtraLifeOfPlayer::oneShot_);

} // namespace uking::action
