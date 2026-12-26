// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct TerrorActorView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mTerrorMgr;
};
BOTW_CHECK_OFFSET(TerrorActorView, mTerrorMgr, 0x388);

struct TerrorEmitterLayout {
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
BOTW_CHECK_SIZE(TerrorEmitterLayout, 0x88);
BOTW_CHECK_OFFSET(TerrorEmitterLayout, mSubObj, 0x10);
BOTW_CHECK_OFFSET(TerrorEmitterLayout, mField5c, 0x5c);
BOTW_CHECK_OFFSET(TerrorEmitterLayout, mTailFlag, 0x80);
BOTW_CHECK_OFFSET(TerrorEmitterLayout, mVtable, 0x84);
#endif
} // namespace

TerrorBehavior* TerrorBehavior::construct(TerrorBehavior* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<TerrorBehavior*>(kOperatorNew,
                                                static_cast<u32>(sizeof(TerrorBehavior)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x102b1cd4u);
        auto* params = reinterpret_cast<be<u32>*>(&self->mLevelParam);
        for (s32 i = 0; i < 15; ++i)
            params[i] = 0u;

        auto* em = reinterpret_cast<TerrorEmitterLayout*>(&self->mEmitter);
        em->mHandle = 0u;
        em->mVtable = gptr<const void>::from_raw(0x102b1b80u);
        em->mInnerVtable = gptr<const void>::from_raw(0x102b1b90u);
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
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x0332cb98, &TerrorBehavior::construct);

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

void TerrorBehavior::calc() {
    const f32 ratio = *mOffsetSpeedRatio;
    if (!(ratio > 0.0f))
        return;
    const auto& velocity = actorView(mActor)->mVelocity;
    const f32 x = static_cast<f32>(velocity.x) * ratio;
    const f32 y = static_cast<f32>(velocity.y) * ratio;
    const f32 z = static_cast<f32>(velocity.z) * ratio;
    mEmitter.mOffset.x = x;
    mEmitter.mOffset.y = y;
    mEmitter.mOffset.z = z;
}

BOTW_EXPORT(0x0332cf9c, &TerrorBehavior::calc);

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
