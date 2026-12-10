// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBrightBowSlowFall.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SlowFallActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidBody;
    BOTW_PAD(0xf8, 0x100);
    be<f32> mMtx[12];
};
BOTW_CHECK_OFFSET(SlowFallActorView, mRigidBody, 0xf4);
BOTW_CHECK_OFFSET(SlowFallActorView, mMtx, 0x1f8);

struct Matrix34Raw {
    be<f32> m[12];
};

inline f32 quietF32(be<f32> v) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(v))); }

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
BOTW_EXPORT(0x0212f110, &BrightBowSlowFall::loadParams_);

} // namespace uking::action
