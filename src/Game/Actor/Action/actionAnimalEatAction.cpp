// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalEatAction.h"

namespace uking::action {

void AnimalEatAction::loadParams_() {
    getStaticParam(&mMinFramesPlayWaitAS_s, "MinFramesPlayWaitAS");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool AnimalEatAction::init_(sead::Heap* heap) { return true; }

void AnimalEatAction::leave_() {}

bool AnimalEatAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873dcu, 0x104873e0u, 0x100171d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100171c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100171b4u>>(type);
}

BOTW_EXPORT(0x020c30d4, &AnimalEatAction::loadParams_);

BOTW_EXPORT(0x020c2b00, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020c2b54, &AnimalEatAction::init_);
BOTW_EXPORT(0x020c30d0, &AnimalEatAction::leave_);
BOTW_EXPORT(0x020c350c, &AnimalEatAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
