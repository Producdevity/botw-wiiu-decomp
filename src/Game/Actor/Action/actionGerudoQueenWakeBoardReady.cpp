// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGerudoQueenWakeBoardReady.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct WakeBoardActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
};
BOTW_CHECK_OFFSET(WakeBoardActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(WakeBoardActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(WakeBoardActorView, mPosZ, 0x224);

struct WakeBoardScaleSubView {
    BOTW_PAD(0x00, 0x41c);
    be<f32> mScale{};
};
BOTW_CHECK_OFFSET(WakeBoardScaleSubView, mScale, 0x41c);

struct WakeBoardScaleMgrView {
    BOTW_PAD(0x00, 0x14);
    gptr<WakeBoardScaleSubView> mSub{};
};
BOTW_CHECK_OFFSET(WakeBoardScaleMgrView, mSub, 0x14);

struct WakeBoardEmitterView {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGeneration{};
    gptr<void> mMgr{};
    gptr<be<u32>> mSlot{};
    BOTW_PAD(0x18, 0x4c);
    be<f32> mPosX{};
    be<f32> mPosY{};
    be<f32> mPosZ{};
    be<f32> mScaleX{};
    be<f32> mScaleY{};
    be<f32> mScaleZ{};
    BOTW_PAD(0x7c, 0xbc);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(WakeBoardEmitterView, mGeneration, 0x0c);
BOTW_CHECK_OFFSET(WakeBoardEmitterView, mMgr, 0x10);
BOTW_CHECK_OFFSET(WakeBoardEmitterView, mSlot, 0x14);
BOTW_CHECK_OFFSET(WakeBoardEmitterView, mPosX, 0x64);
BOTW_CHECK_OFFSET(WakeBoardEmitterView, mScaleX, 0x70);
BOTW_CHECK_OFFSET(WakeBoardEmitterView, mFlags, 0x138);

} // namespace

void GerudoQueenWakeBoardReady::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u64 handle =
        botw::abi::call<u64>(0x031abb78u, detail::ptrOf(mActor), detail::globalPtr(0x10062034u));
    mEffectHandleHi = static_cast<u32>(handle >> 32);
    mEffectHandleLo = static_cast<u32>(handle);
    const f32 blend = detail::readGlobal<f32>(0x10062030u);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10062040u), 0u, 0u, 0u, blend);
}

void GerudoQueenWakeBoardReady::calc_() {
    const auto* actor = reinterpret_cast<const WakeBoardActorView*>(detail::ptrOf(mActor));
    const f32 pos_x = static_cast<f32>(actor->mPosX);
    const f32 pos_y = static_cast<f32>(actor->mPosY);
    const f32 pos_z = static_cast<f32>(actor->mPosZ);

    f32 base_scale = 0.0f;
    const auto* mgr = detail::readGlobalPtr<WakeBoardScaleMgrView>(0x1046d6d8u);
    if (mgr != nullptr && detail::ptrOf(mgr->mSub) != nullptr) {
        base_scale = static_cast<f32>(detail::ptrOf(mgr->mSub)->mScale);
    } else {
        base_scale = detail::readGlobal<f32>(0x10062050u);
    }
    const f32 scale = base_scale + base_scale;

    auto* emitter = detail::globalPtr<WakeBoardEmitterView>(static_cast<u32>(mEffectHandleHi));
    if (emitter != nullptr &&
        static_cast<u32>(emitter->mGeneration) == static_cast<u32>(mEffectHandleLo)) {
        emitter->mPosX = pos_x;
        emitter->mPosY = pos_y;
        emitter->mPosZ = pos_z;
        emitter->mScaleX = scale;
        emitter->mScaleY = scale;
        emitter->mScaleZ = scale;
        emitter->mFlags = static_cast<u32>(emitter->mFlags) | 0x4u;
    }

    detail::setFinished(this);
}

void GerudoQueenWakeBoardReady::leave_() {
    auto* emitter = detail::globalPtr<WakeBoardEmitterView>(static_cast<u32>(mEffectHandleHi));
    if (emitter != nullptr &&
        static_cast<u32>(emitter->mGeneration) == static_cast<u32>(mEffectHandleLo)) {
        void* mgr = detail::ptrOf(emitter->mMgr);
        void* tag = detail::globalPtr(0x10062018u);
        const u32 slot_val = static_cast<u32>(*detail::ptrOf(emitter->mSlot));
        botw::abi::call<void>(0x03b9f470u, mgr, tag, slot_val);
        emitter = detail::globalPtr<WakeBoardEmitterView>(static_cast<u32>(mEffectHandleHi));
        const u32 slot_val_2 = static_cast<u32>(*detail::ptrOf(emitter->mSlot));
        botw::abi::call<void>(0x03ba12a8u, mgr, emitter, tag, slot_val_2);
        emitter = detail::globalPtr<WakeBoardEmitterView>(static_cast<u32>(mEffectHandleHi));
        botw::abi::call<void>(0x03b95ad8u, emitter, -1);
    }
}

bool GerudoQueenWakeBoardReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489034u, 0x10489038u, 0x10062008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061fe8u>>(type);
}

BOTW_EXPORT(0x0225226c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022522c8, &GerudoQueenWakeBoardReady::enter_);
BOTW_EXPORT(0x0225233c, &GerudoQueenWakeBoardReady::calc_);
BOTW_EXPORT(0x02252434, &GerudoQueenWakeBoardReady::leave_);
BOTW_EXPORT(0x022525b4, &GerudoQueenWakeBoardReady::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
