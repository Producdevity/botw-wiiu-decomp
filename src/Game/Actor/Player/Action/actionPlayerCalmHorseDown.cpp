// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCalmHorseDown.h"

namespace uking::action {

bool PlayerCalmHorseDown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe70u, 0x10490ee4u, 0x101c9398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9378u>>(type);
}

bool PlayerCalmHorseDown::init_(sead::Heap* heap) { return true; }

void PlayerCalmHorseDown::loadParams_() {
    getStaticParam(&mPlayCalmDownAnimFrames_s, "PlayCalmDownAnimFrames");
    getStaticParam(&mEnergyDecreasePerSec_s, "EnergyDecreasePerSec");
    getDynamicParam(&mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS");
}

BOTW_EXPORT(0x02c67718, &PlayerCalmHorseDown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6681c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c66870, &PlayerCalmHorseDown::init_);
BOTW_EXPORT(0x02c67270, &PlayerCalmHorseDown::loadParams_);

} // namespace uking::action
