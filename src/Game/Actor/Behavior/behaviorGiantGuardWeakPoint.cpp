// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantGuardWeakPoint.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct GiantRefUnitView {
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x04, 0x54);
    be<s32> mRefCount;
};
BOTW_CHECK_OFFSET(GiantRefUnitView, mVtable, 0x00);
BOTW_CHECK_OFFSET(GiantRefUnitView, mRefCount, 0x58);
#endif
} // namespace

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

void GiantGuardWeakPoint::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02023bc8u, &mGuardState);
#endif
}

BOTW_EXPORT(0x029bdd20, &GiantGuardWeakPoint::destroy);
BOTW_EXPORT(0x029be0cc, &GiantGuardWeakPoint::enter);
BOTW_EXPORT(0x029be7f0, &GiantGuardWeakPoint::leave);

} // namespace uking::behavior
