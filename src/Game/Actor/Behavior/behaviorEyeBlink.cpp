// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEyeBlink.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorEyeBlinkView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x9c0);
    u8 mEyeBlinkCtrl;
    BOTW_PAD(0xaad, 0x10b);
    be<f32> mEyeTimer;
    BOTW_PAD(0xbbc, 0x16);
    u8 mEyeFlag;
};
BOTW_CHECK_OFFSET(ActorEyeBlinkView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorEyeBlinkView, mEyeBlinkCtrl, 0xaac);
BOTW_CHECK_OFFSET(ActorEyeBlinkView, mEyeTimer, 0xbb8);
BOTW_CHECK_OFFSET(ActorEyeBlinkView, mEyeFlag, 0xbd2);
#endif
} // namespace

bool EyeBlink::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    (void)heap;
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    auto* actor = reinterpret_cast<ActorEyeBlinkView*>(static_cast<void*>(mActor));
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017bcf8u;
    }
    if (!actor)
        return false;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return false;

    botw::abi::call<void>(0x02b27c54u, &actor->mEyeBlinkCtrl, &mNameA, &mNameB,
                          static_cast<void*>(mParam3));
    const u32 min_val =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(static_cast<const void*>(mParam0)));
    const u32 max_val =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(static_cast<const void*>(mParam1)));
    auto* rng = static_cast<void*>(*botw::guest_to_host<gptr<void>>(0x1046c948u));
    const u32 rnd = botw::abi::call<u32>(0x030c499cu, rng);
    const u32 range = max_val - min_val;
    const u32 delta = static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(range)) >> 32);
    mTimer = static_cast<f32>(static_cast<s32>(delta + min_val));
    return true;
#else
    (void)heap;
    return false;
#endif
}

void EyeBlink::enter() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    auto* actor = reinterpret_cast<ActorEyeBlinkView*>(static_cast<void*>(mActor));
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017bcf8u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;
    botw::abi::call<void>(0x02b27dccu, &actor->mEyeBlinkCtrl);
#endif
}

EyeBlink* EyeBlink::construct(EyeBlink* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<EyeBlink*>(kOperatorNew, static_cast<u32>(sizeof(EyeBlink)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017bd7cu);
        self->mParam0 = gptr<void>::from_raw(0u);
        self->mParam1 = gptr<void>::from_raw(0u);
        self->mParam2 = gptr<void>::from_raw(0u);
        self->mNameA.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mNameA.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mNameB.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mNameB.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mParam3 = gptr<void>::from_raw(0u);
        self->mTimer = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void EyeBlink::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0379241cu, &mTimer, -1.0f);
    if (static_cast<f32>(mTimer) > 0.0f)
        return;

    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    auto* actor = reinterpret_cast<ActorEyeBlinkView*>(static_cast<void*>(mActor));
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017bcf8u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;

    const u32 param2 =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(static_cast<const void*>(mParam2)));
    botw::abi::call<void>(0x02b27fa0u, &actor->mEyeBlinkCtrl, param2);

    const u32 min_val =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(static_cast<const void*>(mParam0)));
    const u32 max_val =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(static_cast<const void*>(mParam1)));
    auto* rng = static_cast<void*>(*botw::guest_to_host<gptr<void>>(0x1046c948u));
    const u32 rnd = botw::abi::call<u32>(0x030c499cu, rng);
    const u32 range = max_val - min_val;
    const u32 delta = static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(range)) >> 32);
    mTimer = static_cast<f32>(static_cast<s32>(delta + min_val));
#endif
}

void EyeBlink::leave() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    auto* actor = reinterpret_cast<ActorEyeBlinkView*>(static_cast<void*>(mActor));
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017bcf8u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;
    if (static_cast<f32>(actor->mEyeTimer) > 0.0f)
        actor->mEyeFlag = 1u;
    else
        botw::abi::call<void>(0x02b27e94u, &actor->mEyeBlinkCtrl);
#endif
}

void EyeBlink::destroy(EyeBlink* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(0x1017bd7cu);
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    auto* actor = reinterpret_cast<ActorEyeBlinkView*>(static_cast<void*>(self->mActor));
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017bcf8u;
    }
    if (actor) {
        const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
        if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
            botw::abi::call<void>(0x02b27e94u, &actor->mEyeBlinkCtrl);
    }
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029ba35c, &EyeBlink::construct);
BOTW_EXPORT(0x029ba440, &EyeBlink::destroy);
BOTW_EXPORT(0x029ba500, &EyeBlink::init_);
BOTW_EXPORT(0x029ba61c, &EyeBlink::enter);
BOTW_EXPORT(0x029ba6a4, &EyeBlink::leave);
BOTW_EXPORT(0x029ba75c, &EyeBlink::calc);

} // namespace uking::behavior
