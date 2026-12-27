// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildArrowRain.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include <bit>
#include <cmath>

namespace uking::action {

namespace {

struct RainMatrix33 {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(RainMatrix33, 0x24);

} // namespace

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

void BowChildArrowRain::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x80), actor);

    const f32 dx = static_cast<f32>(mTargetPos_d->x) - detail::readField<f32>(actor, 0x204);
    const f32 dy = static_cast<f32>(mTargetPos_d->y) - detail::readField<f32>(actor, 0x214);
    const f32 dz = static_cast<f32>(mTargetPos_d->z) - detail::readField<f32>(actor, 0x224);
    const f32 eps_zero = detail::readGlobal<f32>(0x10027774u);
    const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    botw::GuestLocal<sead::Vector3f> dir;
    if (sq_len > eps_zero) {
        const f32 inv_len = detail::invSqrt(sq_len);
        dir->x = dx * inv_len;
        dir->y = dy * inv_len;
        dir->z = dz * inv_len;
    } else {
        dir->x = dx;
        dir->y = dy;
        dir->z = dz;
    }

    botw::GuestLocal<sead::Vector3f> euler;
    detail::writeField<u32>(euler.ptr(), 0x00, detail::readGlobal<u32>(0x10027774u));
    detail::writeField<u32>(euler.ptr(), 0x04, detail::readGlobal<u32>(0x100277c0u));
    detail::writeField<u32>(euler.ptr(), 0x08, detail::readGlobal<u32>(0x10027774u));
    botw::GuestLocal<RainMatrix33> rot_mtx;
    botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), euler.ptr());

    const f32 vx = static_cast<f32>(dir->x);
    const f32 vy = static_cast<f32>(dir->y);
    const f32 vz = static_cast<f32>(dir->z);
    dir->x = std::fmaf(
        static_cast<f32>(rot_mtx->m[0][2]), vz,
        std::fmaf(static_cast<f32>(rot_mtx->m[0][0]), vx, static_cast<f32>(rot_mtx->m[0][1]) * vy));
    dir->y = std::fmaf(
        static_cast<f32>(rot_mtx->m[1][2]), vz,
        std::fmaf(static_cast<f32>(rot_mtx->m[1][0]), vx, static_cast<f32>(rot_mtx->m[1][1]) * vy));
    dir->z = std::fmaf(
        static_cast<f32>(rot_mtx->m[2][2]), vz,
        std::fmaf(static_cast<f32>(rot_mtx->m[2][0]), vx, static_cast<f32>(rot_mtx->m[2][1]) * vy));

    botw::abi::call<void>(0x02123178u, this);

    for (s32 i = 0; i < 5; ++i) {
        const s32 val = static_cast<s32>(mArrA4[i]);
        if (val == 0)
            continue;
        const s32 next = val - 1;
        mArrA4[i] = next;
        if (next != 0)
            continue;
        botw::GuestLocal<sead::Vector3f> pos;
        if (botw::abi::call<u32>(0x021236b4u, this, pos.ptr()) != 0u) {
            botw::abi::call<void>(0x0212391cu, this, pos.ptr(), i);
            mBytePairs4a8[i * 2 + 1] = 1;
            mBytePairs4a8[i * 2] = 0;
        } else {
            mArrA4[i] = 20;
        }
    }

    botw::abi::call<void>(
        0x02b808c8u, detail::fieldPtr(this, 0x80), dir.ptr(), detail::readGlobal<f32>(0x100277c4u),
        detail::readGlobal<f32>(0x100277c8u), detail::readGlobal<f32>(0x100277b0u));

    const u32 state = static_cast<u32>(static_cast<s32>(mState5c));
    const f32 timer_thresh = detail::readGlobal<f32>(0x100277a4u);

    if (state == 0u) {
        const f32 cur = static_cast<f32>(mField68);
        const f32 target = static_cast<f32>(*detail::ptrOf(mMoveSpeed_s));
        mField68 = std::fmaf(target - cur, detail::readGlobal<f32>(0x100277ccu), cur);
        botw::GuestLocal<sead::Vector3f> tmp_pos;
        botw::abi::call<void>(0x02123d34u, this, tmp_pos.ptr());
        botw::abi::call<void>(0x02124564u, this, tmp_pos.ptr(), 1u);
    } else if (state == 1u) {
        const f32 cur = static_cast<f32>(mField68);
        const f32 target = detail::readGlobal<f32>(0x100277d0u);
        mField68 = std::fmaf(target - cur, detail::readGlobal<f32>(0x1002779cu), cur);
        botw::GuestLocal<sead::Vector3f> tmp_pos;
        botw::abi::call<void>(0x02123d34u, this, tmp_pos.ptr());
        botw::abi::call<void>(0x02124564u, this, tmp_pos.ptr(), 1u);
        botw::abi::call<void>(0x02124950u, this);
        botw::abi::call<void>(0x037924b4u, &mOpenTimer);
        if (!(static_cast<f32>(mOpenTimer) > timer_thresh)) {
            detail::writeField<u32>(this, 0xc4, detail::readField<u32>(tmp_pos.ptr(), 0x00));
            detail::writeField<u32>(this, 0xc8, detail::readField<u32>(tmp_pos.ptr(), 0x04));
            detail::writeField<u32>(this, 0xcc, detail::readField<u32>(tmp_pos.ptr(), 0x08));
            mState5c = 2;
        }
    } else if (state == 2u) {
        botw::abi::call<void>(0x02124564u, this, detail::globalPtr(0x10549dd0u), 0u);
        botw::abi::call<void>(0x02124950u, this);
        if (static_cast<u8>(mFlag75) == 0u)
            return;
        if (static_cast<u8>(mFlag76) == 0u) {
            botw::abi::call<void>(0x037924b4u, &mTimer49c);
            if (!(static_cast<f32>(mTimer49c) > timer_thresh))
                mFlag76 = 1;
            return;
        }
        if (botw::abi::call<u32>(0x02124c7cu, this) != 0u)
            setFinished();
    }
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
BOTW_EXPORT(0x02124dd0, &BowChildArrowRain::calc_);
BOTW_EXPORT(0x02125264, &BowChildArrowRain::leave_);
BOTW_EXPORT(0x02125268, &BowChildArrowRain::loadParams_);
BOTW_EXPORT(0x02125ad8, &BowChildArrowRain::handleMessage_);

} // namespace uking::action
