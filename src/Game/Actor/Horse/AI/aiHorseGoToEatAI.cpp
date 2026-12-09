// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/AI/aiHorseGoToEatAI.h"

namespace uking::ai {

bool HorseGoToEatAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901bcu, 0x10492d24u, 0x102a9f18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102a9f08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a9ef8u>>(type);
}

bool HorseGoToEatAI::init_(sead::Heap* heap) { return true; }

void HorseGoToEatAI::loadParams_() {
    getStaticParam(&mTimeoutFrame_s, "TimeoutFrame");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x032d7fcc, &HorseGoToEatAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d74f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032d7548, &HorseGoToEatAI::init_);
BOTW_EXPORT(0x032d7a94, &HorseGoToEatAI::loadParams_);

} // namespace uking::ai
