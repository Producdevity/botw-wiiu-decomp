// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSpAttack.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Player/playerHelpers.h"

namespace uking::action {

namespace {

struct SpAttackPair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(SpAttackPair, 0x08);

struct SpAttackLinkStorage {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mPtr4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(SpAttackLinkStorage, 0x0c);

struct SpAttackElemView {
    BOTW_PAD(0x00, 0x61c);
    be<f32> mVal61c{};
    BOTW_PAD(0x620, 0x64c - 0x620);
    be<f32> mVal64c{};
};
BOTW_CHECK_OFFSET(SpAttackElemView, mVal61c, 0x61c);
BOTW_CHECK_OFFSET(SpAttackElemView, mVal64c, 0x64c);

struct SpAttackHolderView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount240{};
    gptr<gptr<SpAttackElemView>> mEntries244{};
};
BOTW_CHECK_OFFSET(SpAttackHolderView, mCount240, 0x240);
BOTW_CHECK_OFFSET(SpAttackHolderView, mEntries244, 0x244);

struct SpAttackSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<SpAttackHolderView> mSub78{};
};
BOTW_CHECK_OFFSET(SpAttackSub39cView, mSub78, 0x78);

struct SpAttackPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x4);
    gptr<SpAttackSub39cView> mSub39c{};
    BOTW_PAD(0x3a0, 0x83c - 0x3a0);
    be<u32> mFlags83c{};
    BOTW_PAD(0x840, 0x8dc - 0x840);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    be<u32> mFlags8e8{};
    BOTW_PAD(0x8ec, 0x900 - 0x8ec);
    u8 mFlag900{};
    BOTW_PAD(0x901, 0x914 - 0x901);
    be<u32> mField914{};
    BOTW_PAD(0x918, 0x1238 - 0x918);
    sead::Vector3f mPos1238{};
    BOTW_PAD(0x1244, 0x12c8 - 0x1244);
    sead::Vector3f mTargetPos12c8{};
    BOTW_PAD(0x12d4, 0x12ec - 0x12d4);
    be<u32> mField12ec{};
    BOTW_PAD(0x12f0, 0x12fc - 0x12f0);
    be<f32> mField12fc{};
    be<f32> mField1300{};
    be<u32> mField1304{};
    BOTW_PAD(0x1308, 0x16dc - 0x1308);
    gptr<void> mSub16dc{};
    BOTW_PAD(0x16e0, 0x17e4 - 0x16e0);
    be<f32> mField17e4{};
    be<f32> mField17e8{};
    be<u32> mField17ec{};
    BOTW_PAD(0x17f0, 0x19b0 - 0x17f0);
    be<s32> mField19b0{};
    BOTW_PAD(0x19b4, 0x1ae4 - 0x19b4);
    be<u32> mField1ae4{};
    be<u32> mField1ae8{};
};
BOTW_CHECK_OFFSET(SpAttackPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mFlags8e8, 0x8e8);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mFlag900, 0x900);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mField914, 0x914);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mPos1238, 0x1238);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mTargetPos12c8, 0x12c8);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mField12ec, 0x12ec);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mField12fc, 0x12fc);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mField1304, 0x1304);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mSub16dc, 0x16dc);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mField17e4, 0x17e4);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mField17ec, 0x17ec);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mField19b0, 0x19b0);
BOTW_CHECK_OFFSET(SpAttackPlayerView, mField1ae4, 0x1ae4);

f32 invSqrtSp(f32 x, f32 half, f32 three) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return -std::fmaf(est * est, x, -three) * (est * half);
}

u32 lookupAtanIdx(f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); }

u32 calcAtan2Idx(f32 x, f32 y, f32 zero) {
    if (y == zero && x == zero)
        return 0u;
    if (!(y < zero)) {
        if (!(x < zero)) {
            if (!(y < x))
                return lookupAtanIdx(x / y);
            return 0x40000000u - lookupAtanIdx(y / x);
        }
        if (!(y < -x))
            return 0u - lookupAtanIdx(-(x / y));
        return 0xc0000000u + lookupAtanIdx(-(y / x));
    }
    if (!(x < zero)) {
        if (!(-y < x))
            return 0x80000000u - lookupAtanIdx(-(x / y));
        return 0x40000000u + lookupAtanIdx(-(y / x));
    }
    if (!(y > x))
        return 0x80000000u + lookupAtanIdx(x / y);
    return 0xc0000000u - lookupAtanIdx(y / x);
}

} // namespace

