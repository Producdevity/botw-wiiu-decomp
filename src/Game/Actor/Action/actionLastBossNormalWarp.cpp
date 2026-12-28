// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossNormalWarp.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

namespace {

struct NormalWarpActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(NormalWarpActorRef, 0x0c);

struct NormalWarpVec3Bits {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(NormalWarpVec3Bits, 0x0c);

inline f32 normalWarpInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * 0.5);
    return -std::fmaf(est_sq, x, -3.0f) * half_est;
}

inline f32 bitsToF32(u32 bits) { return std::bit_cast<f32>(bits); }

inline void copyVec3Bits(void* dst, const void* src) {
    const auto* s = static_cast<const u8*>(src);
    auto* d = static_cast<u8*>(dst);
    std::memcpy(d + 0x0, s + 0x0, sizeof(be<u32>));
    std::memcpy(d + 0x4, s + 0x4, sizeof(be<u32>));
    std::memcpy(d + 0x8, s + 0x8, sizeof(be<u32>));
}

inline NormalWarpVec3Bits mulMtx33Vec3(const std::array<be<u32>, 9>& m, f32 vx, f32 vy, f32 vz) {
    const f32 m00 = bitsToF32(static_cast<u32>(m[0]));
    const f32 m01 = bitsToF32(static_cast<u32>(m[1]));
    const f32 m02 = bitsToF32(static_cast<u32>(m[2]));
    const f32 m10 = bitsToF32(static_cast<u32>(m[3]));
    const f32 m11 = bitsToF32(static_cast<u32>(m[4]));
    const f32 m12 = bitsToF32(static_cast<u32>(m[5]));
    const f32 m20 = bitsToF32(static_cast<u32>(m[6]));
    const f32 m21 = bitsToF32(static_cast<u32>(m[7]));
    const f32 m22 = bitsToF32(static_cast<u32>(m[8]));
    NormalWarpVec3Bits out;
    out.x = std::bit_cast<u32>(std::fmaf(m02, vz, std::fmaf(m00, vx, m01 * vy)));
    out.y = std::bit_cast<u32>(std::fmaf(m12, vz, std::fmaf(m10, vx, m11 * vy)));
    out.z = std::bit_cast<u32>(std::fmaf(m22, vz, std::fmaf(m20, vx, m21 * vy)));
    return out;
}

inline void addVec3InPlace(NormalWarpVec3Bits& dst, const NormalWarpVec3Bits& rhs) {
    dst.x =
        std::bit_cast<u32>(bitsToF32(static_cast<u32>(dst.x)) + bitsToF32(static_cast<u32>(rhs.x)));
    dst.y =
        std::bit_cast<u32>(bitsToF32(static_cast<u32>(dst.y)) + bitsToF32(static_cast<u32>(rhs.y)));
    dst.z =
        std::bit_cast<u32>(bitsToF32(static_cast<u32>(dst.z)) + bitsToF32(static_cast<u32>(rhs.z)));
}

inline void addNormalWarpLayer(void* query_sub, u32 layer) {
    botw::GuestLocal<be<u32>> bit_arg(layer);
    const u32 mask = botw::abi::call<u32>(0x0332ec0cu, bit_arg.ptr());
    botw::GuestLocal<be<u32>> word_arg(layer);
    const u32 word_idx = botw::abi::call<u32>(0x0332ebe4u, word_arg.ptr());
    const s32 set_off = 0x0c + (word_idx < 2u ? static_cast<s32>(word_idx * 4u) : 0);
    detail::writeField<u32>(query_sub, set_off, detail::readField<u32>(query_sub, set_off) | mask);
    const s32 clr_off = 0x14 + (word_idx < 2u ? static_cast<s32>(word_idx * 4u) : 0);
    detail::writeField<u32>(query_sub, clr_off, detail::readField<u32>(query_sub, clr_off) & ~mask);
}

inline void disableNormalWarpLayer(void* controller, s32 layer) {
    botw::GuestLocal<be<s32>> layer_arg(layer);
    botw::abi::call<void>(0x034c0d48u, controller, layer_arg.ptr());
}

