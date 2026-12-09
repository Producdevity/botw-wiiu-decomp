// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonRotateTagWaterChemical.h"

namespace uking::ai {

bool DungeonRotateTagWaterChemical::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bbc4u, 0x1048bbc0u, 0x100e6aacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e6a9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e6a8cu>>(type);
}

bool DungeonRotateTagWaterChemical::init_(sead::Heap* heap) { return true; }

void DungeonRotateTagWaterChemical::leave_() {}

void DungeonRotateTagWaterChemical::loadParams_() {
    getStaticParam(&mSlowDownRotRadAccel_s, "SlowDownRotRadAccel");
    getStaticParam(&mSlowDownTimer_s, "SlowDownTimer");
    getStaticParam(&mRotRadAccel_s, "RotRadAccel");
    getStaticParam(&mReverseDotTh_s, "ReverseDotTh");
}

BOTW_EXPORT(0x0258bb90, &DungeonRotateTagWaterChemical::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0258af50, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0258afa4, &DungeonRotateTagWaterChemical::init_);
BOTW_EXPORT(0x0258b8f8, &DungeonRotateTagWaterChemical::leave_);
BOTW_EXPORT(0x0258b8fc, &DungeonRotateTagWaterChemical::loadParams_);

} // namespace uking::ai