bool PlayerSpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049002cu, 0x104910c8u, 0x101d8ad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8ac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8a84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8a64u>>(type);
}

void PlayerSpAttack::loadParams_() {
    getStaticParam(&mSwordSearchFrame_s, "SwordSearchFrame");
    getStaticParam(&mSwordSearchAngle_s, "SwordSearchAngle");
}

bool PlayerSpAttack::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

void PlayerSpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);

    auto* player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x08000000u;
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x10000000u;
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x40u;
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x02000000u;
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x10000000u;

    const u32 zero_bits = detail::readGlobal<u32>(0x101d8ae4u);
    const f32 zero_f = detail::readGlobal<f32>(0x101d8ae4u);
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x80000000u;
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mField1ae4 = zero_bits;
    player->mField1ae8 = zero_bits;

    if (!player::isRuneSelected(detail::ptrOf(mActor), player::Rune::RemoteBomb)) {
        botw::abi::call<void>(0x02d9b938u, detail::ptrOf(mActor), 1u);
        const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
        void* sub = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314);
        void* weapon = botw::abi::call<void*>(0x033bccd8u, sub, slot);
        using WeaponType = sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x101d8ab4u>;
        const auto* weapon_type = WeaponType::get();
        if (weapon != nullptr && detail::vcallAt<bool>(weapon, 0xe8, 0x0c, weapon_type)) {
            void* w_arg = botw::abi::call<void*>(0x03798bf0u, weapon);
            player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x0370ee34u, detail::ptrOf(player->mSub394), 0x2cu, w_arg, 0u);
        }
    }

    botw::GuestLocal<SpAttackLinkStorage> link{};
    void* mgr = detail::readGlobalPtr(0x1046ce48u);
    botw::abi::call<void>(0x031727e4u, mgr, 3u, 0u, link.ptr());
    const auto* src_pos = botw::abi::call<const be<u32>*>(0x030e425cu, link.ptr());
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    std::memcpy(&player->mTargetPos12c8.x, &src_pos[0], sizeof(be<u32>));
    std::memcpy(&player->mTargetPos12c8.y, &src_pos[1], sizeof(be<u32>));
    std::memcpy(&player->mTargetPos12c8.z, &src_pos[2], sizeof(be<u32>));

    const u32 one_bits = detail::readGlobal<u32>(0x101d8ae8u);
    const f32 one_f = detail::readGlobal<f32>(0x101d8ae8u);
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mField1304 = one_bits;
    std::memcpy(&player->mField12fc, detail::ptrOf(mSwordSearchFrame_s), sizeof(be<f32>));
    std::memcpy(&player->mField1300, detail::ptrOf(mSwordSearchFrame_s), sizeof(be<f32>));

    const f32 angle_scale = detail::readGlobal<f32>(0x101d8aecu);
    const f32 angle_deg = static_cast<f32>(*detail::ptrOf(mSwordSearchAngle_s));
    const u64 conv = botw::abi::call<u64>(0x0421184cu, static_cast<f64>(angle_deg * angle_scale));
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    player->mField12ec = static_cast<u32>(conv);

    botw::GuestLocal<sead::Vector3f> vec;
    vec->x = static_cast<f32>(player->mTargetPos12c8.x) - static_cast<f32>(player->mPos1238.x);
    vec->y = static_cast<f32>(player->mTargetPos12c8.y) - static_cast<f32>(player->mPos1238.y);
    vec->z = static_cast<f32>(player->mTargetPos12c8.z) - static_cast<f32>(player->mPos1238.z);

    const f32 base_dist = botw::abi::call<f32>(0x030e27d8u, link.ptr());
    const f32 len = botw::abi::call<f32>(0x03c6fcf0u, vec.ptr());
    const f32 sq_len = std::fmaf(vec->y, vec->y, vec->x * vec->x) + vec->z * vec->z;
    const f32 half = detail::readGlobal<f32>(0x101d8af0u);
    const f32 three = detail::readGlobal<f32>(0x101d8af4u);
    if (sq_len > zero_f) {
        const f32 inv = invSqrtSp(sq_len, half, three);
        vec->x = vec->x * inv;
        vec->y = vec->y * inv;
        vec->z = vec->z * inv;
    }

    const f32 xz_sq = vec->x * vec->x + vec->z * vec->z;
    const f32 horiz = (xz_sq > zero_f) ? (invSqrtSp(xz_sq, half, three) * xz_sq) : (zero_f * xz_sq);
    const f32 pitch = botw::abi::call<f32>(0x04210e90u, vec->y, horiz);
    const f32 cos_pitch = botw::abi::call<f32>(0x04210d48u, pitch);
    const f32 total_dist = len + (base_dist / cos_pitch);

    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x03713060u, detail::ptrOf(player->mSub394), 16u, 0u, total_dist);
    botw::abi::call<void>(0x02d7377cu, detail::ptrOf(mActor), zero_f);
    botw::abi::call<void>(0x02da2460u, detail::ptrOf(mActor));
    const u32 mask_arg = botw::abi::call<u32>(0x02b70c30u, detail::ptrOf(mActor), link.ptr());
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x03713120u, detail::ptrOf(player->mSub394), 0x42u, 0x22u, mask_arg, 0u);

    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<u32>(player->mField914) == 0u &&
        botw::abi::call<u32>(0x02d955e8u, player) != 0u) {
        player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x03713120u, detail::ptrOf(player->mSub394), 0x42u, 0x1eu, 1u, 0u);
    }

    botw::abi::call<void>(0x02d955ccu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d8af8u), 1u,
                          one_f);
    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x03073758u, detail::ptrOf(player->mSub16dc));
    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
}

