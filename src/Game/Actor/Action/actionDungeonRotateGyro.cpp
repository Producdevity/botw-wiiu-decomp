// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonRotateGyro.h"
#include "Game/Actor/linkHandle.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct Matrix33f {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(Matrix33f, 0x24);

struct Matrix34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(Matrix34f, 0x30);

struct Quatf {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
    be<f32> w{};
};
BOTW_CHECK_SIZE(Quatf, 0x10);

struct GyroActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GyroActorRef, 0x0c);

// Starts from the largest of the four components, so that no small value is divided by.
void matrixToQuat(Quatf& q, const be<f32> (*m)[3]) {
    const f32 xx = m[0][0];
    const f32 yy = m[1][1];
    const f32 zz = m[2][2];
    const f32 w_sq = 0.25f * (xx + yy + zz + 1.0f);
    const f32 x_sq = detail::nmsub(0.5f, yy + zz, w_sq);
    const f32 y_sq = detail::nmsub(0.5f, zz + xx, w_sq);
    const f32 z_sq = detail::nmsub(0.5f, xx + yy, w_sq);

    // Difference and sum of the two elements that mirror each other.
    const auto diff = [m](s32 r, s32 c) {
        return static_cast<f32>(m[r][c]) - static_cast<f32>(m[c][r]);
    };
    const auto sum = [m](s32 r, s32 c) {
        return static_cast<f32>(m[r][c]) + static_cast<f32>(m[c][r]);
    };
    const auto inverse_root = [](f32 value) {
        return value > 0.0f ? detail::invSqrt(value) : 0.0f;
    };

    enum class Largest { X, Y, Z, W };
    Largest largest = y_sq > z_sq ? Largest::Y : Largest::Z;
    if (w_sq > x_sq && w_sq > y_sq)
        largest = w_sq > z_sq ? Largest::W : Largest::Z;
    else if (!(w_sq > x_sq) && x_sq > y_sq)
        largest = x_sq > z_sq ? Largest::X : Largest::Z;

    switch (largest) {
    case Largest::W: {
        const f32 inv = inverse_root(w_sq);
        const f32 scale = inv * 0.25f;
        q.w = w_sq * inv;
        q.x = diff(2, 1) * scale;
        q.y = diff(0, 2) * scale;
        q.z = diff(1, 0) * scale;
        break;
    }
    case Largest::X: {
        const f32 inv = inverse_root(x_sq);
        const f32 scale = inv * 0.25f;
        q.x = x_sq * inv;
        q.w = diff(2, 1) * scale;
        q.y = sum(0, 1) * scale;
        q.z = sum(0, 2) * scale;
        break;
    }
    case Largest::Y: {
        const f32 inv = inverse_root(y_sq);
        const f32 scale = inv * 0.25f;
        q.y = y_sq * inv;
        q.w = diff(0, 2) * scale;
        q.z = sum(1, 2) * scale;
        q.x = sum(1, 0) * scale;
        break;
    }
    case Largest::Z: {
        const f32 inv = inverse_root(z_sq);
        const f32 scale = inv * 0.25f;
        q.z = z_sq * inv;
        q.w = diff(1, 0) * scale;
        q.x = sum(2, 0) * scale;
        q.y = sum(2, 1) * scale;
        break;
    }
    }
}

f32 lengthSq(const sead::Vector3f& v) {
    const f32 x = static_cast<f32>(v.x);
    const f32 y = static_cast<f32>(v.y);
    const f32 z = static_cast<f32>(v.z);
    return std::fmaf(z, z, std::fmaf(x, x, y * y));
}

f32 getTimeMgrFloat(s32 base_offset) {
    const void* time_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 idx = botw::abi::call<u32>(0x020077c4u);
    const u32 slot =
        detail::readField<u32>(detail::globalPtr(0x1054aba0u), static_cast<s32>(idx * 4u));
    const s32 off = base_offset + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    const void* ptr = detail::readPtr(time_mgr, off);
    return detail::readField<f32>(ptr, 0x00);
}

