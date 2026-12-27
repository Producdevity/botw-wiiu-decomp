// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoMove.h"

#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void KokkoMove::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    const u32 zero_bits = detail::readGlobal<u32>(0x10075904u);
    const u32 one_bits = detail::readGlobal<u32>(0x10075908u);
    detail::writeField<u32>(this, 0x3c, zero_bits);
    detail::writeField<u32>(this, 0x50, one_bits);
    detail::writeField<u32>(this, 0x44, one_bits);
    detail::writeField<u32>(this, 0x48, zero_bits);
    detail::writeField<u32>(this, 0x40, zero_bits);
    detail::writeField<u8>(this, 0x54, 1u);
    detail::writeField<u32>(this, 0x4c, zero_bits);

    auto* target = detail::ptrOf(mTargetPos_d);
    if (std::isnan(static_cast<f32>(target->x)) || std::isnan(static_cast<f32>(target->y)) ||
        std::isnan(static_cast<f32>(target->z))) {
        setFailed();
        return;
    }

    void* actor = detail::ptrOf(mActor);
    void* nav = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    void* obj = nullptr;
    void* as_ctrl = nullptr;
    if (!nav || !(obj = botw::abi::call<void*>(0x037966a8u, actor)) ||
        !(as_ctrl = detail::readPtr(actor, 0x394))) {
        setFailed();
        return;
    }

    auto readNanBits = []() -> u32 {
        if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
            detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
            detail::writeGlobal<u32>(0x10485d38u, 1u);
        }
        return detail::readGlobal<u32>(0x10486b1cu);
    };

    auto resetNavPath = [&]() {
        void* mutex = detail::fieldPtr(nav, 0x198);
        botw::abi::call<void>(0x030bb668u, mutex);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x00010000u);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) & 0xffdfefffu);
        detail::writeField<u8>(nav, 0x248, 0u);
        const u32 nan_a = readNanBits();
        detail::writeField<u32>(nav, 0x15c, nan_a);
        detail::writeField<u32>(nav, 0x160, nan_a);
        detail::writeField<u32>(nav, 0x164, nan_a);
        const u32 nan_b = readNanBits();
        detail::writeField<u32>(nav, 0x1f0, zero_bits);
        detail::writeField<u32>(nav, 0x168, nan_b);
        detail::writeField<u32>(nav, 0x1f4, zero_bits);
        detail::writeField<u32>(nav, 0x16c, nan_b);
        detail::writeField<u32>(nav, 0x1f8, zero_bits);
        detail::writeField<u32>(nav, 0x170, nan_b);
        detail::writeField<u8>(nav, 0x197, 0u);
        detail::writeField<u32>(nav, 0x280, zero_bits);
        botw::abi::call<void>(0x030bb69cu, mutex);
        botw::abi::call<void>(0x034676b4u, nav, target);
    };

    const f32 zero = detail::readGlobal<f32>(0x10075904u);
    if (detail::readBool(*mIsCancelRequestedPathFirst_s)) {
        resetNavPath();
    } else {
        const f32 gx = detail::readField<f32>(nav, 0x15c);
        const f32 gy = detail::readField<f32>(nav, 0x160);
        const f32 gz = detail::readField<f32>(nav, 0x164);
        if ((std::isnan(gx) || std::isnan(gy) || std::isnan(gz)) &&
            (detail::readField<u32>(nav, 0x1d4) & 0x41000u) != 0u) {
            const f32 tx = static_cast<f32>(target->x);
            const f32 ty = static_cast<f32>(target->y);
            const f32 tz = static_cast<f32>(target->z);
            if (std::isnan(tx) || std::isnan(ty) || std::isnan(tz) ||
                (tx == zero && ty == zero && tz == zero)) {
                setFailed();
                return;
            }
            resetNavPath();
        }
    }

    if (detail::readBool(*mIsChangeable_s)) {
        mFlags.set(Flag_Changeable);
    } else {
        mFlags.reset(Flag_Changeable);
    }

    if (static_cast<u8>(*mASName_s.cstr()) == detail::readGlobal<u8>(0x10263a00u)) {
        setFailed();
    }

    const f32 scaled_speed = static_cast<f32>(*mSpeed_s) * detail::readGlobal<f32>(0x1007590cu);
    botw::abi::call<void>(0x03467dd8u, nav);
    botw::abi::call<void>(0x03467a10u, nav, detail::readBool(*mUseLocalSteering_s) ? 1u : 0u);

    const f32 max_speed = detail::readGlobal<f32>(0x10075910u);
    if (!std::isnan(scaled_speed) && !(std::fabs(scaled_speed) > max_speed) &&
        !(scaled_speed < zero)) {
        void* mutex = detail::fieldPtr(nav, 0x198);
        botw::abi::call<void>(0x030bb668u, mutex);
        detail::writeField<f32>(nav, 0x270, scaled_speed);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x400u);
        botw::abi::call<void>(0x030bb69cu, mutex);
    }

    const void* nav_sub4 = detail::readPtr(nav, 0x04);
    const void* nav_sub78 = detail::readPtr(nav_sub4, 0x78);
    const f32 min_speed = detail::readField<f32>(nav_sub78, 0x08);
    if (!(scaled_speed < min_speed)) {
        f32 clamped_speed = scaled_speed;
        if (std::fabs(clamped_speed) > max_speed) {
            clamped_speed = detail::readGlobal<f32>(0x102c8ce0u);
        }
        void* mutex = detail::fieldPtr(nav, 0x198);
        botw::abi::call<void>(0x030bb668u, mutex);
        detail::writeField<f32>(nav, 0x274, clamped_speed);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x800u);
        botw::abi::call<void>(0x030bb69cu, mutex);
    }

    botw::abi::call<void>(0x03467794u, nav, zero);
    botw::abi::call<void>(0x03467784u, nav, static_cast<f32>(*mNavMeshGoalDistanceTolerance_s));

    if (!detail::readBool(*mAvoidPlayer_s)) {
        botw::GuestLocal<detail::LocalStorage<0x0c>> access;
        detail::writeField<u8>(access.ptr(), 0x00, 0u);
        detail::writeField<u32>(access.ptr(), 0x04, 0u);
        detail::writeField<u8>(access.ptr(), 0x08, 0u);

        const void* player_link = botw::abi::call<const void*>(0x02b62ba8u);
        const s32 id = detail::readField<s32>(player_link, 0x04);
        if (id == -1) {
            botw::abi::call<void>(0x031f9dc0u, access.ptr(), nullptr);
        } else {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(player_link, 0x00));
            void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(player_link, 0x00),
                                                static_cast<u32>(id),
                                                detail::readField<u8>(player_link, 0x08));
            void* acquired = nullptr;
            if (proc != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x100758f4u);
                }
                if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
                    proc = nullptr;
                }
                acquired = botw::abi::call<void*>(0x031f9dc0u, access.ptr(), proc);
            }
            if (lock != nullptr) {
                botw::abi::call<void>(0x030bb69cu, lock);
            }
            if (acquired != nullptr) {
                if (void* pos = botw::abi::call<void*>(0x030e16f8u, access.ptr())) {
                    botw::abi::call<void>(0x03471444u, nav, pos);
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
    }

    const u32 nan_bits = readNanBits();
    botw::GuestLocal<sead::Vector3f> vec;
    detail::writeField<u32>(vec.ptr(), 0x00, nan_bits);
    detail::writeField<u32>(vec.ptr(), 0x04, nan_bits);
    detail::writeField<u32>(vec.ptr(), 0x08, nan_bits);

    if (callVirtual<u32>(0x104u) != 0u) {
        const u32 c_914 = detail::readGlobal<u32>(0x10075914u);
        detail::writeField<u32>(this, 0x4c, c_914);
        detail::writeField<u32>(this, 0x48, c_914);
    }

    detail::writeField<u32>(vec.ptr(), 0x00, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(vec.ptr(), 0x04, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(vec.ptr(), 0x08, detail::readField<u32>(actor, 0x220));
    botw::abi::call<void>(0x03448b44u, obj, scaled_speed);
    botw::abi::call<void>(0x0344a29cu, obj, vec.ptr());

    botw::GuestLocal<sead::Vector3f> out_vel;
    botw::abi::call<void>(0x0344c0b8u, obj, out_vel.ptr());
    botw::GuestLocal<sead::Vector3f> tmp_vel;
    detail::copyWords(tmp_vel.ptr(), out_vel.ptr(), 3u);
    botw::abi::call<void>(0x03467c58u, nav, tmp_vel.ptr());
    botw::abi::call<void>(0x03467cfcu, nav, vec.ptr());

    if (detail::readBool(*mIsIgnoreSameAS_s)) {
        auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
        if (cur_as->isEqual(mASName_s)) {
            return;
        }
    }

    const f32 blend = detail::readGlobal<f32>(0x10075908u);
    botw::abi::call<void>(0x0370dcf8u, as_ctrl, &mASName_s, 0u, 0u, 1u, blend, blend);
}

void KokkoMove::calc_() {
    if (callVirtual<u32>(0x2cu) != 0u || callVirtual<u32>(0x24u) != 0u) {
        return;
    }
    if (detail::readField<u8>(this, 0x54) != 0u) {
        detail::writeField<u8>(this, 0x54, 0u);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    void* nav = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    void* obj = nullptr;
    if (!nav || !(obj = botw::abi::call<void*>(0x037966a8u, actor)) ||
        !detail::readPtr(actor, 0x394)) {
        setFailed();
        return;
    }

    const bool is_mode_zero = botw::abi::call<u32>(0x0344a464u, obj) == 0u;
    void* mutex = detail::fieldPtr(nav, 0x198);
    botw::abi::call<void>(0x030bb668u, mutex);
    const u32 nav_state = detail::readField<u8>(nav, 0x248);
    botw::abi::call<void>(0x030bb69cu, mutex);

    switch (nav_state) {
    case 0:
        if ((detail::readField<u32>(nav, 0x1d4) & 0x41000u) == 0u) {
            botw::abi::call<void>(0x034676b4u, nav, detail::ptrOf(mTargetPos_d));
        }
        if (!is_mode_zero) {
            return;
        }
        break;
    case 1:
        break;
    case 2:
        setFinished();
        if (!is_mode_zero) {
            return;
        }
        break;
    case 3:
        if (!is_mode_zero) {
            return;
        }
        setFailed();
        break;
    default:
        if (!is_mode_zero) {
            return;
        }
        break;
    }

    if (callVirtual<u32>(0x2cu) != 0u || callVirtual<u32>(0x24u) != 0u) {
        return;
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x3c));
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x48));

    const f32 eps = detail::readGlobal<f32>(0x10075918u);
    const f32 zero = detail::readGlobal<f32>(0x10075904u);
    const f32 one = detail::readGlobal<f32>(0x1007591cu);
    botw::GuestLocal<sead::Vector3f> dir;
    if (detail::readField<f32>(this, 0x48) > eps) {
        botw::abi::call<void>(0x030bb668u, mutex);
        const u32 dx = detail::readField<u32>(nav, 0x1f0);
        const u32 dz = detail::readField<u32>(nav, 0x1f8);
        botw::abi::call<void>(0x030bb69cu, mutex);
        detail::writeField<u32>(dir.ptr(), 0x00, dx);
        detail::writeField<u32>(dir.ptr(), 0x04, detail::readGlobal<u32>(0x10075904u));
        detail::writeField<u32>(dir.ptr(), 0x08, dz);
    } else {
        const f32 px = detail::readField<f32>(actor, 0x204);
        const f32 pz = detail::readField<f32>(actor, 0x224);
        auto* target = detail::ptrOf(mTargetPos_d);
        const f32 tx = static_cast<f32>(target->x);
        const f32 tz = static_cast<f32>(target->z);
        detail::writeField<f32>(dir.ptr(), 0x00, tx - px);
        detail::writeField<f32>(dir.ptr(), 0x04, zero);
        detail::writeField<f32>(dir.ptr(), 0x08, tz - pz);
    }

    const f32 dir_x = detail::readField<f32>(dir.ptr(), 0x00);
    const f32 dir_z = detail::readField<f32>(dir.ptr(), 0x08);
    const f32 horiz_sq = dir_x * dir_x + dir_z * dir_z;
    if (!(horiz_sq > eps)) {
        detail::writeField<u32>(dir.ptr(), 0x00, detail::readField<u32>(obj, 0x34) ^ 0x80000000u);
        detail::writeField<u32>(dir.ptr(), 0x04, detail::readField<u32>(obj, 0x38) ^ 0x80000000u);
        detail::writeField<u32>(dir.ptr(), 0x08, detail::readField<u32>(obj, 0x3c) ^ 0x80000000u);
        if (!(detail::readField<f32>(this, 0x3c) > eps)) {
            const f32 ang = static_cast<f32>(*mAngularSpeed_s);
            const f32 turn_time = detail::readGlobal<f32>(0x10075920u) / (ang + ang);
            detail::writeField<f32>(this, 0x40, turn_time);
            detail::writeField<f32>(this, 0x3c, turn_time);
        }
    }

    auto approxInvSqrt = [](f32 value) -> f32 {
        const f32 half = detail::readGlobal<f32>(0x10075924u);
        const f32 three = detail::readGlobal<f32>(0x10075928u);
        const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(value)));
        const f32 est_sq = est * est;
        const f32 half_est = est * half;
        return (-std::fmaf(est_sq, value, -three)) * half_est;
    };

    const f32 norm_x = detail::readField<f32>(dir.ptr(), 0x00);
    const f32 norm_y = detail::readField<f32>(dir.ptr(), 0x04);
    const f32 norm_z = detail::readField<f32>(dir.ptr(), 0x08);
    const f32 dir_sq = std::fmaf(norm_y, norm_y, norm_x * norm_x) + norm_z * norm_z;
    if (dir_sq > zero) {
        const f32 inv_len = approxInvSqrt(dir_sq);
        detail::writeField<f32>(dir.ptr(), 0x08, norm_z * inv_len);
        detail::writeField<f32>(dir.ptr(), 0x00, norm_x * inv_len);
        detail::writeField<f32>(dir.ptr(), 0x04, norm_y * inv_len);
    }

    if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
        detail::writeGlobal<u32>(0x10485d38u, 1u);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    const u32 nan_bits = detail::readGlobal<u32>(0x10486b1cu);
    botw::GuestLocal<sead::Vector3f> out_dir;
    detail::writeField<u32>(out_dir.ptr(), 0x00, nan_bits);
    detail::writeField<u32>(out_dir.ptr(), 0x04, nan_bits);
    detail::writeField<u32>(out_dir.ptr(), 0x08, nan_bits);

    const f32 target_yaw =
        botw::abi::call<f32>(0x04210e90u, detail::readField<f32>(dir.ptr(), 0x08),
                             detail::readField<f32>(dir.ptr(), 0x00));
    const f32 cur_yaw = botw::abi::call<f32>(0x04210e90u, detail::readField<f32>(obj, 0x3c),
                                             detail::readField<f32>(obj, 0x34));
    f32 diff = target_yaw - cur_yaw;
    f32 speed = static_cast<f32>(*mSpeed_s) * detail::readGlobal<f32>(0x1007590cu);
    const f32 pi = detail::readGlobal<f32>(0x10075920u);
    const f32 two_pi = detail::readGlobal<f32>(0x1007592cu);
    if (diff > pi) {
        diff -= two_pi;
    } else if (diff < detail::readGlobal<f32>(0x10075930u)) {
        diff += two_pi;
    }

    const f32 abs_diff = std::fabs(diff);
    const f32 small_angle = detail::readGlobal<f32>(0x10075934u);
    if (abs_diff < small_angle) {
        const u32 neg_one_bits = detail::readGlobal<u32>(0x10075908u);
        detail::writeField<u32>(this, 0x40, neg_one_bits);
        detail::writeField<u32>(this, 0x3c, neg_one_bits);
        detail::copyWords(out_dir.ptr(), dir.ptr(), 3u);
    } else {
        f32 turn_rate = 0.0f;
        f32 timer_48 = 0.0f;
        if (detail::readField<f32>(this, 0x3c) > eps) {
            timer_48 = detail::readField<f32>(this, 0x48);
            speed *= detail::readGlobal<f32>(0x10075924u);
            const f32 ang = static_cast<f32>(*mAngularSpeed_s);
            turn_rate = ang + ang;
        } else if (!(abs_diff < detail::readGlobal<f32>(0x10075938u)) || !(diff > zero)) {
            timer_48 = detail::readField<f32>(this, 0x48);
            turn_rate = static_cast<f32>(*mAngularSpeed_s);
        } else {
            turn_rate = -static_cast<f32>(*mAngularSpeed_s);
            timer_48 = detail::readField<f32>(this, 0x48);
        }
        if (timer_48 > eps) {
            const f32 neg_one = detail::readGlobal<f32>(0x10075908u);
            const f32 sign = turn_rate >= 0.0f ? one : neg_one;
            turn_rate = (abs_diff / timer_48) * sign;
        }

        const f32 yaw_step = botw::abi::call<f32>(0x022c66a4u, this, turn_rate);
        botw::GuestLocal<sead::Vector3f> euler;
        detail::writeField<u32>(euler.ptr(), 0x00, detail::readGlobal<u32>(0x10075904u));
        detail::writeField<f32>(euler.ptr(), 0x04, yaw_step);
        detail::writeField<u32>(euler.ptr(), 0x08, detail::readGlobal<u32>(0x10075904u));
        botw::GuestLocal<detail::LocalStorage<0x24>> rot_mtx;
        botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), euler.ptr());

        const f32 fx = detail::readField<f32>(obj, 0x34);
        const f32 fy = detail::readField<f32>(obj, 0x38);
        const f32 fz = detail::readField<f32>(obj, 0x3c);
        const f32 m00 = detail::readField<f32>(rot_mtx.ptr(), 0x00);
        const f32 m01 = detail::readField<f32>(rot_mtx.ptr(), 0x04);
        const f32 m02 = detail::readField<f32>(rot_mtx.ptr(), 0x08);
        const f32 m20 = detail::readField<f32>(rot_mtx.ptr(), 0x18);
        const f32 m21 = detail::readField<f32>(rot_mtx.ptr(), 0x1c);
        const f32 m22 = detail::readField<f32>(rot_mtx.ptr(), 0x20);
        const f32 new_x = std::fmaf(m02, fz, std::fmaf(m00, fx, m01 * fy));
        const f32 new_z = std::fmaf(m22, fz, std::fmaf(m20, fx, m21 * fy));
        const f32 new_sq = std::fmaf(new_x, new_x, new_z * new_z);
        detail::writeField<f32>(out_dir.ptr(), 0x00, new_x);
        detail::writeField<f32>(out_dir.ptr(), 0x04, zero);
        detail::writeField<f32>(out_dir.ptr(), 0x08, new_z);
        if (new_sq > zero) {
            const f32 inv_len = approxInvSqrt(new_sq);
            detail::writeField<f32>(out_dir.ptr(), 0x08, new_z * inv_len);
            detail::writeField<f32>(out_dir.ptr(), 0x00, new_x * inv_len);
            detail::writeField<f32>(out_dir.ptr(), 0x04, zero * inv_len);
        }
    }

    botw::abi::call<void>(0x0344a29cu, obj, out_dir.ptr());
    botw::abi::call<void>(0x0344b2bcu, obj, detail::fieldPtr(obj, 0x34));
    botw::abi::call<void>(0x03448b44u, obj, speed);

    const f32 abs_speed = std::fabs(speed);
    const f32 max_speed = detail::readGlobal<f32>(0x10075910u);
    auto updateNavSpeed = [&]() {
        if (!(max_speed < abs_speed) && !std::isnan(speed) && !(speed < zero)) {
            botw::abi::call<void>(0x030bb668u, mutex);
            detail::writeField<f32>(nav, 0x270, speed);
            detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x400u);
            botw::abi::call<void>(0x030bb69cu, mutex);
        }
    };
    updateNavSpeed();

    const void* nav_sub4 = detail::readPtr(nav, 0x04);
    const void* nav_sub78 = detail::readPtr(nav_sub4, 0x78);
    const f32 min_speed = detail::readField<f32>(nav_sub78, 0x08);
    if (!(speed < min_speed)) {
        f32 clamped_speed = speed;
        if (max_speed < std::fabs(clamped_speed)) {
            clamped_speed = detail::readGlobal<f32>(0x102c8ce0u);
        }
        botw::abi::call<void>(0x030bb668u, mutex);
        detail::writeField<f32>(nav, 0x274, clamped_speed);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x800u);
        botw::abi::call<void>(0x030bb69cu, mutex);
    }

    botw::abi::call<void>(0x0344a2b8u, obj, one);
    botw::abi::call<void>(0x0344a2c8u, obj, zero);
    updateNavSpeed();
}

