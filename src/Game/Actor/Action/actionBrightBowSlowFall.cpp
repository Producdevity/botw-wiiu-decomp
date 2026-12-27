// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBrightBowSlowFall.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SlowFallActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidBody;
    BOTW_PAD(0xf8, 0x100);
    be<f32> mMtx[12];
    BOTW_PAD(0x228, 0x34);
    be<f32> mVel[3];
};
BOTW_CHECK_OFFSET(SlowFallActorView, mRigidBody, 0xf4);
BOTW_CHECK_OFFSET(SlowFallActorView, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(SlowFallActorView, mVel, 0x25c);

struct Matrix34Raw {
    be<f32> m[12];
};

inline f32 quietF32(be<f32> v) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(v))); }

inline void copyPosBits(sead::Vector3f& dst, const SlowFallActorView* actor) {
    std::memcpy(&dst.x, &actor->mMtx[3], sizeof(f32));
    std::memcpy(&dst.y, &actor->mMtx[7], sizeof(f32));
    std::memcpy(&dst.z, &actor->mMtx[11], sizeof(f32));
}

inline void copyVec3Bits(sead::Vector3f& dst, const sead::Vector3f& src) {
    std::memcpy(&dst, &src, sizeof(sead::Vector3f));
}

inline f32 slowFallInvSqrt(f32 x) {
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate * 0.5);
    return -std::fmaf(estimate_squared, x, -3.0f) * half_estimate;
}

} // namespace

bool BrightBowSlowFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487aecu, 0x10487ae8u, 0x10028550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10028540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10028530u>>(type);
}

bool BrightBowSlowFall::init_(sead::Heap* heap) { return true; }

void BrightBowSlowFall::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = reinterpret_cast<SlowFallActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr)
        return;

    void* rb = detail::ptrOf(actor->mRigidBody);
    if (rb == nullptr)
        return;

    botw::GuestLocal<Matrix34Raw> mtx;
    for (int i = 0; i < 12; ++i)
        mtx->m[i] = 0.0f;

    botw::abi::call<void>(0x037cfed8u, mtx.ptr(), detail::ptrOf(mInitRotate_s));

    mtx->m[3] = quietF32(actor->mMtx[3]);
    mtx->m[7] = quietF32(actor->mMtx[7]);
    mtx->m[11] = quietF32(actor->mMtx[11]);

    botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), &actor->mMtx);
    botw::abi::call<void>(0x037b4ddcu, actor);

    botw::GuestLocal<sead::Vector3f> rb_vel;
    auto* cur_actor = reinterpret_cast<SlowFallActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x03488a84u, rb_vel.ptr(), detail::ptrOf(cur_actor->mRigidBody));

    botw::GuestLocal<sead::Vector3f> out_vec;
    botw::GuestLocal<be<f32>> out_angle;
    *out_angle = 0.0f;
    botw::abi::call<void>(0x037cee90u, out_vec.ptr(), out_angle.ptr(), rb_vel.ptr(), mtx.ptr(),
                          detail::globalPtr(0x10549de8u));

    if (static_cast<f32>(*out_angle) > 0.1f)
        botw::abi::call<void>(0x03486cd4u, rb, mtx.ptr(), 1u);

    mFlag71 = 0;
    mTimer74 = 0.0f;
    mFlag70 = 0;
    mTimer78 = 0.0f;
    mStartPos.x = quietF32(actor->mMtx[3]);
    mStartPos.y = quietF32(actor->mMtx[7]);
    mStartPos.z = quietF32(actor->mMtx[11]);
}

