// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDoorPushOpen.h"

#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

constexpr u32 kDoorSafeStringVtable = 0x10263910u;
constexpr u32 kDoorEmptyCharAddr = 0x10263a00u;
constexpr u32 kDoorVec3ZeroAddr = 0x10549dd0u;
constexpr u32 kDoorMaxStrCmpLen = 0x80001u;
constexpr u32 kDoorAngleMaskAddr = 0x1031c9f4u;
constexpr u32 kDoorCoreIdxTableAddr = 0x1054aba0u;
constexpr u32 kDoorCoreScaleHolderAddr = 0x1047c258u;
constexpr u32 kDoorLinkMgrAddr = 0x1046ce48u;

struct DoorSafeString {
    be<u32> mStrPtr{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(DoorSafeString, 0x08);

struct DoorVec3f {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(DoorVec3f, 0x0c);

struct DoorMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(DoorMatrix34, 0x30);

struct DoorProcLink {
    u8 mByte0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mWord4{};
    u8 mByte8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(DoorProcLink, 0x0c);

f32 doorInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(estimate * estimate);
    const f32 est_half = static_cast<f32>(estimate * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * est_half;
}

bool doorSafeStringsEqual(const void* lhs, const void* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const auto* lhs_str = detail::readPtr<const u8>(lhs, 0x00);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const auto* rhs_str = detail::readPtr<const u8>(rhs, 0x00);
    if (lhs_str == rhs_str)
        return true;
    const u8 term = detail::readGlobal<u8>(kDoorEmptyCharAddr);
    for (u32 i = 0; i < kDoorMaxStrCmpLen; ++i) {
        const u8 lc = lhs_str[i];
        const u8 rc = rhs_str[i];
        if (lc != rc)
            return false;
        if (lc == term)
            return true;
    }
    return false;
}

u32 doorApproxAtan2Idx(f32 y, f32 x, f32 zero) {
    if (x == zero && y == zero)
        return 0u;
    if (!(x < zero)) {
        if (!(y < zero)) {
            if (!(x < y))
                return botw::abi::call<u32>(0x030ab9a0u, y / x);
            return 0x40000000u - botw::abi::call<u32>(0x030ab9a0u, x / y);
        }
        if (!(x < -y))
            return 0u - botw::abi::call<u32>(0x030ab9a0u, -(y / x));
        return botw::abi::call<u32>(0x030ab9a0u, -(x / y)) + 0xc0000000u;
    }
    if (!(y < zero)) {
        if (!(-x < y))
            return 0x80000000u - botw::abi::call<u32>(0x030ab9a0u, -(y / x));
        return botw::abi::call<u32>(0x030ab9a0u, -(x / y)) + 0x40000000u;
    }
    if (x > y)
        return 0xc0000000u - botw::abi::call<u32>(0x030ab9a0u, x / y);
    return botw::abi::call<u32>(0x030ab9a0u, y / x) + 0x80000000u;
}

u32 doorSampleCoreSlot() {
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    return detail::readGlobal<u32>(kDoorCoreIdxTableAddr + core_id * 4u);
}

f32 doorReadCoreScale() {
    const u32 raw_idx = doorSampleCoreSlot();
    void* holder = detail::readGlobalPtr(kDoorCoreScaleHolderAddr);
    const u32 slot = (raw_idx < 3u) ? raw_idx : 0u;
    const void* scale_ptr = detail::readPtr(holder, 0xc0 + static_cast<s32>(slot * 4u));
    return detail::readField<f32>(scale_ptr, 0x00);
}

f32 doorBiasS32ToFloat(u32 raw_val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (raw_val ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

u32 doorFloatToU32(f32 value, f32 half_range) {
    if (value < half_range)
        return static_cast<u32>(detail::floatToS32(value));
    return static_cast<u32>(detail::floatToS32(static_cast<f32>(value - half_range))) + 0x80000000u;
}

void doorCopyRawVec3(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x00, detail::readField<u32>(src, 0x00));
    detail::writeField<u32>(dst, 0x04, detail::readField<u32>(src, 0x04));
    detail::writeField<u32>(dst, 0x08, detail::readField<u32>(src, 0x08));
}

void doorNormalizeVec3(f32& vx, f32& vy, f32& vz, f32 zero, f32 half, f32 three) {
    const f32 len_sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    if (len_sq > zero) {
        const f32 inv = doorInvSqrt(len_sq, half, three);
        vx = vx * inv;
        vy = vy * inv;
        vz = vz * inv;
    }
}

void doorInitPushAnim(void* player, u32 anim_addr, f32 blend_time) {
    botw::abi::call<void>(0x02d4ad40u, player, detail::globalPtr(anim_addr), 1u, blend_time);
    const u32 zero_bits = detail::readGlobal<u32>(0x101cdb9cu);
    detail::writeField<u32>(player, 0x1ae4, zero_bits);
    detail::writeField<u32>(player, 0x1ae8, zero_bits);
    detail::writeField<u8>(player, 0x12a8, 0u);
    detail::writeField<u8>(player, 0x12a9, 0u);
    detail::writeField<u8>(player, 0x12aa, 0u);
    detail::writeField<u8>(player, 0x12ab, 0u);
}

void doorTriggerOpenAnim(void* player, u32 anim_addr, f32 blend_time) {
    botw::abi::call<void>(0x02d4ad40u, player, detail::globalPtr(anim_addr), 1u, blend_time);
    detail::writeField<u32>(player, 0x1694, detail::readField<u32>(player, 0x12ec));
    detail::writeField<u8>(player, 0x12a9, 1u);
    botw::abi::call<void>(0x02d6b514u, player);
}

} // namespace

void PlayerDoorPushOpen::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e4, detail::readField<u32>(player, 0x8e4) | 4u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 4u);

    player = detail::ptrOf(mActor);
    const void* target_name = botw::abi::call<const void*>(0x02d331b4u, player, 0u);
    const f32 blend_time = detail::readGlobal<f32>(0x101cdb98u);
    const bool matches_name = doorSafeStringsEqual(detail::addOffset(player, 0x91c), target_name);
    if (matches_name && ((detail::readField<u32>(player, 0x83c) >> 3) & 1u) == 0u) {
        doorInitPushAnim(detail::ptrOf(mActor), 0x101cdbb8u, blend_time);
    } else {
        botw::abi::call<void>(0x02d9a938u, detail::ptrOf(mActor));
        doorInitPushAnim(detail::ptrOf(mActor), 0x101cdbc0u, blend_time);
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x101cdb9cu);
    const f32 zero = detail::bitsToFloat(zero_bits);
    const u32 init_z_bits = detail::readGlobal<u32>(0x101cdba0u);
    const u32 timer_bits = detail::readGlobal<u32>(0x101cdba4u);
    const u32 blend_bits = detail::readGlobal<u32>(0x101cdb98u);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x12d8, zero_bits);
    detail::writeField<u32>(player, 0x12d4, zero_bits);
    detail::writeField<u32>(player, 0x12dc, init_z_bits);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x12fc, timer_bits);
    detail::writeField<u32>(player, 0x1304, blend_bits);
    detail::writeField<u32>(player, 0x1300, timer_bits);

