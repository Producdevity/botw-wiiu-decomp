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

BOTW_EXPORT(0x0211b644, &BirdEscape::leave_);
BOTW_EXPORT(0x0211b96c, &BirdEscape::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211974c, &BirdEscape::init_);
BOTW_EXPORT(0x02119754, &BirdEscape::enter_);
BOTW_EXPORT(0x0211b684, &BirdEscape::loadParams_);

} // namespace uking::action
