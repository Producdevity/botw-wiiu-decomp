// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionApplyHorizontalImpulse.h"

namespace uking::action {

void ApplyHorizontalImpulse::loadParams_() {
    getDynamicParam(&mDynVel_d, "DynVel");
    getDynamicParam(&mDynAngVel_d, "DynAngVel");
    getMapUnitParam(&mIsBreakable_m, "IsBreakable");
    getMapUnitParam(&mEnableToEmitSpEffect_m, "EnableToEmitSpEffect");
}

bool ApplyHorizontalImpulse::init_(sead::Heap* heap) { return true; }

void ApplyHorizontalImpulse::leave_() {}

bool ApplyHorizontalImpulse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875fcu, 0x10487600u, 0x1001b1f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b1e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b1d4u>>(type);
}

BOTW_EXPORT(0x020dade8, &ApplyHorizontalImpulse::loadParams_);

BOTW_EXPORT(0x020dabb4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020dac08, &ApplyHorizontalImpulse::init_);
BOTW_EXPORT(0x020dade4, &ApplyHorizontalImpulse::leave_);
BOTW_EXPORT(0x020db340, &ApplyHorizontalImpulse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
