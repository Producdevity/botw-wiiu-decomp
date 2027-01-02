// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokGoalTimerRootAI.h"
#include "Game/Actor/AI/aiGuest.h"

#include <bit>
#include <cmath>

namespace uking::ai {

namespace {

struct KorokActorPosView {
    BOTW_PAD(0x0, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0xc);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0xc);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(KorokActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(KorokActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(KorokActorPosView, mPosZ, 0x224);

struct KorokMtxView {
    BOTW_PAD(0x0, 0xc);
    be<f32> mPosX;
    BOTW_PAD(0x10, 0xc);
    be<f32> mPosY;
    BOTW_PAD(0x20, 0xc);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(KorokMtxView, mPosX, 0xc);
BOTW_CHECK_OFFSET(KorokMtxView, mPosY, 0x1c);
BOTW_CHECK_OFFSET(KorokMtxView, mPosZ, 0x2c);

struct KorokMapObjView {
    BOTW_PAD(0x0, 0x38);
    sead::Vector3f mPos;
};
BOTW_CHECK_OFFSET(KorokMapObjView, mPos, 0x38);

struct KorokActorLink {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(KorokActorLink, 0xc);

f32 readKorokFrameScale() {
#if BOTW_GUEST_LAYOUT
    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 slot = *botw::guest_to_host<be<u32>>(0x1054aba0u + core_id * 4u);
    const u32 offset = 0xc0u + (slot < 3u ? slot * 4u : 0u);
    void* frame_ptr = rawPtr(fieldAt<gptr<void>>(world_mgr, offset));
    return static_cast<f32>(fieldAt<be<f32>>(frame_ptr, 0u));
#else
    return 0.0f;
#endif
}

f32 ppcS32ToF32(s32 value) {
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32u) | (static_cast<u32>(value) ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - 4503601774854144.0);
}

KorokGoalTimerRootAI::TimerSegment& segmentAt(KorokGoalTimerRootAI::TimerSegment* segments,
                                              s32 index) {
    return segments[static_cast<u32>(index) < 10u ? static_cast<u32>(index) : 0u];
}

void copyVec3Raw(sead::Vector3f& dst, const sead::Vector3f& src) {
    fieldAt<be<u32>>(&dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(&src, 0x0u));
    fieldAt<be<u32>>(&dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(&src, 0x4u));
    fieldAt<be<u32>>(&dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(&src, 0x8u));
}

void resetAllKorokSegmentXLinks(KorokGoalTimerRootAI::TimerSegment* segments) {
    for (s32 i = 0; i < 10; ++i)
        botw::abi::call<void>(0x0383f67cu, segmentAt(segments, i).xlink);
}

void emitKorokXLink(void* actor, const char* name, u8* handle) {
    botw::abi::call<void>(0x0383e968u, actor, name, 2u, handle);
}

} // namespace

void KorokGoalTimerRootAI::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* actor = reinterpret_cast<const KorokActorPosView*>(rawPtr(mActor));
    mActorPos.x = actor->mPosX;
    mActorPos.y = actor->mPosY;
    mActorPos.z = actor->mPosZ;

    botw::GuestLocal<KorokActorLink> link;
    link->mFlag0 = 0u;
    link->mActor = nullptr;
    link->mFlag8 = 0u;

    const char* block_name = rodataStr<0x10118480u>("FldObj_KorokStartingBlock_A_01");
    const char* empty_str = rodataStr<0x10118464u>("");
    {
        botw::GuestLocal<sead::SafeString> key(block_name);
        botw::abi::call<void>(0x0339a314u, link.ptr(), actor, key.ptr());
    }

    const KorokMapObjView* start_obj = nullptr;
    {
        botw::GuestLocal<sead::SafeString> key(block_name);
        botw::GuestLocal<sead::SafeString> sub(empty_str);
        start_obj = botw::abi::call<const KorokMapObjView*>(0x0339a630u, rawPtr(mActor), key.ptr(),
                                                            sub.ptr(), 0u);
    }

    if (rawPtr(link->mActor) != nullptr) {
        const auto* mtx = botw::abi::call<const KorokMtxView*>(0x030e3a9cu, link.ptr());
        mStartPos.x = mtx->mPosX;
        mStartPos.y = mtx->mPosY;
        mStartPos.z = mtx->mPosZ;
    } else if (start_obj != nullptr) {
        mStartPos.x = start_obj->mPos.x;
        mStartPos.y = start_obj->mPos.y;
        mStartPos.z = start_obj->mPos.z;
    }

    const auto* actor2 = reinterpret_cast<const KorokActorPosView*>(rawPtr(mActor));
    const f32 y_off = botw::global_at<be<f32>, 0x104df408u>();
    const f32 gx = actor2->mPosX;
    const f32 gy = static_cast<f32>(actor2->mPosY) + y_off;
    const f32 gz = actor2->mPosZ;

    botw::GuestLocal<sead::Vector3f> diff;
    diff->x = gx - static_cast<f32>(mStartPos.x);
    diff->y = gy - static_cast<f32>(mStartPos.y);
    diff->z = gz - static_cast<f32>(mStartPos.z);

    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
    const f32 t = std::fma(0.11013215780258179f, dist - 16.0f, 10.0f);

    mDist = dist;
    mSpeed = dist / t;
    mGoalTimer = (static_cast<f32>(*rawPtr(mGoalCountLimit_m)) - t) - 15.0f;
    mElapsed = 0.0f;
    mFlag13C = 0u;
    mFlag13D = 0u;
    mFlag13E = 0u;
    mFlag13F = 0u;
    mFlag140 = 0u;
    mFlag141 = 1u;
    mFlag142 = 0u;
    mState158 = 0u;
    mFlag188 = 0u;
    mGoalPos.x = gx;
    mGoalPos.y = gy;
    mGoalPos.z = gz;

    const KorokMapObjView* ground_obj = nullptr;
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10118468u>("Npc_HiddenKorokGround"));
        botw::GuestLocal<sead::SafeString> sub(empty_str);
        ground_obj = botw::abi::call<const KorokMapObjView*>(0x0339a630u, rawPtr(mActor), key.ptr(),
                                                             sub.ptr(), 0u);
    }

