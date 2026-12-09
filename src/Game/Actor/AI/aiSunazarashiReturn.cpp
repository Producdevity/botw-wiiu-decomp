// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSunazarashiReturn.h"

namespace uking::ai {

bool SunazarashiReturn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd20u, 0x1048dd1cu, 0x10160e2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160e1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160e0cu>>(type);
}

bool SunazarashiReturn::init_(sead::Heap* heap) { return true; }

void SunazarashiReturn::leave_() {}

void SunazarashiReturn::loadParams_() {
    getStaticParam(&mIsForceReturnHome_s, "IsForceReturnHome");
    getAITreeVariable(&mSunazarashiReturnPos_a, "SunazarashiReturnPos");
}

BOTW_EXPORT(0x02908208, &SunazarashiReturn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02907a2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02907a80, &SunazarashiReturn::init_);
BOTW_EXPORT(0x02907fb0, &SunazarashiReturn::leave_);
BOTW_EXPORT(0x02907fb4, &SunazarashiReturn::loadParams_);

} // namespace uking::ai
