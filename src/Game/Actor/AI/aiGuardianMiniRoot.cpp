// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniRoot.h"

#include <cmath>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

s32 ppcFctiwz(f32 v) {
    if (std::isnan(v) || v <= -2147483648.0f)
        return std::numeric_limits<s32>::min();
    if (v >= 2147483648.0f)
        return std::numeric_limits<s32>::max();
    return static_cast<s32>(v);
}

} // namespace

void GuardianMiniRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0269a5f8u, this);
    botw::abi::call<void>(0x025e754cu, this, params);

    const u8 flag = botw::abi::call<u8>(0x0269a910u, this);
    fieldAt<u8>(this, 0x148u) = flag;
    fieldAt<be<u32>>(this, 0x160u) = 0u;
    fieldAt<be<f32>>(this, 0x150u) = 0.0f;
    fieldAt<u8>(this, 0x149u) = 0;
    fieldAt<be<f32>>(this, 0x154u) = 0.0f;
    fieldAt<u8>(this, 0x14Au) = 0;
    fieldAt<be<f32>>(this, 0x14Cu) = 0.0f;
    fieldAt<u8>(this, 0x264u) = 0;

    if (flag != 0) {
        botw::abi::call<void>(0x0269aaacu, this);
        botw::abi::call<void>(0x0269b148u, this);
    } else {
        botw::abi::call<void>(0x0269aaacu, this);
        botw::abi::call<void>(0x0269b020u, this, 1u);
        botw::abi::call<void>(0x0269b148u, this);
    }

    botw::GuestCString neck_cs("Neck");
    botw::GuestLocal<sead::SafeString> neck_ss(neck_cs.cstr());
    botw::abi::call<void>(0x03124a4cu, reinterpret_cast<u8*>(this) + 0x1A8u, neck_ss.ptr());
    botw::abi::call<void>(0x0379888cu, static_cast<ksys::act::Actor*>(mActor),
                          reinterpret_cast<u8*>(this) + 0x1A8u, 0u);
    fieldAt<u8>(this, 0x15Cu) = 1;
    botw::abi::call<void>(0x0269b150u, this, 0.0f);
    botw::abi::call<void>(0x0269b1a0u, this);
}

void GuardianMiniRoot::leave_() {
    botw::abi::call<void>(0x025e83d8u, this);
    botw::abi::call<void>(0x037988acu, static_cast<ksys::act::Actor*>(mActor),
                          reinterpret_cast<u8*>(this) + 0x1A8u);
    botw::abi::call<void>(0x0269a000u, this);
    botw::abi::call<void>(0x0269b150u, this, 1.0f);
}

void GuardianMiniRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mNeckRotRatio_s, "NeckRotRatio");
    getStaticParam(&mJustGuardNumForBreak_s, "JustGuardNumForBreak");
    getStaticParam(&mRotStopSpeed_s, "RotStopSpeed");
    getAITreeVariable(&mDamagedCount_a, "DamagedCount");
    getAITreeVariable(&mIsTransformedGuardianMini_a, "IsTransformedGuardianMini");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

bool GuardianMiniRoot::handleMessage_(const ksys::Message& message) {
    if (!botw::abi::call<bool>(0x02b333e8u, reinterpret_cast<u8*>(this) + 0x164u, &message))
        return botw::abi::call<bool>(0x025e85f0u, this, &message);

    if (fieldAt<u8>(this, 0x198u) != 0)
        return false;

    constexpr f32 kTwoPi = 6.2831854820251465f;
    constexpr f32 kRadToDeg = 57.2957763671875f;
    constexpr f32 kDegToRad = 0.01745329238474369f;
    constexpr f32 kTwoPiThirds = 2.094395160675049f;

    f32 cur_angle = fieldAt<be<f32>>(this, 0x150u);
    if (!(cur_angle < kTwoPi)) {
        cur_angle -= kTwoPi;
        fieldAt<be<f32>>(this, 0x150u) = cur_angle;
    } else if (!(cur_angle > -kTwoPi)) {
        cur_angle += kTwoPi;
        fieldAt<be<f32>>(this, 0x150u) = cur_angle;
    }

    const f32 speed = fieldAt<be<f32>>(this, 0x194u);
    fieldAt<be<f32>>(this, 0x14Cu) = speed;

    s32 deg = ppcFctiwz(cur_angle * kRadToDeg);
    if (deg <= 0)
        deg += 360;
    else if (deg >= 360)
        deg -= 360;

    const s32 rem = deg % 120;
    f32 snap_offset = 0.0f;
    if (rem != 0) {
        snap_offset = static_cast<f32>(120 - rem) * kDegToRad;
        if (speed < 0.0f)
            snap_offset -= kTwoPiThirds;
    }

    f32 delta_angle = fieldAt<be<f32>>(this, 0x18Cu);
    if (speed < 0.0f)
        delta_angle = -delta_angle;

    const f32 target_angle = (cur_angle + delta_angle) + snap_offset;
    fieldAt<be<f32>>(this, 0x154u) = target_angle;

    s32 target_deg = ppcFctiwz(target_angle * kRadToDeg);
    const s32 target_rem = target_deg % 120;
    if (target_rem != 0) {
        const s32 quot = target_deg / 120;
        const bool is_neg = target_deg < 0;
        s32 snapped = ppcFctiwz(std::fabs(static_cast<f32>(quot))) * 120;
        if (std::fabs(static_cast<f32>(target_rem)) > 60.0f)
            snapped += 120;
        if (is_neg)
            snapped = -snapped;
        target_deg = snapped;
    }

    if (target_deg >= 360)
        target_deg -= 360;
    else if (target_deg <= -360)
        target_deg += 360;

    fieldAt<u8>(this, 0x15Cu) = 0;
    fieldAt<be<s32>>(this, 0x158u) = target_deg;
    fieldAt<be<f32>>(this, 0x14Cu) = std::fabs(static_cast<f32>(fieldAt<be<f32>>(this, 0x14Cu)));
    return true;
}

