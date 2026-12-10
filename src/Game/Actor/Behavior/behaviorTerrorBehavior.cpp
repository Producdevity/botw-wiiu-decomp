// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct TerrorActorView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mTerrorMgr;
};
BOTW_CHECK_OFFSET(TerrorActorView, mTerrorMgr, 0x388);
#endif
} // namespace

void TerrorBehavior::destroy(TerrorBehavior* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(0x102b1cd4u);
    botw::abi::call<void>(0x03177798u, &self->mEmitter);
    self->mEmitter.mVtable = gptr<const void>::from_raw(0x102b1b80u);
    botw::abi::call<void>(0x03177798u, &self->mEmitter);
    botw::abi::call<void>(0x03176280u, &self->mEmitter.mSub[0], 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void TerrorBehavior::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const TerrorActorView*>(static_cast<void*>(mActor));
    const u32 mgr = actor->mTerrorMgr.raw();
    if (mgr == 0u)
        return;
    botw::abi::call<void>(0x03177a70u, &mEmitter, static_cast<f32>(*mRadiusParam));
    const f32 level_f = static_cast<f32>(static_cast<s32>(*mLevelParam));
    const u32 level_id = botw::abi::call<u32>(0x0332cddcu, this, level_f);
    botw::GuestLocal<be<s32>> mode(2);
    botw::abi::call<void>(0x03177af8u, &mEmitter, mode.ptr(), level_id);
    botw::abi::call<void>(0x03177698u, mgr, &mEmitter);
#endif
}

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorTerrorView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mTerrorCtrl;
};
BOTW_CHECK_OFFSET(ActorTerrorView, mTerrorCtrl, 0x388);
#endif
} // namespace

bool TerrorBehavior::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03177824u, &mTerrorEmitter);
#endif
    return true;
}

void TerrorBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorTerrorView*>(static_cast<const void*>(mActor));
    if (auto* ctrl = static_cast<void*>(actor->mTerrorCtrl))
        botw::abi::tail_call<void>(0x03177734u, ctrl, &mTerrorEmitter);
#endif
}

bool TerrorBehavior::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (auto* emitter = static_cast<void*>(mTerrorEmitter)) {
        if (botw::abi::call<s32>(0x03485c18u, emitter) != 0)
            return false;
    }
#endif
    return true;
}

BOTW_EXPORT(0x0332cdb4, &TerrorBehavior::init_);
BOTW_EXPORT(0x0332cf80, &TerrorBehavior::leave);
BOTW_EXPORT(0x0332d350, &TerrorBehavior::updateForPreDelete);

BOTW_EXPORT(0x0332cd24, &TerrorBehavior::destroy);
BOTW_EXPORT(0x0332ced8, &TerrorBehavior::enter);

} // namespace uking::behavior
