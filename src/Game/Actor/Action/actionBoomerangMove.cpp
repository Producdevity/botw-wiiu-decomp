// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBoomerangMove.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct BoomerangCompView {
    BOTW_PAD(0x00, 0x114);
    be<f32> mParam{};
};
BOTW_CHECK_OFFSET(BoomerangCompView, mParam, 0x114);

struct BoomerangProcLink {
    be<u8> flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    be<u8> flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(BoomerangProcLink, 0x0c);

struct BoomerangAabb {
    sead::Vector3f min{};
    sead::Vector3f max{};
};
BOTW_CHECK_SIZE(BoomerangAabb, 0x18);

f32 invSqrtBoomerang(f32 value, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return static_cast<f32>(-std::fma(static_cast<f64>(est_sq), static_cast<f64>(value),
                                      -static_cast<f64>(three))) *
           half_est;
}

f32 readBoomerangFrameScale(s32 base_offset) {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = base_offset + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    void* frame_ptr = detail::readPtr(world_mgr, offset);
    return detail::readField<f32>(frame_ptr, 0);
}

void copyBoomerangVec3Raw(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, 0x0));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, 0x4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, 0x8));
}

void writeBoomerangVec3(void* dst, f32 x, f32 y, f32 z) {
    detail::writeField<f32>(dst, 0x0, x);
    detail::writeField<f32>(dst, 0x4, y);
    detail::writeField<f32>(dst, 0x8, z);
}

void normalizeBoomerangVec3(void* vec, f32 zero, f32 half, f32 three) {
    const f32 x = detail::readField<f32>(vec, 0x0);
    const f32 y = detail::readField<f32>(vec, 0x4);
    const f32 z = detail::readField<f32>(vec, 0x8);
    const f32 sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (sq > zero) {
        const f32 inv = invSqrtBoomerang(sq, half, three);
        detail::writeField<f32>(vec, 0x0, x * inv);
        detail::writeField<f32>(vec, 0x4, y * inv);
        detail::writeField<f32>(vec, 0x8, z * inv);
    }
}

f32 lengthXZBoomerang(f32 x, f32 z, f32 zero, f32 half, f32 three) {
    const f32 sq = std::fmaf(x, x, z * z);
    const f32 inv = sq > zero ? invSqrtBoomerang(sq, half, three) : zero;
    return inv * sq;
}

void adjustBoomerangGroundVelY(BoomerangMove* self, const void* pos, void* move_vel, f32 check_y,
                               f32 predict_t, f32 zero, f32 half, f32 three, f32 fps) {
    const f32 min_y = detail::readField<f32>(self, 0xa4);
    if (check_y < min_y)
        check_y = min_y;

    const f32 px = detail::readField<f32>(pos, 0x0);
    const f32 py = detail::readField<f32>(pos, 0x4);
    const f32 pz = detail::readField<f32>(pos, 0x8);
    const f32 vx = detail::readField<f32>(move_vel, 0x0);
    const f32 vy = detail::readField<f32>(move_vel, 0x4);
    const f32 vz = detail::readField<f32>(move_vel, 0x8);

    botw::GuestLocal<sead::Vector3f> start_pos;
    botw::GuestLocal<sead::Vector3f> end_pos;
    botw::GuestLocal<sead::Vector3f> hit_pos;
    copyBoomerangVec3Raw(start_pos.ptr(), pos);
    writeBoomerangVec3(end_pos.ptr(), px + vx * predict_t, (py + vy * predict_t) - check_y,
                       pz + vz * predict_t);

    if (botw::abi::call<u32>(0x0211e954u, self, start_pos.ptr(), end_pos.ptr(), hit_pos.ptr(),
                             nullptr) == 0u) {
        return;
    }

    const f32 dx = detail::readField<f32>(hit_pos.ptr(), 0x0) - px;
    const f32 dy = detail::readField<f32>(hit_pos.ptr(), 0x4) - py;
    const f32 dz = detail::readField<f32>(hit_pos.ptr(), 0x8) - pz;
    const f32 rem_y = dy + check_y;
    if (vx == zero && vz == zero)
        return;

    const f32 delta_xz_len = lengthXZBoomerang(dx, dz, zero, half, three);
    const f32 vel_xz_len = lengthXZBoomerang(vx, vz, zero, half, three);
    const f32 hit_frames = (delta_xz_len * fps) / vel_xz_len;
    detail::writeField<f32>(move_vel, 0x4, (rem_y * fps) / hit_frames);
}

} // namespace

