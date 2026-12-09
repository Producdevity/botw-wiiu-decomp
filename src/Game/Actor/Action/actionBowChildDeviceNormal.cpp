// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildDeviceNormal.h"

namespace uking::action {

bool BowChildDeviceNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ad8u, 0x10487ad4u, 0x10027f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027f14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10027f04u>>(type);
}

bool BowChildDeviceNormal::init_(sead::Heap* heap) { return true; }

void BowChildDeviceNormal::leave_() {}

void BowChildDeviceNormal::loadParams_() {
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mAccelRate_s, "AccelRate");
    getStaticParam(&mBrakeStartDist_s, "BrakeStartDist");
    getStaticParam(&mVibrationSpeed_s, "VibrationSpeed");
    getStaticParam(&mStopDist_s, "StopDist");
    getStaticParam(&mVibrationLength_s, "VibrationLength");
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mIsMoveAccel_s, "IsMoveAccel");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

BOTW_EXPORT(0x0212ba08, &BowChildDeviceNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02129508, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212955c, &BowChildDeviceNormal::init_);
BOTW_EXPORT(0x0212a5c8, &BowChildDeviceNormal::leave_);
BOTW_EXPORT(0x0212a5cc, &BowChildDeviceNormal::loadParams_);

} // namespace uking::action
