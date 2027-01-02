// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHangWallCatch.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

#if BOTW_GUEST_LAYOUT
f32 hangWallInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(estimate * estimate);
    const f32 half_est = static_cast<f32>(estimate * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * half_est;
}

void enableHangWallLayer(void* filter, u32 layer) {
    botw::GuestLocal<be<u32>> layer_a(layer);
    const u32 bit = botw::abi::call<u32>(0x0332ec0cu, layer_a.ptr());
    botw::GuestLocal<be<u32>> layer_b(layer);
    const u32 word_idx = botw::abi::call<u32>(0x0332ebe4u, layer_b.ptr());
    const u32 idx = word_idx < 2u ? word_idx : 0u;
    const s32 set_off = 0x0c + static_cast<s32>(idx * 4u);
    const s32 clr_off = 0x14 + static_cast<s32>(idx * 4u);
    detail::writeField<u32>(filter, set_off, detail::readField<u32>(filter, set_off) | bit);
    detail::writeField<u32>(filter, clr_off, detail::readField<u32>(filter, clr_off) & ~bit);
}
#endif

struct PlayerHangWallActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
    BOTW_PAD(0x398, 0x544);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x95c);
    be<f32> mPosY123c{};
    BOTW_PAD(0x1240, 0x454);
    be<u32> mAngle1694{};
    BOTW_PAD(0x1698, 0x18);
    be<u32> mAngle16b0{};
    BOTW_PAD(0x16b4, 0x430);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
    BOTW_PAD(0x1aec, 0xa0);
    be<f32> mWallY1b8c{};
};
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mCtrl394, 0x394);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mPosY123c, 0x123c);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mAngle1694, 0x1694);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mAngle16b0, 0x16b0);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mSpeed1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerHangWallActorView, mWallY1b8c, 0x1b8c);

} // namespace

void PlayerHangWallCatch::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    // The calls below can replace the actor, so that it is read again after each of them.
    const auto player = [this] {
        return reinterpret_cast<PlayerHangWallActorView*>(detail::ptrOf(mActor));
    };
    auto* p = player();
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x42u;
    f32 diff =
        (static_cast<f32>(p->mWallY1b8c) - static_cast<f32>(p->mPosY123c)) - 1.399999976158142f;
    if (diff < 0.0f) {
        diff = 0.0f;
    } else if (diff > 0.5f) {
        diff = 0.5f;
    }
    botw::abi::call<void>(0x03713060u, detail::ptrOf(p->mCtrl394), 16u, 0u, diff);
    botw::abi::call<void>(0x02d4ad40u, player(), detail::globalPtr(0x101d0344u), 1u, -1.0f);
    p = player();
    const u32 mask = *reinterpret_cast<const be<u32>*>(detail::globalPtr(0x1031c9f4u));
    botw::GuestLocal<be<u32>> oppAngle;
    *oppAngle = (static_cast<u32>(p->mAngle16b0) ^ 0x80000000u) & mask;
    botw::abi::call<void>(0x02d66930u, p, oppAngle.ptr());
    p = player();
    p->mAngle1694 = (static_cast<u32>(p->mAngle16b0) ^ 0x80000000u) & mask;
    p->mSpeed1ae4 = 0.0f;
    p->mSpeed1ae8 = 0.0f;
    if (auto* phys = botw::abi::call<void*>(0x037966a8u, p)) {
        botw::GuestLocal<be<s32>> mode;
        *mode = 3;
        botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
    }
    if (botw::abi::call<u32>(0x02d963acu, player()) == 0) {
        botw::abi::call<void>(0x02d97c40u, player(), 0u, 0u);
    }
}

