// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseMoveToPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void HorseMoveToPlayer::loadParams_() {
    botw::abi::call<void>(0x026b40f0u, this); // uking::ai::HorseFollow::loadParams_
    getStaticParam(&mDistanceSuccessEndIfInterrupted_s, "DistanceSuccessEndIfInterrupted");
    getStaticParam(&mDistanceResetGearInput_s, "DistanceResetGearInput");
}

bool HorseMoveToPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026b37ccu, this, heap);
}

bool HorseMoveToPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5c4u, 0x1048c5c0u, 0x1010fa84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2b4u, 0x1048b2b8u, 0x1010fa74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010fa64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010fa54u>>(type);
}

BOTW_EXPORT(0x026b72f0, &HorseMoveToPlayer::loadParams_);

BOTW_EXPORT(0x026b6590, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026b3778u>);
BOTW_EXPORT(0x026b65e4, &HorseMoveToPlayer::init_);
BOTW_EXPORT(0x026b76a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026b76f8, &HorseMoveToPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
