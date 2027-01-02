// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerLadder.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPlayerTraversal.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

#include <array>
#include <bit>
#include <cmath>

namespace uking::ai {

namespace detail = uking::action::detail;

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

bool ladderIsCurrentChild(const ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

bool ladderSafeStringsEqual(const char* lhs, const char* rhs) {
    if (lhs == rhs)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (s32 rem = 0x80001; rem != 0; --rem) {
        const u8 a = static_cast<u8>(*lhs);
        const u8 b = static_cast<u8>(*rhs);
        if (a != b)
            return false;
        if (a == nul)
            return true;
        ++lhs;
        ++rhs;
    }
    return false;
}

f32 ladderInvSqrt(f32 x, f32 three, f32 half) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    return static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                      static_cast<f64>(x), -static_cast<f64>(three))) *
           (static_cast<f32>(est) * half);
}

void ladderChangeToClimbWithDir(PlayerLadder* self, u32 move_dir, bool notify_dist,
                                f32 notify_val) {
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x02d08c20u);
    pack->mCount = 0;
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101df934u));
    botw::abi::call<void>(0x030ec67cu, pack.ptr(), move_dir, key.ptr(), -1);
    if (notify_dist)
        botw::abi::call<void>(0x02d07398u, self, notify_val);
    botw::abi::call<void>(0x02d06c7cu, self, botw::global_ptr_at<u8, 0x101df990u>(), pack.ptr());
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02d08cbcu, 0u, 0u);
}

void ladderChangeChild(PlayerLadder* self, u32 str_addr) {
    botw::abi::call<void>(0x02d06c7cu, self, detail::globalPtr<u8>(str_addr), nullptr);
}

void ladderDestroyRayQuery(void* query) { botw::abi::call<void>(0x02e37ea8u, query, 2u); }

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

bool PlayerLadder::tryJump() {
    botw::GuestLocal<std::array<be<u32>, 2>> animation;
    (*animation)[0] = botw::global_at<be<u32>, 0x101df810u>();
    (*animation)[1] = botw::global_at<be<u32>, 0x101df814u>();
    if (botw::abi::call<u32>(0x0370f4fcu, rawPtr(actor::actorView(mActor)->mASList), 22u, 0u,
                             animation.ptr(), 1u) != 0u ||
        detail::vcallAt<u32>(rawPtr(mActor), 0xe8, 0x994) != 0u ||
        botw::abi::call<u32>(0x02de42bcu, traversal::input(rawPtr(mActor)), 2u) == 0u)
        return false;

    const f32 height = botw::global_at<be<f32>, 0x101e5f90u>();
    const f32 radius = botw::global_at<be<f32>, 0x101e5fa0u>();
    auto start = traversal::position(rawPtr(mActor), height);
    auto end = start;
    end.y = std::fma(radius, 3.0f, static_cast<f32>(start.y));
    traversal::Ray ray(0u);
    botw::abi::call<void>(0x02e3817cu, ray.query());
    if (ray.cast(start, end))
        return false;

    void* player = rawPtr(mActor);
    const f32 jump_height =
        std::fma(radius, static_cast<f32>(botw::global_at<be<f32>, 0x101df8dcu>()),
                 static_cast<f32>(botw::global_at<be<f32>, 0x101df8e0u>()));
    start = traversal::position(player, jump_height);
    end = traversal::offset(start, traversal::forward(player),
                            botw::global_at<be<f32>, 0x101df8e8u>());
    botw::abi::call<void>(0x034c9a48u, ray.query());
    botw::abi::call<void>(0x02e37fa4u, ray.query());
    if (ray.cast(start, end) && ray.material() != 4u)
        return false;
    ladderChangeChild(this, 0x101df8ecu);
    return true;
}

