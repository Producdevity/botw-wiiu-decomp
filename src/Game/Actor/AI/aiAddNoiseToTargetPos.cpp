// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddNoiseToTargetPos.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NoiseParamPackStorage {
    u8 raw[0x684];
};

[[maybe_unused]] f32 ppcInvSqrt(f32 x) {
    const f32 r0 = static_cast<f32>(1.0 / std::sqrt(static_cast<double>(x)));
    return std::fmaf(-(r0 * r0), x, 3.0f) * (r0 * 0.5f);
}

} // namespace

bool AddNoiseToTargetPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b178u, 0x1048b174u, 0x100c73c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c73b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c73a0u>>(type);
}

bool AddNoiseToTargetPos::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void AddNoiseToTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 dist_min = *rawPtr(mRandDistMin_s);
    const f32 left_max = *rawPtr(mRandLeftMax_s);
    const f32 right_max = *rawPtr(mRandRightMax_s);
    const f32 y_max = *rawPtr(mRandYMax_s);
    const f32 dist_max = *rawPtr(mRandDistMax_s);
    const f32 y_min = *rawPtr(mRandYMin_s);

    const f32 rand_lr = std::fmaf(randomF32(globalRandom()), right_max - left_max, left_max);
    const f32 rand_y = std::fmaf(randomF32(globalRandom()), y_max - y_min, y_min);
    const f32 rand_dist = std::fmaf(randomF32(globalRandom()), dist_max - dist_min, dist_min);

    const void* actor = rawPtr(mActor);
    f32 right_x = fieldAt<be<f32>>(actor, 0x1f8u);
    f32 right_y = fieldAt<be<f32>>(actor, 0x208u);
    f32 right_z = fieldAt<be<f32>>(actor, 0x218u);
    const f32 right_len_sq =
        std::fmaf(right_z, right_z, std::fmaf(right_x, right_x, right_y * right_y));
    if (right_len_sq > 0.0f) {
        const f32 inv = ppcInvSqrt(right_len_sq);
        right_x *= inv;
        right_y *= inv;
        right_z *= inv;
    }

    right_y = 0.0f;
    const f32 right_xz_sq = std::fmaf(right_x, right_x, right_z * right_z);
    if (right_xz_sq > 0.0f) {
        const f32 inv = ppcInvSqrt(right_xz_sq);
        right_x *= inv;
        right_y *= inv;
        right_z *= inv;
    }

    const sead::Vector3f up = sead::Vector3f::ey();
    f32 fwd_x = fieldAt<be<f32>>(actor, 0x200u);
    f32 fwd_y = 0.0f;
    f32 fwd_z = fieldAt<be<f32>>(actor, 0x220u);
    const f32 fwd_sq = std::fmaf(fwd_x, fwd_x, fwd_z * fwd_z);
    if (fwd_sq > 0.0f) {
        const f32 inv = ppcInvSqrt(fwd_sq);
        fwd_x *= inv;
        fwd_y *= inv;
        fwd_z *= inv;
    }

    auto& noise = fieldAt<sead::Vector3f>(this, 0x40u);
    f32 nx = right_x * rand_lr;
    f32 ny = right_y * rand_lr;
    f32 nz = right_z * rand_lr;
    nx = std::fmaf(static_cast<f32>(up.x), rand_y, nx);
    ny = std::fmaf(static_cast<f32>(up.y), rand_y, ny);
    nz = std::fmaf(rand_y, static_cast<f32>(up.z), nz);
    nx = std::fmaf(fwd_x, rand_dist, nx);
    ny = std::fmaf(fwd_y, rand_dist, ny);
    nz = std::fmaf(rand_dist, fwd_z, nz);
    noise.x = nx;
    noise.y = ny;
    noise.z = nz;

    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::abi::call<void>(0x024c079cu, this, target_pos.ptr(), rawPtr(mTargetPos_d), &noise);

    botw::GuestLocal<NoiseParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x024c1260u);
    fieldAt<be<s32>>(pack.ptr(), 0x680u) = 0;

    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x100c73e8u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), target_pos.ptr(), target_key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x100c73e0u>("行動"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x024c12fcu, 0u, 0u);
}

void AddNoiseToTargetPos::leave_() {}

void AddNoiseToTargetPos::loadParams_() {
    getStaticParam(&mRandYMin_s, "RandYMin");
    getStaticParam(&mRandYMax_s, "RandYMax");
    getStaticParam(&mRandLeftMax_s, "RandLeftMax");
    getStaticParam(&mRandRightMax_s, "RandRightMax");
    getStaticParam(&mRandDistMin_s, "RandDistMin");
    getStaticParam(&mRandDistMax_s, "RandDistMax");
    getStaticParam(&mIsUpdateEveryFrame_s, "IsUpdateEveryFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024c16dc, &AddNoiseToTargetPos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c0740, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c0794, &AddNoiseToTargetPos::init_);
BOTW_EXPORT(0x024c0994, &AddNoiseToTargetPos::enter_);
BOTW_EXPORT(0x024c0f18, &AddNoiseToTargetPos::leave_);
BOTW_EXPORT(0x024c0f1c, &AddNoiseToTargetPos::loadParams_);

} // namespace uking::ai
