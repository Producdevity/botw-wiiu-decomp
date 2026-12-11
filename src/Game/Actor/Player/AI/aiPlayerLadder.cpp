// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerLadder.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cmath>

namespace uking::ai {

namespace {

struct PlayerLadderActorView {
    BOTW_PAD(0x0, 0x260);
    be<f32> mVelY260;
    BOTW_PAD(0x264, 0x678);
    be<u32> mFlags8DC;
    BOTW_PAD(0x8e0, 0x12c);
    be<f32> mAngleA0C;
    BOTW_PAD(0xa10, 0xc8c);
    be<u32> mVal169C;
    BOTW_PAD(0x16a0, 0x10);
    u8 mSub16B0[0x38];
    u8 mState16E8;
};
BOTW_CHECK_OFFSET(PlayerLadderActorView, mVelY260, 0x260);
BOTW_CHECK_OFFSET(PlayerLadderActorView, mFlags8DC, 0x8dc);
BOTW_CHECK_OFFSET(PlayerLadderActorView, mAngleA0C, 0xa0c);
BOTW_CHECK_OFFSET(PlayerLadderActorView, mVal169C, 0x169c);
BOTW_CHECK_OFFSET(PlayerLadderActorView, mSub16B0, 0x16b0);
BOTW_CHECK_OFFSET(PlayerLadderActorView, mState16E8, 0x16e8);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void PlayerLadder::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* comp = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)); comp != nullptr) {
        botw::GuestLocal<be<u32>> mode(3u);
        botw::abi::call<void>(0x0344a898u, comp, mode.ptr());
    }

    if (botw::abi::call<u32>(0x037b7cacu, this) != 0u) {
        aiChangeChildIdx(this, static_cast<u16>(mPendingChildIdx));
    } else {
        auto* p = reinterpret_cast<PlayerLadderActorView*>(rawPtr(mActor));
        const bool is_jump = ((static_cast<u32>(p->mFlags8DC) & 2u) != 0u) ||
                             (virtualCall<u32>(p, 0xe8u, 187u) != 0u) ||
                             (virtualCall<u32>(rawPtr(mActor), 0xe8u, 185u) != 0u);
        if (is_jump) {
            const f32 vy = reinterpret_cast<const PlayerLadderActorView*>(rawPtr(mActor))->mVelY260;
            const u32 move_dir = (vy > 0.0f) ? 0u : 1u;

            botw::GuestLocal<InlineParamPackStorage> pack;
            botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x02d08c20u);
            pack->mCount = 0;

            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101df894u>("MoveDir"));
            botw::abi::call<void>(0x030ec67cu, pack.ptr(), move_dir, key.ptr(), -1);
            botw::abi::call<void>(0x02d06c7cu, this, rodataStr<0x101df8a4u>("ジャンプ着地"),
                                  pack.ptr());
            mFlag20 = 0u;
            botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02d08cbcu, 0u, 0u);
        } else {
            const u8 state =
                reinterpret_cast<const PlayerLadderActorView*>(rawPtr(mActor))->mState16E8;
            if (state == 4u) {
                botw::abi::call<void>(0x02d06c7cu, this, rodataStr<0x101df8b8u>("登り始め"),
                                      nullptr);
                mFlag21 = 0u;
                mFlag20 = 1u;
            } else if (state == 6u || state == 5u) {
                botw::abi::call<void>(0x02d06c7cu, this, rodataStr<0x101df8c8u>("下り始め"),
                                      nullptr);
                mFlag21 = 1u;
                mFlag20 = 1u;
            } else {
                botw::abi::call<void>(0x02d06c7cu, this, rodataStr<0x101df89cu>("移動"), nullptr);
            }
        }
    }

    auto* p2 = reinterpret_cast<PlayerLadderActorView*>(rawPtr(mActor));
    const f32 deg_scale = botw::global_at<be<f32>, 0x1058039cu>();
    const s32 ang_i = botw::abi::call<s32>(0x037cd5acu, p2->mSub16B0);
    if (p2->mState16E8 == 4u) {
        reinterpret_cast<PlayerLadderActorView*>(rawPtr(mActor))->mAngleA0C =
            static_cast<f32>(ang_i) * deg_scale;
    } else {
        const f32 deg = std::fma(static_cast<f32>(ang_i), deg_scale, -180.0f);
        auto* p3 = reinterpret_cast<PlayerLadderActorView*>(rawPtr(mActor));
        p3->mAngleA0C = deg;
        auto* p4 = reinterpret_cast<PlayerLadderActorView*>(rawPtr(mActor));
        if (static_cast<f32>(p4->mAngleA0C) < -180.0f)
            p4->mAngleA0C = static_cast<f32>(p4->mAngleA0C) + 360.0f;
    }

    botw::abi::call<void>(0x02d97c40u, rawPtr(mActor), 0u, 0u);
    auto* p5 = reinterpret_cast<PlayerLadderActorView*>(rawPtr(mActor));
    mVal24 = p5->mVal169C;
    const f32 t = *rawPtr(mLadderToClimbTime_s);
    mClimbTimer = t;
    mClimbTimerMax = t;
    mVal30 = -1.0f;
    botw::abi::call<void>(0x02d85874u, p5);
}

bool PlayerLadder::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049020cu, 0x104911b4u, 0x101df838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101df828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101df818u>>(type);
}

bool PlayerLadder::init_(sead::Heap* heap) { return true; }

void PlayerLadder::loadParams_() { getStaticParam(&mLadderToClimbTime_s, "LadderToClimbTime"); }

BOTW_EXPORT(0x02d06c80, &PlayerLadder::enter_);
BOTW_EXPORT(0x02d08db4, &PlayerLadder::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d08e70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d08ec4, &PlayerLadder::init_);
BOTW_EXPORT(0x02d089b8, &PlayerLadder::loadParams_);

} // namespace uking::ai
