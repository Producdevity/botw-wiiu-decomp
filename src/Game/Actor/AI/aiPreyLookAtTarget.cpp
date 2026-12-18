// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyLookAtTarget.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

struct Matrix33fStorage {
    be<f32> m[9]{};
};
BOTW_CHECK_SIZE(Matrix33fStorage, 0x24);

[[maybe_unused]] bool startsWithLit(const char* str, const char* prefix) {
    for (u32 i = 0; prefix[i] != '\0'; ++i) {
        if (static_cast<u8>(str[i]) != static_cast<u8>(prefix[i]))
            return false;
    }
    return true;
}

} // namespace

bool PreyLookAtTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0c4u, 0x1048d0c0u, 0x10138a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10138a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10138a00u>>(type);
}

bool PreyLookAtTarget::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void PreyLookAtTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = rawPtr(mActor);
    const f32 actor_pos_x = fieldAt<be<f32>>(actor, 0x204u);
    const f32 actor_pos_y = fieldAt<be<f32>>(actor, 0x214u);
    const f32 actor_pos_z = fieldAt<be<f32>>(actor, 0x224u);

    const auto* target = rawPtr(mTargetPos_d);
    mViewPos.x = target->x;
    mViewPos.y = target->y;
    mViewPos.z = target->z;

    const auto* state_str = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, rawPtr(fieldAt<gptr<void>>(actor, 0x394u)), 0u, 0u);
    const bool is_not_hearing =
        !startsWithLit(state_str->cstr(), rodataStr<0x10138a44u>("Hearing"));

    if (is_not_hearing) {
        actor = rawPtr(mActor);
        const f32 fwd_x = fieldAt<be<f32>>(actor, 0x200u);
        const f32 fwd_y = fieldAt<be<f32>>(actor, 0x210u);
        const f32 fwd_z = fieldAt<be<f32>>(actor, 0x220u);
        const f32 pos2_x = fieldAt<be<f32>>(actor, 0x204u);
        const f32 pos2_z = fieldAt<be<f32>>(actor, 0x224u);

        f32 diff_x = static_cast<f32>(mViewPos.x) - pos2_x;
        f32 diff_y = 0.0f;
        f32 diff_z = static_cast<f32>(mViewPos.z) - pos2_z;

        const f32 dist_sq = std::fmaf(diff_x, diff_x, diff_z * diff_z);
        f32 dist = dist_sq;
        if (dist_sq > 0.0f) {
            const f32 r0 = static_cast<f32>(1.0 / std::sqrt(static_cast<double>(dist_sq)));
            const f32 inv = std::fmaf(-(r0 * r0), dist_sq, 3.0f) * (r0 * 0.5f);
            dist = dist_sq * inv;
            diff_x *= inv;
            diff_y *= inv;
            diff_z *= inv;
        }

        const f32 cross_y = std::fmaf(fwd_z, diff_x, -(fwd_x * diff_z));
        const f32 sign = (cross_y >= 0.0f) ? 1.0f : -1.0f;
        const f32 dot = std::fmaf(fwd_z, diff_z, fwd_x * diff_x + fwd_y * diff_y);

        const f32 limit_angle = *rawPtr(mLimitAngle_s);
        const f32 cos_limit = botw::abi::call<f32>(0x04210d48u, limit_angle);
        if (dot < cos_limit) {
            botw::GuestLocal<sead::Vector3f> euler;
            euler->x = 0.0f;
            euler->y = limit_angle * sign;
            euler->z = 0.0f;
            botw::GuestLocal<Matrix33fStorage> rot;
            botw::abi::call<void>(0x020344ecu, rot.ptr(), euler.ptr());

            f32 rx = std::fmaf(
                static_cast<f32>(rot->m[2]), fwd_z,
                std::fmaf(static_cast<f32>(rot->m[0]), fwd_x, static_cast<f32>(rot->m[1]) * fwd_y));
            f32 ry = std::fmaf(
                static_cast<f32>(rot->m[5]), fwd_z,
                std::fmaf(static_cast<f32>(rot->m[3]), fwd_x, static_cast<f32>(rot->m[4]) * fwd_y));
            f32 rz = std::fmaf(
                static_cast<f32>(rot->m[8]), fwd_z,
                std::fmaf(static_cast<f32>(rot->m[6]), fwd_x, static_cast<f32>(rot->m[7]) * fwd_y));

            const f32 r_sq = std::fmaf(rz, rz, std::fmaf(rx, rx, ry * ry));
            if (r_sq > 0.0f) {
                const f32 r0 = static_cast<f32>(1.0 / std::sqrt(static_cast<double>(r_sq)));
                const f32 scale = std::fmaf(-(r0 * r0), r_sq, 3.0f) * ((r0 * dist) * 0.5f);
                rx *= scale;
                ry *= scale;
                rz *= scale;
            }
            mViewPos.x = actor_pos_x + rx;
            mViewPos.y = actor_pos_y + ry;
            mViewPos.z = actor_pos_z + rz;
        }

        actor = rawPtr(mActor);
        const f32 vy = mViewPos.y;
        const f32 height = fieldAt<be<f32>>(actor, 0x29cu);
        if (vy < height) {
            const f32 delta = static_cast<f32>(fieldAt<be<f32>>(actor, 0x29cu)) - vy;
            const f32 clamped = (delta - 1.0f >= 0.0f) ? 1.0f : delta;
            mViewPos.y = vy + clamped;
        }

        botw::abi::call<void>(0x029505e4u, rawPtr(mActor), &mViewPos);
    }

    mFlag38 = 0u;
    if (void* sub = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu)))
        mFlag38 = static_cast<u8>((fieldAt<u8>(sub, 0x26cu) >> 1) & 1u);

    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027effb4u);
    pack->count = 0;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10138a4cu>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), &mViewPos, key.ptr(), -1);
    const char* child = is_not_hearing ? rodataStr<0x10138a58u>("ふり向き")
                                       : rodataStr<0x10138a68u>("連続ふり向き");
    aiChangeChildRaw(this, child, reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x027f0050u, 0u, 0u);
}

void PreyLookAtTarget::loadParams_() {
    getStaticParam(&mLimitAngle_s, "LimitAngle");
    getStaticParam(&mIsUpdateViewPos_s, "IsUpdateViewPos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x027f0430, &PreyLookAtTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ef394, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ef3e8, &PreyLookAtTarget::init_);
BOTW_EXPORT(0x027ef3f0, &PreyLookAtTarget::enter_);
BOTW_EXPORT(0x027efd10, &PreyLookAtTarget::loadParams_);

} // namespace uking::ai