f32 columnAngleDelta(const be<f32> (&cur)[3][3], const be<f32> (&prev)[3][3], s32 col) {
    botw::GuestLocal<sead::Vector3f> v_cur{};
    v_cur->x = static_cast<f32>(cur[0][col]);
    v_cur->y = static_cast<f32>(cur[1][col]);
    v_cur->z = static_cast<f32>(cur[2][col]);

    botw::GuestLocal<sead::Vector3f> v_prev{};
    v_prev->x = static_cast<f32>(prev[0][col]);
    v_prev->y = static_cast<f32>(prev[1][col]);
    v_prev->z = static_cast<f32>(prev[2][col]);

    const f32 dot = std::fmaf(static_cast<f32>(v_cur->z), static_cast<f32>(v_prev->z),
                              static_cast<f32>(v_cur->x) * static_cast<f32>(v_prev->x) +
                                  static_cast<f32>(v_cur->y) * static_cast<f32>(v_prev->y));
    botw::GuestLocal<sead::Vector3f> cross_v{};
    botw::abi::call<void>(0x03c6fc8cu, v_cur.ptr(), v_prev.ptr(), cross_v.ptr());
    const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross_v.ptr());
    const f32 ang = std::fabs(botw::abi::call<f32>(0x02022574u, cross_len, dot));

    constexpr f32 kPi = 3.1415927410125732f;
    constexpr f32 kTwoPi = 6.2831854820251465f;
    return ang > kPi ? kTwoPi - ang : ang;
}

} // namespace

