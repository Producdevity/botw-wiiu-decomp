// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWillBallFollowAttack.h"

namespace uking::ai {

void WillBallFollowAttack::loadParams_() {
    getStaticParam(&mImmidiateLightningTime_s, "ImmidiateLightningTime");
    getStaticParam(&mCycleY_s, "CycleY");
    getStaticParam(&mDelayTimer_s, "DelayTimer");
    getStaticParam(&mImmidiateLightningXZ_s, "ImmidiateLightningXZ");
    getStaticParam(&mImmidiateLightningY_s, "ImmidiateLightningY");
    getStaticParam(&mAmplitudeY_s, "AmplitudeY");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mCenterPos_d, "CenterPos");
}

bool WillBallFollowAttack::init_(sead::Heap* heap) { return true; }

void WillBallFollowAttack::leave_() {}

bool WillBallFollowAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2a8u, 0x1048e2a4u, 0x101723b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101723a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172398u>>(type);
}

BOTW_EXPORT(0x02975fdc, &WillBallFollowAttack::loadParams_);

BOTW_EXPORT(0x02975660, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029756b4, &WillBallFollowAttack::init_);
BOTW_EXPORT(0x02975fd8, &WillBallFollowAttack::leave_);
BOTW_EXPORT(0x02976864, &WillBallFollowAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