    const void* body = botw::abi::call<const void*>(0x037966a8u, detail::ptrOf(mActor));
    const f32 half = detail::readGlobal<f32>(0x101cdba8u);
    const f32 three = detail::readGlobal<f32>(0x101cdbacu);

    if (body != nullptr) {
        botw::GuestLocal<DoorProcLink> door_link{};
        door_link->mByte0 = 0u;
        door_link->mWord4 = 0u;
        door_link->mByte8 = 0u;
        if (botw::abi::call<u32>(0x03172cc0u, detail::readGlobalPtr(kDoorLinkMgrAddr),
                                 door_link.ptr()) != 0u) {
            const void* door_mtx = botw::abi::call<const void*>(0x030e3a9cu, door_link.ptr());
            f32 z_x = detail::readField<f32>(door_mtx, 0x08);
            f32 z_y = detail::readField<f32>(door_mtx, 0x18);
            f32 z_z = detail::readField<f32>(door_mtx, 0x28);
            doorNormalizeVec3(z_x, z_y, z_z, zero, half, three);

            f32 x_x = detail::readField<f32>(door_mtx, 0x00);
            f32 x_y = detail::readField<f32>(door_mtx, 0x10);
            f32 x_z = detail::readField<f32>(door_mtx, 0x20);
            doorNormalizeVec3(x_x, x_y, x_z, zero, half, three);

            const f32 pos_x = detail::readField<f32>(door_mtx, 0x0c);
            const f32 pos_y = detail::readField<f32>(door_mtx, 0x1c);
            const f32 pos_z = detail::readField<f32>(door_mtx, 0x2c);

            if (botw::abi::call<u32>(0x030e0790u, door_link.ptr(), 0x2aef50f2u) != 0u) {
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12ab, 1u);
                const void* vec_zero = detail::globalPtr(kDoorVec3ZeroAddr);
                x_x = detail::readField<f32>(vec_zero, 0x00);
                x_y = detail::readField<f32>(vec_zero, 0x04);
                x_z = detail::readField<f32>(vec_zero, 0x08);
            }

            const f32 z_offset =
                detail::readGlobal<f32>(0x101e5f94u) + detail::readGlobal<f32>(0x101cdbb0u);
            const f32 x_offset = detail::readGlobal<f32>(0x101cdbb4u);
            const f32 side_x = x_x * x_offset;
            const f32 side_y = x_y * x_offset;
            const f32 side_z = x_z * x_offset;

            const f32 front_x = (pos_x + z_x * z_offset) + side_x;
            const f32 front_y = (pos_y + z_y * z_offset) + side_y;
            const f32 front_z = (pos_z + z_z * z_offset) + side_z;

            const f32 neg_z_offset = -z_offset;
            const f32 back_x = (pos_x + z_x * neg_z_offset) + side_x;
            const f32 back_y = (pos_y + z_y * neg_z_offset) + side_y;
            const f32 back_z = (pos_z + z_z * neg_z_offset) + side_z;

            player = detail::ptrOf(mActor);
            const f32 actor_x = detail::readField<f32>(player, 0x1238);
            const f32 actor_z = detail::readField<f32>(player, 0x1240);

            const f32 df_x = front_x - actor_x;
            const f32 df_z = front_z - actor_z;
            const f32 df_sq = std::fmaf(df_x, df_x, df_z * df_z);
            const f32 dist_front =
                (df_sq > zero) ? (doorInvSqrt(df_sq, half, three) * df_sq) : (zero * df_sq);

            const f32 db_x = back_x - actor_x;
            const f32 db_z = back_z - actor_z;
            const f32 db_sq = std::fmaf(db_x, db_x, db_z * db_z);
            const f32 dist_back =
                (db_sq > zero) ? (doorInvSqrt(db_sq, half, three) * db_sq) : (zero * db_sq);

            player = detail::ptrOf(mActor);
            if (dist_front < dist_back) {
                detail::writeField<f32>(player, 0x12c8, front_x);
                detail::writeField<f32>(player, 0x12cc, front_y);
                detail::writeField<f32>(player, 0x12d0, front_z);
                const u32 yaw = doorApproxAtan2Idx(-z_x, -z_z, zero);
                detail::writeField<u32>(player, 0x12ec, yaw);
            } else {
                detail::writeField<f32>(player, 0x12c8, back_x);
                detail::writeField<f32>(player, 0x12cc, back_y);
                detail::writeField<f32>(player, 0x12d0, back_z);
                const u32 yaw = doorApproxAtan2Idx(z_x, z_z, zero);
                detail::writeField<u32>(player, 0x12ec, yaw);
            }
        }
        botw::abi::call<void>(0x031f9d70u, door_link.ptr(), 2u);
    }

    botw::GuestLocal<DoorProcLink> secondary_link{};
    secondary_link->mByte0 = 0u;
    secondary_link->mWord4 = 0u;
    secondary_link->mByte8 = 0u;
    if (botw::abi::call<u32>(0x03172cc0u, detail::readGlobalPtr(kDoorLinkMgrAddr),
                             secondary_link.ptr()) != 0u) {
        if (botw::abi::call<u32>(0x030e0790u, secondary_link.ptr(), 0xfd9844a1u) != 0u)
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, 1u);
        const void* door_mtx = botw::abi::call<const void*>(0x030e3a9cu, secondary_link.ptr());
        player = detail::ptrOf(mActor);
        const u32 nx_bits = detail::readField<u32>(door_mtx, 0x08);
        const u32 ny_bits = detail::readField<u32>(door_mtx, 0x18);
        const u32 nz_bits = detail::readField<u32>(door_mtx, 0x28);
        detail::writeField<u32>(player, 0x12d4, nx_bits);
        detail::writeField<u32>(player, 0x12d8, ny_bits);
        detail::writeField<u32>(player, 0x12dc, nz_bits);
        f32 nx = detail::bitsToFloat(nx_bits);
        f32 ny = detail::bitsToFloat(ny_bits);
        f32 nz = detail::bitsToFloat(nz_bits);
        const f32 len_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
        if (len_sq > zero) {
            const f32 inv = doorInvSqrt(len_sq, half, three);
            detail::writeField<f32>(player, 0x12d4, nx * inv);
            detail::writeField<f32>(player, 0x12d8, ny * inv);
            detail::writeField<f32>(player, 0x12dc, nz * inv);
        }
    }
    botw::abi::call<void>(0x031f9d70u, secondary_link.ptr(), 2u);
}

