// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseEatAction.h"

namespace uking::action {

bool HorseEatAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488110u, 0x10488114u, 0x102a7a2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a7a1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7a0cu>>(type);
}

bool HorseEatAction::init_(sead::Heap* heap) { return true; }

void HorseEatAction::leave_() {}

void HorseEatAction::loadParams_() {
    getStaticParam(&mTargetDirToStickX_s, "TargetDirToStickX");
    getStaticParam(&mTargetDistOffset_s, "TargetDistOffset");
    getStaticParam(&mTargetDistToStickY_s, "TargetDistToStickY");
    getStaticParam(&mMaxStickXForEat_s, "MaxStickXForEat");
    getStaticParam(&mMaxStickYForEat_s, "MaxStickYForEat");
    getStaticParam(&mDelayFrames_s, "DelayFrames");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x032c7fa0, &HorseEatAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c72e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032c7334, &HorseEatAction::init_);
BOTW_EXPORT(0x032c7ac4, &HorseEatAction::leave_);
BOTW_EXPORT(0x032c7ac8, &HorseEatAction::loadParams_);

} // namespace uking::action
