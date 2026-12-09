// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitForEventAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void HorseWaitForEventAction::loadParams_() {
    getDynamicParam(&mIsAngryEnable_d, "IsAngryEnable");
    getDynamicParam(&mIsEatEnable_d, "IsEatEnable");
    getDynamicParam(&mIsLoveEnable_d, "IsLoveEnable");
    getDynamicParam(&mHasToCue_d, "HasToCue");
    getDynamicParam(&mIsNoMorph_d, "IsNoMorph");
}

bool HorseWaitForEventAction::init_(sead::Heap* heap) { return true; }

void HorseWaitForEventAction::leave_() {}

bool HorseWaitForEventAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdfcu, 0x10492d10u, 0x102a97c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a97b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a97a8u>>(type);
}

BOTW_EXPORT(0x032d4dac, &HorseWaitForEventAction::loadParams_);

BOTW_EXPORT(0x032d48b0, &constructAction<HorseWaitForEventAction, 0x102a982cu>);
BOTW_EXPORT(0x032d4944, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d4998, &HorseWaitForEventAction::init_);
BOTW_EXPORT(0x032d4da8, &HorseWaitForEventAction::leave_);
BOTW_EXPORT(0x032d5600, &HorseWaitForEventAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