void PlayerHangWallCatch::calc_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<std::array<be<f32>, 3>> move_delta{};
    detail::writeField<u32>(move_delta.ptr(), 0x00, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(move_delta.ptr(), 0x04, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(move_delta.ptr(), 0x08, detail::readGlobal<u32>(0x10549dd8u));

    void* player = detail::ptrOf(mActor);
    f32 fwd_x = detail::readField<f32>(player, 0x1570);
    f32 fwd_y = detail::readField<f32>(player, 0x1580);
    f32 fwd_z = detail::readField<f32>(player, 0x1590);
    const f32 zero = detail::readGlobal<f32>(0x101d0338u);
    const f32 half = detail::readGlobal<f32>(0x101d033cu);
    const f32 three = detail::readGlobal<f32>(0x101d0354u);
    const f32 fwd_sq = std::fmaf(fwd_z, fwd_z, std::fmaf(fwd_x, fwd_x, fwd_y * fwd_y));
    if (fwd_sq > zero) {
        const f32 inv = hangWallInvSqrt(fwd_sq, half, three);
        fwd_x *= inv;
        fwd_y *= inv;
        fwd_z *= inv;
    }

    const f32 radius = detail::readGlobal<f32>(0x101e5f94u);
    botw::GuestLocal<be<u32>> query_type(3u);
    botw::GuestLocal<be<u32>> query_sub_type(15u);
    botw::GuestLocal<std::array<u8, 0x48>> query{};
    botw::abi::call<void>(0x034d1b60u, query.ptr(), query_type.ptr(), query_sub_type.ptr(), 0u,
                          0x80u, 0u, detail::globalPtr(0x10549dd0u), detail::globalPtr(0x10549fecu),
                          0u, radius);

    void* filter = detail::readPtr(query.ptr(), 0x04);
    enableHangWallLayer(filter, 0u);
    enableHangWallLayer(filter, 2u);

    player = detail::ptrOf(mActor);
    const f32 step_x = fwd_x * radius;
    const f32 step_y = fwd_y * radius;
    const f32 step_z = fwd_z * radius;
    const u32 px_bits = detail::readField<u32>(player, 0x1238);
    const u32 py_bits = detail::readField<u32>(player, 0x123c);
    const u32 pz_bits = detail::readField<u32>(player, 0x1240);
    botw::GuestLocal<std::array<be<f32>, 3>> cast_start{};
    (*cast_start)[0] = std::bit_cast<f32>(px_bits) + step_x;
    (*cast_start)[1] = std::bit_cast<f32>(py_bits) + step_y;
    (*cast_start)[2] = std::bit_cast<f32>(pz_bits) + step_z;

    const f32 height = detail::readGlobal<f32>(0x101d0358u);
    botw::GuestLocal<std::array<be<f32>, 3>> cast_end{};
    detail::writeField<u32>(cast_end.ptr(), 0x00, detail::readField<u32>(cast_start.ptr(), 0x00));
    (*cast_end)[1] = static_cast<f32>((*cast_start)[1]) + height;
    detail::writeField<u32>(cast_end.ptr(), 0x08, detail::readField<u32>(cast_start.ptr(), 0x08));

    botw::abi::call<void>(0x034d0170u, query.ptr(), cast_start.ptr(), cast_end.ptr());
    detail::vcallAt<void>(query.ptr(), 0x3c, 0x1c, 1u);

    if (detail::readField<u8>(query.ptr(), 0x30) != 0u) {
        void* ctx = detail::fieldPtr(filter, 0x34);
        botw::GuestLocal<std::array<u8, 0x14>> begin_it{};
        botw::GuestLocal<std::array<u8, 0x14>> end_it{};
        botw::abi::call<void>(0x034cefacu, begin_it.ptr(), ctx, detail::readPtr(filter, 0x08));
        u32 cur = detail::readField<u32>(begin_it.ptr(), 0x00);
        const u32 cap = detail::readField<u32>(begin_it.ptr(), 0x08);
        detail::writeField<u32>(begin_it.ptr(), 0x10, 0x102ccd20u);
        botw::abi::call<void>(0x034cf0b4u, end_it.ptr(), ctx, detail::readPtr(filter, 0x08), 1u);
        const u32 end = detail::readField<u32>(end_it.ptr(), 0x00);
        detail::writeField<u32>(end_it.ptr(), 0x10, 0x102ccd20u);

        bool found = false;
        while (cur != end && !found) {
            const f32 dt = detail::readGlobal<f32>(0x101d035cu);
            void* entry = detail::readPtr(botw::guest_to_host<void>(cur), 0x00);
            void* body = detail::readPtr(entry, 0x04);
            if (body != nullptr) {
                botw::GuestLocal<std::array<be<f32>, 3>> vel{};
                botw::abi::call<void>(0x03488aecu, body, vel.ptr());
                if (!(static_cast<f32>((*vel)[0]) == zero && static_cast<f32>((*vel)[1]) == zero &&
                      static_cast<f32>((*vel)[2]) == zero)) {
                    botw::GuestLocal<std::array<be<f32>, 3>> body_pos{};
                    botw::abi::call<void>(0x0348957cu, body, body_pos.ptr());
                    player = detail::ptrOf(mActor);
                    f32 rel_x =
                        static_cast<f32>((*body_pos)[0]) - detail::readField<f32>(player, 0x1238);
                    f32 rel_y =
                        static_cast<f32>((*body_pos)[1]) - detail::readField<f32>(player, 0x123c);
                    f32 rel_z =
                        static_cast<f32>((*body_pos)[2]) - detail::readField<f32>(player, 0x1240);
                    const f32 rel_sq =
                        std::fmaf(rel_z, rel_z, std::fmaf(rel_x, rel_x, rel_y * rel_y));
                    if (rel_sq > zero) {
                        const f32 inv = hangWallInvSqrt(rel_sq, half, three);
                        rel_x *= inv;
                        rel_y *= inv;
                        rel_z *= inv;
                    }
                    if (botw::abi::call<u32>(0x0348609cu, body) != 2u) {
                        (*vel)[1] = zero;
                    }
                    const f32 dot = std::fmaf(fwd_z, rel_z, fwd_x * rel_x + fwd_y * rel_y);
                    if (dot > zero) {
                        (*move_delta)[0] = static_cast<f32>((*vel)[0]) * dt;
                        (*move_delta)[1] = static_cast<f32>((*vel)[1]) * dt;
                        (*move_delta)[2] = static_cast<f32>((*vel)[2]) * dt;
                        found = true;
                    }
                }
            }
            do {
                cur += 4u;
                if (cur == cap) {
                    break;
                }
            } while ((detail::readField<u8>(detail::readPtr(botw::guest_to_host<void>(cur), 0x00),
                                            0x44) &
                      1u) != 0u);
        }
        detail::writeField<u32>(begin_it.ptr(), 0x00, cur);
    }

    botw::abi::call<void>(0x02d7af44u, detail::ptrOf(mActor), move_delta.ptr());
    detail::vcallAt<void>(this, 0x0c, 0x104);
    botw::abi::call<void>(0x034d1dd0u, query.ptr(), 2u);
#endif
}

bool PlayerHangWallCatch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff38u, 0x10490fd8u, 0x101d0328u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d02f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d02e8u>>(type);
}

BOTW_EXPORT(0x02c95900, &PlayerHangWallCatch::enter_);
BOTW_EXPORT(0x02c95aa8, &PlayerHangWallCatch::calc_);
BOTW_EXPORT(0x02c963e4, &PlayerHangWallCatch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c96524, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c9589c,
            &constructActionWithPad<PlayerHangWallCatch, 0x101d036cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
