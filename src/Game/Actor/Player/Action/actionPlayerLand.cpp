// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLand.h"

#include <cmath>

#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

namespace {

struct PlayerLandActorView {
    BOTW_PAD(0x00, 0x234c);
    u8 mLandHandle[4];
};
BOTW_CHECK_OFFSET(PlayerLandActorView, mLandHandle, 0x234c);

void initSafeStringPair(sead::SafeString* out, u32 str_addr, u32 vtbl_addr) {
    detail::writeField<u32>(out, 0x0, detail::readGlobal<u32>(str_addr));
    detail::writeField<u32>(out, 0x4, detail::readGlobal<u32>(vtbl_addr));
}

f32 calcVectorMag2D(f32 len_sq, f32 c_zero, f32 c_half, f32 c_three) {
    if (len_sq > c_zero) {
        const f32 est = 1.0f / std::sqrt(len_sq);
        const f32 est_sq = est * est;
        const f32 half_est = est * c_half;
        const f32 corr = detail::nmsub(est_sq, len_sq, c_three);
        return (corr * half_est) * len_sq;
    }
    return c_zero * len_sq;
}

} // namespace

void PlayerLand::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 flag_614 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614);
    PlayerAction::enter_(params);

    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 1u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x08000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x10000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 4u);
    if (flag_614 != 0u) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8e8, detail::readField<u32>(player, 0x8e8) | 0x10u);
    }

    botw::GuestLocal<sead::SafeString> key_1(sead::SafeString::fromGuestAddr(0x101d2f44u));
    const auto* as_str1 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u);
    if (as_str1->isEqual(*key_1)) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x8000u);
    }

    player = detail::ptrOf(mActor);
    if (((detail::readField<u32>(player, 0x894) >> 0x11) & 1u) != 0u)
        detail::writeField<u32>(player, 0x848, detail::readField<u32>(player, 0x848) | 4u);

    player = detail::ptrOf(mActor);
    void* sub1298 = detail::readPtr(player, 0x1298);
    const f32 sx = detail::readField<f32>(sub1298, 0x11c);
    const f32 sy = detail::readField<f32>(sub1298, 0x120);
    const f32 len_sq = std::fmaf(sx, sx, sy * sy);
    const u32 c_zero_bits = detail::readGlobal<u32>(0x101d2f20u);
    const f32 c_zero = detail::readGlobal<f32>(0x101d2f20u);
    const f32 c_half = detail::readGlobal<f32>(0x101d2f24u);
    const f32 c_three = detail::readGlobal<f32>(0x101d2f28u);
    const f32 mag = calcVectorMag2D(len_sq, c_zero, c_half, c_three);
    botw::abi::call<void>(0x037130a8u, detail::readPtr(player, 0x394), 0u, 1u, 0u, mag);

    player = detail::ptrOf(mActor);
    const bool skip = (((detail::readField<u32>(player, 0x840) >> 8) & 1u) != 0u &&
                       detail::readField<u8>(player, 0x901) == 0u);
    if (!skip && botw::abi::call<u32>(0x02d8a680u, player) == 0u) {
        player = detail::ptrOf(mActor);
        void* as_ctrl = detail::readPtr(player, 0x394);
        botw::GuestLocal<be<u32>> cur_ang{};
        botw::abi::call<void>(0x02d5a5d8u, player, cur_ang.ptr());
        player = detail::ptrOf(mActor);
        const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        botw::GuestLocal<be<u32>> diff_ang{};
        *diff_ang = (detail::readField<u32>(player, 0x16a0) - static_cast<u32>(*cur_ang)) & mask;
        const s32 s_diff = botw::abi::call<s32>(0x037cd5acu, diff_ang.ptr());
        const f32 val =
            static_cast<f32>(static_cast<f64>(s_diff)) * detail::readGlobal<f32>(0x1058039cu);
        botw::abi::call<void>(0x03713060u, as_ctrl, 6u, 0u, val);
    } else {
        botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 6u, 0u,
                              c_zero);
    }

    player = detail::ptrOf(mActor);
    const f32 dy = detail::readField<f32>(player, 0x123c) - detail::readField<f32>(player, 0x1af8);
    botw::abi::call<void>(0x03713060u, detail::readPtr(player, 0x394), 0x10u, 0u, dy);

    botw::GuestLocal<sead::SafeString> key_0(sead::SafeString::fromGuestAddr(0x101d2f3cu));
    const auto* as_str0 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
    if (!as_str0->isEqual(*key_0)) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d2f3cu),
                              1u, detail::readGlobal<f32>(0x101d2f38u));
    }

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x854, detail::readField<u32>(player, 0x854) | 1u);
    player = detail::ptrOf(mActor);
    detail::writeField<u8>(player, 0x12a8, 0u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1b44, c_zero_bits);

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0u) {
        auto* found = botw::abi::call<ksys::act::Actor*>(
            0x0378de50u, detail::fieldPtr(detail::ptrOf(mActor), 0x234c), 0u, 0u);
        if (auto* target =
                dynamicCastActor<ksys::act::BaseProc, 0x10485cd8u, 0x10485cdcu, 0x101d2ef0u>(
                    found)) {
            target->wakeUp(0u);
        }
    }
}