bool PlayerLadder::tryAdvance() {
    if (tryJump())
        return true;
    void* player = rawPtr(mActor);
    if (!(fieldAt<be<f32>>(player, 0x1ac4u) > botw::global_at<be<f32>, 0x101df8e0u>()) ||
        fieldAt<u8>(player, 0x90cu) > 1u)
        return false;

    f32 clearance = botw::global_at<be<f32>, 0x101df900u>();
    if (fieldAt<u8>(player, 0x90cu) == 0u) {
        const f32 height = botw::global_at<be<f32>, 0x101e5f90u>();
        const auto start = traversal::position(player, height);
        auto end = start;
        end.y += height;
        traversal::Ray overhead(0u);
        botw::abi::call<void>(0x02e3817cu, overhead.query());
        if (overhead.cast(start, end)) {
            botw::GuestLocal<sead::Vector3f> point;
            botw::abi::call<void>(0x02e382a0u, overhead.query(), point.ptr());
            clearance = point->y - fieldAt<be<f32>>(rawPtr(mActor), 0x123cu);
            if (clearance < height + 0.5f)
                return false;
        }
    }

    player = rawPtr(mActor);
    auto start = fieldAt<sead::Vector3f>(player, 0x1238u);
    const f32 radius = botw::global_at<be<f32>, 0x101e5fa0u>();
    if (fieldAt<u8>(player, 0x90cu) == 0u)
        start.y = (start.y + botw::global_at<be<f32>, 0x101e5f90u>()) + radius;
    else
        start.y = (start.y - radius) - botw::global_at<be<f32>, 0x101df904u>();

    const auto end = traversal::offset(start, traversal::forward(player),
                                       botw::global_at<be<f32>, 0x101df8e8u>());
    traversal::Ray ray(15u);
    botw::abi::call<void>(0x02e37fa4u, ray.query());
    const bool hit = ray.cast(start, end);
    if (hit && ray.material() == 4u) {
        ladderChangeChild(this, 0x101df908u);
    } else if (fieldAt<u8>(rawPtr(mActor), 0x90cu) != 0u) {
        ladderChangeChild(this, 0x101df920u);
    } else {
        const f32 height = botw::global_at<be<f32>, 0x101e5f90u>();
        if (hit || !(clearance > height + height))
            return false;
        botw::abi::call<void>(0x02d07398u, this, 0.0f);
        ladderChangeChild(this, 0x101df910u);
    }
    return true;
}

bool PlayerLadder::hasClimbableSurface() const {
    const auto direction = traversal::forward(rawPtr(mActor));
    const auto start = traversal::position(rawPtr(mActor), botw::global_at<be<f32>, 0x101df930u>());
    const f32 reach = botw::global_at<be<f32>, 0x101e5f94u>();
    const auto end = traversal::offset(start, direction, reach + reach);
    traversal::Ray ray(15u);
    botw::abi::call<void>(0x034c9a98u, ray.query());
    botw::abi::call<void>(0x02e37fa4u, ray.query());
    return ray.cast(start, end) && (ray.material() == 3u || ray.material() == 4u);
}

