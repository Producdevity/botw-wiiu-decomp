// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatWait.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SquatWaitPlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x08);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x83c - 0x398);
    be<u32> mFlags83c{};
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x854 - 0x844);
    be<u32> mFlags854{};
    BOTW_PAD(0x858, 0x8e4 - 0x858);
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x900 - 0x8e8);
    be<u8> mFlag900{};
    be<u8> mFlag901{};
    BOTW_PAD(0x902, 0x91c - 0x902);
    sead::SafeString mStr91c{};
    BOTW_PAD(0x924, 0x1298 - 0x924);
    gptr<void> mSub1298{};
    BOTW_PAD(0x129c, 0x12a8 - 0x129c);
    be<u8> mFlag12a8{};
    BOTW_PAD(0x12a9, 0x01);
    be<u8> mFlag12aa{};
    BOTW_PAD(0x12ab, 0x12fc - 0x12ab);
    be<f32> mWaitTimer{};
    BOTW_PAD(0x1300, 0x1700 - 0x1300);
    be<u32> mField1700{};
};
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mFlags854, 0x854);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mFlag900, 0x900);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mFlag901, 0x901);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mStr91c, 0x91c);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mSub1298, 0x1298);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mFlag12aa, 0x12aa);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mWaitTimer, 0x12fc);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mField1700, 0x1700);

bool isAttentionModeActive(const SquatWaitPlayerView* player) {
    if (botw::abi::call<u32>(0x02de4280u, detail::ptrOf(player->mSub1298), 0xdu) == 0u)
        return false;
    if (detail::vcallAt<u32>(player, 0xe8, 0x654) != 0u)
        return false;
    if ((static_cast<u32>(player->mFlags840) & 0x2000u) != 0u)
        return false;
    return detail::vcallAt<u32>(player, 0xe8, 0x594) == 0u;
}

bool isAltStanceActive(const SquatWaitPlayerView* player) {
    if (detail::vcallAt<u32>(player, 0xe8, 0xb3c) != 0u)
        return true;
    if (detail::vcallAt<u32>(player, 0xe8, 0x59c) == 0u)
        return true;
    return (static_cast<u32>(player->mFlags83c) & 0x40000000u) != 0u;
}

bool isSubFlag8Active(const SquatWaitPlayerView* player) {
    return (static_cast<u32>(player->mFlags840) & 0x100u) != 0u &&
           static_cast<u8>(player->mFlag901) == 0u;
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

} // namespace

void PlayerSquatWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    auto set_flag = [this](s32 offset, u32 bit) {
        void* actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, offset, detail::readField<u32>(actor, offset) | bit);
    };

    set_flag(0x8dc, 0x1u);
    set_flag(0x8dc, 0x08000000u);
    set_flag(0x8dc, 0x10000000u);
    set_flag(0x8dc, 0x4u);
    set_flag(0x8e4, 0x00040000u);
    set_flag(0x8e0, 0x4u);
    set_flag(0x8e4, 0x10u);
    set_flag(0x8e0, 0x200u);
    set_flag(0x8e4, 0x20u);
    set_flag(0x8e4, 0x40u);
    set_flag(0x8e4, 0x00400000u);
    set_flag(0x8e4, 0x4000u);

    auto matches_as = [this](u32 str_addr) {
        botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(str_addr));
        auto* actor = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        const auto* cur = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(actor->mSub394), 0u, 0u);
        return safeStringsEqual(cur, key.ptr());
    };

    const bool is_squat_as = matches_as(0x101d9044u) || matches_as(0x101d905cu) ||
                             matches_as(0x101d906cu) || matches_as(0x101d907cu);

    const u32 default_wait_bits = detail::readGlobal<u32>(0x101d903cu);
    const f32 blend_time = detail::readGlobal<f32>(0x101d9040u);
    void* player = detail::ptrOf(mActor);
    if (is_squat_as) {
        detail::writeField<u32>(player, 0x1300, default_wait_bits);
        detail::writeField<f32>(player, 0x1304, blend_time);
        detail::writeField<u32>(player, 0x12fc, default_wait_bits);
    } else {
        const u32 wait_time_bits = detail::readField<u32>(detail::ptrOf(mWaitTime_s), 0x0);
        detail::writeField<f32>(player, 0x1304, blend_time);
        detail::writeField<u32>(player, 0x12fc, wait_time_bits);
        detail::writeField<u32>(player, 0x1300, wait_time_bits);
    }

    const bool use_alt = detail::vcallAt<u32>(player, 0xe8, 0xb3c) != 0u ||
                         detail::vcallAt<u32>(player, 0xe8, 0x59c) == 0u ||
                         (detail::readField<u32>(player, 0x83c) & 0x40000000u) != 0u;

    player = detail::ptrOf(mActor);
    const char* anim_name = detail::globalPtr<const char>(0x101d905cu);
    if (use_alt && ((detail::readField<u32>(player, 0x840) & 0x100u) == 0u ||
                    detail::readField<u8>(player, 0x901) != 0u)) {
        anim_name = detail::globalPtr<const char>(0x101d9050u);
    }

    botw::abi::call<void>(0x02d4ad40u, player, anim_name, 1u, blend_time);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1ae4, default_wait_bits);
    detail::writeField<u32>(player, 0x1ae8, default_wait_bits);

    player = detail::ptrOf(mActor);
    if ((detail::readField<u32>(player, 0x840) & 0x100u) == 0u ||
        detail::readField<u8>(player, 0x901) != 0u) {
        botw::abi::call<void>(0x02da2460u, player);
    }

    player = detail::ptrOf(mActor);
    const u8 bit9 = static_cast<u8>((detail::readField<u32>(player, 0x854) >> 9) & 1u);
    detail::writeField<u8>(player, 0x12a8, bit9);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, static_cast<u8>(0u));

    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        botw::abi::call<void>(0x0344a830u, body,
                              detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
    }

    auto* player_view = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player_view->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 1u);

    botw::abi::call<void>(0x030734d8u, 0xdu);

    player = detail::ptrOf(mActor);
    if ((detail::readField<u32>(player, 0x83c) & 0x8u) != 0u) {
        const auto* rune_name = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 1u);
        const auto* selected = detail::fieldPtr<const sead::SafeString>(player, 0x91c);
        if (!safeStringsEqual(selected, rune_name)) {
            botw::abi::call<void>(0x02d98f68u, detail::ptrOf(mActor));
        }
    }
}

