// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRiddenByNPC.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void HorseRiddenByNPC::loadParams_() {
    botw::abi::call<void>(0x032c1900u, this); // uking::ai::HorseRiddenByNPCBase::loadParams_
    getStaticParam(&mNavMeshCharacterScaleAtPrecise_s, "NavMeshCharacterScaleAtPrecise");
}

bool HorseRiddenByNPC::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x032c15c0u, this, heap);
}

bool HorseRiddenByNPC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5e4u, 0x1048c5e8u, 0x101105c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c5dcu, 0x1048c5e0u, 0x101105a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10110598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10110588u>>(type);
}

BOTW_EXPORT(0x026beadc, &HorseRiddenByNPC::loadParams_);

BOTW_EXPORT(0x026bd870, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026bd8c4, &HorseRiddenByNPC::init_);
BOTW_EXPORT(0x026c08e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c0928, &HorseRiddenByNPC::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
