// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFishSafeReturn.h"

namespace uking::ai {

void FishSafeReturn::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mDivePercent_s, "DivePercent");
    getStaticParam(&mAllowReturnThreatDist_s, "AllowReturnThreatDist");
    getDynamicParam(&mIsEscape_d, "IsEscape");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool FishSafeReturn::init_(sead::Heap* heap) { return true; }

void FishSafeReturn::leave_() {}

bool FishSafeReturn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf88u, 0x1048bf84u, 0x100f6d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f6d34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f6d24u>>(type);
}

BOTW_EXPORT(0x0261414c, &FishSafeReturn::loadParams_);

BOTW_EXPORT(0x0261336c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02613458, &FishSafeReturn::init_);
BOTW_EXPORT(0x02614148, &FishSafeReturn::leave_);
BOTW_EXPORT(0x02614b64, &FishSafeReturn::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
