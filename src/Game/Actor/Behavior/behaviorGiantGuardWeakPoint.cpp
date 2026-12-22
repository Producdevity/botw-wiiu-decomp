// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantGuardWeakPoint.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::behavior {

namespace detail = uking::action::detail;

namespace {
#if BOTW_GUEST_LAYOUT
struct GiantRefUnitView {
    gptr<const be<u32>> mVtable;
    gptr<void> mActor;
    gptr<const char> mStrTop;
    gptr<const be<u32>> mStrVtable;
    be<u32> mInt10;
    u8 mByte14;
    BOTW_PAD(0x15, 3);
    u8 mArrA[0x18];
    be<u32> mArrAInt;
    u8 mArrAByte;
    BOTW_PAD(0x35, 3);
    u8 mArrB[0x18];
    be<u32> mArrBInt;
    u8 mArrBByte;
    BOTW_PAD(0x55, 3);
    be<s32> mRefCount;
};
BOTW_CHECK_OFFSET(GiantRefUnitView, mVtable, 0x00);
BOTW_CHECK_OFFSET(GiantRefUnitView, mActor, 0x04);
BOTW_CHECK_OFFSET(GiantRefUnitView, mStrTop, 0x08);
BOTW_CHECK_OFFSET(GiantRefUnitView, mArrA, 0x18);
BOTW_CHECK_OFFSET(GiantRefUnitView, mArrB, 0x38);
BOTW_CHECK_OFFSET(GiantRefUnitView, mRefCount, 0x58);
BOTW_CHECK_SIZE(GiantRefUnitView, 0x5c);
#endif
} // namespace

GiantGuardWeakPoint* GiantGuardWeakPoint::construct(GiantGuardWeakPoint* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GiantGuardWeakPoint*>(detail::allocObject(0xb4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kBehaviorCtor, self, arg);
    detail::writeGuestPtr(self, 0x10, 0x1017c884u);

    for (s32 off = 0x14; off <= 0x24; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x28; off <= 0x48; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x50, 0u);
    botw::abi::call<void>(0x020237ecu, &self->mGuardState,
                          detail::globalPtr(detail::readField<u32>(self, 0x00)));

    const f32 timer_init = static_cast<f32>(*botw::global_ptr_at<const be<f32>, 0x1017c7b8u>());
    const f32 timer_c_init = static_cast<f32>(*botw::global_ptr_at<const be<f32>, 0x1017c7bcu>());
    self->mTimerA = timer_init;
    self->mTimerB = timer_init;
    self->mTimerC = timer_c_init;
    self->mFlagAC = 0u;
    self->mFlagAD = 0u;
    detail::writeField<u32>(self, 0xb0, 0u);
    return self;
}

bool GiantGuardWeakPoint::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    auto* holder = mParam50.get();
    mUnitHolder = gptr<gptr<void>>::from_raw(0u);
    if (!holder)
        return false;

    auto* guard = botw::guest_to_host<be<u32>>(0x1048eebcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048eeb8u);
    auto* obj = static_cast<GiantRefUnitView*>(holder->get());
    if (!obj) {
        obj = botw::abi::call<GiantRefUnitView*>(0x0308e5a0u, 92u, heap, 4u);
        if (!obj)
            return false;
        obj->mVtable = gptr<const be<u32>>::from_raw(0x1017c778u);
        obj->mActor = gptr<void>::from_raw(mActor.raw());
        obj->mStrTop = gptr<const char>::from_raw(0x10263a00u);
        obj->mStrVtable = gptr<const be<u32>>::from_raw(0x10263910u);
        obj->mByte14 = 0u;
        obj->mInt10 = 0u;
        botw::abi::call<void>(0x0420cbd8u, obj->mArrA, 3u, 8u, 0x029bebb4u);
        obj->mArrAInt = 0u;
        obj->mArrAByte = 0u;
        botw::abi::call<void>(0x0420cbd8u, obj->mArrB, 3u, 8u, 0x029bebb4u);
        obj->mArrBInt = 0u;
        obj->mArrBByte = 0u;
        obj->mRefCount = 1;
        obj->mVtable = gptr<const be<u32>>::from_raw(0x1017c798u);
        *holder = gptr<void>::from_raw(botw::host_to_guest(obj));
        mUnitHolder = gptr<gptr<void>>::from_raw(botw::host_to_guest(holder));
    } else {
        if (static_cast<u32>(*guard) == 0u) {
            *rtti = 0x1017c758u;
            *guard = 1u;
        }
        if (botw::abi::call<s32>(static_cast<u32>(obj->mVtable[3]), obj, rtti) == 0)
            return false;
        obj->mRefCount = static_cast<s32>(obj->mRefCount) + 1;
        mUnitHolder = gptr<gptr<void>>::from_raw(botw::host_to_guest(holder));
    }

    auto* obj2 = static_cast<GiantRefUnitView*>(holder->get());
    if (static_cast<u32>(*guard) == 0u) {
        *rtti = 0x1017c758u;
        *guard = 1u;
    }
    if (obj2 && botw::abi::call<s32>(static_cast<u32>(obj2->mVtable[3]), obj2, rtti) == 0)
        obj2 = nullptr;

    void* payload = obj2 ? static_cast<void*>(&obj2->mActor) : nullptr;
    const u32 p14 = static_cast<u32>(*mParam14);
    const s32 ok = botw::abi::call<s32>(0x02023988u, &mGuardState, p14, mParam40, mParam28,
                                        mParam30, mParam38, mParam48, payload);
    return ok != 0;
#else
    (void)heap;
    return false;
#endif
}

