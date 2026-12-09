// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTowingPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TowingPlayer::loadParams_() {
    botw::abi::call<void>(0x0293a11cu, this); // uking::ai::Towing::loadParams_
    getStaticParam(&mInterruptDef_s, "InterruptDef");
    getStaticParam(&mCheckPlayerStateDef_s, "CheckPlayerStateDef");
}

bool TowingPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02938264u, this, heap);
}

bool TowingPlayer::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0a0u, 0x1048e0a4u, 0x1016b35cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048e09cu, 0x1048e098u, 0x1016b324u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016b314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016b304u>>(type);
}

BOTW_EXPORT(0x0293b8a0, &TowingPlayer::loadParams_);

BOTW_EXPORT(0x0293ad6c, &TowingPlayer::init_);
BOTW_EXPORT(0x0293bbc4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0293bc0c, &TowingPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