void PlayerSquatWait::calc_() {
    auto* player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    if (isAttentionModeActive(player)) {
        auto* p = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        p->mFlags8e4 = static_cast<u32>(p->mFlags8e4) & ~0x20u;
    } else {
        auto* p = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        p->mFlags8e4 = static_cast<u32>(p->mFlags8e4) | 0x20u;
    }

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x654) != 0u) {
        botw::GuestLocal<be<u32>> yaw_idx;
        botw::abi::call<void>(0x02e65d74u, yaw_idx.ptr());
        botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), yaw_idx.ptr());
    }

    if (static_cast<u8>(mChangeableFlag) == 0u) {
        player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        if (static_cast<u8>(player->mFlag12a8) != 0u)
            player->mFlags854 = static_cast<u32>(player->mFlags854) | 0x200u;
    }

    player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    const f32 eps = detail::readGlobal<f32>(0x101d908cu);
    if (static_cast<f32>(player->mWaitTimer) > eps) {
        botw::abi::call<void>(0x037924b4u, &player->mWaitTimer);
    } else {
        mChangeableFlag = 1u;
    }
    botw::abi::call<void>(0x02da383cu, detail::ptrOf(mActor));
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0u)
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);

    auto player_matches_as = [](const SquatWaitPlayerView* p, u32 layer, u32 str_addr) {
        botw::GuestLocal<sead::SafeString> target(detail::globalPtr<const char>(str_addr));
        const auto* cur = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(p->mSub394), layer, layer);
        return safeStringsEqual(cur, target.ptr());
    };
    auto matches_as = [this, &player_matches_as](u32 layer, u32 str_addr) {
        return player_matches_as(reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor)),
                                 layer, str_addr);
    };

    const f32 blend_time = detail::readGlobal<f32>(0x101d9040u);
    player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    bool use_normal_wait = false;
    if (isAltStanceActive(player)) {
        player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        if (!isSubFlag8Active(player)) {
            if (botw::abi::call<u32>(0x02d33b84u, player) == 0u ||
                botw::abi::call<u32>(0x02d35a20u, player) == 0u) {
                use_normal_wait = true;
            }
        }
    }

    if (use_normal_wait) {
        if (matches_as(0u, 0x101d90a0u)) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr<const char>(0x101d9094u), 1u, blend_time);
        }
        player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        if (isAttentionModeActive(player))
            botw::abi::call<void>(0x02d6add8u, detail::ptrOf(mActor));
    } else {
        if (matches_as(0u, 0x101d9094u)) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr<const char>(0x101d90a0u), 1u, blend_time);
        }
        botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
    }

    player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    bool play_upper = false;
    if (isAltStanceActive(player)) {
        player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        if (!isSubFlag8Active(player) && botw::abi::call<u32>(0x02d9f648u, player) == 0u) {
            auto* p1 = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
            const auto* rune1 = botw::abi::call<const sead::SafeString*>(0x02d331b4u, p1, 1u);
            bool matches_rune = safeStringsEqual(&p1->mStr91c, rune1);
            if (!matches_rune) {
                auto* p2 = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
                if ((static_cast<u32>(p2->mFlags83c) & 0x8u) != 0u) {
                    matches_rune = true;
                } else {
                    const auto* rune3 =
                        botw::abi::call<const sead::SafeString*>(0x02d331b4u, p2, 3u);
                    matches_rune = safeStringsEqual(&p2->mStr91c, rune3);
                }
            }
            if (matches_rune) {
                // The game keeps the same actor for all three checks.
                player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
                if (!player_matches_as(player, 1u, 0x101d9018u) &&
                    !player_matches_as(player, 1u, 0x101d9024u) &&
                    !player_matches_as(player, 1u, 0x101d9030u)) {
                    play_upper = true;
                }
            }
        }
    }

    if (play_upper) {
        if (!matches_as(1u, 0x101d90b0u)) {
            botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor),
                                  detail::globalPtr<const char>(0x101d90b0u), 0u, blend_time);
        }
        botw::abi::call<void>(0x02d4b468u, detail::ptrOf(mActor));
    } else {
        if (matches_as(1u, 0x101d90b0u))
            botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    }

    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u)
        botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));

    const u32 flag_8a680 = botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor));
    player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, flag_8a680 != 0u ? 0u : 1u);

    auto read_turn_angle = [this]() {
        botw::GuestLocal<std::array<be<u32>, 2>> key_pair;
        (*key_pair)[0] = detail::readGlobal<u32>(0x101d8fc0u);
        (*key_pair)[1] = detail::readGlobal<u32>(0x101d8fc4u);
        auto* p = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        return botw::abi::call<f32>(0x03712f44u, detail::ptrOf(p->mSub394), 0x1au, key_pair.ptr(),
                                    0u);
    };

    player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<u8>(player->mFlag12aa) != 0u) {
        const f32 turn_angle = read_turn_angle();
        if (turn_angle == detail::readGlobal<f32>(0x101d903cu)) {
            auto* p = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
            p->mFlag12aa = 0u;
            botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), blend_time);
        } else {
            botw::abi::call<void>(0x02d7edbcu, detail::ptrOf(mActor));
        }
    } else {
        f32 threshold = detail::readGlobal<f32>(0x101d9090u);
        if (isAttentionModeActive(player) && static_cast<u8>(player->mFlag900) != 0u)
            threshold = static_cast<f32>(*detail::ptrOf(mAtnTurnDiffAng_s));

        const f32 turn_angle = read_turn_angle();
        if (std::fabs(turn_angle) > threshold) {
            auto* p = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
            p->mFlag12aa = 1u;
            botw::abi::call<void>(0x02d7edbcu, detail::ptrOf(mActor));
        } else {
            botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), blend_time);
        }
    }
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerSquatWait::leave_() {
    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        auto* player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, body, static_cast<u32>(player->mField1700));
    }

    auto* player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);

    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), detail::readGlobal<f32>(0x101d9040u));

    player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d90c0u)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
}

bool PlayerSquatWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490038u, 0x104910d4u, 0x101d9008u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8fe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8fc8u>>(type);
}

void PlayerSquatWait::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mAtnTurnDiffAng_s, "AtnTurnDiffAng");
}

bool PlayerSquatWait::isChangeable() const { return static_cast<u8>(mChangeableFlag) != 0; }

BOTW_EXPORT(0x02cd9420, &PlayerSquatWait::enter_);
BOTW_EXPORT(0x02cd9a30, &PlayerSquatWait::calc_);
BOTW_EXPORT(0x02cda5f4, &PlayerSquatWait::leave_);
BOTW_EXPORT(0x02cdac34, &PlayerSquatWait::isChangeable);
BOTW_EXPORT(0x02cda768, &PlayerSquatWait::loadParams_);
BOTW_EXPORT(0x02cdaaa0, &PlayerSquatWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdabe0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd93b0, &constructAction<PlayerSquatWait, 0x101d90fcu, 0x02c6430cu, PlayerAction>);

} // namespace uking::action
