// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitAction.h"

namespace uking::action {

bool HorseWaitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x102a95f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a95e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a95d8u>>(type);
}

bool HorseWaitAction::init_(sead::Heap* heap) { return true; }

void HorseWaitAction::loadParams_() {
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mSmoothStopFrames_s, "SmoothStopFrames");
    getStaticParam(&mSmoothStopFramesGear3_s, "SmoothStopFramesGear3");
    getStaticParam(&mMinFramesGear1_s, "MinFramesGear1");
    getStaticParam(&mIsCourbetteEnabled_s, "IsCourbetteEnabled");
    getStaticParam(&mIsLight_s, "IsLight");
}

BOTW_EXPORT(0x032d47f4, &HorseWaitAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d3604, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d3658, &HorseWaitAction::init_);
BOTW_EXPORT(0x032d44e0, &HorseWaitAction::loadParams_);

} // namespace uking::action