BoomerangMove* BoomerangMove::construct(BoomerangMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BoomerangMove*>(detail::allocObject(0xacu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10027068u);

    for (s32 off = 0x10; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u32>(self, 0x44, 0u);

    const u32 f_3c = detail::readGlobal<u32>(0x10026f3cu);
    const u32 f_40 = detail::readGlobal<u32>(0x10026f40u);
    detail::writeField<u32>(self, 0x48, f_3c);
    detail::writeField<u32>(self, 0x4c, f_40);
    for (s32 off = 0x50; off < 0x8c; off += 4)
        detail::writeField<u32>(self, off, f_40);

    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x8c));
    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x98 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    detail::writeField<u32>(self, 0xa4, f_40);
    detail::writeField<u32>(self, 0xa8, f_3c);
    return self;
}

void BoomerangMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x0b, detail::readField<u8>(this, 0x0b) | 4u);
    void* actor = detail::ptrOf(mActor);
    const sead::Vector3f* offset = detail::ptrOf(mTargetOffset_s);
    detail::writeField<f32>(this, 0x5c, static_cast<f32>(offset->x));
    detail::writeField<f32>(this, 0x60, static_cast<f32>(offset->y));
    detail::writeField<f32>(this, 0x64, static_cast<f32>(offset->z));
    detail::writeField<f32>(this, 0x58, 0.0f);
    detail::writeField<f32>(this, 0x98, 0.0f);
    detail::writeField<f32>(this, 0xa0, 0.0f);
    detail::writeField<f32>(this, 0x48, 1.0f);
    detail::writeField<f32>(this, 0x50, 0.0f);
    detail::writeField<f32>(this, 0xa4, 0.0f);
    detail::writeField<f32>(this, 0x9c, 0.0f);
    detail::writeField<f32>(this, 0x4c, 0.0f);
    detail::writeField<f32>(this, 0x54, 0.0f);

    botw::abi::call<void>(0x0339bd70u, actor);
    if (auto* comp = detail::vcallAt<BoomerangCompView*>(actor, 0xe8, 0x30c); comp != nullptr) {
        mSavedParam = comp->mParam;
        comp->mParam = 0.0f;
    }

    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x10026f2cu);
    }
    if (detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) != 0u &&
        actor != nullptr) {
        botw::GuestLocal<BoomerangProcLink> link;
        link->ptr4 = 0u;
        link->flag0 = 0u;
        link->flag8 = 0u;
        if (detail::readField<s32>(actor, 0xb00) == -1) {
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
            detail::writeField<f32>(this, 0x60, 0.0f);
            detail::writeField<f32>(this, 0x64, 0.0f);
            detail::writeField<f32>(this, 0x5c, 0.0f);
        } else {
            void* lock_obj = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(actor, 0xafc));
            void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(actor, 0xafc),
                                                detail::readField<u32>(actor, 0xb00),
                                                detail::readField<u8>(actor, 0xb04));
            bool has_owner = false;
            if (proc != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x10026efcu);
                }
                void* cast_proc =
                    detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u
                        ? proc
                        : nullptr;
                has_owner = botw::abi::call<u32>(0x031f9dc0u, link.ptr(), cast_proc) != 0u;
            }
            if (lock_obj != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock_obj);
            if (has_owner) {
                void* owner_mtx = botw::abi::call<void*>(0x030e3a9cu, link.ptr());
                botw::abi::call<void>(0x03c6fe08u, owner_mtx, detail::fieldPtr(this, 0x5c),
                                      detail::fieldPtr(this, 0x5c));
            } else {
                detail::writeField<f32>(this, 0x60, 0.0f);
                detail::writeField<f32>(this, 0x5c, 0.0f);
                detail::writeField<f32>(this, 0x64, 0.0f);
            }
        }
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    }

    f32 pre_curve = static_cast<f32>(*detail::ptrOf(mPreCurveTimer_s));
    detail::writeField<f32>(this, 0x6c, pre_curve);
    detail::writeField<f32>(this, 0x68, pre_curve);
    detail::writeField<f32>(this, 0x70, -1.0f);

    f32 fly_lim = static_cast<f32>(*detail::ptrOf(mFlyLimitTime_s));
    detail::writeField<f32>(this, 0x88, -1.0f);
    detail::writeField<f32>(this, 0x84, fly_lim);
    detail::writeField<f32>(this, 0x80, fly_lim);

    detail::writeField<f32>(this, 0x8c, static_cast<f32>(*detail::ptrOf(mRadSpeed_s)));
    detail::writeField<f32>(this, 0x90, static_cast<f32>(*detail::ptrOf(mRadSpeed_s)));

    if (void* rb = botw::abi::call<void*>(0x0211e0b8u, this); rb != nullptr) {
        botw::abi::call<void>(0x0348cfa4u, rb, 0.0f);
        botw::abi::call<void>(0x03488aecu, rb, detail::fieldPtr(this, 0x50));
        detail::writeField<f32>(this, 0x48,
                                botw::abi::call<f32>(0x03c6fcf0u, detail::fieldPtr(this, 0x50)));
        for (u32 flag_val : {3u, 4u, 13u, 11u}) {
            botw::GuestLocal<be<u32>> flag(flag_val);
            botw::abi::call<void>(0x034878b0u, rb, flag.ptr());
        }
        botw::GuestLocal<sead::Vector3f> ang_vel;
        botw::abi::call<void>(0x03488be0u, ang_vel.ptr(), rb);
        detail::writeField<f32>(this, 0x4c, botw::abi::call<f32>(0x03c6fcf0u, ang_vel.ptr()));

        botw::GuestLocal<BoomerangAabb> aabb;
        f32 flt_max = detail::readGlobal<f32>(0x10026f4cu);
        f32 flt_min = detail::readGlobal<f32>(0x10026f50u);
        aabb->min.x = flt_max;
        aabb->min.y = flt_max;
        aabb->min.z = flt_max;
        aabb->max.x = flt_min;
        aabb->max.y = flt_min;
        aabb->max.z = flt_min;
        botw::abi::call<void>(0x0348c6c4u, rb, aabb.ptr());

        detail::writeField<f32>(
            this, 0x98, (static_cast<f32>(aabb->max.x) - static_cast<f32>(aabb->min.x)) * 0.5f);
        detail::writeField<f32>(
            this, 0x9c, (static_cast<f32>(aabb->max.y) - static_cast<f32>(aabb->min.y)) * 0.5f);
        detail::writeField<f32>(
            this, 0xa0, (static_cast<f32>(aabb->max.z) - static_cast<f32>(aabb->min.z)) * 0.5f);
    }

    detail::writeField<u32>(this, 0x44, 0u);
}