bool GuardianMiniRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892ccu, 0x1048c4e8u, 0x1010bce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1010bc30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010bc20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010bba8u>>(type);
}

bool GuardianMiniRoot::init_(sead::Heap* heap) {
    using MiniEnemyTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1010bd20u>;

    struct MiniEnemyView {
        BOTW_PAD(0x0, 0xc00);
        u8 mSubC00[0x4]{};
    };
    BOTW_CHECK_OFFSET(MiniEnemyView, mSubC00, 0xc00);

    struct MiniMsgObj1 {
        gptr<void> mActorSub{};
        be<u32> mMsgId{};
        u8 mFlag8{};
        u8 mPad9[3]{};
        be<u32> mVtable{};
        be<u32> mVec[3]{};
        be<f32> mFloat1C{};
        u8 mFlag20{};
        u8 mPad21[3]{};
        be<u32> mVal24{};
    };
    BOTW_CHECK_SIZE(MiniMsgObj1, 0x28);

    struct MiniMsgObj2 {
        gptr<void> mActorSub{};
        be<u32> mMsgId{};
        u8 mFlag8{};
        u8 mPad9[3]{};
        be<u32> mVtable{};
        be<u32> mVal10{};
        be<u32> mVal14{};
    };
    BOTW_CHECK_SIZE(MiniMsgObj2, 0x18);

    if (!botw::abi::call<bool>(0x025e7548u, this, heap))
        return false;

    auto* obj1 = botw::abi::call<MiniMsgObj1*>(0x0308e5a0u, 40u, heap, 4u);
    if (obj1 == nullptr) {
        mObj1A0 = nullptr;
        return false;
    }
    obj1->mActorSub = reinterpret_cast<u8*>(rawPtr(mActor)) + 0x3d4u;
    obj1->mMsgId = 0x08000021u;
    obj1->mFlag8 = 0u;
    obj1->mVtable = 0x1010bc88u;
    const auto* zero = &botw::global_at<be<u32>, 0x10549dd0u>();
    obj1->mVec[0] = zero[0];
    obj1->mVec[1] = zero[1];
    obj1->mVec[2] = zero[2];
    obj1->mFloat1C = botw::global_at<be<f32>, 0x1010bd74u>();
    obj1->mFlag20 = 0u;
    obj1->mVal24 = 0u;
    mObj1A0 = obj1;

    auto* obj2 = botw::abi::call<MiniMsgObj2*>(0x0308e5a0u, 24u, heap, 4u);
    if (obj2 == nullptr) {
        mObj1A4 = nullptr;
        return false;
    }
    obj2->mActorSub = reinterpret_cast<u8*>(rawPtr(mActor)) + 0x3d4u;
    obj2->mMsgId = 0x08000047u;
    obj2->mFlag8 = 0u;
    obj2->mVtable = 0x1010bca0u;
    obj2->mVal10 = 0u;
    obj2->mVal14 = 0u;
    mObj1A4 = obj2;

    for (u32 i = 0; i < 3u; ++i) {
        mFlags24C[i] = 0u;
        mFlags24F[i] = 0u;
    }

    if (auto* enemy = reinterpret_cast<MiniEnemyView*>(
            dynamicCast<MiniEnemyTypeNode>(rawPtr(mActor), 0xe8u))) {
        botw::abi::call<void>(0x02ae05e4u, enemy->mSubC00, mSub254);
    }
    return true;
}

BOTW_EXPORT(0x0269a320, &GuardianMiniRoot::init_);
BOTW_EXPORT(0x0269b234, &GuardianMiniRoot::enter_);
BOTW_EXPORT(0x0269d854, &GuardianMiniRoot::leave_);
BOTW_EXPORT(0x0269d8a4, &GuardianMiniRoot::loadParams_);
BOTW_EXPORT(0x0269db0c, &GuardianMiniRoot::handleMessage_);

BOTW_EXPORT(0x0269e5d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0269e80c, &GuardianMiniRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
