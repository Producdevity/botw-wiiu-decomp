// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBirdEscape.h"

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

struct ASNamePair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(ASNamePair, 0x08);

f32 randUnitF32() {
    const u32 r = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    const u32 bits = (r >> 9) | 0x3f800000u;
    f32 val = 0.0f;
    std::memcpy(&val, &bits, sizeof(val));
    return val - 1.0f;
}

using detail::rotateVecByQuat;

void normalizeVec3(sead::Vector3f& v, f32 k_zero) {
    const f32 vx = static_cast<f32>(v.x);
    const f32 vy = static_cast<f32>(v.y);
    const f32 vz = static_cast<f32>(v.z);
    const f32 len_sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    if (len_sq > k_zero) {
        const f32 inv = detail::invSqrt(len_sq);
        v.x = vx * inv;
        v.y = vy * inv;
        v.z = vz * inv;
    }
}

void rotateDirToward(sead::Vector3f& dir, const sead::Vector3f& target, f32 max_angle, f32 k_zero,
                     f32 k_half, f32 k_one, f32 k_eps) {
    botw::GuestLocal<sead::Vector3f> cross{};
    botw::abi::call<void>(0x03c6fc8cu, &dir, &target, cross.ptr());

    const f32 dot = std::fmaf(static_cast<f32>(dir.z), static_cast<f32>(target.z),
                              static_cast<f32>(dir.x) * static_cast<f32>(target.x) +
                                  static_cast<f32>(dir.y) * static_cast<f32>(target.y));
    const f32 one_plus_dot = dot + k_one;

    f32 qx = k_zero;
    f32 qy = k_zero;
    f32 qz = k_zero;
    f32 qw = k_one;
    if (one_plus_dot > k_eps) {
        const f32 cos_max = botw::abi::call<f32>(0x0205495cu, max_angle);
        if (cos_max > dot) {
            const f32 s2 = (cos_max + k_one) + (cos_max + k_one);
            const f32 inv_s = s2 > k_zero ? detail::invSqrt(s2) : k_zero;
            const f32 sin_max = botw::abi::call<f32>(0x02034470u, max_angle);
            const f32 sin_cur_sq = detail::nmsub(dot, dot, k_one);
            const f32 inv_sin_cur = sin_cur_sq > k_zero ? detail::invSqrt(sin_cur_sq) : k_zero;
            const f32 k = inv_s * (sin_max * inv_sin_cur);
            qx = static_cast<f32>(cross->x) * k;
            qy = static_cast<f32>(cross->y) * k;
            qz = static_cast<f32>(cross->z) * k;
            qw = (s2 * inv_s) * k_half;
        } else {
            const f32 s2 = one_plus_dot + one_plus_dot;
            const f32 inv_s = s2 > k_zero ? detail::invSqrt(s2) : k_zero;
            qx = static_cast<f32>(cross->x) * inv_s;
            qy = static_cast<f32>(cross->y) * inv_s;
            qz = static_cast<f32>(cross->z) * inv_s;
            qw = (s2 * inv_s) * k_half;
        }
    }
    rotateVecByQuat(dir, qx, qy, qz, qw);
}

bool isCurrentASEqual(const void* actor, u32 rodata_addr) {
    const auto* as_name = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(actor, 0x394), 0u, 0u);
    const botw::GuestLocal<sead::SafeString> target_str(
        sead::SafeString::fromGuestAddr(rodata_addr));
    return as_name->isEqual(*target_str);
}

void copyRawVec3(sead::Vector3f& dst, const void* src, s32 off_x, s32 off_y, s32 off_z) {
    const be<u32> rx(detail::readField<u32>(src, off_x));
    const be<u32> ry(detail::readField<u32>(src, off_y));
    const be<u32> rz(detail::readField<u32>(src, off_z));
    std::memcpy(&dst.x, &rx, sizeof(rx));
    std::memcpy(&dst.y, &ry, sizeof(ry));
    std::memcpy(&dst.z, &rz, sizeof(rz));
}

void copyRawF32(be<f32>& dst, u32 raw_bits) {
    const be<u32> val(raw_bits);
    std::memcpy(&dst, &val, sizeof(val));
}

} // namespace

void BirdEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* rb = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (rb == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<be<u32>> mode{};
    *mode.ptr() = 3u;
    botw::abi::call<void>(0x02b61634u, detail::fieldPtr(this, 0x44), rb, mode.ptr());

    const void* actor = detail::ptrOf(mActor);
    mStartPos.x = detail::readField<f32>(actor, 0x204);
    mStartPos.y = detail::readField<f32>(actor, 0x214);
    mStartPos.z = detail::readField<f32>(actor, 0x224);

    f32 fx = detail::readField<f32>(actor, 0x200);
    f32 fy = 0.0f;
    f32 fz = detail::readField<f32>(actor, 0x220);
    mStartDir.x = fx;
    mStartDir.y = fy;
    mStartDir.z = fz;
    const f32 fwd_len_sq = std::fmaf(fx, fx, fz * fz);
    if (fwd_len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(fwd_len_sq);
        mStartDir.x = fx * inv;
        mStartDir.y = fy * inv;
        mStartDir.z = fz * inv;
    }

    sead::Vector3f escape_base = mStartDir;
    if (botw::abi::call<u32>(0x0294e318u, detail::ptrOf(mActor)) != 0u) {
        const auto* threat_pos =
            botw::abi::call<const sead::Vector3f*>(0x0294e940u, detail::ptrOf(mActor));
        // Wii U code reads the returned threat position even though the computed vector is unused.
        (void)*reinterpret_cast<const volatile u32*>(&threat_pos->x);
        (void)*reinterpret_cast<const volatile u32*>(&threat_pos->y);
        (void)*reinterpret_cast<const volatile u32*>(&threat_pos->z);
    }

    const f32 dot_fwd =
        std::fmaf(static_cast<f32>(escape_base.z), static_cast<f32>(mStartDir.z),
                  static_cast<f32>(escape_base.x) * static_cast<f32>(mStartDir.x) +
                      static_cast<f32>(escape_base.y) * static_cast<f32>(mStartDir.y));
    mFieldBC = 0.0f;
    mNeedTurnBack = 1u;
    if (dot_fwd > 0.0f) {
        mNeedTurnBack = 0u;
        escape_base = mStartDir;
    }

    botw::GuestLocal<sead::Vector3f> up_vec{};
    up_vec->x = 0.0f;
    up_vec->y = 1.0f;
    up_vec->z = 0.0f;
    botw::abi::call<void>(0x03c6fc8cu, &mStartDir, up_vec.ptr(), &mSideDir);

    const u32 rnd_sign = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    const s32 sign_i = static_cast<s32>(rnd_sign & 2u) - 1;
    const f32 turn_yaw =
        static_cast<f32>(*detail::ptrOf(mTargetTurnAngle_s)) * static_cast<f32>(sign_i);

    botw::GuestLocal<sead::Vector3f> euler{};
    euler->x = 0.0f;
    euler->y = turn_yaw;
    euler->z = 0.0f;
    botw::GuestLocal<Matrix33f> yaw_mtx{};
    botw::abi::call<void>(0x020344ecu, yaw_mtx.ptr(), euler.ptr());

    const f32 bx = static_cast<f32>(escape_base.x);
    const f32 by = static_cast<f32>(escape_base.y);
    const f32 bz = static_cast<f32>(escape_base.z);
    const f32 ex = std::fmaf(
        static_cast<f32>(yaw_mtx->m[0][2]), bz,
        std::fmaf(static_cast<f32>(yaw_mtx->m[0][0]), bx, static_cast<f32>(yaw_mtx->m[0][1]) * by));
    const f32 ey_c = std::fmaf(
        static_cast<f32>(yaw_mtx->m[1][2]), bz,
        std::fmaf(static_cast<f32>(yaw_mtx->m[1][0]), bx, static_cast<f32>(yaw_mtx->m[1][1]) * by));
    const f32 ez = std::fmaf(
        static_cast<f32>(yaw_mtx->m[2][2]), bz,
        std::fmaf(static_cast<f32>(yaw_mtx->m[2][0]), bx, static_cast<f32>(yaw_mtx->m[2][1]) * by));
    mEscapeDir.x = ex;
    mEscapeDir.y = ey_c;
    mEscapeDir.z = ez;

    const f32 esc_len_sq = std::fmaf(ez, ez, std::fmaf(ex, ex, ey_c * ey_c));
    if (esc_len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(esc_len_sq);
        mEscapeDir.x = ex * inv;
        mEscapeDir.y = ey_c * inv;
        mEscapeDir.z = ez * inv;
    }

    const auto* ey = detail::globalPtr<const sead::Vector3f>(0x10549de8u);
    const f32 upper_angle = static_cast<f32>(*detail::ptrOf(mTargetUpperAngle_s));
    botw::GuestLocal<sead::Vector3f> pitch_axis{};
    botw::abi::call<void>(0x03c6fc8cu, &mEscapeDir, ey, pitch_axis.ptr());

    const f32 cos_cur = std::fmaf(static_cast<f32>(mEscapeDir.z), static_cast<f32>(ey->z),
                                  static_cast<f32>(mEscapeDir.x) * static_cast<f32>(ey->x) +
                                      static_cast<f32>(mEscapeDir.y) * static_cast<f32>(ey->y));
    const f32 one_plus_cos = cos_cur + 1.0f;

    f32 qx = 0.0f;
    f32 qy = 0.0f;
    f32 qz = 0.0f;
    f32 qw = 1.0f;
    if (one_plus_cos > 1.1920928955078125e-06f) {
        const f32 cos_limit = botw::abi::call<f32>(0x0205495cu, upper_angle);
        if (cos_limit > cos_cur) {
            const f32 s2 = (cos_limit + 1.0f) + (cos_limit + 1.0f);
            const f32 inv_s = s2 > 0.0f ? detail::invSqrt(s2) : 0.0f;
            const f32 sin_limit = botw::abi::call<f32>(0x02034470u, upper_angle);
            const f32 sin_cur_sq = std::fmaf(-cos_cur, cos_cur, 1.0f);
            const f32 inv_sin_cur = sin_cur_sq > 0.0f ? detail::invSqrt(sin_cur_sq) : 0.0f;
            const f32 k = inv_s * (sin_limit * inv_sin_cur);
            qx = static_cast<f32>(pitch_axis->x) * k;
            qy = static_cast<f32>(pitch_axis->y) * k;
            qz = static_cast<f32>(pitch_axis->z) * k;
            qw = (s2 * inv_s) * 0.5f;
        } else {
            const f32 s2 = one_plus_cos + one_plus_cos;
            const f32 inv_s = s2 > 0.0f ? detail::invSqrt(s2) : 0.0f;
            qx = static_cast<f32>(pitch_axis->x) * inv_s;
            qy = static_cast<f32>(pitch_axis->y) * inv_s;
            qz = static_cast<f32>(pitch_axis->z) * inv_s;
            qw = (s2 * inv_s) * 0.5f;
        }
    }
    rotateVecByQuat(mEscapeDir, qx, qy, qz, qw);

    const f32 rx = static_cast<f32>(mEscapeDir.x);
    const f32 ry = static_cast<f32>(mEscapeDir.y);
    const f32 rz = static_cast<f32>(mEscapeDir.z);
    const f32 rot_len_sq = std::fmaf(rz, rz, std::fmaf(rx, rx, ry * ry));
    if (rot_len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(rot_len_sq);
        mEscapeDir.x = rx * inv;
        mEscapeDir.y = ry * inv;
        mEscapeDir.z = rz * inv;
    }

    const f32 h_min = static_cast<f32>(*detail::ptrOf(mTargetHeightMin_s));
    const f32 h_max = static_cast<f32>(*detail::ptrOf(mTargetHeightMax_s));
    mTargetHeight = std::fmaf(randUnitF32(), h_max - h_min, h_min);

    const f32 w_min = static_cast<f32>(*detail::ptrOf(mTargetEscapeWidthMin_s));
    const f32 w_max = static_cast<f32>(*detail::ptrOf(mTargetEscapeWidthMax_s));
    mTargetWidth = std::fmaf(randUnitF32(), w_max - w_min, w_min);

    botw::abi::call<void>(0x02b63230u, rb, &mStartDir);
    botw::abi::call<void>(0x03448b44u, rb, 0.0f);

    const f32 s_min = static_cast<f32>(*detail::ptrOf(mMoveSpeedMin_s));
    const f32 s_max = static_cast<f32>(*detail::ptrOf(mMoveSpeedMax_s));
    mMoveSpeed = std::fmaf(randUnitF32(), s_max - s_min, s_min) * 30.0f;

    mField88 = 0.0f;
    mField8c = 0.0f;
    mField94 = 0.0f;
    mField98 = 0.0f;
    mFieldA0 = 60.0f;
    mFieldA4 = 60.0f;
    mFieldA8 = -1.0f;

    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10026368u), 1u, 0u, 0u, -1.0f);

    if (static_cast<u8>(mNeedTurnBack) != 0u) {
        const auto* src_pair = detail::globalPtr<const ASNamePair>(0x100262f8u);
        botw::GuestLocal<ASNamePair> pair{};
        pair->mWord0 = static_cast<u32>(src_pair->mWord0);
        pair->mWord4 = static_cast<u32>(src_pair->mWord4);
        const f32 frame = botw::abi::call<f32>(
            0x03712cfcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u, pair.ptr());
        const f32 rate = frame == 0.0f ? frame : 1.0f;
        mTakeOffRate0 = rate;
        mTakeOffRate1 = rate;
        mTakeOffRate2 = -1.0f;
        mTakeOffRate3 = rate;
    }
}

