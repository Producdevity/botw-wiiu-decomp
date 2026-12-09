// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideTurn.h"

namespace uking::ai {

bool HorseRideTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c670u, 0x1048c66cu, 0x10112460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10112450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10112440u>>(type);
}

bool HorseRideTurn::init_(sead::Heap* heap) { return true; }

void HorseRideTurn::leave_() {}

void HorseRideTurn::loadParams_() {
    getStaticParam(&mFinAngle_s, "FinAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x026c9cb4, &HorseRideTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026c8efc, &HorseRideTurn::init_);
BOTW_EXPORT(0x026c9480, &HorseRideTurn::leave_);
BOTW_EXPORT(0x026c9484, &HorseRideTurn::loadParams_);

} // namespace uking::ai