    if (ground_obj != nullptr) {
        mKorokPos.x = ground_obj->mPos.x;
        mKorokPos.y = ground_obj->mPos.y;
        mKorokPos.z = ground_obj->mPos.z;
    } else {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101184a0u>("Npc_HiddenKorokFly"));
        botw::GuestLocal<sead::SafeString> sub(empty_str);
        const auto* fly_obj = botw::abi::call<const KorokMapObjView*>(0x0339a630u, rawPtr(mActor),
                                                                      key.ptr(), sub.ptr(), 0u);
        if (fly_obj != nullptr) {
            mKorokPos.x = fly_obj->mPos.x;
            mKorokPos.y = static_cast<f32>(fly_obj->mPos.y) - 1.5f;
            mKorokPos.z = fly_obj->mPos.z;
        }
    }

    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
}

void KorokGoalTimerRootAI::calc_() {
    constexpr f32 kZero = 0.0f;
    constexpr f32 kOne = 1.0f;
    constexpr f32 kHalf = 0.5f;
    constexpr f32 kStepRate = 0.3f;
    constexpr f32 kElapsedTarget = -15.0f;
    constexpr f32 kSignDistRatio = 0.875f;
    constexpr f32 kFadeTarget = 1.5f;
    constexpr f32 kScaleSlope = 1.2f;
    constexpr f32 kNumSegmentsF = 10.0f;
    constexpr f32 kBaseAngleStep = 36.0f;
    constexpr f32 kResetMargin = 50.0f;
    constexpr f32 kDistSqScale = 10000.0f;

    void* const time_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>());
    const bool is_active_time = botw::abi::call<u32>(0x031ca674u, time_mgr) != 0u ||
                                botw::abi::call<u32>(0x031cb284u, time_mgr) != 0u;
    if (is_active_time) {
        if (mFlag141 == 0u && mFlag188 == 0u) {
            botw::abi::call<void>(0x0383f67cu, mXLink1AC);
            mFlag188 = 1u;
        }
    } else if (mFlag141 == 0u && mFlag188 != 0u) {
        if (static_cast<s32>(static_cast<u32>(mState158)) > 0)
            emitKorokXLink(rawPtr(mActor), rodataStr<0x10118510u>("Finding"), mXLink1AC);
        mFlag188 = 0u;
    }

    if (botw::abi::call<u32>(0x0339a0d0u, rawPtr(mActor)) != 0u) {
        if (static_cast<f32>(mElapsed) != static_cast<f32>(mGoalTimer) && mFlag13F == 0u &&
            mFlag13C == 0u) {
            botw::abi::call<void>(0x0339a250u, rawPtr(mActor));
            mFlag13F = 1u;
            mFlag140 = 0u;
            emitKorokXLink(rawPtr(mActor), rodataStr<0x1011852cu>("Korog_Sign_toGoal"), mXLink18C);
            copyVec3Raw(mGoalPos, mStartPos);
        }
        mFlag13C = 1u;
    } else {
        mFlag13C = 0u;
    }

    const u32 goal_signal = botw::abi::call<u32>(0x0339a268u, rawPtr(mActor));
    bool run_state_blocks = false;
    if (mFlag13D != 0u) {
        const f32 dt = readKorokFrameScale();
        botw::abi::call<void>(0x02034490u, &mElapsed, kElapsedTarget, dt);
        if (!(static_cast<f32>(mElapsed) > kZero)) {
            resetAllKorokSegmentXLinks(mSegments);
            botw::abi::call<void>(0x0383f67cu, mXLink1AC);
        }
        run_state_blocks = true;
    } else if (goal_signal != 0u) {
        mFlag13D = 1u;
        mElapsed = kZero;
        run_state_blocks = true;
    }

    if (!run_state_blocks) {
        if (static_cast<f32>(mElapsed) > kZero) {
            const auto* actor = reinterpret_cast<const KorokActorPosView*>(rawPtr(mActor));
            const f32 actor_x = actor->mPosX;
            const f32 actor_y = actor->mPosY;
            const f32 actor_z = actor->mPosZ;
            const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
            botw::GuestLocal<sead::Vector3f> diff;
            diff->x = actor_x - static_cast<f32>(player_pos->x);
            diff->y = actor_y - static_cast<f32>(player_pos->y);
            diff->z = actor_z - static_cast<f32>(player_pos->z);
            const f32 player_dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
            if (!(player_dist < static_cast<f32>(mDist) + kResetMargin)) {
                const s32 start_idx = 10 - static_cast<s32>(static_cast<u32>(mState158));
                for (s32 i = start_idx; i < 10; ++i) {
                    TimerSegment& seg = segmentAt(mSegments, i);
                    botw::abi::call<void>(0x0383f67cu, seg.xlink);
                    emitKorokXLink(rawPtr(mActor), rodataStr<0x10118540u>("Korog_GoalTaimer_off"),
                                   seg.xlink);
                    seg.scale = kOne;
                }
                mElapsed = kZero;
                mState158 = 0u;
                run_state_blocks = true;
            }
        }

        if (!run_state_blocks && mFlag13E != 0u && (mFlag13F == 0u || mFlag140 == 0u) &&
            mFlag188 == 0u) {
            const f32 dt = readKorokFrameScale();
            botw::abi::call<void>(0x02034490u, &mElapsed, kElapsedTarget, dt);
            const s32 count = static_cast<s32>(static_cast<u32>(mState158));
            const f32 elapsed = static_cast<f32>(mElapsed);
            if (count > 1) {
                const f32 slot_time = static_cast<f32>(mGoalTimer) / kNumSegmentsF;
                const f32 threshold = slot_time * (ppcS32ToF32(count) - kOne);
                const s32 idx = 10 - count;
                if (elapsed > threshold) {
                    segmentAt(mSegments, idx).scale =
                        ((elapsed - threshold) / slot_time) * kScaleSlope + kStepRate;
                } else {
                    botw::abi::call<void>(0x026eaee0u, this, segmentAt(mSegments, idx).xlink);
                    const s32 cur_idx = 10 - static_cast<s32>(static_cast<u32>(mState158));
                    segmentAt(mSegments, cur_idx).scale = kOne;
                    mState158 = static_cast<u32>(mState158) - 1u;
                }
            } else if (count == 1) {
                if (elapsed > kZero) {
                    const f32 slot_time = static_cast<f32>(mGoalTimer) / kNumSegmentsF;
                    mSegments[9].scale = std::fma(elapsed / slot_time, kScaleSlope, kStepRate);
                } else {
                    botw::abi::call<void>(0x026eaee0u, this, mSegments[9].xlink);
                    const s32 cur_idx = 10 - static_cast<s32>(static_cast<u32>(mState158));
                    segmentAt(mSegments, cur_idx).scale = kOne;
                    mState158 = static_cast<u32>(mState158) - 1u;
                }
            } else if (!(elapsed > kElapsedTarget)) {
                botw::abi::call<void>(0x0339a0c4u, rawPtr(mActor));
                botw::abi::call<void>(0x0383f67cu, mXLink1AC);
                resetAllKorokSegmentXLinks(mSegments);
                mFlag141 = 1u;
                if (mFlag13F == 0u)
                    mFlag13E = 0u;
            }
        }
    }

    if (mFlag13F != 0u && mFlag140 == 0u && mFlag188 == 0u) {
        const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        const f32 dx = static_cast<f32>(player_pos->x) - static_cast<f32>(mActorPos.x);
        const f32 dy = static_cast<f32>(player_pos->y) - static_cast<f32>(mActorPos.y);
        const f32 dz = static_cast<f32>(player_pos->z) - static_cast<f32>(mActorPos.z);
        const f32 dist_sq = std::fma(dz, dz, std::fma(dx, dx, dy * dy));

        const auto* actor = reinterpret_cast<const KorokActorPosView*>(rawPtr(mActor));
        const f32 y_off = botw::global_at<be<f32>, 0x104df408u>();
        botw::GuestLocal<sead::Vector3f> target;
        target->x = actor->mPosX;
        target->y =
            std::fma(y_off, (dist_sq / kDistSqScale) + kOne, static_cast<f32>(actor->mPosY));
        target->z = actor->mPosZ;

        const f32 speed = mSpeed;
        const f32 dt = readKorokFrameScale();
        const bool reached =
            botw::abi::call<bool>(0x020077e4u, &mGoalPos, target.ptr(), speed * dt);
        if (reached) {
            mFlag140 = 1u;
            emitKorokXLink(rawPtr(mActor), rodataStr<0x10118558u>("Korog_GoalAppear"), mXLink19C);
            if (mFlag141 != 0u) {
                mElapsed = kOne;
                botw::abi::call<void>(0x0339a080u, rawPtr(mActor));
                mState158 = 10u;
                emitKorokXLink(rawPtr(mActor), rodataStr<0x1011856cu>("AppearGoal"), mXLink19C);
                mFlag142 = 1u;
                mFlag13E = 1u;
            } else {
                mElapsed = mGoalTimer;
                if (mState158 == 0u) {
                    mState158 = 1u;
                    botw::abi::call<void>(0x0383f67cu, mSegments[9].xlink);
                    const s32 idx = 10 - static_cast<s32>(static_cast<u32>(mState158));
                    emitKorokXLink(rawPtr(mActor), rodataStr<0x10118518u>("Korog_GoalTaimer_on"),
                                   segmentAt(mSegments, idx).xlink);
                    const s32 idx2 = 10 - static_cast<s32>(static_cast<u32>(mState158));
                    segmentAt(mSegments, idx2).scale = kStepRate;
                }
            }
        }
        botw::abi::call<void>(0x0383f3d8u, mXLink18C, &mGoalPos);
        botw::GuestLocal<sead::Vector3f> diff;
        diff->x = static_cast<f32>(mGoalPos.x) - static_cast<f32>(mStartPos.x);
        diff->y = static_cast<f32>(mGoalPos.y) - static_cast<f32>(mStartPos.y);
        diff->z = static_cast<f32>(mGoalPos.z) - static_cast<f32>(mStartPos.z);
        const f32 traveled = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
        if (!(traveled < static_cast<f32>(mDist) * kSignDistRatio))
            botw::abi::call<void>(0x0383f67cu, mXLink18C);
    }

    if (mFlag13E == 0u && mFlag13D == 0u)
        return;
    if (mFlag13F == 0u || mFlag140 == 0u || mFlag188 != 0u) {
        botw::abi::call<void>(0x026eaf70u, this);
        return;
    }

    if (mFlag141 != 0u) {
        if (static_cast<f32>(mElapsed) < kZero) {
            for (s32 i = 0; i < 10; ++i) {
                TimerSegment& seg = segmentAt(mSegments, i);
                if (mFlag142 != 0u) {
                    seg.scale = kFadeTarget;
                    seg.fade = kZero;
                    seg.angle = kBaseAngleStep * ppcS32ToF32(i + 1);
                    emitKorokXLink(rawPtr(mActor), rodataStr<0x10118518u>("Korog_GoalTaimer_on"),
                                   seg.xlink);
                    if (i == 9)
                        mFlag142 = 0u;
                } else {
                    const f32 dt = readKorokFrameScale();
                    const f32 decay = botw::abi::call<f32>(0x0421067cu, kHalf, dt);
                    const f32 cur = static_cast<f32>(seg.fade);
                    seg.fade = std::fma(kFadeTarget - cur, kOne - decay, cur);
                }
                const f32 fade_limit = botw::global_at<be<f32>, 0x104df40cu>();
                if (!(static_cast<f32>(seg.fade) < fade_limit)) {
                    seg.fade = kFadeTarget;
                    botw::abi::call<void>(0x0339a25cu, rawPtr(mActor));
                    if (i == 9) {
                        mElapsed = mGoalTimer;
                        if (mFlag188 == 0u)
                            emitKorokXLink(rawPtr(mActor), rodataStr<0x10118510u>("Finding"),
                                           mXLink1AC);
                        mFlag141 = 0u;
                        mFlag13F = 0u;
                    }
                }
            }
        } else {
            const f32 dt = readKorokFrameScale();
            botw::abi::call<void>(0x02034490u, &mElapsed, kElapsedTarget, dt);
        }
        botw::abi::call<void>(0x026eaf70u, this);
        return;
    }

    const s32 idx = 10 - static_cast<s32>(static_cast<u32>(mState158));
    TimerSegment& seg = segmentAt(mSegments, idx);
    const f32 dt = readKorokFrameScale();
    const f32 decay = botw::abi::call<f32>(0x0421067cu, kHalf, dt);
    const f32 cur = static_cast<f32>(seg.scale);
    seg.scale = std::fma(kFadeTarget - cur, kOne - decay, cur);

    const f32 scale_limit = botw::global_at<be<f32>, 0x104df410u>();
    TimerSegment& current =
        segmentAt(mSegments, 10 - static_cast<s32>(static_cast<u32>(mState158)));
    if (!(static_cast<f32>(current.scale) < scale_limit)) {
        current.scale = kFadeTarget;
        if (static_cast<s32>(static_cast<u32>(mState158)) == 10) {
            botw::abi::call<void>(0x0339a25cu, rawPtr(mActor));
            mFlag13F = 0u;
        } else {
            mState158 = static_cast<u32>(mState158) + 1u;
            const s32 next_idx = 10 - static_cast<s32>(static_cast<u32>(mState158));
            botw::abi::call<void>(0x0383f67cu, segmentAt(mSegments, next_idx).xlink);
            emitKorokXLink(rawPtr(mActor), rodataStr<0x10118518u>("Korog_GoalTaimer_on"),
                           segmentAt(mSegments, next_idx).xlink);
            segmentAt(mSegments, next_idx).scale = kStepRate;
        }
    }
    botw::abi::call<void>(0x026eaf70u, this);
}

bool KorokGoalTimerRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7f8u, 0x1048c7f4u, 0x10118254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10118244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10118234u>>(type);
}

bool KorokGoalTimerRootAI::init_(sead::Heap* heap) { return true; }

void KorokGoalTimerRootAI::leave_() {}

void KorokGoalTimerRootAI::loadParams_() { getMapUnitParam(&mGoalCountLimit_m, "GoalCountLimit"); }

BOTW_EXPORT(0x026ed020, &KorokGoalTimerRootAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026eab24, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026eab78, &KorokGoalTimerRootAI::init_);
BOTW_EXPORT(0x026eab80, &KorokGoalTimerRootAI::enter_);
BOTW_EXPORT(0x026eb68c, &KorokGoalTimerRootAI::calc_);
BOTW_EXPORT(0x026ec574, &KorokGoalTimerRootAI::leave_);
BOTW_EXPORT(0x026ec578, &KorokGoalTimerRootAI::loadParams_);

} // namespace uking::ai