void GiantGuardWeakPoint::destroy(GiantGuardWeakPoint* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(0x1017c884u);
    if (self->mUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x1048eebcu);
        auto* rtti = botw::guest_to_host<be<u32>>(0x1048eeb8u);
        auto* obj = static_cast<GiantRefUnitView*>(self->mUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1017c758u;
        }
        if (obj) {
            const u32 check_fn = static_cast<u32>(obj->mVtable[3]);
            if (botw::abi::call<s32>(check_fn, obj, rtti) == 0)
                obj = nullptr;
        }
        if (obj) {
            s32 ref = static_cast<s32>(obj->mRefCount);
            if (ref > 0) {
                --ref;
                obj->mRefCount = ref;
                if (ref <= 0) {
                    *self->mUnitHolder = gptr<void>::from_raw(0u);
                    const u32 dtor_fn = static_cast<u32>(obj->mVtable[7]);
                    botw::abi::call<void>(dtor_fn, obj, 3);
                }
            }
        }
        self->mUnitHolder = gptr<gptr<void>>::from_raw(0u);
    }
    botw::abi::call<void>(0x02023974u, &self->mGuardState, 2);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void GiantGuardWeakPoint::enter() {
#if BOTW_GUEST_LAYOUT
    const f32 timer = static_cast<f32>(static_cast<s32>(*mTimerParam));
    mTimerA = timer;
    mTimerB = timer;
    mTimerC = -1.0f;
    const u32 has_weak = botw::abi::call<u32>(0x02b5d8d0u, static_cast<void*>(mActor));
    mFlagAC = static_cast<u8>(has_weak);
    mFlagAD =
        (has_weak != 0u) ? botw::abi::call<u8>(0x02b5c744u, static_cast<void*>(mActor), 1u) : 0u;
#endif
}

void GiantGuardWeakPoint::calc() {
#if BOTW_GUEST_LAYOUT
    if (mFlagAC != 0u) {
        if (mFlagAD == 0u) {
            const s32 state = static_cast<s32>(mGuardSubState);
            if (state == 1 || state == 2)
                botw::abi::call<void>(0x02023b84u, &mGuardState);
            return;
        }
        const s32 res = botw::abi::call<s32>(0x02b5d704u, static_cast<void*>(mActor));
        mFlagAD = static_cast<u8>(res);
        if (res == 0) {
            const s32 state = static_cast<s32>(mGuardSubState);
            if (state == 1 || state == 2)
                botw::abi::call<void>(0x02023b84u, &mGuardState);
            return;
        }
    }

    const f32 c_reset = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x1017c7bcu));
    const f32 c_zero = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x1017c7d0u));
    const s32 state = static_cast<s32>(mGuardSubState);

    auto reset_timer = [&]() {
        const f32 t = static_cast<f32>(static_cast<s32>(*mTimerParam));
        mTimerA = t;
        mTimerB = t;
        mTimerC = c_reset;
    };

    if (state == 1 || state == 2) {
        if (botw::abi::call<s32>(0x029be160u, this) != 0) {
            reset_timer();
            botw::abi::call<void>(0x02023c44u, &mGuardState);
            return;
        }
        if (static_cast<f32>(mTimerA) > c_zero) {
            botw::abi::call<void>(0x037924b4u, &mTimerA);
            botw::abi::call<void>(0x02023c44u, &mGuardState);
            return;
        }
        reset_timer();
        botw::abi::call<void>(0x02023b84u, &mGuardState);
        botw::abi::call<void>(0x02023c44u, &mGuardState);
        return;
    }

    if (botw::abi::call<s32>(0x029be4b0u, this) != 0 &&
        botw::abi::call<s32>(0x029be160u, this) != 0) {
        if (static_cast<f32>(mTimerA) > c_zero) {
            botw::abi::call<void>(0x037924b4u, &mTimerA);
            botw::abi::call<void>(0x02023c44u, &mGuardState);
            return;
        }
        reset_timer();
        botw::abi::call<void>(0x02023b08u, &mGuardState);
        botw::abi::call<void>(0x02023c44u, &mGuardState);
        return;
    }

    reset_timer();
    botw::abi::call<void>(0x02023c44u, &mGuardState);
#endif
}

void GiantGuardWeakPoint::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02023bc8u, &mGuardState);
#endif
}

BOTW_EXPORT(0x029bdb7c, &GiantGuardWeakPoint::construct);
BOTW_EXPORT(0x029bdd20, &GiantGuardWeakPoint::destroy);
BOTW_EXPORT(0x029bde3c, &GiantGuardWeakPoint::init_);
BOTW_EXPORT(0x029be0cc, &GiantGuardWeakPoint::enter);
BOTW_EXPORT(0x029be590, &GiantGuardWeakPoint::calc);
BOTW_EXPORT(0x029be7f0, &GiantGuardWeakPoint::leave);

} // namespace uking::behavior