inline void* dynamicCastAtE8(void* obj, u32 guard_addr, u32 slot_addr, u32 name_addr) {
#if BOTW_GUEST_LAYOUT
    auto* guard = detail::globalPtr<be<u32>>(guard_addr);
    auto* slot = detail::globalPtr<be<u32>>(slot_addr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *slot = name_addr;
    }
    if (obj != nullptr && detail::vcallAt<u32>(obj, 0xe8, 0x0c, slot) != 0u)
        return obj;
    return nullptr;
#else
    (void)obj;
    (void)guard_addr;
    (void)slot_addr;
    (void)name_addr;
    return nullptr;
#endif
}

} // namespace

void LastBossNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr)
        return;

    void* actor = detail::ptrOf(mActor);
    void* controller = detail::readPtr(actor, 0x3a0);
    if (controller != nullptr) {
        if (detail::readField<u8>(detail::ptrOf(mDisableAirWallHit_s), 0) != 0u) {
            disableNormalWarpLayer(controller, 7);
            if (void* sub50 = detail::readPtr(controller, 0x50)) {
                botw::GuestLocal<NormalWarpActorRef> ref;
                ref->mFlag0 = 0u;
                ref->mActor = nullptr;
                ref->mFlag8 = 0u;

                void* link = botw::abi::call<void*>(0x02b62ba8u);
                if (detail::readField<s32>(link, 0x4) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
                } else {
                    void* pool = detail::readPtr(link, 0x0);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, pool);
                    void* target =
                        botw::abi::call<void*>(0x0378d8dcu, pool, detail::readField<u32>(link, 0x4),
                                               detail::readField<u8>(link, 0x8));
                    if (target != nullptr) {
                        target = dynamicCastAtE8(target, 0x10485cd8u, 0x10485cdcu, 0x10077ac0u);
                        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }

                if (detail::readPtr(ref.ptr(), 0x4) != nullptr) {
                    if (void* dst = botw::abi::call<void*>(0x030e2cb4u, ref.ptr(), 0u))
                        botw::abi::call<void>(0x034c45f8u, controller, dst, 0u);
                }
                botw::abi::call<void>(0x0344bac4u, sub50);
                botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
            }
        }

        if (detail::readField<u8>(detail::ptrOf(mDisableGroundHit_s), 0) != 0u) {
            disableNormalWarpLayer(controller, 8);
            disableNormalWarpLayer(controller, 16);
        }

        static constexpr std::array<s32, 9> kDisabledLayers = {2, 10, 9, 4, 13, 3, 0, 1, 5};
        for (s32 layer : kDisabledLayers)
            disableNormalWarpLayer(controller, layer);
    }

    botw::abi::call<void>(0x0344f0b8u, body, 0u);
    botw::abi::call<void>(0x03448a68u, body, 0u);
    botw::abi::call<void>(0x0344e9e0u, body, 0u);
    botw::abi::call<void>(0x02c1a5fcu, detail::ptrOf(mActor));

    const f32 warp_time_first = static_cast<f32>(*detail::ptrOf(mWarpTime_s));
    const u32 rand_u32 = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    const f32 rand_unit =
        bitsToF32((rand_u32 >> 9) | 0x3f800000u) - detail::readGlobal<f32>(0x10077b14u);
    const f32 warp_time_second = static_cast<f32>(*detail::ptrOf(mWarpTime_s));
    const f32 total_time = std::fmaf(rand_unit, warp_time_first, warp_time_second);
    const f32 zero = detail::readGlobal<f32>(0x10077b10u);
    const f32 neg_one = detail::readGlobal<f32>(0x10077b44u);
    mWarpTimerInit = zero;
    mTimer84 = neg_one;
    mWarpTimer = total_time;
    mTimer7c = total_time;
    mTimer80 = total_time;

    void* boss = dynamicCastAtE8(detail::ptrOf(mActor), 0x10488f34u, 0x10488f38u, 0x10077b00u);
    botw::GuestLocal<NormalWarpVec3Bits> target_pos;
    copyVec3Bits(target_pos.ptr(), detail::globalPtr(0x10549dd0u));
    mFlag5a = 0u;
    mFlag58 = 0u;
    if (boss != nullptr) {
        copyVec3Bits(target_pos.ptr(), detail::fieldPtr(boss, 0xe94));
    } else {
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), target_pos.ptr());
    }

    std::array<be<u32>, 9> mtx33{};
    void* world_mgr = detail::readPtr(detail::readGlobalPtr(0x1047c3d8u), 0xf0);
    if (world_mgr != nullptr) {
        const u32 handle = botw::abi::call<u32>(0x034d3e94u, world_mgr, 0u);
        botw::GuestLocal<be<u32>> handle_arg(handle);
        botw::GuestLocal<std::array<be<u32>, 12>> mtx_out;
        botw::abi::call<void>(0x034d3b80u, mtx_out.ptr(), world_mgr, handle_arg.ptr(),
                              detail::globalPtr(0x10549864u));
        mtx33[0] = (*mtx_out)[0];
        mtx33[1] = (*mtx_out)[1];
        mtx33[2] = (*mtx_out)[2];
        mtx33[3] = (*mtx_out)[4];
        mtx33[4] = (*mtx_out)[5];
        mtx33[5] = (*mtx_out)[6];
        mtx33[6] = (*mtx_out)[8];
        mtx33[7] = (*mtx_out)[9];
        mtx33[8] = (*mtx_out)[10];
    }

    const void* chase_dist_ptr = detail::ptrOf(mChaseDist_s);
    const f32 cd_x = bitsToF32(detail::readField<u32>(chase_dist_ptr, 0x0));
    const f32 cd_y = bitsToF32(detail::readField<u32>(chase_dist_ptr, 0x4));
    const f32 cd_z = bitsToF32(detail::readField<u32>(chase_dist_ptr, 0x8));
    const void* chase_off_ptr = detail::ptrOf(mChaseDistOffset_s);
    const f32 co_x = bitsToF32(detail::readField<u32>(chase_off_ptr, 0x0));
    const f32 co_y = bitsToF32(detail::readField<u32>(chase_off_ptr, 0x4));
    const f32 co_z = bitsToF32(detail::readField<u32>(chase_off_ptr, 0x8));

    botw::GuestLocal<NormalWarpVec3Bits> corner_ppp(mulMtx33Vec3(mtx33, cd_x, cd_y, cd_z));
    botw::GuestLocal<NormalWarpVec3Bits> corner_nnn(mulMtx33Vec3(mtx33, -cd_x, -cd_y, -cd_z));
    botw::GuestLocal<NormalWarpVec3Bits> corner_pnp(mulMtx33Vec3(mtx33, cd_x, -cd_y, cd_z));
    botw::GuestLocal<NormalWarpVec3Bits> corner_npn(mulMtx33Vec3(mtx33, -cd_x, cd_y, -cd_z));
    NormalWarpVec3Bits offset_rot = mulMtx33Vec3(mtx33, co_x, co_y, co_z);

    NormalWarpVec3Bits center = *target_pos;
    addVec3InPlace(center, offset_rot);
    addVec3InPlace(*corner_nnn, center);
    addVec3InPlace(*corner_ppp, center);
    addVec3InPlace(*corner_pnp, center);
    addVec3InPlace(*corner_npn, center);

    const void* target_d_ptr = detail::ptrOf(mTargetPos_d);
    copyVec3Bits(&mWarpBasePos, target_d_ptr);
    copyVec3Bits(&mSavedTargetPos, target_d_ptr);
    if (detail::readField<u8>(detail::ptrOf(mIsChasePlayer_s), 0) == 0u) {
        const void* cur_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(&mWarpBasePos, 0x0, detail::readField<u32>(cur_actor, 0x204));
        detail::writeField<u32>(&mWarpBasePos, 0x4, detail::readField<u32>(cur_actor, 0x214));
        detail::writeField<u32>(&mWarpBasePos, 0x8, detail::readField<u32>(cur_actor, 0x224));
    }
    copyVec3Bits(&mOffsetVec, detail::globalPtr(0x10549dd0u));

    const f32 half = detail::readGlobal<f32>(0x10077b1cu);
    if (detail::readField<u8>(detail::ptrOf(mIsReturnHome_d), 0) != 0u) {
        mFlag58 = 1u;
        if (detail::readField<u8>(detail::ptrOf(mIsEscapeFromPlayer_s), 0) != 0u) {
            f32 dx = bitsToF32(static_cast<u32>(target_pos->x)) - static_cast<f32>(mWarpBasePos.x);
            f32 dz = bitsToF32(static_cast<u32>(target_pos->z)) - static_cast<f32>(mWarpBasePos.z);
            const f32 len_sq = std::fmaf(dx, dx, dz * dz);
            if (len_sq > zero) {
                const f32 inv = normalWarpInvSqrt(len_sq);
                dx *= inv;
                dz *= inv;
            }
            const f32 k_pos = detail::readGlobal<f32>(0x10077b48u);
            const f32 k_neg = detail::readGlobal<f32>(0x10077b4cu);
            const f32 k_y = detail::readGlobal<f32>(0x10077b50u);
            const f32 sx = dx >= 0.0f ? k_pos : k_neg;
            const f32 sz = dz >= 0.0f ? k_pos : k_neg;
            const void* cd2 = detail::ptrOf(mChaseDist_s);
            const f32 lx = bitsToF32(detail::readField<u32>(cd2, 0x0)) * sx;
            const f32 ly = bitsToF32(detail::readField<u32>(cd2, 0x4)) * k_y;
            const f32 lz = bitsToF32(detail::readField<u32>(cd2, 0x8)) * sz;
            NormalWarpVec3Bits rel = mulMtx33Vec3(mtx33, lx, ly, lz);
            NormalWarpVec3Bits base = *target_pos;
            addVec3InPlace(base, rel);
            copyVec3Bits(&mWarpBasePos, &base);
        } else {
            NormalWarpVec3Bits home_off;
            copyVec3Bits(&home_off, detail::ptrOf(mHomePosOffset_s));
            NormalWarpVec3Bits base = *target_pos;
            addVec3InPlace(base, home_off);
            copyVec3Bits(&mWarpBasePos, &base);
        }
    }

    botw::GuestLocal<u8> need_ground(1u);
    if (static_cast<u8>(mFlag58) == 0u) {
        botw::GuestLocal<std::array<NormalWarpVec3Bits, 8>> candidates;
        botw::abi::call<void>(0x0420cbd8u, candidates.ptr(), 8u, 12u, 0x022d8288u);
        const f32 rad0 = static_cast<f32>(*detail::ptrOf(mCheckShapeRadius_s)) * half;
        botw::abi::call<void>(0x022d2fd4u, this, candidates.ptr(), rad0);

        botw::GuestLocal<NormalWarpVec3Bits> start_pos;
        copyVec3Bits(start_pos.ptr(), &mWarpBasePos);
        botw::GuestLocal<be<s32>> best_idx(-1);
        botw::GuestLocal<be<s32>> fallback_idx(-1);
        botw::GuestLocal<be<f32>> best_dist(zero);
        botw::GuestLocal<be<f32>> fallback_dist(zero);
        botw::abi::call<void>(0x022d3ca0u, this, need_ground.ptr(), best_idx.ptr(),
                              fallback_idx.ptr(), best_dist.ptr(), fallback_dist.ptr(),
                              start_pos.ptr(), corner_ppp.ptr(), corner_nnn.ptr(), corner_pnp.ptr(),
                              corner_npn.ptr(), zero);

        const f32 check_rad = static_cast<f32>(*detail::ptrOf(mCheckShapeRadius_s));
        bool found_candidate = static_cast<f32>(*best_dist) > check_rad;
        if (!found_candidate) {
            const f32 rad1 = check_rad * detail::readGlobal<f32>(0x10077b54u);
            botw::abi::call<void>(0x022d2fd4u, this, candidates.ptr(), rad1);
            botw::abi::call<void>(0x022d3ca0u, this, need_ground.ptr(), best_idx.ptr(),
                                  fallback_idx.ptr(), best_dist.ptr(), fallback_dist.ptr(),
                                  start_pos.ptr(), corner_ppp.ptr(), corner_nnn.ptr(),
                                  corner_pnp.ptr(), corner_npn.ptr(), zero);
            const f32 check_rad2 = static_cast<f32>(*detail::ptrOf(mCheckShapeRadius_s));
            if (static_cast<f32>(*best_dist) > check_rad2) {
                found_candidate = true;
            } else {
                *best_idx = -1;
                const void* cur_actor = detail::ptrOf(mActor);
                mOffsetVec.x =
                    detail::readField<f32>(cur_actor, 0x204) - static_cast<f32>(mWarpBasePos.x);
                mOffsetVec.y =
                    detail::readField<f32>(cur_actor, 0x214) - static_cast<f32>(mWarpBasePos.y);
                mOffsetVec.z =
                    detail::readField<f32>(cur_actor, 0x224) - static_cast<f32>(mWarpBasePos.z);
            }
        }

        if (found_candidate && static_cast<s32>(*best_idx) >= 0) {
            s32 chosen = static_cast<s32>(*best_idx);
            const f32 thresh =
                static_cast<f32>(*fallback_dist) * detail::readGlobal<f32>(0x10077b58u);
            if (!(static_cast<f32>(*best_dist) > thresh)) {
                const u32 r = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
                const s32 pct = static_cast<s32>((static_cast<u64>(r) * 100ull) >> 32);
                if (pct >= 80 && static_cast<s32>(*fallback_idx) >= 0)
                    chosen = static_cast<s32>(*fallback_idx);
            }
            const u32 idx = static_cast<u32>(chosen) < 8u ? static_cast<u32>(chosen) : 0u;
            copyVec3Bits(&mOffsetVec, &(*candidates)[idx]);
            if (detail::vcallAt<u32>(this, 0x0c, 0x104) != 0u) {
                mOffsetVec.y = detail::vcallAt<f32>(this, 0x0c, 0x10c);
            }
        }
    }

    botw::GuestLocal<NormalWarpVec3Bits> warp_pos;
    copyVec3Bits(warp_pos.ptr(), &mOffsetVec);
    NormalWarpVec3Bits warp_base;
    copyVec3Bits(&warp_base, &mWarpBasePos);
    addVec3InPlace(*warp_pos, warp_base);

    if (detail::readField<u8>(detail::ptrOf(mDisableGroundHit_s), 0) == 0u) {
        const f32 cast_radius = static_cast<f32>(*detail::ptrOf(mCheckShapeRadius_s)) - half;
        botw::GuestLocal<std::array<u8, 0x48>> query1;
        botw::GuestLocal<be<s32>> type_a(13);
        botw::GuestLocal<be<s32>> type_b(15);
        botw::abi::call<void>(0x034d1b60u, query1.ptr(), type_a.ptr(), type_b.ptr(), 0u, 0x80u, 0u,
                              detail::globalPtr(0x10549dd0u), detail::globalPtr(0x10549fecu), 0u,
                              cast_radius);
        void* query1_sub = detail::readPtr(query1.ptr(), 0x04);
        addNormalWarpLayer(query1_sub, 0u);
        addNormalWarpLayer(query1_sub, 8u);
        addNormalWarpLayer(query1_sub, 2u);
        addNormalWarpLayer(query1_sub, 7u);

        const f32 y_lift = cast_radius + detail::readGlobal<f32>(0x10077b14u);
        const void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<NormalWarpVec3Bits> cast_end1;
        cast_end1->x = detail::readField<u32>(cur_actor, 0x204);
        cast_end1->y = std::bit_cast<u32>(detail::readField<f32>(cur_actor, 0x214) + y_lift);
        cast_end1->z = detail::readField<u32>(cur_actor, 0x224);

        botw::GuestLocal<NormalWarpVec3Bits> cast_start1;
        cast_start1->x = warp_pos->x;
        cast_start1->y = std::bit_cast<u32>(bitsToF32(static_cast<u32>(warp_pos->y)) + y_lift);
        cast_start1->z = warp_pos->z;

        botw::abi::call<void>(0x034d0170u, query1.ptr(), cast_end1.ptr(), cast_start1.ptr());
        if (detail::vcallAt<u32>(query1.ptr(), 0x3c, 0x1c, 1u) != 0u) {
            const u32 list = detail::readField<u32>(query1_sub, 0x08);
            void* point_buf = detail::fieldPtr(query1_sub, 0x34);
            botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> iter;
            botw::abi::call<void>(0x034cefacu, iter.ptr(), point_buf, list);
            iter->mVtable = detail::globalPtr<const void>(0x102ccd20u);

            botw::GuestLocal<NormalWarpVec3Bits> hit_pos;
            botw::abi::call<void>(0x034c991cu, iter.ptr(), hit_pos.ptr(), query1.ptr());
            f32 dx =
                bitsToF32(static_cast<u32>(hit_pos->x)) - bitsToF32(static_cast<u32>(cast_end1->x));
            f32 dy =
                bitsToF32(static_cast<u32>(hit_pos->y)) - bitsToF32(static_cast<u32>(cast_end1->y));
            f32 dz =
                bitsToF32(static_cast<u32>(hit_pos->z)) - bitsToF32(static_cast<u32>(cast_end1->z));
            const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            f32 dist = len_sq;
            if (len_sq > zero) {
                const f32 inv = normalWarpInvSqrt(len_sq);
                dx *= inv;
                dy *= inv;
                dz *= inv;
                dist = len_sq * inv;
            }
            if (!(dist < cast_radius)) {
                const f32 back = dist - cast_radius;
                const f32 nx = bitsToF32(static_cast<u32>(cast_end1->x)) + dx * back;
                const f32 ny = bitsToF32(static_cast<u32>(cast_end1->y)) + dy * back;
                const f32 nz = bitsToF32(static_cast<u32>(cast_end1->z)) + dz * back;
                warp_pos->x = std::bit_cast<u32>(nx);
                warp_pos->y = std::bit_cast<u32>(ny - y_lift);
                warp_pos->z = std::bit_cast<u32>(nz);
            }
        }

        if (detail::vcallAt<u32>(this, 0x0c, 0x104) != 0u) {
            botw::GuestLocal<std::array<u8, 0x48>> query2;
            botw::GuestLocal<be<s32>> type2_a(13);
            botw::GuestLocal<be<s32>> type2_b(15);
            botw::abi::call<void>(0x034d1b60u, query2.ptr(), type2_a.ptr(), type2_b.ptr(), 0u,
                                  0x80u, 0u, detail::globalPtr(0x10549dd0u),
                                  detail::globalPtr(0x10549fecu), 0u, cast_radius);
            void* query2_sub = detail::readPtr(query2.ptr(), 0x04);
            addNormalWarpLayer(query2_sub, 0u);
            addNormalWarpLayer(query2_sub, 8u);
            addNormalWarpLayer(query2_sub, 2u);
            addNormalWarpLayer(query2_sub, 7u);

            const f32 ray_up = cast_radius + detail::readGlobal<f32>(0x10077b20u);
            const f32 ray_len = cast_radius + detail::readGlobal<f32>(0x10077b24u);
            botw::GuestLocal<NormalWarpVec3Bits> cast_start2;
            cast_start2->x = warp_pos->x;
            cast_start2->y = std::bit_cast<u32>(bitsToF32(static_cast<u32>(warp_pos->y)) + ray_up);
            cast_start2->z = warp_pos->z;

            botw::GuestLocal<NormalWarpVec3Bits> down_dir;
            down_dir->x = detail::readGlobal<u32>(0x10549de8u) ^ 0x80000000u;
            down_dir->y = detail::readGlobal<u32>(0x10549decu) ^ 0x80000000u;
            down_dir->z = detail::readGlobal<u32>(0x10549df0u) ^ 0x80000000u;

            botw::abi::call<void>(0x034d01f8u, query2.ptr(), cast_start2.ptr(), down_dir.ptr(),
                                  ray_len);
            if (detail::vcallAt<u32>(query2.ptr(), 0x3c, 0x1c, 1u) != 0u) {
                const u32 list = detail::readField<u32>(query2_sub, 0x08);
                void* point_buf = detail::fieldPtr(query2_sub, 0x34);

                botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> init_it;
                botw::abi::call<void>(0x034cefacu, init_it.ptr(), point_buf, list);
                init_it->mVtable = detail::globalPtr<const void>(0x102ccd20u);

                botw::GuestLocal<NormalWarpVec3Bits> contact_pos;
                botw::abi::call<void>(0x034c99ccu, init_it.ptr(), contact_pos.ptr(), 1u);

                botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> it;
                botw::abi::call<void>(0x034cefacu, it.ptr(), point_buf, list);
                it->mVtable = detail::globalPtr<const void>(0x102ccd20u);

                f32 best_y = bitsToF32(static_cast<u32>(warp_pos->y));
                botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> end;
                botw::abi::call<void>(0x034cf0b4u, end.ptr(), point_buf, list, 1u);
                end->mVtable = detail::globalPtr<const void>(0x102ccd20u);

                while (it->mPoint != end->mPoint) {
                    botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> cur_it;
                    botw::abi::call<void>(0x034cefacu, cur_it.ptr(), point_buf, list);
                    cur_it->mVtable = detail::globalPtr<const void>(0x102ccd20u);
                    botw::abi::call<void>(0x034c99ccu, cur_it.ptr(), contact_pos.ptr(), 1u);

                    const f32 cy = bitsToF32(static_cast<u32>(contact_pos->y));
                    if (!(best_y > cy)) {
                        best_y = cy;
                        copyVec3Bits(warp_pos.ptr(), contact_pos.ptr());
                    }

                    auto* cur = detail::ptrOf(it->mPoint);
                    auto* sentinel = detail::ptrOf(it->mPointsEnd);
                    do {
                        ++cur;
                        if (cur == sentinel)
                            break;
                    } while ((detail::ptrOf(*cur)->mFlags &
                              ksys::phys::ContactPoint::kFlag_Disabled) != 0);
                    it->mPoint = cur;

                    botw::abi::call<void>(0x034cf0b4u, end.ptr(), point_buf, list, 1u);
                    end->mVtable = detail::globalPtr<const void>(0x102ccd20u);
                }

                warp_pos->y = std::bit_cast<u32>(best_y - detail::readGlobal<f32>(0x10077b30u));
            }
            botw::abi::call<void>(0x034d1dd0u, query2.ptr(), 2u);
        }
        botw::abi::call<void>(0x034d1dd0u, query1.ptr(), 2u);
    }

    if (static_cast<u8>(mFlag58) == 0u) {
        if (botw::abi::call<u32>(0x022d4280u, this) == 0u) {
            mFlag59 = 1u;
            return;
        }
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, target_pos.ptr(), &mWarpBasePos);
        if (dist < detail::readGlobal<f32>(0x10077b5cu) && static_cast<u8>(*need_ground) == 0u) {
            botw::abi::call<void>(0x0344b8e4u, body, &mWarpBasePos);
            mFlag59 = 1u;
            return;
        }
        copyVec3Bits(&mSavedTargetPos, &mWarpBasePos);
        mFlag58 = 1u;
        botw::GuestLocal<NormalWarpVec3Bits> final_pos;
        copyVec3Bits(final_pos.ptr(), target_pos.ptr());
        NormalWarpVec3Bits home_off;
        copyVec3Bits(&home_off, detail::ptrOf(mHomePosOffset_s));
        addVec3InPlace(*final_pos, home_off);
        botw::abi::call<void>(0x0344b8e4u, body, final_pos.ptr());
        mFlag59 = 1u;
        return;
    }

    copyVec3Bits(&mWarpBasePos, warp_pos.ptr());
    mFlag59 = 1u;
}

