// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonRotateSymmetry.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct DungeonRotActorView {
    BOTW_PAD(0x00, 0x22c);
    u8 mField22c[0x4]{};
    BOTW_PAD(0x230, 0x188);
    be<u32> mField3b8{};
    BOTW_PAD(0x3bc, 0x50);
    u8 mField40c[0x4]{};
};
BOTW_CHECK_OFFSET(DungeonRotActorView, mField22c, 0x22c);
BOTW_CHECK_OFFSET(DungeonRotActorView, mField3b8, 0x3b8);
BOTW_CHECK_OFFSET(DungeonRotActorView, mField40c, 0x40c);

struct DungeonRotMtxView {
    be<f32> m00{};
    be<f32> m04{};
    BOTW_PAD(0x08, 0x0c);
    be<f32> m14{};
    BOTW_PAD(0x18, 0x0c);
    be<f32> m24{};
    BOTW_PAD(0x28, 0x08);
};
BOTW_CHECK_SIZE(DungeonRotMtxView, 0x30);

struct DungeonMgrView {
    BOTW_PAD(0x00, 0x50);
    gptr<void> mSub50{};
};
BOTW_CHECK_OFFSET(DungeonMgrView, mSub50, 0x50);

struct DungeonEntryView {
    BOTW_PAD(0x00, 0x5a4);
    be<u8> mFlag5a4{};
};
BOTW_CHECK_OFFSET(DungeonEntryView, mFlag5a4, 0x5a4);

struct DungeonSymmetryEmitterView {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGeneration{};
    gptr<void> mMgr{};
    gptr<be<u32>> mSlot{};
};
BOTW_CHECK_OFFSET(DungeonSymmetryEmitterView, mGeneration, 0x0c);
BOTW_CHECK_OFFSET(DungeonSymmetryEmitterView, mMgr, 0x10);
BOTW_CHECK_OFFSET(DungeonSymmetryEmitterView, mSlot, 0x14);

struct DungeonSymmetryHandleView {
    gptr<DungeonSymmetryEmitterView> mEmitter{};
    be<u32> mGen{};
};
BOTW_CHECK_SIZE(DungeonSymmetryHandleView, 0x08);

} // namespace

void DungeonRotateSymmetry::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mCurAngle40 = 0.0f;
    mTargetAngle3c = 0.0f;
    const f32 initRot = static_cast<f32>(*detail::ptrOf(mInitDgnRotRad_m));
    if (initRot < 0.0f) {
        mRotDir50 = 3;
    } else {
        mRotDir50 = (initRot > 0.0f) ? 1u : 0u;
    }
    mFlag51 = 0;
    mFlag52 = 0;
    auto* actor = reinterpret_cast<DungeonRotActorView*>(detail::ptrOf(mActor));
    mSaved3b8 = actor->mField3b8;
    botw::GuestLocal<sead::SafeString> key(
        reinterpret_cast<const char*>(detail::globalPtr(0x10036b50u)));
    if (botw::abi::call<u32>(0x03420b1cu, actor->mField40c, &mIdx4c, key.ptr()) != 1u) {
        mIdx4c = -1;
    }
    mAngSpeedRad44 = static_cast<f32>(*detail::ptrOf(mTiltAngularSpeed_m)) * 0.01745329238474369f;
    botw::GuestLocal<DungeonRotMtxView> mtx;
    botw::abi::call<void>(0x03c6fe5cu, actor->mField22c, mtx.ptr());
    mAxis30.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx->m04)));
    mAxis30.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx->m14)));
    mAxis30.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx->m24)));
    if (static_cast<f32>(mCurAngle40) == static_cast<f32>(mTargetAngle3c)) {
        mFlag52 = 1;
    }
    botw::abi::call<void>(0x02953da0u, actor, &mAxis30,
                          static_cast<s32>(*detail::ptrOf(mRemainsPartType_m)));
    mState58 = 0;
    const u32 id = botw::abi::call<u32>(0x0217a8e0u, this);
    auto* mgr = detail::ptrOf(
        *reinterpret_cast<const gptr<DungeonMgrView>*>(detail::globalPtr(0x1047c390u)));
    if (auto* entry =
            botw::abi::call<DungeonEntryView*>(0x03596a28u, detail::ptrOf(mgr->mSub50), id)) {
        entry->mFlag5a4 = 1;
    }
}

void DungeonRotateSymmetry::leave_() {
    auto* handle = static_cast<DungeonSymmetryHandleView*>(detail::ptrOf(mObj54));
    if (handle == nullptr)
        return;
    auto* emitter = detail::ptrOf(handle->mEmitter);
    if (emitter == nullptr ||
        static_cast<u32>(emitter->mGeneration) != static_cast<u32>(handle->mGen)) {
        return;
    }
    void* mgr = detail::ptrOf(emitter->mMgr);
    void* tag = detail::globalPtr(0x10036b28u);
    const u32 slot_val = static_cast<u32>(*detail::ptrOf(emitter->mSlot));
    botw::abi::call<void>(0x03b9f470u, mgr, tag, slot_val);
    emitter = detail::ptrOf(handle->mEmitter);
    const u32 slot_val_2 = static_cast<u32>(*detail::ptrOf(emitter->mSlot));
    botw::abi::call<void>(0x03ba12a8u, mgr, emitter, tag, slot_val_2);
    emitter = detail::ptrOf(handle->mEmitter);
    botw::abi::call<void>(0x03b95ad8u, emitter, -1);
}

void DungeonRotateSymmetry::loadParams_() {
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mRemainsPartType_m, "RemainsPartType");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
    getMapUnitParam(&mTiltAngularSpeed_m, "TiltAngularSpeed");
    getMapUnitParam(&mInitDgnRotRad_m, "InitDgnRotRad");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
}

bool DungeonRotateSymmetry::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880b8u, 0x104880bcu, 0x10036b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10036b08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10036af8u>>(type);
}

bool DungeonRotateSymmetry::init_(sead::Heap* heap) {
    void* obj_1 = botw::abi::call<void*>(0x0308e5a0u, 8u, heap, 4u);
    if (obj_1 == nullptr) {
        detail::writePtr(this, 0x54, obj_1);
        return true;
    }
    detail::writeField<u32>(obj_1, 0x4, static_cast<u32>(0u));
    detail::writeField<u32>(obj_1, 0x0, static_cast<u32>(0u));
    detail::writePtr(this, 0x54, obj_1);
    return true;
}

BOTW_EXPORT(0x0217a890, &DungeonRotateSymmetry::init_);
BOTW_EXPORT(0x0217ab30, &DungeonRotateSymmetry::enter_);
BOTW_EXPORT(0x0217b25c, &DungeonRotateSymmetry::leave_);
BOTW_EXPORT(0x0217b300, &DungeonRotateSymmetry::loadParams_);
BOTW_EXPORT(0x0217b568, &DungeonRotateSymmetry::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
