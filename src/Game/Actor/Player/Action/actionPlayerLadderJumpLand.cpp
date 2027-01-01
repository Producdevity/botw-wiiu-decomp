// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderJumpLand.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct LadderJumpPlayerView {
    BOTW_PAD(0x00, 0x12c8);
    be<f32> mSrcX{};
    be<f32> mSrcY{};
    be<f32> mSrcZ{};
    be<f32> mDstX{};
    be<f32> mDstY{};
    be<f32> mDstZ{};
};
BOTW_CHECK_OFFSET(LadderJumpPlayerView, mSrcX, 0x12c8);
BOTW_CHECK_OFFSET(LadderJumpPlayerView, mDstX, 0x12d4);

void initSafeStringPair(sead::SafeString* out, u32 str_addr, u32 vtbl_addr) {
    detail::writeField<u32>(out, 0x0, detail::readGlobal<u32>(str_addr));
    detail::writeField<u32>(out, 0x4, detail::readGlobal<u32>(vtbl_addr));
}

void sendPhysicsFlags(void* actor, u32 fn_addr) {
    if (void* phys = botw::abi::call<void*>(0x037966a8u, actor); phys != nullptr) {
        botw::GuestLocal<be<u32>> flag_a(8u);
        botw::abi::call<void>(fn_addr, phys, flag_a.ptr());
        botw::GuestLocal<be<u32>> flag_b(2u);
        botw::abi::call<void>(fn_addr, phys, flag_b.ptr());
    }
}

} // namespace

void PlayerLadderJumpLand::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 flag_5e4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4);
    PlayerAction::enter_(params);

    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x00200000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x10u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x00000200u);

    botw::abi::call<void>(0x02d69d08u, detail::ptrOf(mActor));

    player = detail::ptrOf(mActor);
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    botw::GuestLocal<be<u32>> flipped_angle{};
    *flipped_angle = (detail::readField<u32>(player, 0x16b0) + 0x80000000u) & mask;
    botw::abi::call<void>(0x02d66930u, player, flipped_angle.ptr());

    player = detail::ptrOf(mActor);
    const u32 ang2 = (detail::readField<u32>(player, 0x16b0) + 0x80000000u) & mask;
    detail::writeField<u32>(player, 0x1694, ang2);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x12cc, detail::readField<u32>(player, 0x1d00));
    detail::writeField<u32>(player, 0x12d0, detail::readField<u32>(player, 0x1d04));
    detail::writeField<u32>(player, 0x12c8, detail::readField<u32>(player, 0x1cfc));

    player = detail::ptrOf(mActor);
    botw::abi::call<void>(0x037ce3bcu, detail::fieldPtr(player, 0x12c8),
                          detail::fieldPtr(player, 0x16b0), detail::readGlobal<f32>(0x101e5fa4u));

    player = detail::ptrOf(mActor);
    const f32 cur_y = detail::readField<f32>(player, 0x123c);
    const f32 ref_y = detail::readField<f32>(player, 0x1d00);
    const f32 step = detail::readGlobal<f32>(0x101e5fa0u);
    const f32 half = detail::readGlobal<f32>(0x101d26acu);
    f32 snapped_y = 0.0f;
    if (ref_y > cur_y) {
        f32 diff = ref_y - cur_y;
        while (diff > step)
            diff -= step;
        snapped_y =
            (flag_5e4 != 0u || diff < step * half) ? (cur_y + diff) : (cur_y - (step - diff));
    } else {
        f32 diff = cur_y - ref_y;
        while (diff > step)
            diff -= step;
        snapped_y =
            (flag_5e4 != 0u || !(diff < step * half)) ? (cur_y + (step - diff)) : (cur_y - diff);
    }
    const f32 max_y = detail::nmsub(step, detail::readGlobal<f32>(0x101d26b0u),
                                    detail::readField<f32>(player, 0x1b28));
    if (snapped_y > max_y)
        snapped_y = max_y;
    detail::writeField<f32>(player, 0x12cc, snapped_y);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x12d4, detail::readField<u32>(player, 0x1238));
    detail::writeField<u32>(player, 0x12d8, detail::readField<u32>(player, 0x123c));
    detail::writeField<u32>(player, 0x12dc, detail::readField<u32>(player, 0x1240));
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);

    player = detail::ptrOf(mActor);
    const f32 dx = detail::readField<f32>(player, 0x12c8) - detail::readField<f32>(player, 0x12d4);
    const f32 dy = detail::readField<f32>(player, 0x12cc) - detail::readField<f32>(player, 0x12d8);
    const f32 dz = detail::readField<f32>(player, 0x12d0) - detail::readField<f32>(player, 0x12dc);
    const f32 len_sq = std::fmaf(dx, dx, dz * dz);
    const f32 c_eps = detail::readGlobal<f32>(0x101d26b4u);
    const f32 c_three = detail::readGlobal<f32>(0x101d26b8u);
    f32 dist = 0.0f;
    if (len_sq > c_eps) {
        const f32 est = 1.0f / std::sqrt(len_sq);
        const f32 est_sq = est * est;
        const f32 half_est = est * half;
        const f32 corr = detail::nmsub(est_sq, len_sq, c_three);
        dist = (corr * half_est) * len_sq;
    } else {
        dist = c_eps * len_sq;
    }

    const f32 c_dist_thresh = detail::readGlobal<f32>(0x101e5f94u);
    const f32 blend = detail::readGlobal<f32>(0x101d26c8u);
    player = detail::ptrOf(mActor);
    if (dist < c_dist_thresh) {
        const f32 vel_y = detail::readField<f32>(player, 0x260);
        if (vel_y < detail::readGlobal<f32>(0x101d26bcu)) {
            botw::GuestLocal<sead::SafeString> key_jump(
                sead::SafeString::fromGuestAddr(0x101d26dcu));
            const auto* as_str = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, detail::readPtr(player, 0x394), 0u, 0u);
            if (as_str->isEqual(*key_jump)) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d26f8u), 1u, blend);
            } else {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d26ecu), 1u, blend);
            }
        } else {
            botw::abi::call<void>(0x02d4ad40u, player, detail::globalPtr(0x101d26f8u), 1u, blend);
        }
        sendPhysicsFlags(detail::ptrOf(mActor), 0x0344ba94u);
    } else {
        f32 fx = detail::readField<f32>(player, 0x1568);
        f32 fy = detail::readField<f32>(player, 0x1578);
        f32 fz = detail::readField<f32>(player, 0x1588);
        const f32 fwd_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        if (fwd_sq > c_eps) {
            const f32 est = 1.0f / std::sqrt(fwd_sq);
            const f32 est_sq = est * est;
            const f32 half_est = est * half;
            const f32 corr = detail::nmsub(est_sq, fwd_sq, c_three);
            const f32 inv = corr * half_est;
            fx *= inv;
            fy *= inv;
            fz *= inv;
        }
        const f32 dot = std::fmaf(fz, dz, fx * dx + fy * dy);
        const f32 c_pos = detail::readGlobal<f32>(0x101d26c0u);
        const f32 c_neg = detail::readGlobal<f32>(0x101d26c4u);
        const f32 dir_sign = (-dot >= 0.0f) ? c_pos : c_neg;
        botw::abi::call<void>(0x03713060u, detail::readPtr(player, 0x394), 9u, 0u, dir_sign);
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d26ccu),
                              1u, blend);
        sendPhysicsFlags(detail::ptrOf(mActor), 0x0344ba94u);
    }
}

