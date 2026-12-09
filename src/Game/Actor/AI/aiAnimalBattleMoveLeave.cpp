// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalBattleMoveLeave.h"

namespace uking::ai {

bool AnimalBattleMoveLeave::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b298u, 0x1048b294u, 0x100c98d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c98c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c98b4u>>(type);
}

bool AnimalBattleMoveLeave::init_(sead::Heap* heap) { return true; }

void AnimalBattleMoveLeave::leave_() {}

void AnimalBattleMoveLeave::loadParams_() {
    getStaticParam(&mCheckForwardDist_s, "CheckForwardDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024d1154, &AnimalBattleMoveLeave::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024cf868, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024cf8bc, &AnimalBattleMoveLeave::init_);
BOTW_EXPORT(0x024d0a50, &AnimalBattleMoveLeave::leave_);
BOTW_EXPORT(0x024d0a54, &AnimalBattleMoveLeave::loadParams_);

} // namespace uking::ai
