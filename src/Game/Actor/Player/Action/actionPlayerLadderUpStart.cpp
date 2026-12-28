// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderUpStart.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

namespace {

f32 ladderInvSqrtStep(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est) * half;
    return -std::fmaf(est_sq, x, -three) * half_est;
}

} // namespace

void PlayerLadderUpStart::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x00200000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x00000010u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x00000200u);
    botw::abi::call<void>(0x02d69d08u, detail::ptrOf(mActor));

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x12d4, detail::readField<u32>(player, 0x1238));
    detail::writeField<u32>(player, 0x12dc, detail::readField<u32>(player, 0x1240));
    detail::writeField<u32>(player, 0x12d8, detail::readField<u32>(player, 0x123c));

    player = detail::ptrOf(mActor);
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    const u32 raw_ang = detail::readField<u32>(player, 0x16b0);
    botw::GuestLocal<be<u32>> flipped_ang((raw_ang + 0x80000000u) & mask);
    botw::abi::call<void>(0x02d66930u, player, flipped_ang.ptr());

    player = detail::ptrOf(mActor);
    const u32 updated_ang = (detail::readField<u32>(player, 0x16b0) + 0x80000000u) & mask;
    *flipped_ang = updated_ang;
    detail::writeField<u32>(player, 0x1694, updated_ang);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x12c8, detail::readField<u32>(player, 0x1cfc));
    detail::writeField<u32>(player, 0x12cc, detail::readField<u32>(player, 0x1d00));
    detail::writeField<u32>(player, 0x12d0, detail::readField<u32>(player, 0x1d04));

    player = detail::ptrOf(mActor);
    botw::abi::call<void>(0x037ce3bcu, detail::fieldPtr(player, 0x12c8),
                          detail::fieldPtr(player, 0x16b0), detail::readGlobal<f32>(0x101e5fa4u));

    player = detail::ptrOf(mActor);
    if (detail::readField<f32>(player, 0x12cc) < detail::readField<f32>(player, 0x123c)) {
        const f32 step = detail::readGlobal<f32>(0x101e5fa0u);
        do {
            detail::writeField<f32>(player, 0x12cc, detail::readField<f32>(player, 0x12cc) + step);
            player = detail::ptrOf(mActor);
        } while (detail::readField<f32>(player, 0x12cc) < detail::readField<f32>(player, 0x123c));
    }

    botw::abi::call<void>(0x02d4ad40u, player, detail::globalPtr(0x101d2d80u), 1u,
                          detail::readGlobal<f32>(0x101d2d64u));

    botw::GuestLocal<std::array<be<u32>, 2>> anim_key{};
    detail::writeField<u32>(anim_key.ptr(), 0x0, detail::readGlobal<u32>(0x101d2d0cu));
    detail::writeField<u32>(anim_key.ptr(), 0x4, detail::readGlobal<u32>(0x101d2d10u));
    const f32 anim_len = botw::abi::call<f32>(
        0x03712cfcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u, anim_key.ptr());

    player = detail::ptrOf(mActor);
    const f32 diff_x =
        detail::readField<f32>(player, 0x12c8) - detail::readField<f32>(player, 0x12d4);
    const f32 diff_y =
        detail::readField<f32>(player, 0x12cc) - detail::readField<f32>(player, 0x12d8);
    const f32 diff_z =
        detail::readField<f32>(player, 0x12d0) - detail::readField<f32>(player, 0x12dc);

    const f32 zero = detail::readGlobal<f32>(0x101d2d68u);
    const f32 half = detail::readGlobal<f32>(0x101d2d6cu);
    const f32 three = detail::readGlobal<f32>(0x101d2d70u);
    const f32 xz_sq = std::fmaf(diff_x, diff_x, diff_z * diff_z);
    const f32 scale = detail::readGlobal<f32>(0x101d2d74u) / anim_len;
    f32 xz_len = zero * xz_sq;
    if (xz_sq > zero) {
        const f32 inv = ladderInvSqrtStep(xz_sq, half, three);
        xz_len = inv * xz_sq;
    }

    player = detail::ptrOf(mActor);
    detail::writeField<f32>(player, 0x12e0, diff_x * scale);
    detail::writeField<f32>(player, 0x12e4, diff_y * scale);
    detail::writeField<f32>(player, 0x12e8, diff_z * scale);

    f32 as_val = zero;
    if (!(xz_len < detail::readGlobal<f32>(0x101e5f94u))) {
        player = detail::ptrOf(mActor);
        f32 fx = detail::readField<f32>(player, 0x1568);
        f32 fy = detail::readField<f32>(player, 0x1578);
        f32 fz = detail::readField<f32>(player, 0x1588);
        const f32 len_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        if (len_sq > zero) {
            const f32 inv = ladderInvSqrtStep(len_sq, half, three);
            fx *= inv;
            fy *= inv;
            fz *= inv;
        }
        const f32 dot = std::fmaf(fz, diff_z, fx * diff_x + fy * diff_y);
        as_val = (-dot >= 0.0f) ? detail::readGlobal<f32>(0x101d2d78u)
                                : detail::readGlobal<f32>(0x101d2d7cu);
    }

    player = detail::ptrOf(mActor);
    botw::abi::call<void>(0x03713060u, detail::readPtr(player, 0x394), 9u, 0u, as_val);
}

bool PlayerLadderUpStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff94u, 0x10491034u, 0x101d2d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2d34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2d14u>>(type);
}

void PlayerLadderUpStart::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

void PlayerLadderUpStart::calc_() {
    constexpr u32 kSetPosition = 0x02da1fc4u;
    constexpr u32 kIsASFinished = 0x0370e3bcu;
    constexpr s32 kPosition = 0x12d4;
    constexpr s32 kVelocity = 0x12e0;
    auto* player = detail::ptrOf(mActor);
    const f32 delta = actor::getDeltaTime();
    const auto* velocity = detail::fieldPtr<const sead::Vector3f>(player, kVelocity);
    auto* position = detail::fieldPtr<sead::Vector3f>(player, kPosition);
    position->x = position->x + velocity->x * delta;
    position->y = position->y + velocity->y * delta;
    position->z = position->z + velocity->z * delta;
    botw::abi::call<void>(kSetPosition, detail::ptrOf(mActor),
                          detail::fieldPtr(detail::ptrOf(mActor), kPosition));
    if (botw::abi::call<u32>(kIsASFinished, detail::ptrOf(actor::actorView(mActor)->mASList), 0,
                             0) != 0u) {
        detail::setFinished(this);
    }
}

BOTW_EXPORT(0x02ca79ec, &PlayerLadderUpStart::enter_);
BOTW_EXPORT(0x02ca7ec0, &PlayerLadderUpStart::loadParams_);
BOTW_EXPORT(0x02ca81c4, &PlayerLadderUpStart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca8304, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca7980,
            &constructActionWithPad<PlayerLadderUpStart, 0x101d2da4u, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02ca7db4, &PlayerLadderUpStart::calc_);

} // namespace uking::action
