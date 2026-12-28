// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SquatMovePlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x08);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x83c - 0x398);
    be<u32> mFlags83C{};
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x8dc - 0x844);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x901 - 0x8e8);
    be<u8> mFlag901{};
    BOTW_PAD(0x902, 0x90c - 0x902);
    be<u8> mByte90C{};
    BOTW_PAD(0x90d, 0x91c - 0x90d);
    sead::SafeString mStr91C{};
    BOTW_PAD(0x924, 0x1298 - 0x924);
    gptr<void> mSub1298{};
    BOTW_PAD(0x129c, 0x1694 - 0x129c);
    be<u32> mSavedAngle1694{};
    BOTW_PAD(0x1698, 0x16a0 - 0x1698);
    be<u32> mAngle16A0{};
    BOTW_PAD(0x16a4, 0x1700 - 0x16a4);
    be<u32> mField1700{};
    be<u32> mDamageParam{};
    BOTW_PAD(0x1708, 0x1ac4 - 0x1708);
    be<f32> mTimer1AC4{};
    BOTW_PAD(0x1ac8, 0x1ae4 - 0x1ac8);
    be<f32> mSpeed1AE4{};
    be<f32> mSpeed1AE8{};
};
BOTW_CHECK_OFFSET(SquatMovePlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlags83C, 0x83c);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mFlag901, 0x901);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mByte90C, 0x90c);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mStr91C, 0x91c);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mSub1298, 0x1298);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mSavedAngle1694, 0x1694);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mAngle16A0, 0x16a0);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mField1700, 0x1700);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mDamageParam, 0x1704);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mTimer1AC4, 0x1ac4);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mSpeed1AE4, 0x1ae4);
BOTW_CHECK_OFFSET(SquatMovePlayerView, mSpeed1AE8, 0x1ae8);

f32 squatMoveInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate * 0.5);
    return -std::fmaf(estimate_squared, x, -3.0f) * half_estimate;
}

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

bool checkCurAnimEqual(const SquatMovePlayerView* player, u32 layer, u32 flag, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(str_addr)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), layer, flag);
    return safeStringsEqual(cur, target.ptr());
}

bool isModeDActive(const SquatMovePlayerView* player) {
    if (botw::abi::call<u32>(0x02de4280u, detail::ptrOf(player->mSub1298), 0xd) == 0u)
        return false;
    if (detail::vcallAt<u32>(player, 0xe8, 0x654) != 0u)
        return false;
    if ((static_cast<u32>(player->mFlags840) & 0x00002000u) != 0u)
        return false;
    return detail::vcallAt<u32>(player, 0xe8, 0x594) == 0u;
}

bool isGuardModeActive(const SquatMovePlayerView* player) {
    if (detail::vcallAt<u32>(player, 0xe8, 0xb3c) != 0u)
        return false;
    if (detail::vcallAt<u32>(player, 0xe8, 0x59c) == 0u)
        return false;
    return (static_cast<u32>(player->mFlags83C) & 0x40000000u) == 0u;
}

bool isSubFlag8Active(const SquatMovePlayerView* player) {
    return (static_cast<u32>(player->mFlags840) & 0x00000100u) != 0u &&
           static_cast<u8>(player->mFlag901) == 0u;
}

bool isZoraModeActive(const SquatMovePlayerView* player) {
    return botw::abi::call<u32>(0x02d33b84u, player) != 0u &&
           botw::abi::call<u32>(0x02d35a20u, player) != 0u;
}

f32 calcAngleDelta(const SquatMovePlayerView* player) {
    botw::GuestLocal<be<u32>> base_angle;
    botw::abi::call<void>(0x02d5a5d8u, player, base_angle.ptr());
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    botw::GuestLocal<be<u32>> diff(
        (static_cast<u32>(player->mAngle16A0) - static_cast<u32>(*base_angle)) & mask);
    const u32 signed_val = botw::abi::call<u32>(0x037cd5acu, diff.ptr());
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(signed_val ^ 0x80000000u);
    const f64 bias = detail::readGlobal<f64>(0x101d8e38u);
    const f32 angle = static_cast<f32>(std::bit_cast<f64>(bits) - bias);
    return angle * detail::readGlobal<f32>(0x1058039cu);
}

} // namespace

void PlayerSquatMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x08000000u | 0x10000000u | 0x4u;
    player->mFlags8e4 =
        static_cast<u32>(player->mFlags8e4) | 0x00040000u | 0x10u | 0x00400000u | 0x4000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x4u | 0x200u;
    if (void* obj = botw::abi::call<void*>(0x037966a8u, player); obj != nullptr) {
        botw::abi::call<void>(0x0344a830u, obj, static_cast<u32>(player->mDamageParam));
    }
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 1u);
}

void PlayerSquatMove::calc_() {
    auto* player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d82368u, player);

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    void* as_ctrl = detail::ptrOf(player->mSub394);
    const f32 initial_angle = calcAngleDelta(player);
    botw::abi::call<void>(0x03713060u, as_ctrl, 9u, 0u, initial_angle);
    botw::abi::call<void>(0x02d9fab8u, detail::ptrOf(mActor));

    const f32 finish_thresh = detail::readGlobal<f32>(0x101d8e44u);
    const f32 blend = detail::readGlobal<f32>(0x101d8e48u);
    const f32 k_zero = detail::readGlobal<f32>(0x101d8e40u);

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    bool handled_primary = false;
    bool skip_to_secondary = false;
    if (static_cast<f32>(player->mTimer1AC4) > finish_thresh) {
        botw::GuestLocal<std::array<be<u32>, 2>> anim_tag;
        (*anim_tag)[0] = 0u;
        (*anim_tag)[1] = 0u;
        const f32 ratio = botw::abi::call<f32>(0x03712f44u, detail::ptrOf(player->mSub394), 0u,
                                               anim_tag.ptr(), 0u);
        if (ratio == k_zero) {
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            if (!checkCurAnimEqual(player, 0u, 0u, 0x101d8e58u)) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d8e58u), 1u, blend);
            }
            skip_to_secondary = true;
        } else {
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            if (isModeDActive(player))
                handled_primary = true;
        }
    } else {
        if (isModeDActive(player))
            handled_primary = true;
    }

    if (!skip_to_secondary) {
        if (!handled_primary) {
            if (botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) != 0u) {
                handled_primary = true;
            } else {
                player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
                if (isGuardModeActive(player) || isSubFlag8Active(player) ||
                    detail::vcallAt<u32>(player, 0xe8, 0x654) != 0u) {
                    handled_primary = true;
                } else {
                    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
                    if (isZoraModeActive(player))
                        handled_primary = true;
                }
            }
        }

        player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
        if (handled_primary) {
            botw::GuestLocal<be<u32>> base_angle;
            botw::abi::call<void>(0x02d5a5d8u, player, base_angle.ptr());
            const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
            botw::GuestLocal<be<u32>> diff(
                (static_cast<u32>(player->mAngle16A0) - static_cast<u32>(*base_angle)) & mask);
            botw::GuestLocal<be<u32>> flag(mask & 0x20000000u);
            const u8 out = botw::abi::call<u8>(0x02d69d4cu, player, diff.ptr(), flag.ptr());
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            player->mByte90C = out;
            if (!checkCurAnimEqual(player, 0u, 0u, 0x101d8e70u)) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d8e70u), 1u, blend);
            }
        } else {
            const u32 use_alt = (isGuardModeActive(player) || isSubFlag8Active(player)) ? 1u : 0u;
            const u32 anim_addr = use_alt != 0u ? 0x101d8e80u : 0x101d8e64u;
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            if (!checkCurAnimEqual(player, 0u, 0u, anim_addr)) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(anim_addr), 1u, blend);
            }
        }
    }

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    bool check_8e90_only = isGuardModeActive(player);
    bool skip_8e90 = false;
    if (!check_8e90_only) {
        player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
        if (!isSubFlag8Active(player)) {
            if (botw::abi::call<u32>(0x02d9f648u, player) != 0u) {
                check_8e90_only = true;
            } else {
                player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
                const auto* str_a =
                    botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 1u);
                bool try_layer1 = safeStringsEqual(&player->mStr91C, str_a);
                if (!try_layer1) {
                    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
                    if ((static_cast<u32>(player->mFlags83C) & 0x8u) == 0u) {
                        try_layer1 = true;
                    } else {
                        const auto* str_b =
                            botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 3u);
                        try_layer1 = safeStringsEqual(&player->mStr91C, str_b);
                    }
                }
                if (try_layer1) {
                    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
                    if (checkCurAnimEqual(player, 1u, 1u, 0x101d8e10u) ||
                        checkCurAnimEqual(player, 1u, 1u, 0x101d8e1cu) ||
                        checkCurAnimEqual(player, 1u, 1u, 0x101d8e28u)) {
                        check_8e90_only = true;
                    } else {
                        player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
                        if (!checkCurAnimEqual(player, 1u, 1u, 0x101d8e90u)) {
                            botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor),
                                                  detail::globalPtr(0x101d8e90u), 0u, blend);
                        }
                        botw::abi::call<void>(0x02d4b468u, detail::ptrOf(mActor));
                        skip_8e90 = true;
                    }
                } else {
                    check_8e90_only = true;
                }
            }
        }
    }

    if (!skip_8e90) {
        player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
        if (checkCurAnimEqual(player, 1u, 1u, 0x101d8e90u))
            botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    }

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    if (detail::vcallAt<u32>(player, 0xe8, 0x654) != 0u) {
        botw::GuestLocal<std::array<u8, 0x10>> default_str;
        botw::abi::call<void>(0x02e65d74u, default_str.ptr());
        botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), default_str.ptr());
    }
    botw::abi::call<void>(0x02da383cu, detail::ptrOf(mActor));
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0u) {
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
    }

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    bool special_mode = isGuardModeActive(player);
    if (!special_mode) {
        player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
        special_mode = isSubFlag8Active(player) || isZoraModeActive(player);
    }
    if (special_mode) {
        botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
    } else {
        player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
        if (isModeDActive(player)) {
            botw::abi::call<void>(0x02d6add8u, detail::ptrOf(mActor));
        }
    }

    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
        bool do_alt_move = isModeDActive(player);
        if (!do_alt_move) {
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            do_alt_move = isGuardModeActive(player);
        }
        if (!do_alt_move) {
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            do_alt_move =
                isSubFlag8Active(player) || detail::vcallAt<u32>(player, 0xe8, 0x654) != 0u;
        }
        if (!do_alt_move) {
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            do_alt_move = isZoraModeActive(player);
        }
        if (do_alt_move) {
            botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
        } else {
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            void* speed_info = botw::abi::call<void*>(0x0370edecu, detail::ptrOf(player->mSub394));
            botw::abi::call<void>(0x02d68564u, detail::ptrOf(mActor),
                                  detail::readField<f32>(speed_info, 0x04));
            if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x704) == 0u) {
                player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
                botw::GuestLocal<be<u32>> saved_angle;
                botw::abi::call<void>(0x02d5a5d8u, player, saved_angle.ptr());
                player->mSavedAngle1694 = static_cast<u32>(*saved_angle);
            }
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            const auto* vel = botw::abi::call<const std::array<be<f32>, 3>*>(
                0x0370eda4u, detail::ptrOf(player->mSub394));
            const f32 vx = static_cast<f32>((*vel)[0]);
            const f32 vz = static_cast<f32>((*vel)[2]);
            const f32 sq = std::fmaf(vx, vx, vz * vz);
            const f32 mag = sq > k_zero ? squatMoveInvSqrt(sq) * sq : k_zero * sq;
            player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
            player->mSpeed1AE4 = mag;
            player->mSpeed1AE8 = mag;
        }
    }

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    const f32 angle_delta = calcAngleDelta(player);
    const f32 deadzone = detail::readGlobal<f32>(0x101d8e54u);
    const f32 turn_rate = (std::fabs(angle_delta) - deadzone >= 0.0f) ? angle_delta : k_zero;
    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x03713060u, detail::ptrOf(player->mSub394), 6u, 0u, turn_rate);

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    if (!(static_cast<f32>(player->mTimer1AC4) > finish_thresh))
        detail::setFinished(this);

    const u32 move_cond = botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor));
    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, move_cond == 0u ? 1u : 0u);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerSquatMove::leave_() {
    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        auto* player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, body, static_cast<u32>(player->mField1700));
    }

    auto* player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);

    player = reinterpret_cast<SquatMovePlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d8ea0u)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
}

bool PlayerSquatMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490034u, 0x104910d0u, 0x101d8e00u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8df0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8de0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8dc0u>>(type);
}

BOTW_EXPORT(0x02cd7d08, &PlayerSquatMove::enter_);
BOTW_EXPORT(0x02cd7e10, &PlayerSquatMove::calc_);
BOTW_EXPORT(0x02cd8de8, &PlayerSquatMove::leave_);
BOTW_EXPORT(0x02cd9214, &PlayerSquatMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd9354, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd7ca4, &constructActionWithPad<PlayerSquatMove, 0x101d8eb8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
