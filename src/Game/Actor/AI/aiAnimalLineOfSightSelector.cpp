// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalLineOfSightSelector.h"

namespace uking::ai {

bool AnimalLineOfSightSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2ccu, 0x1048b2d0u, 0x100ca1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca180u>>(type);
}

bool AnimalLineOfSightSelector::init_(sead::Heap* heap) { return true; }

void AnimalLineOfSightSelector::leave_() {}

void AnimalLineOfSightSelector::loadParams_() {
    getStaticParam(&mStartGear_s, "StartGear");
    getStaticParam(&mMinGear_s, "MinGear");
    getStaticParam(&mMaxGear_s, "MaxGear");
    getStaticParam(&mGearUpRestrictionFrames_s, "GearUpRestrictionFrames");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024d5f14, &AnimalLineOfSightSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d4dc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d4e1c, &AnimalLineOfSightSelector::init_);
BOTW_EXPORT(0x024d5790, &AnimalLineOfSightSelector::leave_);
BOTW_EXPORT(0x024d5794, &AnimalLineOfSightSelector::loadParams_);

} // namespace uking::ai