void BoomerangMove::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    void* actor = detail::ptrOf(mActor);
    const f32 frame_scale = readBoomerangFrameScale(0xc0) / readBoomerangFrameScale(0xb4);
    void* rb = botw::abi::call<void*>(0x0211e0b8u, this);

    botw::GuestLocal<sead::Vector3f> hit_dir;
    const u32 hit_res = botw::abi::call<u32>(0x0211e720u, this, hit_dir.ptr());

    const f32 c_three = detail::readGlobal<f32>(0x10026f54u);
    const f32 c_half = detail::readGlobal<f32>(0x10026f48u);
    const f32 c_zero = detail::readGlobal<f32>(0x10026f40u);
    const f32 c_one = detail::readGlobal<f32>(0x10026f3cu);
    const f32 c_eps_scale = detail::readGlobal<f32>(0x10026f70u);
    const f32 c_eps = detail::readGlobal<f32>(0x10026f74u);

    if (hit_res != 0u) {
        normalizeBoomerangVec3(hit_dir.ptr(), c_zero, c_half, c_three);
        if (rb != nullptr) {
            botw::GuestLocal<sead::Vector3f> vel_buf;
            botw::abi::call<void>(0x03488aecu, rb, vel_buf.ptr());
            const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel_buf.ptr());
            const f32 bx = (detail::readField<f32>(hit_dir.ptr(), 0x0) * speed) * c_eps_scale;
            const f32 by = (detail::readField<f32>(hit_dir.ptr(), 0x4) * speed) * c_eps_scale;
            const f32 bz = (detail::readField<f32>(hit_dir.ptr(), 0x8) * speed) * c_eps_scale;
            writeBoomerangVec3(vel_buf.ptr(), bx, by, bz);
            botw::abi::call<void>(0x03489708u, rb, vel_buf.ptr(), c_eps);
            botw::abi::call<void>(0x03488b8cu, rb, vel_buf.ptr());
            const f32 ax = detail::readField<f32>(vel_buf.ptr(), 0x0) * c_half;
            const f32 ay = detail::readField<f32>(vel_buf.ptr(), 0x4) * c_half;
            const f32 az = detail::readField<f32>(vel_buf.ptr(), 0x8) * c_half;
            writeBoomerangVec3(vel_buf.ptr(), ax, ay, az);
            botw::abi::call<void>(0x03489868u, rb, vel_buf.ptr(), c_eps);
        }
        detail::setFailed(this);
        return;
    }

    const f32 fly_limit_param = detail::readField<f32>(detail::ptrOf(mFlyLimitTime_s), 0x0);
    if (fly_limit_param > c_zero && detail::readField<f32>(this, 0x80) > c_eps) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x80));
        if (!(detail::readField<f32>(this, 0x80) > c_eps)) {
            detail::setFailed(this);
            return;
        }
    }

    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x8c));
    if (rb == nullptr)
        return;

    botw::GuestLocal<sead::Vector3f> lin_vel;
    botw::GuestLocal<sead::Vector3f> ang_vel;
    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x03488b40u, lin_vel.ptr(), rb);
    botw::abi::call<void>(0x03488be0u, ang_vel.ptr(), rb);
    botw::abi::call<void>(0x03489980u, pos.ptr(), rb);

    const f32 ang_speed = botw::abi::call<f32>(0x03c6fcf0u, ang_vel.ptr());
    const f32 c_min_speed = detail::readGlobal<f32>(0x10026f78u);
    const f32 lin_xz_len =
        lengthXZBoomerang(detail::readField<f32>(lin_vel.ptr(), 0x0),
                          detail::readField<f32>(lin_vel.ptr(), 0x8), c_zero, c_half, c_three);
    if (ang_speed < c_min_speed || lin_xz_len < c_min_speed) {
        detail::writeField<u32>(this, 0x44, 3u);
        botw::abi::call<void>(0x0348cfa4u, rb, c_one);
        detail::setFinished(this);
        return;
    }

    const f32 c_neg_one = detail::readGlobal<f32>(0x10026f44u);
    const f32 c_align_rate = detail::readGlobal<f32>(0x10026f7cu);
    const f32 c_decay_time = detail::readGlobal<f32>(0x10026f80u);
    const f32 c_fps = detail::readGlobal<f32>(0x10026f84u);
    const f32 c_curve_max_mul = detail::readGlobal<f32>(0x10026f88u);
    const f32 c_curve_boost = detail::readGlobal<f32>(0x10026f8cu);
    const f32 c_straight_blend = detail::readGlobal<f32>(0x10026f90u);

    botw::GuestLocal<sead::Vector3f> norm_vel;
    copyBoomerangVec3Raw(norm_vel.ptr(), lin_vel.ptr());
    normalizeBoomerangVec3(norm_vel.ptr(), c_zero, c_half, c_three);

    botw::GuestLocal<detail::LocalStorage<0x30u>> actor_mtx;
    detail::copyWords(actor_mtx.ptr(), detail::fieldPtr(actor, 0x1f8), 12u);

    botw::GuestLocal<sead::Vector3f> axis_y;
    detail::writeField<u32>(axis_y.ptr(), 0x0, detail::readField<u32>(actor_mtx.ptr(), 0x04));
    detail::writeField<u32>(axis_y.ptr(), 0x4, detail::readField<u32>(actor_mtx.ptr(), 0x14));
    detail::writeField<u32>(axis_y.ptr(), 0x8, detail::readField<u32>(actor_mtx.ptr(), 0x24));
    normalizeBoomerangVec3(axis_y.ptr(), c_zero, c_half, c_three);

    botw::GuestLocal<sead::Vector3f> axis_z;
    detail::writeField<u32>(axis_z.ptr(), 0x0, detail::readField<u32>(actor_mtx.ptr(), 0x08));
    detail::writeField<u32>(axis_z.ptr(), 0x4, detail::readField<u32>(actor_mtx.ptr(), 0x18));
    detail::writeField<u32>(axis_z.ptr(), 0x8, detail::readField<u32>(actor_mtx.ptr(), 0x28));
    normalizeBoomerangVec3(axis_z.ptr(), c_zero, c_half, c_three);

    const f32 axis_y_comp = detail::readField<f32>(axis_y.ptr(), 0x4);
    if (!(std::fabs(axis_y_comp) > c_min_speed)) {
        const f32 sign = axis_y_comp >= 0.0f ? c_one : c_neg_one;
        detail::writeField<f32>(axis_y.ptr(), 0x4, sign * c_min_speed);
        normalizeBoomerangVec3(axis_y.ptr(), c_zero, c_half, c_three);
    }

    botw::GuestLocal<sead::Vector3f> actor_pos;
    detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

    botw::GuestLocal<detail::LocalStorage<0x30u>> basis_mtx;
    botw::abi::call<void>(0x037d045cu, basis_mtx.ptr(), norm_vel.ptr(), axis_y.ptr(),
                          actor_pos.ptr(), 0u);

    botw::GuestLocal<sead::Vector3f> up_vec;
    detail::writeField<u32>(up_vec.ptr(), 0x0, detail::readField<u32>(basis_mtx.ptr(), 0x04));
    detail::writeField<u32>(up_vec.ptr(), 0x4, detail::readField<u32>(basis_mtx.ptr(), 0x14));
    detail::writeField<u32>(up_vec.ptr(), 0x8, detail::readField<u32>(basis_mtx.ptr(), 0x24));
    normalizeBoomerangVec3(up_vec.ptr(), c_zero, c_half, c_three);

    botw::GuestLocal<sead::Vector3f> cross_tmp;
    botw::GuestLocal<be<f32>> ang_pos;
    botw::GuestLocal<be<f32>> ang_neg;
    botw::GuestLocal<sead::Vector3f> neg_up;
    void* unit_y = detail::globalPtr(0x10549de8u);
    botw::abi::call<void>(0x037cd9b8u, cross_tmp.ptr(), ang_pos.ptr(), axis_y.ptr(), up_vec.ptr(),
                          unit_y);
    writeBoomerangVec3(neg_up.ptr(), -detail::readField<f32>(up_vec.ptr(), 0x0),
                       -detail::readField<f32>(up_vec.ptr(), 0x4),
                       -detail::readField<f32>(up_vec.ptr(), 0x8));
    botw::abi::call<void>(0x037cd9b8u, cross_tmp.ptr(), ang_neg.ptr(), axis_y.ptr(), neg_up.ptr(),
                          unit_y);
    if (static_cast<f32>(*ang_pos) > static_cast<f32>(*ang_neg)) {
        writeBoomerangVec3(up_vec.ptr(), -detail::readField<f32>(up_vec.ptr(), 0x0),
                           -detail::readField<f32>(up_vec.ptr(), 0x4),
                           -detail::readField<f32>(up_vec.ptr(), 0x8));
    }

    botw::GuestLocal<sead::Vector3f> cur_axis;
    copyBoomerangVec3Raw(cur_axis.ptr(), axis_y.ptr());
    const bool cur_zero = detail::readField<f32>(cur_axis.ptr(), 0x0) == c_zero &&
                          detail::readField<f32>(cur_axis.ptr(), 0x4) == c_zero &&
                          detail::readField<f32>(cur_axis.ptr(), 0x8) == c_zero;
    const bool up_zero = detail::readField<f32>(up_vec.ptr(), 0x0) == c_zero &&
                         detail::readField<f32>(up_vec.ptr(), 0x4) == c_zero &&
                         detail::readField<f32>(up_vec.ptr(), 0x8) == c_zero;
    const f32 blend_dt = readBoomerangFrameScale(0xc0);
    const f32 blend_left = botw::abi::call<f32>(0x0202356cu, c_align_rate, blend_dt);
    const f32 blend_alpha = c_one - blend_left;
    if (cur_zero || up_zero) {
        const f32 cx = detail::readField<f32>(cur_axis.ptr(), 0x0);
        const f32 cy = detail::readField<f32>(cur_axis.ptr(), 0x4);
        const f32 cz = detail::readField<f32>(cur_axis.ptr(), 0x8);
        const f32 ux = detail::readField<f32>(up_vec.ptr(), 0x0);
        const f32 uy = detail::readField<f32>(up_vec.ptr(), 0x4);
        const f32 uz = detail::readField<f32>(up_vec.ptr(), 0x8);
        writeBoomerangVec3(cur_axis.ptr(), cx + (ux - cx) * blend_alpha,
                           cy + (uy - cy) * blend_alpha, cz + (uz - cz) * blend_alpha);
    } else {
        botw::abi::call<void>(0x037ce150u, cur_axis.ptr(), up_vec.ptr(), blend_alpha);
    }

    botw::GuestLocal<sead::Vector3f> actor_pos_b;
    detail::writeField<u32>(actor_pos_b.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(actor_pos_b.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(actor_pos_b.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
    botw::abi::call<void>(0x037d02b4u, basis_mtx.ptr(), axis_z.ptr(), cur_axis.ptr(),
                          actor_pos_b.ptr(), 0u);

    botw::GuestLocal<sead::Vector3f> rot_ext;
    botw::abi::call<void>(0x03c6fe08u, basis_mtx.ptr(), detail::fieldPtr(this, 0x98),
                          rot_ext.ptr());
    detail::writeField<f32>(this, 0xa4,
                            std::fabs(detail::readField<f32>(rot_ext.ptr(), 0x4)) + c_eps_scale);
    botw::abi::call<void>(0x0348ab18u, rb, basis_mtx.ptr(), c_eps);

    botw::GuestLocal<sead::Vector3f> ang_tmp;
    botw::GuestLocal<sead::Vector3f> local_ang;
    botw::abi::call<void>(0x03488b8cu, rb, ang_tmp.ptr());
    writeBoomerangVec3(local_ang.ptr(), c_zero, detail::readField<f32>(this, 0x4c), c_zero);
    botw::abi::call<void>(0x03c6fe08u, basis_mtx.ptr(), local_ang.ptr(), local_ang.ptr());
    writeBoomerangVec3(
        ang_tmp.ptr(),
        detail::readField<f32>(ang_tmp.ptr(), 0x0) + detail::readField<f32>(local_ang.ptr(), 0x0),
        detail::readField<f32>(ang_tmp.ptr(), 0x4) + detail::readField<f32>(local_ang.ptr(), 0x4),
        detail::readField<f32>(ang_tmp.ptr(), 0x8) + detail::readField<f32>(local_ang.ptr(), 0x8));
    botw::abi::call<void>(0x03489868u, rb, ang_tmp.ptr(), c_eps);

    if (detail::readGlobal<u8>(0x1046300cu) != 0u && detail::readField<s32>(this, 0x44) != 3) {
        botw::GuestLocal<sead::Vector3f> debug_target;
        botw::GuestLocal<sead::Vector3f> debug_pos;
        detail::vcallWithThis<void>(this, 0x0c, 0x104, debug_target.ptr(), this);
        copyBoomerangVec3Raw(debug_pos.ptr(), debug_target.ptr());
        botw::abi::call<void>(0x03489980u, debug_pos.ptr(), rb);
    }

    s32 state = detail::readField<s32>(this, 0x44);
    if (state < 0)
        return;

    if (state == 0) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x68));
        if (!(detail::readField<f32>(this, 0x68) > c_eps)) {
            const f32 base_speed = botw::abi::call<f32>(0x03c6fcf0u, detail::fieldPtr(this, 0x50));
            const f32 rate = detail::readField<f32>(detail::ptrOf(mCurveSpeedRate_s), 0x0);
            detail::writeField<f32>(this, 0x48, base_speed * rate);
            botw::abi::call<void>(0x0339bd18u, actor, detail::fieldPtr(this, 0x34));
            detail::writeField<u32>(this, 0x44, 1u);
            detail::writeField<f32>(this, 0x74, c_decay_time);
            detail::writeField<f32>(this, 0x78, c_decay_time);
            detail::writeField<f32>(this, 0x7c, c_neg_one);
            state = 1;
        } else {
            botw::GuestLocal<sead::Vector3f> vel_dir;
            botw::GuestLocal<sead::Vector3f> move_vel;
            copyBoomerangVec3Raw(vel_dir.ptr(), lin_vel.ptr());
            normalizeBoomerangVec3(vel_dir.ptr(), c_zero, c_half, c_three);
            const f32 speed = detail::readField<f32>(this, 0x48);
            const f32 mvx = detail::readField<f32>(vel_dir.ptr(), 0x0) * speed;
            const f32 mvy = detail::readField<f32>(vel_dir.ptr(), 0x4) * speed;
            const f32 mvz = detail::readField<f32>(vel_dir.ptr(), 0x8) * speed;
            writeBoomerangVec3(move_vel.ptr(), mvx, mvy, mvz);

            const f32 mv_xz_len = lengthXZBoomerang(mvx, mvz, c_zero, c_half, c_three);
            if (mv_xz_len > c_zero) {
                const f32 check_y =
                    detail::readField<f32>(detail::ptrOf(mStraightCheckYDist_s), 0x0);
                const f32 predict_t = frame_scale / c_fps;
                adjustBoomerangGroundVelY(this, pos.ptr(), move_vel.ptr(), check_y, predict_t,
                                          c_zero, c_half, c_three, c_fps);
            }
            const f32 next_vy =
                botw::abi::call<f32>(0x0211eae8u, this, detail::readField<u32>(this, 0x44),
                                     detail::readField<f32>(lin_vel.ptr(), 0x4),
                                     detail::readField<f32>(move_vel.ptr(), 0x4));
            detail::writeField<f32>(move_vel.ptr(), 0x4, next_vy);
            botw::abi::call<void>(0x03489708u, rb, move_vel.ptr(), c_eps);
            return;
        }
    }

    if (detail::readField<f32>(this, 0x74) > c_eps) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x74));
        f32 rate = (c_decay_time - detail::readField<f32>(this, 0x74)) / c_decay_time;
        if (rate < c_zero)
            rate = c_zero;
        else if (rate > c_one)
            rate = c_one;
        botw::abi::call<void>(0x0211ed8cu, this, rate);
    }

    botw::GuestLocal<sead::Vector3f> horiz_lin;
    writeBoomerangVec3(horiz_lin.ptr(), detail::readField<f32>(lin_vel.ptr(), 0x0), c_zero,
                       detail::readField<f32>(lin_vel.ptr(), 0x8));
    normalizeBoomerangVec3(horiz_lin.ptr(), c_zero, c_half, c_three);

    botw::GuestLocal<sead::Vector3f> target_pos;
    detail::vcallWithThis<void>(this, 0x0c, 0x104, target_pos.ptr(), this);

    botw::GuestLocal<sead::Vector3f> to_target;
    writeBoomerangVec3(
        to_target.ptr(),
        detail::readField<f32>(target_pos.ptr(), 0x0) - detail::readField<f32>(pos.ptr(), 0x0),
        detail::readField<f32>(target_pos.ptr(), 0x4) - detail::readField<f32>(pos.ptr(), 0x4),
        detail::readField<f32>(target_pos.ptr(), 0x8) - detail::readField<f32>(pos.ptr(), 0x8));

    botw::GuestLocal<sead::Vector3f> horiz_target;
    writeBoomerangVec3(horiz_target.ptr(), detail::readField<f32>(to_target.ptr(), 0x0), c_zero,
                       detail::readField<f32>(to_target.ptr(), 0x8));
    normalizeBoomerangVec3(horiz_target.ptr(), c_zero, c_half, c_three);

    if (state == 1) {
        const f32 max_turn = detail::readField<f32>(this, 0x94);
        f32 turn_rate = max_turn;
        const f32 fly_limit = detail::readField<f32>(detail::ptrOf(mFlyLimitTime_s), 0x0);
        if (fly_limit > c_zero) {
            const f32 elapsed = fly_limit - detail::readField<f32>(this, 0x80);
            f32 scale = elapsed / (fly_limit * c_half);
            if (scale < c_one) {
                scale = c_one;
            } else {
                if (scale > c_curve_max_mul)
                    scale = c_curve_max_mul;
                if (scale > c_one)
                    scale = std::fmaf(scale - c_one, c_curve_boost, scale);
            }
            turn_rate *= scale;
        }

        const u32 turned = botw::abi::call<u32>(0x037cdb00u, horiz_lin.ptr(), horiz_target.ptr(),
                                                c_one, turn_rate, max_turn);
        normalizeBoomerangVec3(horiz_lin.ptr(), c_zero, c_half, c_three);

        const f32 speed = detail::readField<f32>(this, 0x48);
        const f32 mvx = detail::readField<f32>(horiz_lin.ptr(), 0x0) * speed;
        const f32 mvz = detail::readField<f32>(horiz_lin.ptr(), 0x8) * speed;
        botw::GuestLocal<sead::Vector3f> move_vel;
        writeBoomerangVec3(move_vel.ptr(), mvx, 0.0f, mvz);

        const f32 mv_xz_len = lengthXZBoomerang(mvx, mvz, c_zero, c_half, c_three);
        if (!(mv_xz_len > c_zero)) {
            detail::writeField<u32>(this, 0x44, 3u);
            detail::setFinished(this);
        } else {
            const f32 scaled_ty = detail::readField<f32>(to_target.ptr(), 0x4) * c_straight_blend;
            detail::writeField<f32>(to_target.ptr(), 0x4, scaled_ty);
            const f32 target_xz_len = lengthXZBoomerang(
                detail::readField<f32>(to_target.ptr(), 0x0),
                detail::readField<f32>(to_target.ptr(), 0x8), c_zero, c_half, c_three);
            const f32 travel_t = target_xz_len / mv_xz_len;
            detail::writeField<f32>(move_vel.ptr(), 0x4, scaled_ty / travel_t);

            const f32 check_y = detail::readField<f32>(detail::ptrOf(mCurveCheckYDist_s), 0x0);
            const f32 pred_frames =
                detail::readField<f32>(detail::ptrOf(mCurvePredictFrame_s), 0x0);
            const f32 predict_t = (frame_scale * pred_frames) / c_fps;
            adjustBoomerangGroundVelY(this, pos.ptr(), move_vel.ptr(), check_y, predict_t, c_zero,
                                      c_half, c_three, c_fps);

            const f32 next_vy =
                botw::abi::call<f32>(0x0211eae8u, this, detail::readField<u32>(this, 0x44),
                                     detail::readField<f32>(lin_vel.ptr(), 0x4),
                                     detail::readField<f32>(move_vel.ptr(), 0x4));
            detail::writeField<f32>(move_vel.ptr(), 0x4, next_vy);
            botw::abi::call<void>(0x03489708u, rb, move_vel.ptr(), c_eps);
        }

        if (turned != 0u) {
            detail::writeField<u32>(this, 0x44, 2u);
            const f32 base_speed = botw::abi::call<f32>(0x03c6fcf0u, detail::fieldPtr(this, 0x50));
            const f32 rate = detail::readField<f32>(detail::ptrOf(mStraightSpeedRate_s), 0x0);
            detail::writeField<f32>(this, 0x48, base_speed * rate);
        }
        return;
    }

    if (state != 2)
        return;

    const f32 max_turn = detail::readField<f32>(this, 0x94);
    const u32 turned = botw::abi::call<u32>(0x037cdb00u, horiz_lin.ptr(), horiz_target.ptr(), c_one,
                                            max_turn, max_turn);
    normalizeBoomerangVec3(horiz_lin.ptr(), c_zero, c_half, c_three);
    if (turned == 0u) {
        detail::writeField<u32>(this, 0x44, 3u);
        detail::setFinished(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> target_dir;
    botw::GuestLocal<sead::Vector3f> cur_vel;
    copyBoomerangVec3Raw(target_dir.ptr(), horiz_lin.ptr());
    copyBoomerangVec3Raw(cur_vel.ptr(), lin_vel.ptr());
    normalizeBoomerangVec3(target_dir.ptr(), c_zero, c_half, c_three);

    const f32 speed = detail::readField<f32>(this, 0x48);
    const f32 tdx = detail::readField<f32>(target_dir.ptr(), 0x0) * speed;
    const f32 tdy = detail::readField<f32>(target_dir.ptr(), 0x4) * speed;
    const f32 tdz = detail::readField<f32>(target_dir.ptr(), 0x8) * speed;
    const f32 straight_dt = readBoomerangFrameScale(0xc0);
    const f32 straight_left = botw::abi::call<f32>(0x0202356cu, c_straight_blend, straight_dt);
    const f32 straight_alpha = c_one - straight_left;
    const f32 cvx = detail::readField<f32>(cur_vel.ptr(), 0x0);
    const f32 cvy = detail::readField<f32>(cur_vel.ptr(), 0x4);
    const f32 cvz = detail::readField<f32>(cur_vel.ptr(), 0x8);
    writeBoomerangVec3(cur_vel.ptr(), cvx + (tdx - cvx) * straight_alpha,
                       cvy + (tdy - cvy) * straight_alpha, cvz + (tdz - cvz) * straight_alpha);

    const f32 cur_xz_len =
        lengthXZBoomerang(detail::readField<f32>(cur_vel.ptr(), 0x0),
                          detail::readField<f32>(cur_vel.ptr(), 0x8), c_zero, c_half, c_three);
    if (!(cur_xz_len > c_zero)) {
        detail::writeField<u32>(this, 0x44, 3u);
        detail::setFinished(this);
        return;
    }

    const f32 target_xz_len =
        lengthXZBoomerang(detail::readField<f32>(to_target.ptr(), 0x0),
                          detail::readField<f32>(to_target.ptr(), 0x8), c_zero, c_half, c_three);
    const f32 min_travel_t = frame_scale / c_fps;
    const f32 travel_t = target_xz_len / cur_xz_len;
    if (travel_t > min_travel_t) {
        detail::writeField<f32>(cur_vel.ptr(), 0x4,
                                detail::readField<f32>(to_target.ptr(), 0x4) / travel_t);
        const f32 check_y = detail::readField<f32>(detail::ptrOf(mStraightCheckYDist_s), 0x0);
        const f32 pred_frames = detail::readField<f32>(detail::ptrOf(mStraightPredictFrame_s), 0x0);
        const f32 predict_t = (frame_scale * pred_frames) / c_fps;
        adjustBoomerangGroundVelY(this, pos.ptr(), cur_vel.ptr(), check_y, predict_t, c_zero,
                                  c_half, c_three, c_fps);
    }

    const f32 next_vy = botw::abi::call<f32>(0x0211eae8u, this, detail::readField<u32>(this, 0x44),
                                             detail::readField<f32>(lin_vel.ptr(), 0x4),
                                             detail::readField<f32>(cur_vel.ptr(), 0x4));
    detail::writeField<f32>(cur_vel.ptr(), 0x4, next_vy);
    botw::abi::call<void>(0x03489708u, rb, cur_vel.ptr(), c_eps);
}

void BoomerangMove::leave_() {
    if (void* rb = botw::abi::call<void*>(0x0211e0b8u, this); rb != nullptr) {
        botw::abi::call<void>(0x0348799cu, rb);
        botw::abi::call<void>(0x0348cfa4u, rb, detail::readGlobal<f32>(0x10026f3cu));
    }
    void* actor = detail::ptrOf(mActor);
    if (auto* comp = detail::vcallAt<BoomerangCompView*>(actor, 0xe8, 0x30c); comp != nullptr)
        comp->mParam = mSavedParam;
    botw::abi::call<void>(0x0339bd38u, actor, &mCatchAttentionName_s);
}

void BoomerangMove::loadParams_() {
    getStaticParam(&mPreCurveTimer_s, "PreCurveTimer");
    getStaticParam(&mRadSpeed_s, "RadSpeed");
    getStaticParam(&mCurveSpeedRate_s, "CurveSpeedRate");
    getStaticParam(&mStraightSpeedRate_s, "StraightSpeedRate");
    getStaticParam(&mCurvePredictFrame_s, "CurvePredictFrame");
    getStaticParam(&mCurveCheckYDist_s, "CurveCheckYDist");
    getStaticParam(&mStraightPredictFrame_s, "StraightPredictFrame");
    getStaticParam(&mStraightCheckYDist_s, "StraightCheckYDist");
    getStaticParam(&mFlyLimitTime_s, "FlyLimitTime");
    getStaticParam(&mCatchAttentionName_s, "CatchAttentionName");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool BoomerangMove::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

bool BoomerangMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a7cu, 0x10487a78u, 0x10026eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026edcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026eccu>>(type);
}

BOTW_EXPORT(0x0211de20, &BoomerangMove::construct);
BOTW_EXPORT(0x021208c4, &BoomerangMove::leave_);
BOTW_EXPORT(0x0212094c, &BoomerangMove::loadParams_);

BOTW_EXPORT(0x0211e05c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0211e0b0, &BoomerangMove::init_);
BOTW_EXPORT(0x0211e184, &BoomerangMove::enter_);
BOTW_EXPORT(0x0211edd8, &BoomerangMove::calc_);
BOTW_EXPORT(0x021213c0, &BoomerangMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
