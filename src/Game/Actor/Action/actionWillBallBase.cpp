// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallBase.h"

#include "Game/Actor/Action/actionCommon.h"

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

void WillBallBase::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(this, 0x50);
    botw::abi::tail_call<void>(0x0348cfa4u, val_1, fval_2);
}

BOTW_EXPORT(0x02466d4c, &WillBallBase::leave_);
BOTW_EXPORT(0x02466d68, &WillBallBase::loadParams_);

BOTW_EXPORT(0x02466430, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02466484, &WillBallBase::init_);
BOTW_EXPORT(0x02467530, &WillBallBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