void LastBossNormalWarp::loadParams_() {
    getStaticParam(&mOffsetLength_s, "OffsetLength");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mCheckShapeRadius_s, "CheckShapeRadius");
    getStaticParam(&mIsUseChangePos_s, "IsUseChangePos");
    getStaticParam(&mIsEscapeFromPlayer_s, "IsEscapeFromPlayer");
    getStaticParam(&mIsWarpAtGround_s, "IsWarpAtGround");
    getStaticParam(&mIsChasePlayer_s, "IsChasePlayer");
    getStaticParam(&mDisableGroundHit_s, "DisableGroundHit");
    getStaticParam(&mDisableAirWallHit_s, "DisableAirWallHit");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getStaticParam(&mHomePosOffset_s, "HomePosOffset");
    getDynamicParam(&mIsReturnHome_d, "IsReturnHome");
    getDynamicParam(&mIsForceWarp_d, "IsForceWarp");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsKeepDisableDraw_d, "IsKeepDisableDraw");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossNormalWarp::init_(sead::Heap* heap) { return true; }

bool LastBossNormalWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898f0u, 0x104898ecu, 0x10077ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077a90u>>(type);
}

BOTW_EXPORT(0x022d42b0, &LastBossNormalWarp::enter_);
BOTW_EXPORT(0x022d78fc, &LastBossNormalWarp::loadParams_);

BOTW_EXPORT(0x022d2fcc, &LastBossNormalWarp::init_);
BOTW_EXPORT(0x022d86fc, &LastBossNormalWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