void DungeonRotateGyro::calc_() {
    void* actor = detail::ptrOf(mActor);

    botw::GuestLocal<Matrix34f> out_mtx{};
    std::memcpy(out_mtx.ptr(), detail::globalPtr(0x10549864u), sizeof(Matrix34f));

    const auto* zero_vec = detail::globalPtr<const sead::Vector3f>(0x10549dd0u);
    f32 zero_x = static_cast<f32>(zero_vec->x);
    f32 zero_y = static_cast<f32>(zero_vec->y);
    f32 zero_z = static_cast<f32>(zero_vec->z);

    botw::GuestLocal<Matrix34f> cam_mtx{};
    for (s32 r = 0; r < 3; ++r) {
        for (s32 c = 0; c < 3; ++c)
            cam_mtx->m[r][c] = mInitCamMtx[r][c];
    }
    cam_mtx->m[0][3] = zero_x;
    cam_mtx->m[1][3] = zero_y;
    cam_mtx->m[2][3] = zero_z;

    const void* pad_info = botw::abi::call<const void*>(0x02da9ff8u);
    if (pad_info != nullptr) {
        botw::GuestLocal<Matrix33f> gyro_mtx{};
        std::memcpy(gyro_mtx.ptr(), detail::fieldPtr(pad_info, 0x34), sizeof(Matrix33f));

        botw::GuestLocal<Matrix34f> target_mtx34{};
        std::memcpy(target_mtx34.ptr(), detail::globalPtr(0x10549864u), sizeof(Matrix34f));

        botw::GuestLocal<sead::Vector3f> rot_axis{};
        botw::abi::call<void>(0x037cee38u, rot_axis.ptr(), &mBaseGyroMtx, gyro_mtx.ptr(),
                              detail::globalPtr(0x10549de8u));
        const f32 axis_len = botw::abi::call<f32>(0x03c6fcf0u, rot_axis.ptr());

        f32 ax = static_cast<f32>(rot_axis->x);
        f32 ay = static_cast<f32>(rot_axis->y);
        f32 az = static_cast<f32>(rot_axis->z);
        const f32 len_sq = lengthSq(*rot_axis.ptr());
        if (len_sq > 0.0f) {
            const f32 inv = detail::invSqrt(len_sq);
            ax *= inv;
            ay *= inv;
            az *= inv;
        }

        botw::GuestLocal<sead::Vector3f> scaled_axis{};
        scaled_axis->x = ax * axis_len;
        scaled_axis->y = ay * axis_len;
        scaled_axis->z = az * axis_len;

        botw::abi::call<void>(0x03c6fdb4u, cam_mtx.ptr(), scaled_axis.ptr(), scaled_axis.ptr());
        const f32 world_ang = botw::abi::call<f32>(0x03c6fcf0u, scaled_axis.ptr());

        const f32 w_len_sq = lengthSq(*scaled_axis.ptr());
        if (w_len_sq > 0.0f) {
            const f32 inv = detail::invSqrt(w_len_sq);
            scaled_axis->x = static_cast<f32>(scaled_axis->x) * inv;
            scaled_axis->y = static_cast<f32>(scaled_axis->y) * inv;
            scaled_axis->z = static_cast<f32>(scaled_axis->z) * inv;
        }

        botw::abi::call<void>(0x02017804u, cam_mtx.ptr(), scaled_axis.ptr(), world_ang);

        botw::GuestLocal<Matrix34f> actor_init_mtx{};
        std::memcpy(actor_init_mtx.ptr(), detail::globalPtr(0x10549864u), sizeof(Matrix34f));
        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(actor, 0x22c), actor_init_mtx.ptr());
        botw::abi::call<void>(0x03c6fe90u, actor_init_mtx.ptr(), cam_mtx.ptr(), target_mtx34.ptr());

        const bool use_inst_slerp = detail::readBool(*detail::ptrOf(mIsUseInstParamSlerpRatio_s));
        const auto* gyro_slerp_ptr = detail::ptrOf(mGyroSlerpRatio_m);
        // Wii U codegen speculatively loads *mGyroSlerpRatio_m before testing the flag.
        (void)*reinterpret_cast<const volatile u32*>(gyro_slerp_ptr);
        const f32 slerp_ratio = use_inst_slerp ? static_cast<f32>(*detail::ptrOf(mSlerpRatio_s))
                                               : static_cast<f32>(*gyro_slerp_ptr);

        botw::GuestLocal<Matrix33f> target_mtx33{};
        for (s32 r = 0; r < 3; ++r) {
            for (s32 c = 0; c < 3; ++c)
                target_mtx33->m[r][c] = target_mtx34->m[r][c];
        }

        const f32 dt = getTimeMgrFloat(0xc0);
        slerpRotation(mCurRotMtx, mCurRotMtx, target_mtx33->m, slerp_ratio * dt);

        constexpr f32 kDead = 0.0010000000474974513f;
        for (s32 col = 0; col < 3; ++col) {
            const f32 c0 = static_cast<f32>(mCurRotMtx[0][col]);
            const f32 c1 = static_cast<f32>(mCurRotMtx[1][col]);
            const f32 c2 = static_cast<f32>(mCurRotMtx[2][col]);
            const f32 d0 = c0 - static_cast<f32>(mCachedAxes[col].x);
            const f32 d1 = c1 - static_cast<f32>(mCachedAxes[col].y);
            const f32 d2 = c2 - static_cast<f32>(mCachedAxes[col].z);
            if (-kDead > d0 || d0 > kDead || -kDead > d1 || d1 > kDead || -kDead > d2 ||
                d2 > kDead) {
                mCachedAxes[col].x = c0;
                mCachedAxes[col].y = c1;
                mCachedAxes[col].z = c2;
            }
        }

        botw::GuestLocal<sead::Vector3f> ang_deltas{};
        ang_deltas->x = columnAngleDelta(mCurRotMtx, mPrevRotMtx, 0);
        ang_deltas->y = columnAngleDelta(mCurRotMtx, mPrevRotMtx, 1);
        ang_deltas->z = columnAngleDelta(mCurRotMtx, mPrevRotMtx, 2);

        f32 ang_len = botw::abi::call<f32>(0x03c6fcf0u, ang_deltas.ptr());
        const f32 dt_sec = getTimeMgrFloat(0x3c);
        if (dt_sec > 0.0f)
            ang_len /= dt_sec;

        f32 speed_val = ang_len * 500.0f;
        if (speed_val < 0.0f)
            speed_val = 0.0f;
        else if (speed_val > 100.0f)
            speed_val = 100.0f;

        const s32 hist_idx = static_cast<s32>(mSpeedHistoryIdx);
        detail::writeField<f32>(this, 0xe0 + hist_idx * 4, speed_val);
        const s32 next_idx =
            static_cast<s32>(static_cast<u32>(static_cast<s32>(mSpeedHistoryIdx)) + 1u);
        mSpeedHistoryIdx = next_idx % 6;

        std::memcpy(mPrevRotMtx, mCurRotMtx, sizeof(mPrevRotMtx));
        zero_x = static_cast<f32>(zero_vec->x);
        zero_y = static_cast<f32>(zero_vec->y);
        zero_z = static_cast<f32>(zero_vec->z);
    }

    botw::abi::call<void>(0x037d0130u, &mCurRotMtx, &mCachedAxes[2], &mCachedAxes[1], 0u);

    for (s32 r = 0; r < 3; ++r) {
        for (s32 c = 0; c < 3; ++c)
            out_mtx->m[r][c] = mCurRotMtx[r][c];
    }
    out_mtx->m[0][3] = zero_x;
    out_mtx->m[1][3] = zero_y;
    out_mtx->m[2][3] = zero_z;

    botw::GuestLocal<Matrix34f> trans_mtx{};
    std::memcpy(trans_mtx.ptr(), detail::globalPtr(0x10549864u), sizeof(Matrix34f));

    const f32 px = detail::readField<f32>(actor, 0x238);
    const f32 py = detail::readField<f32>(actor, 0x248);
    const f32 pz = detail::readField<f32>(actor, 0x258);

    botw::abi::call<void>(0x03c7006cu, trans_mtx.ptr(), -px, -py, -pz);
    botw::abi::call<void>(0x03c6fe90u, out_mtx.ptr(), trans_mtx.ptr(), out_mtx.ptr());
    botw::abi::call<void>(0x03c7006cu, trans_mtx.ptr(), px, py, pz);
    botw::abi::call<void>(0x03c6fe90u, trans_mtx.ptr(), out_mtx.ptr(), out_mtx.ptr());

    void* dgn_mgr = detail::readGlobalPtr(0x1047c3d8u);
    void* sub_f0 = detail::readPtr(dgn_mgr, 0xf0);
    if (sub_f0 != nullptr) {
        botw::abi::call<void>(0x034d3de8u, sub_f0, &mCtrlArg24, out_mtx.ptr(),
                              static_cast<u32>(mCtrlArg20));
    }

    f32 avg_speed = 0.0f;
    for (s32 i = 0; i < 6; ++i)
        avg_speed += static_cast<f32>(mSpeedHistory[i]);
    avg_speed /= 6.0f;

    void* xlink = detail::readPtr(actor, 0x398);
    if (xlink != nullptr) {
        void* user_inst = detail::readPtr(xlink, 0x44);
        if (user_inst != nullptr)
            botw::abi::call<void>(0x03b9fe0cu, user_inst, 3u, avg_speed);
    }

    void* snd_handle = detail::ptrOf(mSoundHandle);
    if (snd_handle == nullptr)
        return;

    if (!(avg_speed < 1.0f)) {
        const void* ev = detail::readPtr(snd_handle, 0x00);
        if (ev == nullptr ||
            detail::readField<u32>(ev, 0x0c) != detail::readField<u32>(snd_handle, 0x04)) {
            botw::abi::call<void>(0x0359bb54u, actor, detail::globalPtr(0x10036658u),
                                  detail::ptrOf(mSoundHandle));
        }
    } else {
        const void* ev = detail::readPtr(snd_handle, 0x00);
        if (ev != nullptr &&
            detail::readField<u32>(ev, 0x0c) == detail::readField<u32>(snd_handle, 0x04)) {
            void* user_inst = detail::readPtr(ev, 0x10);
            const void* fmt = detail::globalPtr(0x10036624u);
            const void* name1 = detail::readPtr(detail::readPtr(ev, 0x14), 0x00);
            botw::abi::call<void>(0x03b9f470u, user_inst, fmt, name1);

            void* ev2 = detail::readPtr(snd_handle, 0x00);
            const void* name2 = detail::readPtr(detail::readPtr(ev2, 0x14), 0x00);
            botw::abi::call<void>(0x03ba12a8u, user_inst, ev2, fmt, name2);
            botw::abi::call<void>(0x03b95ad8u, detail::readPtr(snd_handle, 0x00), -1);
        }
    }
}

