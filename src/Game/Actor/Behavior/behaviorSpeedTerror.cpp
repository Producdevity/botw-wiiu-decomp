// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSpeedTerror.h"
#include "math/seadVector.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct TerrorMgrView {
    BOTW_PAD(0x00, 0x0c);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x10, 0x30);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(TerrorMgrView, mVtable, 0x0c);
BOTW_CHECK_OFFSET(TerrorMgrView, mFlags, 0x40);

struct ActorTerrorMgrView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidBody;
    BOTW_PAD(0xf8, 0x290);
    gptr<TerrorMgrView> mTerrorMgr;
};
BOTW_CHECK_OFFSET(ActorTerrorMgrView, mRigidBody, 0xf4);
BOTW_CHECK_OFFSET(ActorTerrorMgrView, mTerrorMgr, 0x388);

struct SpeedTerrorEmitterLayout {
    be<u32> mHandle;
    gptr<const void> mInnerVtable;
    gptr<void> mActor;
    u8 mInnerFlag;
    BOTW_PAD(0x0d, 3);
    u8 mSubObj[0x4c];
    be<u32> mField5c;
    be<u32> mPosA[3];
    be<u32> mPosB[3];
    be<u32> mField78;
    be<u32> mField7c;
    u8 mTailFlag;
    BOTW_PAD(0x81, 3);
    gptr<const void> mVtable;
};
BOTW_CHECK_SIZE(SpeedTerrorEmitterLayout, 0x88);
BOTW_CHECK_OFFSET(SpeedTerrorEmitterLayout, mSubObj, 0x10);
BOTW_CHECK_OFFSET(SpeedTerrorEmitterLayout, mField5c, 0x5c);
BOTW_CHECK_OFFSET(SpeedTerrorEmitterLayout, mTailFlag, 0x80);
BOTW_CHECK_OFFSET(SpeedTerrorEmitterLayout, mVtable, 0x84);
#endif
} // namespace

SpeedTerror* SpeedTerror::construct(SpeedTerror* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SpeedTerror*>(kOperatorNew, static_cast<u32>(sizeof(SpeedTerror)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10183384u);

        auto* em = reinterpret_cast<SpeedTerrorEmitterLayout*>(&self->mEmitter);
        em->mHandle = 0u;
        em->mVtable = gptr<const void>::from_raw(0x10183230u);
        em->mInnerVtable = gptr<const void>::from_raw(0x10183240u);
        em->mActor = gptr<void>::from_raw(self->mActor.raw());
        em->mInnerFlag = 0u;
        botw::abi::call<void>(0x031764d8u, em->mSubObj, static_cast<void*>(self->mActor));
        em->mField5c = 0u;
        const auto* zero_vec = botw::guest_to_host<const be<u32>>(0x10549dd0u);
        for (s32 i = 0; i < 3; ++i) {
            em->mPosA[i] = zero_vec[i];
            em->mPosB[i] = zero_vec[i];
        }
        em->mField78 = 0u;
        em->mField7c = 0u;
        em->mTailFlag = 0u;

        auto* params = reinterpret_cast<be<u32>*>(&self->mLevelParam);
        for (s32 i = 0; i < 16; ++i)
            params[i] = 0u;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029de3b8, &SpeedTerror::construct);

bool SpeedTerror::init_(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03177824u, &mTerrorHandle, heap);
#endif
    return true;
}

void SpeedTerror::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorTerrorMgrView*>(static_cast<const void*>(mActor));
    void* mgr = static_cast<void*>(actor->mTerrorMgr);
    if (!mgr)
        return;
    botw::abi::tail_call<void>(0x03177734u, mgr, &mTerrorHandle);
#endif
}

BOTW_EXPORT(0x029de5d8, &SpeedTerror::init_);
BOTW_EXPORT(0x029de77c, &SpeedTerror::leave);

void SpeedTerror::destroy(SpeedTerror* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(0x10183384u);
    botw::abi::call<void>(0x03177798u, &self->mEmitter);
    self->mEmitter.mVtable = gptr<const void>::from_raw(0x10183230u);
    botw::abi::call<void>(0x03177798u, &self->mEmitter);
    botw::abi::call<void>(0x03176280u, &self->mEmitter.mSub[0], 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SpeedTerror::enter() {
#if BOTW_GUEST_LAYOUT
    const f32 level_f = static_cast<f32>(static_cast<s32>(*mLevelParam));
    const u32 level_id = botw::abi::call<u32>(0x029de600u, this, level_f);
    botw::GuestLocal<be<s32>> mode(2);
    botw::abi::call<void>(0x03177af8u, &mEmitter, mode.ptr(), level_id, level_f);
    botw::abi::call<void>(0x03177a70u, &mEmitter, static_cast<f32>(*mRadiusParam));
#endif
}

void SpeedTerror::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorTerrorMgrView*>(static_cast<const void*>(mActor));
    void* body = static_cast<void*>(actor->mRigidBody);
    if (!body)
        return;
    botw::GuestLocal<sead::Vector3f> vel;
    botw::abi::call<void>(0x03488aecu, body, vel.ptr());
    const f32 unit_scale = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x101832a0u));
    if (botw::abi::call<s32>(0x03177ba0u, &mEmitter) == 0) {
        const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel.ptr());
        if (speed < static_cast<f32>(*mStartSpeed) * unit_scale)
            return;
        auto* mgr = static_cast<TerrorMgrView*>(actor->mTerrorMgr);
        if (!mgr)
            return;
        botw::abi::call<void>(0x03177698u, mgr, &mEmitter);
        const f32 level_f = static_cast<f32>(static_cast<s32>(*mLevelParam));
        const u32 level_id = botw::abi::call<u32>(0x029de600u, this, level_f);
        auto* mgr2 = static_cast<TerrorMgrView*>(actor->mTerrorMgr);
        const u32 notify_fn = static_cast<u32>(mgr2->mVtable[0x4c / 4]);
        botw::abi::call<void>(notify_fn, &mgr2->mVtable, 2u);
        mgr2->mFlags = static_cast<u32>(mgr2->mFlags) | level_id;
    } else {
        const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel.ptr());
        if (speed > static_cast<f32>(*mEndSpeed) * unit_scale)
            return;
        if (auto* mgr = static_cast<TerrorMgrView*>(actor->mTerrorMgr))
            botw::abi::call<void>(0x03177734u, mgr, &mEmitter);
    }
#endif
}

BOTW_EXPORT(0x029de548, &SpeedTerror::destroy);
BOTW_EXPORT(0x029de6fc, &SpeedTerror::enter);
BOTW_EXPORT(0x029de798, &SpeedTerror::calc);

} // namespace uking::behavior
