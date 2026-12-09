// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseLoopTarget.h"

namespace uking::ai {

void HorseLoopTarget::loadParams_() {
    getStaticParam(&mTargetName_s, "TargetName");
    getStaticParam(&mIsFlip_s, "IsFlip");
}

bool HorseLoopTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901c0u, 0x10492d28u, 0x1032e134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1032e124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1032e114u>>(type);
}

BOTW_EXPORT(0x03894df4, &HorseLoopTarget::loadParams_);

BOTW_EXPORT(0x038950d0, &HorseLoopTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0389518c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