void slerpRotation(be<f32> (*out)[3], const be<f32> (*from)[3], const be<f32> (*to)[3], f32 ratio) {
    botw::GuestLocal<Quatf> quat_from;
    matrixToQuat(*quat_from, from);
    botw::GuestLocal<Quatf> quat_to;
    matrixToQuat(*quat_to, to);

    botw::GuestLocal<Quatf> quat;
    botw::abi::call<void>(0x03c7012cu, quat_from.ptr(), quat_to.ptr(), quat.ptr(), ratio);
    botw::abi::call<void>(0x0203d48cu, out, quat.ptr());
}

bool DungeonRotateGyro::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048809cu, 0x10488098u, 0x10036614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10036604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100365f4u>>(type);
}

void DungeonRotateGyro::loadParams_() {
    getStaticParam(&mSlerpRatio_s, "SlerpRatio");
    getStaticParam(&mIsUseInstParamSlerpRatio_s, "IsUseInstParamSlerpRatio");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mGyroSlerpRatio_m, "GyroSlerpRatio");
}

bool DungeonRotateGyro::init_(sead::Heap* heap) {
    void* obj_1 = botw::abi::call<void*>(0x0308e5a0u, 8u, heap, 4u);
    if (obj_1 == nullptr) {
        detail::writePtr(this, 0xdc, obj_1);
        return true;
    }
    detail::writeField<u32>(obj_1, 0x4, static_cast<u32>(0u));
    detail::writeField<u32>(obj_1, 0x0, static_cast<u32>(0u));
    detail::writePtr(this, 0xdc, obj_1);
    return true;
}

