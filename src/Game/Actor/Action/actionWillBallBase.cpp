// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallBase.h"

namespace uking::action {

void WillBallBase::loadParams_() {
    getStaticParam(&mRotBaseRatio_s, "RotBaseRatio");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mReachRange_s, "ReachRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
    getStaticParam(&mIsIgnoreLastSpRot_s, "IsIgnoreLastSpRot");
    getStaticParam(&mIsAddAABBHeight_s, "IsAddAABBHeight");
    getStaticParam(&mIsGround_s, "IsGround");
    getStaticParam(&mAccel_s, "Accel");
}

bool WillBallBase::init_(sead::Heap* heap) { return true; }

bool WillBallBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b000u, 0x1048b004u, 0x100bcea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bce98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bce88u>>(type);
}

BOTW_EXPORT(0x02466d68, &WillBallBase::loadParams_);

BOTW_EXPORT(0x02466430, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02466484, &WillBallBase::init_);
BOTW_EXPORT(0x02467530, &WillBallBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
