// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSpeedTerror.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorTerrorMgrView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mTerrorMgr;
};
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

BOTW_EXPORT(0x029de548, &SpeedTerror::destroy);
BOTW_EXPORT(0x029de6fc, &SpeedTerror::enter);

} // namespace uking::behavior
