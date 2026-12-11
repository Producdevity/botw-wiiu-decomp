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
#endif
} // namespace

bool SpeedTerror::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03177824u, &mTerrorHandle);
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
    botw::abi::call<void>(0x03177af8u, &mEmitter, mode.ptr(), level_id);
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