void BrightBowSlowFall::calc_() {
    constexpr f32 kEpsilon = 1.1920928955078125e-07f;
    auto* actor = reinterpret_cast<SlowFallActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr)
        return;

    void* rb = detail::ptrOf(actor->mRigidBody);
    if (rb == nullptr)
        return;

    mTailEffectKeyName_s.callAssureTermination();
    botw::abi::call<void>(0x0383ea00u, actor, mTailEffectKeyName_s.cstr(), 2u,
                          detail::fieldPtr(this, 0x48));

    const auto& world_up = botw::global_at<sead::Vector3f, 0x10549de8u>();

    if (static_cast<u8>(mFlag70) != 0u) {
        if (static_cast<u8>(mFlag71) != 0u) {
            f32 t = static_cast<f32>(mTimer74) + static_cast<f32>(*mAttractionRate_s);
            if (t < 0.0f) {
                t = 0.0f;
            } else if (t > 1.0f) {
                t = 1.0f;
            }
            mTimer74 = t;

            const sead::Vector3f offset{
                static_cast<f32>(world_up.x) * 0.5f,
                static_cast<f32>(world_up.y) * 0.5f,
                static_cast<f32>(world_up.z) * 0.5f,
            };
            const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
            sead::Vector3f target{
                static_cast<f32>(player_pos->x) + static_cast<f32>(offset.x),
                static_cast<f32>(player_pos->y) + static_cast<f32>(offset.y),
                static_cast<f32>(player_pos->z) + static_cast<f32>(offset.z),
            };
            const auto* player_actor = reinterpret_cast<const SlowFallActorView*>(
                botw::abi::call<const void*>(0x02b62e38u));
            const f32 lead_z = static_cast<f32>(player_actor->mVel[2]);
            botw::GuestLocal<sead::Vector3f> lead_target;
            lead_target->x =
                static_cast<f32>(target.x) + static_cast<f32>(player_actor->mVel[0]) * 0.75f;
            lead_target->y =
                static_cast<f32>(target.y) + static_cast<f32>(player_actor->mVel[1]) * 0.75f;
            lead_target->z = static_cast<f32>(target.z) + (lead_z + lead_z);

            const f32 rate = botw::abi::call<f32>(0x0212e88cu, static_cast<f32>(mTimer74));
            botw::GuestLocal<sead::Vector3f> next_pos;
            botw::abi::call<void>(0x0212e7d0u, next_pos.ptr(), &mFloatBasePos, lead_target.ptr(),
                                  rate);
            botw::abi::call<void>(0x0348a4bcu, rb, next_pos.ptr(), 0u);
        } else {
            sead::Vector3f cur_pos;
            copyPosBits(cur_pos, actor);
            const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
            const f32 dx = static_cast<f32>(player_pos->x) - static_cast<f32>(cur_pos.x);
            const f32 dz = static_cast<f32>(player_pos->z) - static_cast<f32>(cur_pos.z);

            const f32 wave_sin = botw::abi::call<f32>(0x02034470u, static_cast<f32>(mTimer78));
            const f32 wave_y = static_cast<f32>(*mFloatWaveWidth_s) * wave_sin;

            sead::Vector3f float_target;
            float_target.x = static_cast<f32>(mFloatBasePos.x) + 0.0f;
            float_target.y = static_cast<f32>(mFloatBasePos.y) + wave_y;
            std::memcpy(&float_target.z, &mFloatBasePos.z, sizeof(f32));

            botw::abi::call<void>(0x0348cfa4u, rb, 0.0f);

            const f32 sq_dist = std::fmaf(dx, dx, dz * dz);
            const f32 horiz_dist =
                sq_dist > 0.0f ? slowFallInvSqrt(sq_dist) * sq_dist : 0.0f * sq_dist;

            sead::Vector3f spring_pos;
            copyPosBits(spring_pos, actor);
            const f32 spring_gain = static_cast<f32>(*mFloatSpring_s);
            botw::GuestLocal<sead::Vector3f> spring_force;
            spring_force->x =
                (static_cast<f32>(float_target.x) - static_cast<f32>(spring_pos.x)) * spring_gain;
            spring_force->y =
                (static_cast<f32>(float_target.y) - static_cast<f32>(spring_pos.y)) * spring_gain;
            spring_force->z =
                (static_cast<f32>(float_target.z) - static_cast<f32>(spring_pos.z)) * spring_gain;
            botw::abi::call<void>(0x0348ca28u, rb, spring_force.ptr());

            sead::Vector3f damper_pos;
            copyPosBits(damper_pos, actor);
            const f32 damper_gain = static_cast<f32>(*mFloatDamper_s);
            botw::GuestLocal<sead::Vector3f> damper_force;
            damper_force->x =
                (static_cast<f32>(mStartPos.x) - static_cast<f32>(damper_pos.x)) * damper_gain;
            damper_force->y =
                (static_cast<f32>(mStartPos.y) - static_cast<f32>(damper_pos.y)) * damper_gain;
            damper_force->z =
                (static_cast<f32>(mStartPos.z) - static_cast<f32>(damper_pos.z)) * damper_gain;
            botw::abi::call<void>(0x0348ca28u, rb, damper_force.ptr());

            mTimer78 = static_cast<f32>(mTimer78) + static_cast<f32>(*mFloatWaveCycle_s);
            if (horiz_dist < static_cast<f32>(*mAttractionRange_s)) {
                mTimer74 = 0.0f;
                mFlag71 = 1u;
                copyPosBits(mFloatBasePos, actor);
                mTimer78 = 0.0f;
            }
        }
    } else {
        botw::abi::call<void>(0x0348cfa4u, rb, static_cast<f32>(*mGravity_s));

        botw::GuestLocal<sead::Vector3f> origin;
        copyPosBits(*origin, actor);
        botw::GuestLocal<sead::Vector3f> neg_up;
        neg_up->x = -static_cast<f32>(world_up.x);
        neg_up->y = -static_cast<f32>(world_up.y);
        neg_up->z = -static_cast<f32>(world_up.z);
        botw::GuestLocal<sead::Vector3f> hit_pos;
        if (botw::abi::call<bool>(0x02b67150u, hit_pos.ptr(), origin.ptr(), neg_up.ptr(),
                                  static_cast<f32>(*mFloatHeight_s))) {
            mFlag70 = 1u;
            mFloatBasePos.x = static_cast<f32>(hit_pos->x) + 0.0f;
            mFloatBasePos.y = static_cast<f32>(hit_pos->y) + static_cast<f32>(*mFloatHeight_s);
            std::memcpy(&mFloatBasePos.z, &hit_pos->z, sizeof(f32));
        } else {
            botw::GuestLocal<sead::Vector3f> brake_origin;
            copyPosBits(*brake_origin, actor);
            botw::GuestLocal<sead::Vector3f> brake_neg_up;
            copyVec3Bits(*brake_neg_up, *neg_up);
            if (botw::abi::call<bool>(0x02b67150u, hit_pos.ptr(), brake_origin.ptr(),
                                      brake_neg_up.ptr(), static_cast<f32>(*mFallBrakeHeight_s))) {
                const f32 neg_brake = -static_cast<f32>(*mFallBrake_s);
                botw::GuestLocal<sead::Vector3f> brake_force;
                brake_force->x = static_cast<f32>(actor->mVel[0]) * neg_brake;
                brake_force->y = static_cast<f32>(actor->mVel[1]) * neg_brake;
                brake_force->z = static_cast<f32>(actor->mVel[2]) * neg_brake;
                botw::abi::call<void>(0x0348ca28u, rb, brake_force.ptr());
            }
        }
    }

    copyPosBits(mStartPos, actor);
    botw::abi::call<void>(0x03489868u, rb, detail::ptrOf(mRotateSpeed_s), kEpsilon);
}