bool BirdEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a44u, 0x10487a40u, 0x10026330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026310u>>(type);
}

bool BirdEscape::init_(sead::Heap* heap) { return true; }

void BirdEscape::loadParams_() {
    getStaticParam(&mMoveSpeedMax_s, "MoveSpeedMax");
    getStaticParam(&mMoveSpeedMin_s, "MoveSpeedMin");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mInterpolateFrameForMaxSpeed_s, "InterpolateFrameForMaxSpeed");
    getStaticParam(&mTargetEscapeWidthMax_s, "TargetEscapeWidthMax");
    getStaticParam(&mTargetEscapeWidthMin_s, "TargetEscapeWidthMin");
    getStaticParam(&mTargetHeightMax_s, "TargetHeightMax");
    getStaticParam(&mTargetHeightMin_s, "TargetHeightMin");
    getStaticParam(&mTargetTurnAngle_s, "TargetTurnAngle");
    getStaticParam(&mContinueEscapeDistanceXZ_s, "ContinueEscapeDistanceXZ");
    getStaticParam(&mAdditionalWidth_s, "AdditionalWidth");
    getStaticParam(&mTargetUpperAngle_s, "TargetUpperAngle");
    getStaticParam(&mStartReduceHeightRate_s, "StartReduceHeightRate");
}