void PlayerDoorPushOpen::calc_() {
    const f32 blend_time = detail::readGlobal<f32>(0x101cdb98u);
    const u32 zero_bits = detail::readGlobal<u32>(0x101cdb9cu);
    const f32 zero = detail::bitsToFloat(zero_bits);
    const f32 half = detail::readGlobal<f32>(0x101cdba8u);
    void* player = detail::ptrOf(mActor);

    if (detail::readField<u8>(player, 0x12a8) != 0u) {
        if (detail::readField<u8>(player, 0x12a9) != 0u) {
            botw::abi::call<void>(0x02d7a7d4u, player);
            if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) != 0u) {
                detail::setFinished(this);
            }
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        }

        botw::GuestLocal<be<u32>> cur_yaw{};
        botw::abi::call<void>(0x02d5a5d8u, player, cur_yaw.ptr());

        const f64 bias = detail::readGlobal<f64>(0x101cdbc8u);
        const f32 raw_timer = doorBiasS32ToFloat(detail::readGlobal<u32>(0x101e41dcu), bias);
        const f32 clamped_timer = (raw_timer >= 0.0f) ? raw_timer : zero;
        const f32 one_val = detail::readGlobal<f32>(0x101cdba0u);
        const f32 inv_base = one_val - detail::readGlobal<f32>(0x101e41d8u);

        (void)doorSampleCoreSlot();
        (void)doorSampleCoreSlot();
        const f32 exp_scale = doorReadCoreScale();
        const f32 turn_rate = one_val - botw::abi::call<f32>(0x0421067cu, inv_base, exp_scale);
        const f32 half_range = detail::readGlobal<f32>(0x101cdbd0u);
        const f32 max_step_f = clamped_timer * doorReadCoreScale();
        const u32 max_step = doorFloatToU32(max_step_f, half_range);
        const f32 min_step_f = detail::readGlobal<f32>(0x101cdbd4u) * doorReadCoreScale();
        const u32 min_step = doorFloatToU32(min_step_f, half_range);
        const u32 target_yaw = detail::readField<u32>(detail::ptrOf(mActor), 0x12ec);
        const u32 turned = botw::abi::call<u32>(0x037cd708u, cur_yaw.ptr(), target_yaw, max_step,
                                                min_step, turn_rate) &
                           0xffu;

        botw::GuestLocal<detail::LocalStorage<0x24u>> rot33{};
        botw::abi::call<void>(0x02650b90u, rot33.ptr(), 0u, static_cast<u32>(*cur_yaw), 0u);
        botw::GuestLocal<DoorMatrix34> mtx34{};
        player = detail::ptrOf(mActor);
        doorCopyRawVec3(detail::fieldPtr(mtx34.ptr(), 0x00), detail::fieldPtr(rot33.ptr(), 0x00));
        detail::writeField<u32>(mtx34.ptr(), 0x0c, detail::readField<u32>(player, 0x1238));
        doorCopyRawVec3(detail::fieldPtr(mtx34.ptr(), 0x10), detail::fieldPtr(rot33.ptr(), 0x0c));
        detail::writeField<u32>(mtx34.ptr(), 0x1c, detail::readField<u32>(player, 0x123c));
        doorCopyRawVec3(detail::fieldPtr(mtx34.ptr(), 0x20), detail::fieldPtr(rot33.ptr(), 0x18));
        detail::writeField<u32>(mtx34.ptr(), 0x2c, detail::readField<u32>(player, 0x1240));
        botw::abi::call<void>(0x03c6fe5cu, mtx34.ptr(), detail::fieldPtr(player, 0x1568));

        const f32 time_limit = detail::readGlobal<f32>(0x101cdbd8u);
        player = detail::ptrOf(mActor);
        if (!(detail::readField<f32>(player, 0x12fc) > time_limit)) {
            botw::GuestLocal<be<u32>> ang_now{};
            botw::abi::call<void>(0x02d5a5d8u, player, ang_now.ptr());
            player = detail::ptrOf(mActor);
            const u32 ang_diff =
                (detail::readField<u32>(player, 0x12ec) - static_cast<u32>(*ang_now)) &
                detail::readGlobal<u32>(kDoorAngleMaskAddr);
            botw::GuestLocal<be<u32>> diff_local(ang_diff);
            botw::abi::call<void>(0x02d6852cu, player, diff_local.ptr());
            if (botw::abi::call<u32>(0x02d95cc8u, detail::ptrOf(mActor)) != 0u) {
                botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                return;
            }
        } else {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(player, 0x12fc));
            if (turned == 0u || botw::abi::call<u32>(0x02d95cc8u, detail::ptrOf(mActor)) != 0u) {
                botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                return;
            }
        }

        botw::GuestLocal<be<u32>> query_key(0x01800005u);
        if (botw::abi::call<u32>(0x03172e00u, detail::readGlobalPtr(kDoorLinkMgrAddr),
                                 query_key.ptr()) == 0u) {
            detail::setFailed(this);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        }
        botw::GuestLocal<be<u32>> clear_key(0x01800005u);
        botw::abi::call<void>(0x03172a24u, detail::readGlobalPtr(kDoorLinkMgrAddr), clear_key.ptr(),
                              0u);

        player = detail::ptrOf(mActor);
        f32 fwd_x = detail::readField<f32>(player, 0x1570);
        f32 fwd_y = detail::readField<f32>(player, 0x1580);
        f32 fwd_z = detail::readField<f32>(player, 0x1590);
        const f32 len_sq = std::fmaf(fwd_z, fwd_z, std::fmaf(fwd_x, fwd_x, fwd_y * fwd_y));
        if (len_sq > zero) {
            const f32 inv = doorInvSqrt(len_sq, half, detail::readGlobal<f32>(0x101cdbacu));
            fwd_x = fwd_x * inv;
            fwd_y = fwd_y * inv;
            fwd_z = fwd_z * inv;
        }
        const f32 dot_xy = (fwd_x * detail::readField<f32>(player, 0x12d4)) +
                           (fwd_y * detail::readField<f32>(player, 0x12d8));
        const f32 dot = std::fmaf(fwd_z, detail::readField<f32>(player, 0x12dc), dot_xy);
        const bool is_back = dot < zero;

        if (detail::readField<u8>(player, 0x12ab) != 0u) {
            doorTriggerOpenAnim(detail::ptrOf(mActor), 0x101cdc10u, blend_time);
        } else if (detail::readField<u8>(player, 0x12aa) != 0u) {
            doorTriggerOpenAnim(detail::ptrOf(mActor), is_back ? 0x101cdc20u : 0x101cdc30u,
                                blend_time);
        } else {
            doorTriggerOpenAnim(detail::ptrOf(mActor), is_back ? 0x101cdbf0u : 0x101cdc00u,
                                blend_time);
        }
        return;
    }

    const void* cur_as =
        botw::abi::call<const void*>(0x0370e458u, detail::readPtr(player, 0x394), 0u, 0u);
    botw::GuestLocal<DoorSafeString> wait_name{};
    wait_name->mStrPtr = 0x101cdbe0u;
    wait_name->mVtable = kDoorSafeStringVtable;
    if (!doorSafeStringsEqual(cur_as, wait_name.ptr())) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cdbe0u),
                              1u, blend_time);
    }

    player = detail::ptrOf(mActor);
    const f32 dx = detail::readField<f32>(player, 0x12c8) - detail::readField<f32>(player, 0x1238);
    const f32 dz = detail::readField<f32>(player, 0x12d0) - detail::readField<f32>(player, 0x1240);
    const u32 target_yaw = doorApproxAtan2Idx(dx, dz, zero);

    void* as_ctrl = detail::readPtr(player, 0x394);
    botw::GuestLocal<be<u32>> cur_yaw{};
    botw::abi::call<void>(0x02d5a5d8u, player, cur_yaw.ptr());
    const u32 ang_diff =
        (target_yaw - static_cast<u32>(*cur_yaw)) & detail::readGlobal<u32>(kDoorAngleMaskAddr);
    botw::GuestLocal<be<u32>> diff_local(ang_diff);
    const u32 signed_idx = botw::abi::call<u32>(0x037cd5acu, diff_local.ptr());
    const f32 angle_deg = doorBiasS32ToFloat(signed_idx, detail::readGlobal<f64>(0x101cdbc8u));
    const f32 blend_ratio = angle_deg * detail::readGlobal<f32>(0x1058039cu);
    botw::abi::call<void>(0x03713060u, as_ctrl, 6u, 0u, blend_ratio);

    botw::abi::call<void>(0x037130a8u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 1u, 0u,
                          detail::readGlobal<f32>(0x101cdbdcu));
    const void* speed_info =
        botw::abi::call<const void*>(0x0370edecu, detail::readPtr(detail::ptrOf(mActor), 0x394));
    botw::abi::call<void>(0x02d68564u, detail::ptrOf(mActor),
                          detail::readField<f32>(speed_info, 0x04));
    detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, target_yaw);

    const void* move_vel =
        botw::abi::call<const void*>(0x0370eda4u, detail::readPtr(detail::ptrOf(mActor), 0x394));
    const f32 vx = detail::readField<f32>(move_vel, 0x00);
    const f32 vz = detail::readField<f32>(move_vel, 0x08);
    const f32 vel_sq = std::fmaf(vx, vx, vz * vz);
    const f32 speed =
        (vel_sq > zero) ? (doorInvSqrt(vel_sq, half, detail::readGlobal<f32>(0x101cdbacu)) * vel_sq)
                        : (zero * vel_sq);

    player = detail::ptrOf(mActor);
    detail::writeField<f32>(player, 0x1ae4, speed);
    detail::writeField<f32>(player, 0x1ae8, speed);

    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
    const f32 dist =
        (dist_sq > zero)
            ? (doorInvSqrt(dist_sq, half, detail::readGlobal<f32>(0x101cdbacu)) * dist_sq)
            : (zero * dist_sq);

    player = detail::ptrOf(mActor);
    if (dist < detail::readField<f32>(player, 0x1ae4)) {
        detail::writeField<u32>(player, 0x1ae4, zero_bits);
        detail::writeField<u32>(player, 0x1ae8, zero_bits);
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cdbe8u),
                              1u, blend_time);
        const u32 timer_bits = detail::readGlobal<u32>(0x101cdba4u);
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x12fc, timer_bits);
        detail::writeField<u32>(player, 0x1300, timer_bits);
        detail::writeField<u32>(player, 0x1304, detail::readGlobal<u32>(0x101cdb98u));
        void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (body != nullptr)
            botw::abi::call<void>(0x0344b8e4u, body,
                                  detail::fieldPtr(detail::ptrOf(mActor), 0x12c8));
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
        player = detail::ptrOf(mActor);
    }

    if (detail::readField<f32>(player, 0x12fc) > detail::readGlobal<f32>(0x101cdbd8u)) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(player, 0x12fc));
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    } else {
        detail::setFailed(this);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    }
}

BOTW_EXPORT(0x02c87230, &PlayerDoorPushOpen::enter_);
BOTW_EXPORT(0x02c87c84, &PlayerDoorPushOpen::calc_);
bool PlayerDoorPushOpen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fee8u, 0x10490f8cu, 0x101cdb88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cdb78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cdb68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cdb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cdb48u>>(type);
}

BOTW_EXPORT(0x02c88a6c, &PlayerDoorPushOpen::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c88bac, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c871cc,
            &constructActionWithPad<PlayerDoorPushOpen, 0x101cdc48u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