void PlayerSpAttack::calc_() {
    if (botw::abi::call<u32>(0x02d955e8u, detail::ptrOf(mActor)) != 0u) {
        auto* player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
        if (static_cast<u32>(player->mField914) == 0u) {
            const auto* src_pair = detail::globalPtr<const SpAttackPair>(0x101d8a4cu);
            botw::GuestLocal<SpAttackPair> pair54{};
            pair54->mWord0 = static_cast<u32>(src_pair->mWord0);
            pair54->mWord4 = static_cast<u32>(src_pair->mWord4);
            if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 0x54u, 0u, 0u, 0u,
                                     pair54.ptr(), 1u) != 0u) {
                player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
                if ((static_cast<u32>(player->mFlags83c) & 0x8u) != 0u)
                    botw::abi::call<void>(0x02d976ecu, player);
            }

            player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
            botw::GuestLocal<SpAttackPair> pair53{};
            pair53->mWord0 = static_cast<u32>(src_pair->mWord0);
            pair53->mWord4 = static_cast<u32>(src_pair->mWord4);
            if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 0x53u, 0u, 0u, 0u,
                                     pair53.ptr(), 1u) != 0u) {
                if (player::isRuneSelected(detail::ptrOf(mActor), player::Rune::RemoteBomb)) {
                    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
                    if (static_cast<u32>(player->mField914) == 0u)
                        botw::abi::call<void>(0x02d98a3cu, player);
                }
            }
        }
    }

    auto* player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<u32>(player->mField914) == 1u && static_cast<s32>(player->mField19b0) == 2) {
        const auto* speed_ptr =
            botw::abi::call<const be<f32>*>(0x0370edecu, detail::ptrOf(player->mSub394));
        botw::abi::call<void>(0x02d68564u, detail::ptrOf(mActor), static_cast<f32>(speed_ptr[1]));
    }

    botw::abi::call<void>(0x02d7aa70u, detail::ptrOf(mActor));
    detail::vcallAt<void>(this, 0x0c, 0x104);

    if (botw::abi::call<u32>(0x02d72a38u, detail::ptrOf(mActor), 0u, 0u) != 0u) {
        setFinished();
        return;
    }

    botw::GuestLocal<sead::SafeString> ev_str(sead::SafeString::fromGuestAddr(0x10263a00u));
    const auto* src_pair3 = detail::globalPtr<const SpAttackPair>(0x101d8a54u);
    botw::GuestLocal<SpAttackPair> pair3{};
    pair3->mWord0 = static_cast<u32>(src_pair3->mWord0);
    pair3->mWord4 = static_cast<u32>(src_pair3->mWord4);

    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    const f32 f_val = detail::readGlobal<f32>(0x101d8b04u);
    const u32 has_ev = botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 3u,
                                            ev_str.ptr(), 0u, 0u, pair3.ptr(), 1u);
    if (has_ev != 0u) {
        botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), ev_str.ptr());
        const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
        botw::GuestLocal<u8> local_flag(0u);
        botw::abi::call<void>(0x0294d2d4u, detail::ptrOf(mActor), slot, 0x80000u, ev_str.ptr(),
                              local_flag.ptr(), 1u, f_val, f_val);
    } else {
        const auto* src_pair4 = detail::globalPtr<const SpAttackPair>(0x101d8a5cu);
        botw::GuestLocal<SpAttackPair> pair4{};
        pair4->mWord0 = static_cast<u32>(src_pair4->mWord0);
        pair4->mWord4 = static_cast<u32>(src_pair4->mWord4);
        player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 3u, 0u, 0u, 0u,
                                 pair4.ptr(), 1u) != 0u) {
            const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
            botw::GuestLocal<player::WeaponAttackArg> hp{};
            hp->mField08 = f_val;
            hp->mField0c = f_val;
            botw::abi::call<void>(0x0294cbccu, detail::ptrOf(mActor), slot, hp.ptr());
        }
    }

    player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
    if (player->mFlag900 != 0u) {
        botw::abi::call<void>(0x02d4dfb0u, player);
    } else if (has_ev != 0u &&
               static_cast<f32>(player->mField12fc) > detail::readGlobal<f32>(0x101d8b08u)) {
        const f32 dx =
            static_cast<f32>(player->mTargetPos12c8.x) - static_cast<f32>(player->mPos1238.x);
        const f32 dz =
            static_cast<f32>(player->mTargetPos12c8.z) - static_cast<f32>(player->mPos1238.z);
        const f32 zero_f = detail::readGlobal<f32>(0x101d8ae4u);
        botw::GuestLocal<be<u32>> angle(calcAtan2Idx(dx, dz, zero_f));
        botw::abi::call<void>(0x02d68bacu, player, angle.ptr(),
                              static_cast<u32>(player->mField12ec));
        player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x037924b4u, &player->mField12fc);
    }

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
        auto* holder = detail::ptrOf(detail::ptrOf(player->mSub39c)->mSub78);
        const u32 count = static_cast<u32>(holder->mCount240);
        auto* entries = detail::ptrOf(holder->mEntries244);
        auto* elem_a = detail::ptrOf(entries[count > 0x15u ? 0x15u : 0u]);
        const f32 val_a = static_cast<f32>(elem_a->mVal61c);
        auto* elem_b = detail::ptrOf(entries[count > 0x15u ? 0x15u : 0u]);
        const f32 val_b = static_cast<f32>(elem_b->mVal64c);
        const f32 prod = val_a * val_b;
        player->mField17ec = detail::readGlobal<u32>(0x101d8ae8u);
        player->mField17e4 = prod;
        player->mField17e8 = prod;
        player = reinterpret_cast<SpAttackPlayerView*>(detail::ptrOf(mActor));
        player->mFlags8e8 = static_cast<u32>(player->mFlags8e8) | 4u;
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerSpAttack::leave_() {
    constexpr s32 kIsAttacking = 0xfc4;
    detail::writeField<u8>(detail::ptrOf(mActor), kIsAttacking, 0);
    player::putRemoteBombAway(mActor);
    player::endWeaponAttack(detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02cd695c, &PlayerSpAttack::calc_);
BOTW_EXPORT(0x02cd764c, &PlayerSpAttack::isChangeable);
BOTW_EXPORT(0x02cd7180, &PlayerSpAttack::loadParams_);
BOTW_EXPORT(0x02cd74b8, &PlayerSpAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd75f8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd63f4, &constructActionWithPad<PlayerSpAttack, 0x101d8b3cu, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02cd7024, &PlayerSpAttack::leave_);

} // namespace uking::action
