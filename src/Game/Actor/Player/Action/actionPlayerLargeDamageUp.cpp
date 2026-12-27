// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLargeDamageUp.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

f32 invSqrt(f32 value, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(value)));
    return std::fmaf(-est * est, value, three) * (est * half);
}

void normalizeColumn(std::array<f32, 3>& col, f32 zero, f32 half, f32 three) {
    const f32 yy = col[1] * col[1];
    const f32 xxyy = std::fmaf(col[0], col[0], yy);
    const f32 len_sq = std::fmaf(col[2], col[2], xxyy);
    if (len_sq > zero) {
        const f32 inv = invSqrt(len_sq, half, three);
        col[2] = col[2] * inv;
        col[0] = col[0] * inv;
        col[1] = col[1] * inv;
    }
}

u32 fastAtan2(f32 y, f32 x, f32 zero) {
    if (x == zero && y == zero)
        return 0u;
    if (x < zero) {
        if (y < zero) {
            if (x > y)
                return 0xc0000000u - botw::abi::call<u32>(0x030ab9a0u, x / y);
            return botw::abi::call<u32>(0x030ab9a0u, y / x) + 0x80000000u;
        }
        if (-x < y)
            return botw::abi::call<u32>(0x030ab9a0u, -(x / y)) + 0x40000000u;
        return 0x80000000u - botw::abi::call<u32>(0x030ab9a0u, -(y / x));
    }
    if (y < zero) {
        if (x < -y)
            return botw::abi::call<u32>(0x030ab9a0u, -(x / y)) + 0xc0000000u;
        return 0u - botw::abi::call<u32>(0x030ab9a0u, -(y / x));
    }
    if (x < y)
        return 0x40000000u - botw::abi::call<u32>(0x030ab9a0u, x / y);
    return botw::abi::call<u32>(0x030ab9a0u, y / x);
}

} // namespace

bool PlayerLargeDamageUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffa4u, 0x10491044u, 0x101d3924u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d3914u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d3904u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d38f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d38e4u>>(type);
}

void PlayerLargeDamageUp::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    const u32 flags8dc = detail::readField<u32>(actor, 0x8dc);
    const u32 had_bit19 = (flags8dc >> 19) & 1u;
    const u32 enter_flag = detail::vcallAt<u32>(actor, 0xe8, 0x664);
    botw::abi::call<void>(0x02c64378u, this, params);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x80000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 1u);
    if (enter_flag != 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x800u);
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x101d3934u);
    const f32 zero = detail::readGlobal<f32>(0x101d3934u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x1ae8, zero_bits);
    detail::writeField<u32>(actor, 0x1ae4, zero_bits);

    if (had_bit19 != 0u) {
        void* holder = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
        if (void* body = detail::readPtr(holder, 0x10)) {
            botw::GuestLocal<std::array<be<f32>, 12>> mtx;
            botw::abi::call<void>(0x03488a30u, body, mtx.ptr());
            const f32 half = detail::readGlobal<f32>(0x101d3938u);
            const f32 three = detail::readGlobal<f32>(0x101d393cu);

            std::array<f32, 3> col0{static_cast<f32>((*mtx)[0]), static_cast<f32>((*mtx)[4]),
                                    static_cast<f32>((*mtx)[8])};
            normalizeColumn(col0, zero, half, three);
            std::array<f32, 3> col1{static_cast<f32>((*mtx)[1]), static_cast<f32>((*mtx)[5]),
                                    static_cast<f32>((*mtx)[9])};
            normalizeColumn(col1, zero, half, three);
            std::array<f32, 3> col2{static_cast<f32>((*mtx)[2]), static_cast<f32>((*mtx)[6]),
                                    static_cast<f32>((*mtx)[10])};
            normalizeColumn(col2, zero, half, three);

            botw::GuestLocal<be<u32>> yaw(0u);
            if (std::fabs(col2[1]) < detail::readGlobal<f32>(0x101d3940u)) {
                const bool neg_col0_y = col0[1] < zero;
                const u32 anim_param_addr = neg_col0_y ? 0x101d3944u : 0x101d3948u;
                botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                      9u, 0u, detail::readGlobal<f32>(anim_param_addr));
                const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
                const u32 offset = mask & 0x40000000u;
                const u32 raw_angle = fastAtan2(col1[0], col1[2], zero);
                *yaw = (neg_col0_y ? (raw_angle - offset) : (raw_angle + offset)) & mask;
            } else if (col2[1] > zero) {
                *yaw = fastAtan2(-col1[0], -col1[2], zero);
                botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                      9u, 0u, detail::readGlobal<f32>(0x101d394cu));
            } else {
                *yaw = fastAtan2(col1[0], col1[2], zero);
                botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                      9u, 0u, zero);
            }
            botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), yaw.ptr());
            detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, static_cast<u32>(*yaw));
        }
    }

    botw::abi::call<void>(0x02d8de6cu, detail::ptrOf(mActor));
    actor = detail::ptrOf(mActor);
    if ((detail::readField<u32>(actor, 0x854) & 0x200u) != 0u) {
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 4u);
        if (void* sub_obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
            botw::abi::call<void>(0x0344a830u, sub_obj,
                                  detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
        }
        botw::GuestLocal<sead::SafeString> event_name(
            reinterpret_cast<const char*>(detail::globalPtr(0x101d3954u)));
        botw::abi::call<void>(0x0370ee34u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x3bu,
                              event_name.ptr(), 0u);
    }

    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d395cu), 1u,
                          detail::readGlobal<f32>(0x101d3950u));
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x854, detail::readField<u32>(actor, 0x854) | 0x40000000u);
}

void PlayerLargeDamageUp::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerLargeDamageUp::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x850);
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x854);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x850,
                                static_cast<u32>((val_2 & 0xffffffffu)));
        detail::writeField<u32>(detail::ptrOf(mActor), 0x854,
                                static_cast<u32>((val_3 & 0xbfffffffu)));
        return;
    }
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x1700);
    botw::abi::call<void>(0x0344a830u, res_1, val_4);
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x850);
    u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x854);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x850, static_cast<u32>((val_5 & 0xffffffffu)));
    detail::writeField<u32>(detail::ptrOf(mActor), 0x854, static_cast<u32>((val_6 & 0xbfffffffu)));
}

bool PlayerLargeDamageUp::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cac828, &PlayerLargeDamageUp::enter_);
BOTW_EXPORT(0x02cad350, &PlayerLargeDamageUp::calc_);
BOTW_EXPORT(0x02cad3a4, &PlayerLargeDamageUp::leave_);
BOTW_EXPORT(0x02cad860, &PlayerLargeDamageUp::isChangeable);
BOTW_EXPORT(0x02cad6cc, &PlayerLargeDamageUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cad80c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cac7c4,
            &constructActionWithPad<PlayerLargeDamageUp, 0x101d3978u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
