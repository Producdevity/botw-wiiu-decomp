// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGearStop.h"

namespace uking::action {

bool GearStop::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ff0u, 0x10488fecu, 0x10061498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061488u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061478u>>(type);
}

bool GearStop::init_(sead::Heap* heap) { return true; }

void GearStop::leave_() {}

void GearStop::loadParams_() {
    getMapUnitParam(&mDgnRotDir_m, "DgnRotDir");
    getMapUnitParam(&mRotateDamp_m, "RotateDamp");
}

BOTW_EXPORT(0x0224ebc4, &GearStop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0224e864, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0224e8b8, &GearStop::init_);
BOTW_EXPORT(0x0224ea6c, &GearStop::leave_);
BOTW_EXPORT(0x0224ea70, &GearStop::loadParams_);

} // namespace uking::action