void DungeonRotateGyro::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    mCtrlArg24 = detail::readField<u32>(actor, 0x3b8);
    mCtrlArg20 = static_cast<u32>(*detail::ptrOf(mInitDgnPriority_m));

    botw::GuestLocal<Matrix34f> actor_mtx{};
    botw::abi::call<void>(0x037985e0u, actor, actor_mtx.ptr());

    for (s32 r = 0; r < 3; ++r)
        std::memcpy(&mCurRotMtx[r][0], &actor_mtx->m[r][0], sizeof(be<f32>) * 3u);

    botw::GuestLocal<GyroActorRef> player_handle{};
    botw::abi::call<void>(0x02d41c94u, player_handle.ptr());
    const auto* player_mtx = botw::abi::call<const Matrix34f*>(0x030e3a9cu, player_handle.ptr());

    botw::GuestLocal<Matrix34f> cam_mtx{};
    std::memcpy(cam_mtx.ptr(), player_mtx, sizeof(Matrix34f));

    const f32 vx = static_cast<f32>(cam_mtx->m[0][2]);
    const f32 vz = static_cast<f32>(cam_mtx->m[2][2]);
    botw::GuestLocal<sead::Vector3f> cam_fwd{};
    cam_fwd->x = vx;
    cam_fwd->y = 0.0f;
    cam_fwd->z = vz;
    const f32 len_sq = std::fmaf(vx, vx, vz * vz);
    if (len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(len_sq);
        cam_fwd->x = vx * inv;
        cam_fwd->z = vz * inv;
    }

    botw::GuestLocal<sead::Vector3f> up_vec{};
    std::memcpy(up_vec.ptr(), detail::globalPtr(0x10549de8u), sizeof(sead::Vector3f));

    botw::GuestLocal<sead::Vector3f> cam_right{};
    botw::abi::call<void>(0x03c6fc8cu, up_vec.ptr(), cam_fwd.ptr(), cam_right.ptr());

    const f32 r_len_sq = lengthSq(*cam_right);
    if (r_len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(r_len_sq);
        cam_right->x = static_cast<f32>(cam_right->x) * inv;
        cam_right->y = static_cast<f32>(cam_right->y) * inv;
        cam_right->z = static_cast<f32>(cam_right->z) * inv;
    }

    std::memcpy(&mInitCamMtx[0][0], &cam_right->x, sizeof(be<f32>));
    std::memcpy(&mInitCamMtx[0][1], &up_vec->x, sizeof(be<f32>));
    std::memcpy(&mInitCamMtx[0][2], &cam_fwd->x, sizeof(be<f32>));
    std::memcpy(&mInitCamMtx[1][0], &cam_right->y, sizeof(be<f32>));
    std::memcpy(&mInitCamMtx[1][1], &up_vec->y, sizeof(be<f32>));
    std::memcpy(&mInitCamMtx[1][2], &cam_fwd->y, sizeof(be<f32>));
    std::memcpy(&mInitCamMtx[2][0], &cam_right->z, sizeof(be<f32>));
    std::memcpy(&mInitCamMtx[2][1], &up_vec->z, sizeof(be<f32>));
    std::memcpy(&mInitCamMtx[2][2], &cam_fwd->z, sizeof(be<f32>));

    for (s32 col = 0; col < 3; ++col) {
        std::memcpy(&mCachedAxes[col].x, &actor_mtx->m[0][col], sizeof(be<f32>));
        std::memcpy(&mCachedAxes[col].y, &actor_mtx->m[1][col], sizeof(be<f32>));
        std::memcpy(&mCachedAxes[col].z, &actor_mtx->m[2][col], sizeof(be<f32>));
    }

    if (const void* pad_info = botw::abi::call<const void*>(0x02da9ff8u))
        std::memcpy(mBaseGyroMtx, detail::fieldPtr(pad_info, 0x34), sizeof(mBaseGyroMtx));

    botw::abi::call<void>(0x031f9d70u, player_handle.ptr(), 2u);

    std::memcpy(mPrevRotMtx, mCurRotMtx, sizeof(mPrevRotMtx));
    for (s32 i = 0; i < 6; ++i)
        mSpeedHistory[i] = 0.0f;
    mSpeedHistoryIdx = 0;
}

void DungeonRotateGyro::leave_() {
    constexpr u32 kFadeLog = 0x10036624u;
    if (const auto* sound = static_cast<const actor::LinkHandle*>(detail::ptrOf(mSoundHandle)))
        sound->fade(kFadeLog);
}

BOTW_EXPORT(0x021781ac, &DungeonRotateGyro::init_);
BOTW_EXPORT(0x021781fc, &DungeonRotateGyro::enter_);
BOTW_EXPORT(0x0217852c, &DungeonRotateGyro::calc_);
BOTW_EXPORT(0x021794bc, &DungeonRotateGyro::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02179114, &DungeonRotateGyro::loadParams_);
BOTW_EXPORT(0x02179070, &DungeonRotateGyro::leave_);
BOTW_EXPORT(0x02179578, &slerpRotation);

} // namespace uking::action
