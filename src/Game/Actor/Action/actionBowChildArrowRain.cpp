// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildArrowRain.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>
#include <cmath>

namespace uking::action {

bool BowChildArrowRain::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ab0u, 0x10487aacu, 0x10027764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100276f4u>>(type);
}

bool BowChildArrowRain::init_(sead::Heap* heap) { return true; }

void BowChildArrowRain::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mState5c = 0;
    mField60 = detail::readGlobal<f32>(0x10027774u);
    const f32 id_f = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mID_d)));
    mField64 = detail::readGlobal<f32>(0x10027778u) * id_f;

    for (s32 i = 0; i < 5; ++i) {
        mArrA4[i] = 0;
    }
    for (u32 i = 0; i < 24u; ++i) {
        mBytePairs4a8[i * 2u] = 0;
        mBytePairs4a8[i * 2u + 1u] = 0;
    }

    const f32 to_target = static_cast<f32>(*detail::ptrOf(mToTargetTime_s));
    mTimer49c = to_target;
    mFlag74 = 0;
    mTimer4a0 = to_target;
    mField4a4 = detail::readGlobal<f32>(0x10027788u);
    mFlag75 = 0;
    mFlag76 = 0;
    mId7c = static_cast<s32>(*detail::ptrOf(mID_d));

    const f32 bias = detail::readGlobal<f32>(0x100276f0u);
    const u32 r1 = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    mRand6c = std::bit_cast<f32>((r1 >> 9) | 0x3f800000u) - bias;

    const u32 r2 = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    const f32 rf2 = std::bit_cast<f32>((r2 >> 9) | 0x3f800000u) - bias;
    mRand70 =
        std::fmaf(rf2, detail::readGlobal<f32>(0x1002778cu), detail::readGlobal<f32>(0x10027790u));
}

void BowChildArrowRain::leave_() {}

void BowChildArrowRain::loadParams_() {
    getStaticParam(&mRainMax_s, "RainMax");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveHeight_s, "MoveHeight");
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mMoveCountNum_s, "MoveCountNum");
    getStaticParam(&mMoveRange_s, "MoveRange");
    getStaticParam(&mMoveOffsetBase_s, "MoveOffsetBase");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mRotateStepMax_s, "RotateStepMax");
    getStaticParam(&mAngleToTarget_s, "AngleToTarget");
    getStaticParam(&mTargetOffsetBase_s, "TargetOffsetBase");
    getStaticParam(&mRainScale_s, "RainScale");
    getStaticParam(&mToTargetTime_s, "ToTargetTime");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mIsIgnoreHightOffset_d, "IsIgnoreHightOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

bool BowChildArrowRain::isChangeable() const {
    u32 val_1 = detail::readField<u32>(this, 0x5c);
    if (static_cast<s32>(val_1) == 2) {
        return ((0u & 0xffu)) != 0;
    }
    if (static_cast<s32>(val_1) == 1) {
        return ((0u & 0xffu)) != 0;
    }
    return ((1u & 0xffu)) != 0;
}

bool BowChildArrowRain::handleMessage_(const ksys::Message* message) {
    constexpr u32 kRainMessage = 0x08000054u;
    constexpr s32 kGetData = 0x2c;
    constexpr s32 kCommand = 0x18;
    constexpr u32 kCommand_End = 1;
    constexpr u32 kPlayAS = 0x037946f0u;
    constexpr u32 kOpen = 0x100278dcu;
    if (message == nullptr || actor::hasReceiverIndex(message) ||
        actor::getMessageType(message) != kRainMessage) {
        return false;
    }
    if (detail::vcallAt<const void*>(message, 0x00, kGetData) == nullptr)
        return true;
    const auto* data = detail::vcallAt<const void*>(message, 0x00, kGetData);
    if (data == nullptr)
        return true;
    if (detail::readField<u32>(data, kCommand) == kCommand_End) {
        mFlag75 = 1;
        return true;
    }
    mOpenTimerStep = -1.0f;
    mState5c = 1;
    mOpenTimer = 45.0f;
    mOpenTime = 45.0f;
    botw::abi::call<void>(kPlayAS, this, detail::globalPtr<const char>(kOpen), 0, 0, 0, -1.0f);
    return true;
}

BOTW_EXPORT(0x02122f84, &BowChildArrowRain::isChangeable);
BOTW_EXPORT(0x02126884, &BowChildArrowRain::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02122f30, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02122fa8, &BowChildArrowRain::init_);
BOTW_EXPORT(0x02122fb0, &BowChildArrowRain::enter_);
BOTW_EXPORT(0x02125264, &BowChildArrowRain::leave_);
BOTW_EXPORT(0x02125268, &BowChildArrowRain::loadParams_);
BOTW_EXPORT(0x02125ad8, &BowChildArrowRain::handleMessage_);

} // namespace uking::action