void PlayerLadderJumpLand::calc_() {
    const f32 dt = detail::getWorldDelta();
    const f32 t = detail::readGlobal<f32>(0x101d2704u) * dt;
    void* player = detail::ptrOf(mActor);
    botw::abi::call<void>(0x020077e4u, detail::fieldPtr(player, 0x12d4),
                          detail::fieldPtr(player, 0x12c8), t);

    player = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02da1fc4u, player, detail::fieldPtr(player, 0x12d4));

    botw::GuestLocal<sead::SafeString> key_0(sead::SafeString::fromGuestAddr(0x101d270cu));
    const auto* as_str = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
    if (!as_str->isEqual(*key_0)) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) == 0u) {
            return;
        }
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d270cu),
                              1u, detail::readGlobal<f32>(0x101d26c8u));
    }

    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0x12a8) != 0u)
        return;

    botw::GuestLocal<sead::SafeString> key_16{};
    initSafeStringPair(key_16.ptr(), 0x101d2654u, 0x101d2658u);
    if (botw::abi::call<u32>(0x0370f4fcu, detail::readPtr(player, 0x394), 0x16u, 0u, key_16.ptr(),
                             1u) != 0u) {
        return;
    }
    player = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> diff{};
    diff->x = detail::readField<f32>(player, 0x1238) - detail::readField<f32>(player, 0x12c8);
    diff->y = detail::readField<f32>(player, 0x123c) - detail::readField<f32>(player, 0x12cc);
    diff->z = detail::readField<f32>(player, 0x1240) - detail::readField<f32>(player, 0x12d0);
    const f32 len = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
    if (!(len < detail::readGlobal<f32>(0x101d2708u)))
        return;
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);

    sendPhysicsFlags(detail::ptrOf(mActor), 0x0344baccu);
    setFinished();
}

void PlayerLadderJumpLand::leave_() {
    auto* player = reinterpret_cast<LadderJumpPlayerView*>(detail::ptrOf(mActor));
    player->mDstX = player->mSrcX;
    player->mDstY = player->mSrcY;
    player->mDstZ = player->mSrcZ;
    void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (obj != nullptr) {
        botw::GuestLocal<be<u32>> flag_a;
        *flag_a = 8u;
        botw::abi::call<void>(0x0344baccu, obj, flag_a.ptr());
        botw::GuestLocal<be<u32>> flag_b;
        *flag_b = 2u;
        botw::abi::call<void>(0x0344baccu, obj, flag_b.ptr());
    }
}

bool PlayerLadderJumpLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff84u, 0x10491024u, 0x101d269cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d268cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d267cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d266cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d265cu>>(type);
}

void PlayerLadderJumpLand::loadParams_() {
    botw::GuestCString name("MoveDir");
    botw::GuestLocal<sead::SafeString> key(name.cstr());
    botw::GuestLocal<gptr<be<s32>>> fallback(botw::abi::call<be<s32>*>(kGetDefaultInt));
    botw::GuestLocal<ksys::act::ai::GhsPmf> getter(ksys::act::ai::GhsPmf{0, -1, 0x02ca59e8u});
    getDynamicParamImpl<0x02ca5ac0u, false>(&mMoveDir_d, key.ptr(), getter.ptr(), fallback.ptr());
}

BOTW_EXPORT(0x02ca4da8, &PlayerLadderJumpLand::enter_);
BOTW_EXPORT(0x02ca5350, &PlayerLadderJumpLand::calc_);
BOTW_EXPORT(0x02ca55dc, &PlayerLadderJumpLand::leave_);
BOTW_EXPORT(0x02ca5658, &PlayerLadderJumpLand::loadParams_);
BOTW_EXPORT(0x02ca5c58, &PlayerLadderJumpLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca5d98, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca4d3c,
            &constructActionWithPad<PlayerLadderJumpLand, 0x101d2728u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