void PlayerLadder::calc_() {
    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;

    const f32 thresh_f8e0 = detail::readGlobal<f32>(0x101df8e0u);
    const u32 mask_c9f4 = detail::readGlobal<u32>(0x1031c9f4u);

    bool used_saved_dir = false;
    if (mFlag20 != 0u) {
        void* actor = detail::ptrOf(mActor);
        const u32 diff_masked =
            (static_cast<u32>(mVal24) - detail::readField<u32>(actor, 0x169c)) & mask_c9f4;
        const s64 abs_diff =
            botw::abi::call<s64>(0x037cd5bcu, static_cast<s64>(static_cast<u64>(diff_masked)));
        if ((abs_diff > 0x20000000ll) ||
            !(detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) > thresh_f8e0)) {
            mFlag20 = 0u;
        }
        if (mFlag20 != 0u) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, mFlag21);
            used_saved_dir = true;
        }
    }

    if (!used_saved_dir) {
        void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<be<u32>> cur_val(detail::readField<u32>(actor, 0x169c));
        botw::GuestLocal<be<u32>> flag_bit(mask_c9f4 & 0x20000000u);
        const u8 dir = botw::abi::call<u8>(0x02d69d4cu, actor, cur_val.ptr(), flag_bit.ptr());
        detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, dir);
    }

    void* active_child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
    if (detail::vcallAt<u32>(active_child, 0x0c, 0x34) != 0u) {
        if (ladderIsCurrentChild(this, 0x101df93cu) || ladderIsCurrentChild(this, 0x101df990u)) {
            if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(detail::ptrOf(mActor), 0x1298),
                                     14u) != 0u) {
                ladderChangeChild(this, 0x101df94cu);
                return;
            }
            bool check_stop = false;
            if (ladderIsCurrentChild(this, 0x101df93cu) &&
                detail::readField<u8>(detail::ptrOf(mActor), 0x90c) == 0u) {
                auto* cur_as = botw::abi::call<sead::SafeString*>(
                    0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
                detail::vcallAt<void>(cur_as, 0x04, 0x1c);
                detail::vcallAt<void>(cur_as, 0x04, 0x1c);
                botw::GuestLocal<sead::SafeString> target_as(
                    sead::SafeString::fromGuestAddr(0x101df9a4u));
                const char* lhs = detail::readPtr<const char>(cur_as, 0x0);
                target_as->callAssureTermination();
                const char* rhs = detail::readPtr<const char>(target_as.ptr(), 0x0);
                if (!ladderSafeStringsEqual(lhs, rhs))
                    check_stop = true;
            }
            if (check_stop && tryJump())
                return;
            if (detail::readField<u8>(detail::ptrOf(mActor), 0x90c) == 1u &&
                botw::abi::call<u32>(0x02d8951cu, detail::ptrOf(mActor)) != 0u) {
                ladderChangeChild(this, 0x101df94cu);
                return;
            }
        } else if (ladderIsCurrentChild(this, 0x101df94cu)) {
            if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) != 0u) {
                ladderChangeChild(this, 0x101df944u);
                return;
            }
        } else if (ladderIsCurrentChild(this, 0x101df9b0u)) {
            void* actor = detail::ptrOf(mActor);
            const f32 c_5fa0 = detail::readGlobal<f32>(0x101e5fa0u);
            const f32 c_f8dc = detail::readGlobal<f32>(0x101df8dcu);
            const f32 y_off = static_cast<f32>(std::fma(
                static_cast<f64>(c_5fa0), static_cast<f64>(c_f8dc), static_cast<f64>(thresh_f8e0)));
            const u32 px_bits = detail::readField<u32>(actor, 0x1238);
            const f32 py = detail::readField<f32>(actor, 0x123c) + y_off;
            const u32 pz_bits = detail::readField<u32>(actor, 0x1240);

            botw::GuestLocal<sead::Vector3f> ray_start;
            detail::writeField<u32>(ray_start.ptr(), 0x0, px_bits);
            detail::writeField<f32>(ray_start.ptr(), 0x4, py);
            detail::writeField<u32>(ray_start.ptr(), 0x8, pz_bits);

            botw::GuestLocal<sead::Vector3f> ray_end;
            detail::writeField<u32>(ray_end.ptr(), 0x0, px_bits);
            detail::writeField<u32>(ray_end.ptr(), 0x4,
                                    detail::readField<u32>(ray_start.ptr(), 0x4));
            detail::writeField<u32>(ray_end.ptr(), 0x8, pz_bits);

            const f32 dx = detail::readField<f32>(actor, 0x1570);
            const f32 dy = detail::readField<f32>(actor, 0x1580);
            const f32 dz = detail::readField<f32>(actor, 0x1590);
            f32 dir_x = dx;
            f32 dir_y = dy;
            f32 dir_z = dz;
            const f32 dxy2 = static_cast<f32>(
                std::fma(static_cast<f64>(dx), static_cast<f64>(dx), static_cast<f64>(dy * dy)));
            const f32 dsq = static_cast<f32>(
                std::fma(static_cast<f64>(dz), static_cast<f64>(dz), static_cast<f64>(dxy2)));
            const f32 eps_f848 = detail::readGlobal<f32>(0x101df848u);
            if (dsq > eps_f848) {
                const f32 three = detail::readGlobal<f32>(0x101df8d8u);
                const f32 half = detail::readGlobal<f32>(0x101df8e4u);
                const f32 inv_len = ladderInvSqrt(dsq, three, half);
                dir_x = dir_x * inv_len;
                dir_y = dir_y * inv_len;
                dir_z = dir_z * inv_len;
            }
            const f32 ray_scale = detail::readGlobal<f32>(0x101df8e8u);
            ray_end->x = static_cast<f32>(ray_end->x) + dir_x * ray_scale;
            ray_end->y = static_cast<f32>(ray_end->y) + dir_y * ray_scale;
            ray_end->z = static_cast<f32>(ray_end->z) + dir_z * ray_scale;

            botw::GuestLocal<be<u32>> hit_mask(15u);
            botw::GuestLocal<detail::LocalStorage<0xb4u>> ray_query;
            botw::abi::call<void>(0x02e37e1cu, ray_query.ptr(), hit_mask.ptr());
            botw::abi::call<void>(0x02e37fa4u, ray_query.ptr());
            botw::abi::call<void>(0x02e37f04u, ray_query.ptr(), ray_start.ptr());
            botw::abi::call<void>(0x02e37f54u, ray_query.ptr(), ray_end.ptr());
            botw::abi::call<void>(0x02e37efcu, ray_query.ptr());

            bool force_climb = false;
            if (detail::readField<u8>(ray_query.ptr(), 0x20) != 0u) {
                const u32 hit_flags = detail::readField<u32>(ray_query.ptr(), 0x58);
                force_climb = (((hit_flags >> 15) & 0x1fu) != 4u);
            } else {
                void* cur_actor = detail::ptrOf(mActor);
                const f32 c_5f90 = detail::readGlobal<f32>(0x101e5f90u);
                const u32 cur_px = detail::readField<u32>(cur_actor, 0x1238);
                const f32 cur_py = detail::readField<f32>(cur_actor, 0x123c) + c_5f90;
                const u32 cur_pz = detail::readField<u32>(cur_actor, 0x1240);

                detail::writeField<u32>(ray_start.ptr(), 0x0, cur_px);
                detail::writeField<f32>(ray_start.ptr(), 0x4, cur_py);
                detail::writeField<u32>(ray_start.ptr(), 0x8, cur_pz);
                detail::writeField<u32>(ray_end.ptr(), 0x0, cur_px);
                detail::writeField<f32>(ray_end.ptr(), 0x4, cur_py + c_5f90);
                detail::writeField<u32>(ray_end.ptr(), 0x8, cur_pz);

                botw::abi::call<void>(0x02e37f04u, ray_query.ptr(), ray_start.ptr());
                botw::abi::call<void>(0x02e37f54u, ray_query.ptr(), ray_end.ptr());
                botw::abi::call<void>(0x02e37efcu, ray_query.ptr());
                if (detail::readField<u8>(ray_query.ptr(), 0x20) == 0u) {
                    botw::abi::call<void>(0x02d07398u, this, eps_f848);
                    ladderChangeChild(this, 0x101df95cu);
                    ladderDestroyRayQuery(ray_query.ptr());
                    return;
                }
                force_climb = true;
            }

            if (force_climb) {
                const u32 move_dir = detail::readField<u8>(detail::ptrOf(mActor), 0x90c);
                ladderChangeToClimbWithDir(this, move_dir, false, 0.0f);
                ladderDestroyRayQuery(ray_query.ptr());
                return;
            }

            botw::GuestLocal<detail::LocalStorage<0x8u>> param_a;
            detail::writeField<u32>(param_a.ptr(), 0x0, detail::readGlobal<u32>(0x101df808u));
            detail::writeField<u32>(param_a.ptr(), 0x4, detail::readGlobal<u32>(0x101df80cu));
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                     45u, 0u, 0u, 0u, param_a.ptr(), 1u) != 0u &&
                tryJump()) {
                ladderDestroyRayQuery(ray_query.ptr());
                return;
            }

            botw::GuestLocal<detail::LocalStorage<0x8u>> param_b;
            detail::writeField<u32>(param_b.ptr(), 0x0, detail::readGlobal<u32>(0x101df808u));
            detail::writeField<u32>(param_b.ptr(), 0x4, detail::readGlobal<u32>(0x101df80cu));
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 2u,
                                     0u, 0u, 0u, param_b.ptr(), 1u) != 0u &&
                tryAdvance()) {
                ladderDestroyRayQuery(ray_query.ptr());
                return;
            }
            ladderDestroyRayQuery(ray_query.ptr());
        } else if (ladderIsCurrentChild(this, 0x101df9c0u)) {
            if (tryAdvance())
                return;
            if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(detail::ptrOf(mActor), 0x1298),
                                     14u) != 0u) {
                ladderChangeChild(this, 0x101df94cu);
                return;
            }
        }
    }

    void* cur_child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
    if (detail::vcallAt<u32>(cur_child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(cur_child, 0x0c, 0x24) != 0u) {
        if (ladderIsCurrentChild(this, 0x101df9d0u)) {
            detail::writeField<u32>(detail::ptrOf(mActor), 0x169c, 0u);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, 0u);
            ladderChangeToClimbWithDir(this, 0u, false, 0.0f);
            return;
        }
        if (ladderIsCurrentChild(this, 0x101df9c0u)) {
            ladderChangeToClimbWithDir(this, 1u, false, 0.0f);
            return;
        }
        if (ladderIsCurrentChild(this, 0x101df9b0u)) {
            const u32 move_dir = detail::readField<u8>(detail::ptrOf(mActor), 0x90c);
            ladderChangeToClimbWithDir(this, move_dir, true, detail::readGlobal<f32>(0x101e5f90u));
            return;
        }
        if (ladderIsCurrentChild(this, 0x101df93cu) || ladderIsCurrentChild(this, 0x101df990u)) {
            if (tryAdvance())
                return;
        } else if (ladderIsCurrentChild(this, 0x101df96cu)) {
            ladderChangeChild(this, 0x101df984u);
            return;
        }
    }

    const bool should_check_finish =
        !ladderIsCurrentChild(this, 0x101df95cu) && !ladderIsCurrentChild(this, 0x101df94cu) &&
        !ladderIsCurrentChild(this, 0x101df9d0u) && !ladderIsCurrentChild(this, 0x101df9c0u) &&
        !ladderIsCurrentChild(this, 0x101df990u);
    if (should_check_finish && !hasClimbableSurface())
        ladderChangeChild(this, 0x101df944u);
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
BOTW_EXPORT(0x02d06fd4, &PlayerLadder::tryJump);
BOTW_EXPORT(0x02d07588, &PlayerLadder::tryAdvance);
BOTW_EXPORT(0x02d07ae8, &PlayerLadder::hasClimbableSurface);
BOTW_EXPORT(0x02d07ce8, &PlayerLadder::calc_);
BOTW_EXPORT(0x02d08db4, &PlayerLadder::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d08e70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d08ec4, &PlayerLadder::init_);
BOTW_EXPORT(0x02d089b8, &PlayerLadder::loadParams_);

} // namespace uking::ai