void PlayerLand::calc_() {
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0u) {
        botw::GuestLocal<sead::SafeString> key_54{};
        initSafeStringPair(key_54.ptr(), 0x101d2eb0u, 0x101d2eb4u);
        bool should_clear = true;
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x54u,
                                 0u, 1u, 1u, key_54.ptr(), 1u) == 0u) {
            botw::GuestLocal<sead::SafeString> key_f54(
                sead::SafeString::fromGuestAddr(0x101d2f54u));
            const auto* as_str = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u);
            if (as_str->isEqual(*key_f54))
                should_clear = false;
        }
        if (should_clear) {
            void* player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc,
                                    detail::readField<u32>(player, 0x8dc) & ~0x8000u);
            auto* found = botw::abi::call<ksys::act::Actor*>(
                0x0378de50u, detail::fieldPtr(detail::ptrOf(mActor), 0x234c), 0u, 0u);
            if (auto* target =
                    dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101d2ef0u>(found)) {
                botw::abi::call<void>(0x0378a24cu, target, 0u);
            }
        }
    }

    botw::abi::call<void>(0x02da383cu, detail::ptrOf(mActor));

    void* player = detail::ptrOf(mActor);
    if (((detail::readField<u32>(player, 0x840) >> 8) & 1u) != 0u &&
        detail::readField<u8>(player, 0x901) == 0u) {
        botw::abi::call<void>(0x02d9cfecu, player);
    }

    botw::abi::call<void>(0x02d97270u, detail::ptrOf(mActor), 0u);

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0u) {
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
        if (botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) != 0u)
            botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
    }

    if (botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) == 0u) {
        player = detail::ptrOf(mActor);
        const bool skip = (((detail::readField<u32>(player, 0x840) >> 8) & 1u) != 0u &&
                           detail::readField<u8>(player, 0x901) == 0u);
        if (!skip) {
            const auto* vec =
                botw::abi::call<const be<f32>*>(0x0370edecu, detail::readPtr(player, 0x394));
            botw::abi::call<void>(0x02d68564u, detail::ptrOf(mActor), static_cast<f32>(vec[1]));
            if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x704) == 0u) {
                botw::GuestLocal<sead::SafeString> key_0b{};
                initSafeStringPair(key_0b.ptr(), 0x101d2eb8u, 0x101d2ebcu);
                if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                         0x0bu, 0u, 0u, 0u, key_0b.ptr(), 1u) == 0u) {
                    botw::GuestLocal<be<u32>> ang{};
                    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), ang.ptr());
                    detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, static_cast<u32>(*ang));
                }
            }
        }
    }

    const auto* vel =
        botw::abi::call<const be<f32>*>(0x0370eda4u, detail::readPtr(detail::ptrOf(mActor), 0x394));
    const f32 vx = static_cast<f32>(vel[0]);
    const f32 vz = static_cast<f32>(vel[2]);
    const f32 len_sq = std::fmaf(vx, vx, vz * vz);
    const f32 c_zero = detail::readGlobal<f32>(0x101d2f20u);
    const f32 c_half = detail::readGlobal<f32>(0x101d2f24u);
    const f32 c_three = detail::readGlobal<f32>(0x101d2f28u);
    const f32 speed = calcVectorMag2D(len_sq, c_zero, c_half, c_three);
    player = detail::ptrOf(mActor);
    detail::writeField<f32>(player, 0x1ae4, speed);
    detail::writeField<f32>(player, 0x1ae8, speed);

    if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(detail::ptrOf(mActor), 0x1298), 2u) != 0u)
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);

    detail::vcallAt<void>(this, 0x0c, 0x104);
    botw::abi::call<void>(0x02d991f8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerLand::leave_() {
    auto* player = reinterpret_cast<PlayerLandActorView*>(detail::ptrOf(mActor));
    if (detail::vcallAt<u32>(player, 0xe8, 0x614) == 0)
        return;
    auto* found = botw::abi::call<ksys::act::Actor*>(0x0378de50u, player->mLandHandle, 0, 0);
    if (auto* target = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101d2ef0u>(found)) {
        botw::abi::call<void>(0x0378a24cu, target, 0);
    }
}

bool PlayerLand::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff98u, 0x10491038u, 0x101d2f10u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2f00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2ec0u>>(type);
}

BOTW_EXPORT(0x02ca83c8, &PlayerLand::enter_);
BOTW_EXPORT(0x02ca8898, &PlayerLand::calc_);
BOTW_EXPORT(0x02ca8c48, &PlayerLand::leave_);
BOTW_EXPORT(0x02ca8fcc, &PlayerLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca910c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca8364, &constructActionWithPad<PlayerLand, 0x101d2f70u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
