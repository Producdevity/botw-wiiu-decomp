// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildDeviceNormal.h"

#include "Game/Actor/Action/actionCommon.h"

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

void BowChildDeviceNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x84, static_cast<u32>(0u));
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x5c), detail::ptrOf(mActor));
    detail::writeField<f32>(this, 0x44, 0.0f);
    detail::writeField<f32>(this, 0x48, 0.0f);
    detail::writeField<f32>(this, 0x4c, -1.0f);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mWaitTime_s), 0x0);
    detail::writeField<u32>(this, 0x90, static_cast<u32>(1u));
    detail::writeField<f32>(this, 0x54, fval_1);
    detail::writeField<u32>(this, 0x8c, static_cast<u32>(0u));
    detail::writeField<f32>(this, 0x50, fval_1);
    detail::writeField<u8>(this, 0x88, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x58, -1.0f);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10027f8cu), 0u, 0u, 0u, -1.0f);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_2 == 0) {
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xf8);
        if (val_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x0348799cu, val_3);
        return;
    } else {
        botw::abi::call<void>(0x0348799cu, val_2);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xf8);
        if (val_4 == 0) {
            return;
        }
        botw::abi::call<void>(0x0348799cu, val_4);
        return;
    }
}

BOTW_EXPORT(0x02129564, &BowChildDeviceNormal::enter_);
BOTW_EXPORT(0x0212ba08, &BowChildDeviceNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02129508, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212955c, &BowChildDeviceNormal::init_);
BOTW_EXPORT(0x0212a5c8, &BowChildDeviceNormal::leave_);
BOTW_EXPORT(0x0212a5cc, &BowChildDeviceNormal::loadParams_);

} // namespace uking::action