void BrightBowSlowFall::loadParams_() {
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mFloatWaveCycle_s, "FloatWaveCycle");
    getStaticParam(&mFloatWaveWidth_s, "FloatWaveWidth");
    getStaticParam(&mFloatHeight_s, "FloatHeight");
    getStaticParam(&mFloatSpring_s, "FloatSpring");
    getStaticParam(&mFloatDamper_s, "FloatDamper");
    getStaticParam(&mFallBrakeHeight_s, "FallBrakeHeight");
    getStaticParam(&mFallBrake_s, "FallBrake");
    getStaticParam(&mAttractionRange_s, "AttractionRange");
    getStaticParam(&mAttractionRate_s, "AttractionRate");
    getStaticParam(&mTailEffectKeyName_s, "TailEffectKeyName");
    getStaticParam(&mInitRotate_s, "InitRotate");
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
}

BOTW_EXPORT(0x0212f3d8, &BrightBowSlowFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0212e5d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212e624, &BrightBowSlowFall::init_);
BOTW_EXPORT(0x0212e62c, &BrightBowSlowFall::enter_);
BOTW_EXPORT(0x0212e894, &BrightBowSlowFall::calc_);
BOTW_EXPORT(0x0212f110, &BrightBowSlowFall::loadParams_);

} // namespace uking::action