void BirdEscape::leave_() {
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x44), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x44), res_1);
}

void BirdEscape::calc_() {
    const void* actor = detail::ptrOf(mActor);
    void* rb = botw::abi::call<void*>(0x037966a8u, actor);
    if (rb == nullptr) {
        setFailed();
        return;
    }

    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(actor, 0x394), 0u, 0u) != 0u) {
        const f32 blend = detail::readGlobal<f32>(0x10026364u);
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10026398u), 1u, 0u, 0u, blend);
    }

    botw::abi::call<void>(0x037924b4u, &mFieldA0);
    if (!(static_cast<f32>(mFieldA0) > detail::readGlobal<f32>(0x10026370u)) &&
        botw::abi::call<u32>(0x0344a50cu, rb) != 0u) {
        setFailed();
        return;
    }

    const f32 k_zero = detail::readGlobal<f32>(0x10026340u);
    const f32 k_one = detail::readGlobal<f32>(0x10026344u);
    const f32 k_half = detail::readGlobal<f32>(0x10026348u);
    const f32 k_eps = detail::readGlobal<f32>(0x10026358u);

    const f32 pos_x = detail::readField<f32>(actor, 0x204);
    const f32 pos_y = detail::readField<f32>(actor, 0x214);
    const f32 pos_z = detail::readField<f32>(actor, 0x224);

    const f32 dx = pos_x - static_cast<f32>(mStartPos.x);
    const f32 dy = pos_y - static_cast<f32>(mStartPos.y);
    const f32 dz = pos_z - static_cast<f32>(mStartPos.z);

    const f32 side_dist =
        std::fmaf(dz, static_cast<f32>(mSideDir.z),
                  dx * static_cast<f32>(mSideDir.x) + dy * static_cast<f32>(mSideDir.y));
    if (std::fabs(side_dist) > static_cast<f32>(mTargetWidth)) {
        const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        const f32 tx = static_cast<f32>(target_pos->x) - pos_x;
        (void)*reinterpret_cast<const volatile u32*>(&target_pos->y);
        const f32 tz = static_cast<f32>(target_pos->z) - pos_z;
        const f32 dist_sq_xz = std::fmaf(tx, tx, tz * tz);
        const f32 inv = dist_sq_xz > k_zero ? detail::invSqrt(dist_sq_xz) : k_zero;
        const f32 dist_xz = inv * dist_sq_xz;
        if (dist_xz < static_cast<f32>(*detail::ptrOf(mContinueEscapeDistanceXZ_s))) {
            mTargetWidth = static_cast<f32>(mTargetWidth) +
                           static_cast<f32>(*detail::ptrOf(mAdditionalWidth_s));
            return;
        }
        setFinished();
        return;
    }

    const f32 reduce_height = static_cast<f32>(mTargetHeight) *
                              static_cast<f32>(*detail::ptrOf(mStartReduceHeightRate_s));
    if (dy > reduce_height) {
        f32 ey = static_cast<f32>(mEscapeDir.y);
        if (ey > detail::readGlobal<f32>(0x10026374u)) {
            const f32 neg_ey = -ey;
            const f32 abs_ey = std::fabs(neg_ey);
            const f32 k_thresh = detail::readGlobal<f32>(0x10026378u);
            if (!(abs_ey > k_thresh)) {
                mEscapeDir.y = k_zero;
                const f32 ex = static_cast<f32>(mEscapeDir.x);
                const f32 ez = static_cast<f32>(mEscapeDir.z);
                const f32 len_sq = std::fmaf(ez, ez, std::fmaf(ex, ex, k_zero * k_zero));
                if (len_sq > k_zero) {
                    const f32 inv = detail::invSqrt(len_sq);
                    mEscapeDir.z = ez * inv;
                    mEscapeDir.x = ex * inv;
                    mEscapeDir.y = k_zero * inv;
                }
            } else {
                const f32 k_scale = detail::readGlobal<f32>(0x1002637cu);
                const f32 k_max = detail::readGlobal<f32>(0x10026380u);
                const f32 scaled = abs_ey * k_scale;
                if (scaled > k_max) {
                    const f32 k_neg_max = detail::readGlobal<f32>(0x10026384u);
                    ey += neg_ey >= 0.0f ? k_max : k_neg_max;
                } else if (scaled < k_thresh) {
                    const f32 k_neg_thresh = detail::readGlobal<f32>(0x10026388u);
                    ey += neg_ey >= 0.0f ? k_thresh : k_neg_thresh;
                } else {
                    ey = std::fmaf(neg_ey, k_scale, ey);
                }
                mEscapeDir.y = ey;
                normalizeVec3(mEscapeDir, k_zero);
            }
        }
    }

    const f32 interp_frames = static_cast<f32>(*detail::ptrOf(mInterpolateFrameForMaxSpeed_s));
    f32 speed_step = static_cast<f32>(mMoveSpeed) / interp_frames;
    if (static_cast<u8>(mNeedTurnBack) != 0u) {
        botw::abi::call<void>(0x037924b4u, &mTakeOffRate0);
        if (!isCurrentASEqual(actor, 0x10026398u)) {
            const f32 remain = static_cast<f32>(mTakeOffRate3) - static_cast<f32>(mTakeOffRate0);
            const f32 frac = remain / static_cast<f32>(mTakeOffRate3);
            const f32 tmp = frac * detail::readGlobal<f32>(0x1002638cu);
            const f32 curve = std::fmaf(tmp, tmp, detail::readGlobal<f32>(0x10026390u));
            speed_step *= curve;
        }
    }

    botw::abi::call<void>(0x037945e8u, &mField88, &mMoveSpeed, speed_step);
    botw::abi::call<void>(0x03448b44u, rb, static_cast<f32>(mField88));

    const f32 turn_step = static_cast<f32>(*detail::ptrOf(mTurnSpeed_s)) / interp_frames;
    botw::abi::call<void>(0x037945e8u, &mField94, detail::ptrOf(mTurnSpeed_s), turn_step);

    botw::GuestLocal<sead::Vector3f> cur_dir{};
    copyRawVec3(*cur_dir, rb, 0x34, 0x38, 0x3c);

    (void)isCurrentASEqual(actor, 0x10026398u);
    rotateDirToward(*cur_dir, mEscapeDir, static_cast<f32>(mField94), k_zero, k_half, k_one, k_eps);
    normalizeVec3(*cur_dir, k_zero);
    botw::abi::call<void>(0x02b63230u, rb, cur_dir.ptr());

    const u32 fwd_x_bits = detail::readField<u32>(actor, 0x200);
    const u32 fwd_y_bits = detail::readField<u32>(actor, 0x210);
    const u32 fwd_z_bits = detail::readField<u32>(actor, 0x220);

    botw::GuestLocal<sead::Vector3f> saved_fwd{};
    copyRawF32(saved_fwd->x, fwd_x_bits);
    copyRawF32(saved_fwd->y, fwd_y_bits);
    copyRawF32(saved_fwd->z, fwd_z_bits);

    botw::GuestLocal<sead::Vector3f> fwd_xz{};
    copyRawF32(fwd_xz->x, fwd_x_bits);
    fwd_xz->y = k_zero;
    copyRawF32(fwd_xz->z, fwd_z_bits);

    const f32 fx = static_cast<f32>(fwd_xz->x);
    const f32 fz = static_cast<f32>(fwd_xz->z);
    const f32 fwd_len_sq = std::fmaf(fx, fx, fz * fz);
    if (fwd_len_sq > k_zero) {
        const f32 inv = detail::invSqrt(fwd_len_sq);
        fwd_xz->x = fx * inv;
        fwd_xz->y = k_zero * inv;
        fwd_xz->z = fz * inv;
    }

    if (!isCurrentASEqual(actor, 0x10026398u)) {
        botw::abi::call<void>(0x0344b2bcu, rb, fwd_xz.ptr());
        return;
    }

    const f32 pitch_step = detail::readGlobal<f32>(0x10026394u);
    rotateDirToward(*saved_fwd, *fwd_xz, pitch_step, k_zero, k_half, k_one, k_eps);
    normalizeVec3(*saved_fwd, k_zero);

    const f32 target_angle = static_cast<f32>(*detail::ptrOf(mTargetUpperAngle_s));
    f32 cur_angle = static_cast<f32>(mFieldBC);
    const f32 diff = target_angle - cur_angle;
    const f32 abs_diff = std::fabs(diff);
    const f32 k_min_step = detail::readGlobal<f32>(0x1049fbacu);
    const f32 k_max_step = detail::readGlobal<f32>(0x1049fba8u);
    if (!(abs_diff > k_min_step)) {
        cur_angle = target_angle;
    } else {
        const f32 k_rate = detail::readGlobal<f32>(0x10026380u);
        const f32 step = abs_diff * k_rate;
        if (step > k_max_step) {
            cur_angle += diff >= k_zero ? k_max_step : -k_max_step;
        } else if (step < k_min_step) {
            cur_angle += diff >= k_zero ? k_min_step : -k_min_step;
        } else {
            cur_angle = std::fmaf(diff, k_rate, cur_angle);
        }
    }
    mFieldBC = cur_angle;

    rotateDirToward(*saved_fwd, *cur_dir, cur_angle, k_zero, k_half, k_one, k_eps);
    normalizeVec3(*saved_fwd, k_zero);
    botw::abi::call<void>(0x0344b2bcu, rb, saved_fwd.ptr());
}

BOTW_EXPORT(0x0211a09c, &BirdEscape::calc_);
BOTW_EXPORT(0x0211b644, &BirdEscape::leave_);
BOTW_EXPORT(0x0211b96c, &BirdEscape::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211974c, &BirdEscape::init_);
BOTW_EXPORT(0x02119754, &BirdEscape::enter_);
BOTW_EXPORT(0x0211b684, &BirdEscape::loadParams_);

} // namespace uking::action
