// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatWait.h"
#include <cmath>
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WaterFloatWait::loadParams_() {
    botw::abi::call<void>(0x0245f138u, this); // uking::action::WaterFloatImmobile::loadParams_
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsEndWhenASFinished_s, "IsEndWhenASFinished");
    getStaticParam(&mASName_s, "ASName");
}

bool WaterFloatWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af90u, 0x1048af94u, 0x100bb9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bb9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bb9b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bb9a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bb998u>>(type);
}

bool WaterFloatWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245f004u, this, heap);
}
void WaterFloatWait::leave_() { botw::abi::tail_call<void>(0x0245f134u, this); }

void WaterFloatWait::calc_() {
    botw::abi::call<void>(0x0245f00cu, this);
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsEndWhenASFinished_s), 0x0);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mTime_s), 0x0);
        if (static_cast<s32>(val_2) <= 0) {
            return;
        }
        f32 fval_3 = detail::readField<f32>(this, 0x54);
        if (fval_3 <= 1.1920929e-07f) {
            detail::setFinished(this);
            return;
        }
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x54));
        return;
    } else {
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
        u32 res_5 = botw::abi::call<u32>(0x0370e3bcu, val_4);
        if (res_5 != 0) {
            detail::setFinished(this);
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mTime_s), 0x0);
        if (static_cast<s32>(val_6) <= 0) {
            return;
        }
        f32 fval_7 = detail::readField<f32>(this, 0x54);
        if (fval_7 <= 1.1920929e-07f) {
            detail::setFinished(this);
            return;
        }
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x54));
        return;
    }
}

void WaterFloatWait::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kPlayAS = 0x037946f0u;
    botw::abi::call<void>(0x0245f008u, this, params);
    const auto time_rand = static_cast<f32>(static_cast<s32>(*mTimeRand_s));
    const f32 random = actor::globalRandom()->getF32();
    const f32 time = std::fma(random, time_rand, static_cast<f32>(static_cast<s32>(*mTime_s)));
    mWaitTime = time;
    mRemainingTime = time;
    mBlendTime = -1.0f;
    if (*mASName_s.cstr() != '\0') {
        mASName_s.callAssureTermination();
        botw::abi::call<void>(kPlayAS, this, mASName_s.cstr(),
                              detail::readField<u8>(detail::ptrOf(mIsIgnoreSameAS_s), 0), 0, 0,
                              -1.0f);
    }
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0245f720, &WaterFloatWait::calc_);
BOTW_EXPORT(0x0245f5e4, &WaterFloatWait::init_);
BOTW_EXPORT(0x0245f7c0, &WaterFloatWait::leave_);
BOTW_EXPORT(0x0245f7c4, &WaterFloatWait::loadParams_);

BOTW_EXPORT(0x0245f980, &WaterFloatWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0245f5e8, &WaterFloatWait::enter_);

} // namespace uking::action
