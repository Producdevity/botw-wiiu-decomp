// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantDownReaction.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct Mtx34View {
    be<f32> m00, m01, m02, m03;
    be<f32> m10, m11, m12, m13;
    be<f32> m20, m21, m22, m23;
};
BOTW_CHECK_SIZE(Mtx34View, 0x30);
BOTW_CHECK_OFFSET(Mtx34View, m11, 0x14);

struct ActorDownView {
    BOTW_PAD(0x000, 0x0e8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x0ec, 0x10c);
    Mtx34View mMtx;
    BOTW_PAD(0x228, 0x328);
    gptr<void> mModelObj;
};
BOTW_CHECK_OFFSET(ActorDownView, mVtable, 0x0e8);
BOTW_CHECK_OFFSET(ActorDownView, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(ActorDownView, mModelObj, 0x550);

struct ContactOutBuf {
    u8 mData[0x10];
};
BOTW_CHECK_SIZE(ContactOutBuf, 0x10);
#endif
} // namespace

void GiantDownReaction::enter() {
    mFlag38 = 0;
    mTimer = -1.0f;
}

BOTW_EXPORT(0x029bd3e4, &GiantDownReaction::enter);

void GiantDownReaction::calc() {
#if BOTW_GUEST_LAYOUT
    const f32 c_eps = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017c598u));
    if (static_cast<f32>(mTimer) > c_eps) {
        const f32 dt = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017c59cu));
        botw::abi::call<void>(0x0379241cu, &mTimer, dt);
    }

    auto* guard = botw::guest_to_host<be<u32>>(0x10485ce0u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10485ce4u);
    auto* actor = reinterpret_cast<ActorDownView*>(mActor.get());
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017c588u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;

    botw::GuestLocal<Mtx34View> mtx;
    const f32 c_angle = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017c5a0u));
    if (actor->mModelObj) {
        botw::abi::call<void>(0x02b0cdfcu, actor->mModelObj.get(), mtx.ptr(), &mBaseName);
    } else {
        botw::abi::call<void>(0x03c6fe5cu, &actor->mMtx, mtx.ptr());
    }
    const f32 cos_val = botw::abi::call<f32>(0x04210d48u, c_angle);
    const bool is_down = static_cast<f32>(mtx->m11) < cos_val;
    auto* ragdoll = botw::abi::call<void*>(0x03798d08u, actor);

    bool hit = false;
    for (s32 i = 0; i < 3; ++i) {
        auto* body = botw::abi::call<void*>(0x03812978u, ragdoll, &mPartNames[i]);
        if (body) {
            botw::GuestLocal<ContactOutBuf> out_buf;
            if (botw::abi::call<u32>(0x033a5b88u, body, 0u, out_buf.ptr(), 0u, 0u, 0u, 0u) != 0u) {
                hit = true;
                break;
            }
        }
    }

    if (!hit || !is_down) {
        mFlag38 = 0u;
        return;
    }

    if (mFlag38 == 0u && !(static_cast<f32>(mTimer) > c_eps)) {
        mFlag38 = 1u;
        mTimer = static_cast<f32>(static_cast<s32>(*mParam14));
        const char* ev_name = botw::guest_to_host<const char>(0x1017c5b0u);
        botw::abi::call<void>(0x0383e968u, actor, ev_name, 2u, 0u);
    }
#endif
}

BOTW_EXPORT(0x029bd3fc, &GiantDownReaction::calc);

void GiantDownReaction::destroy(GiantDownReaction* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, &self->mPartNames[0], 3u, 8u, 0x029bd840u, 0u, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029bd36c, &GiantDownReaction::destroy);

GiantDownReaction* GiantDownReaction::construct(GiantDownReaction* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<GiantDownReaction*>(kOperatorNew,
                                                   static_cast<u32>(sizeof(GiantDownReaction)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017c604u);
        self->mParam14 = gptr<const be<s32>>::from_raw(0u);
        self->mBaseName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mBaseName.mVtable = gptr<const void>::from_raw(0x10263910u);
        botw::abi::call<void>(0x0420cbd8u, &self->mPartNames[0], 3u, 8u, 0x029bd854u);
        self->mFlag38 = 0;
        self->mTimer = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029bd288, &GiantDownReaction::construct);

} // namespace uking::behavior
