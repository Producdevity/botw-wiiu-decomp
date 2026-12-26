// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonMoveTo.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {
struct Matrix34Raw {
    be<u32> m[12];
};
} // namespace

DragonMoveTo* DragonMoveTo::construct(DragonMoveTo* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<DragonMoveTo*>(detail::allocObject(0xd4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
#if BOTW_GUEST_LAYOUT
    detail::writeGuestPtr(self, 0xc, 0x10034750u);
    self->mRollMax_s = nullptr;
    self->mRollSpeed_s = nullptr;
    self->mRollMaxSpeed_s = nullptr;
    self->mRollAmount_s = nullptr;
    self->mRestoreUp_s = nullptr;
    self->mBackAdjustAngle_s = nullptr;
    self->mBackAdjustRestoreUp_s = nullptr;
    self->mFixAngle_s = nullptr;
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    self->mFrontDir_d = nullptr;
    self->mTargetPos_d = nullptr;
    botw::abi::call<void>(0x0200c00cu, self->mTargetItems, 3u, 0x18u, 0x0216e660u);
    self->mSub88Count = 0;
    self->mSub88Buffer = nullptr;
    const auto* ident = botw::global_ptr_at<Matrix34Raw, 0x10549864u>();
    for (u32 i = 0; i < 12u; ++i)
        self->mMtx90[i] = ident->m[i];
    self->mVecC0 = botw::global_at<sead::Vector3f, 0x10549de8u>();
    const f32 init_f = static_cast<f32>(botw::global_at<be<f32>, 0x100344ecu>());
    self->mFloatCC = init_f;
    self->mFloatD0 = init_f;
#endif
    return self;
}

void DragonMoveTo::destroy(DragonMoveTo* self, u32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    detail::writeGuestPtr(self, 0xc, 0x10034750u);
    if (u8* buf = detail::ptrOf(self->mSub88Buffer)) {
        s32 count = static_cast<s32>(self->mSub88Count);
        for (s32 i = 0; i < count; ++i) {
            u8* elem = buf + static_cast<u32>(i) * 0x20u;
            detail::vcallSlot<void>(elem, 0x1c, 0u, 2u);
            count = static_cast<s32>(self->mSub88Count);
            buf = detail::ptrOf(self->mSub88Buffer);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u,
                                            detail::ptrOf(botw::global_at<gptr<u8>, 0x1046c8b0u>()),
                                            detail::ptrOf(self->mSub88Buffer));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::ptrOf(self->mSub88Buffer));
        self->mSub88Count = 0;
        self->mSub88Buffer = nullptr;
    }
#endif
    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool DragonMoveTo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fc8u, 0x10487fc4u, 0x10034510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100344f0u>>(type);
}

void DragonMoveTo::leave_() {
    for (s32 i = 0; i < 3; ++i)
        botw::abi::call<void>(0x0383f67cu, &mTargetItems[i]);
}

void DragonMoveTo::loadParams_() {
    getStaticParam(&mRollMax_s, "RollMax");
    getStaticParam(&mRollSpeed_s, "RollSpeed");
    getStaticParam(&mRollMaxSpeed_s, "RollMaxSpeed");
    getStaticParam(&mRollAmount_s, "RollAmount");
    getStaticParam(&mRestoreUp_s, "RestoreUp");
    getStaticParam(&mBackAdjustAngle_s, "BackAdjustAngle");
    getStaticParam(&mBackAdjustRestoreUp_s, "BackAdjustRestoreUp");
    getStaticParam(&mFixAngle_s, "FixAngle");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mFrontDir_d, "FrontDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0216c24c, &DragonMoveTo::construct);
BOTW_EXPORT(0x0216c3c8, &DragonMoveTo::destroy);
BOTW_EXPORT(0x0216e5a4, &DragonMoveTo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0216db7c, &DragonMoveTo::leave_);
BOTW_EXPORT(0x0216dbe4, &DragonMoveTo::loadParams_);

} // namespace uking::action