void KokkoMove::leave_() {
    void* nav = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!nav || !obj)
        return;
    if (!detail::readBool(*mAvoidPlayer_s)) {
        botw::abi::call<void>(0x03471628u, nav);
    }
    botw::abi::call<void>(0x0344a2b8u, obj, 1.0f);
    botw::abi::call<void>(0x0344a2c8u, obj, 0.0f);
    botw::abi::call<void>(0x03448b44u, obj, 0.0f);
}

void KokkoMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAngularSpeed_s, "AngularSpeed");
    getStaticParam(&mNavMeshGoalDistanceTolerance_s, "NavMeshGoalDistanceTolerance");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mAvoidPlayer_s, "AvoidPlayer");
    getStaticParam(&mUseLocalSteering_s, "UseLocalSteering");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool KokkoMove::init_(sead::Heap* heap) { return true; }

bool KokkoMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489844u, 0x10489840u, 0x100758e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100758d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100758c4u>>(type);
}

BOTW_EXPORT(0x022c5f14, &KokkoMove::enter_);
BOTW_EXPORT(0x022c6724, &KokkoMove::calc_);
BOTW_EXPORT(0x022c6f54, &KokkoMove::leave_);
BOTW_EXPORT(0x022c7020, &KokkoMove::loadParams_);

BOTW_EXPORT(0x022c5eb8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c5f0c, &KokkoMove::init_);
BOTW_EXPORT(0x022c756c, &KokkoMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
