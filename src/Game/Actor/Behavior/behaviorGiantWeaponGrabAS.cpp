// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantWeaponGrabAS.h"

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

void GiantWeaponGrabAS::destroy(GiantWeaponGrabAS* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(0x1017ca84u);
    if (self->mUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x1048eebcu);
        auto* rtti = botw::guest_to_host<be<u32>>(0x1048eeb8u);
        auto* obj = static_cast<GiantRefUnitView*>(self->mUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1017c92cu;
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
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void GiantWeaponGrabAS::enter() {
    mIsGrabbing = 0;
    mFlag6d = 0;
}

void GiantWeaponGrabAS::leave() {
#if BOTW_GUEST_LAYOUT
    if (mIsGrabbing == 0)
        return;
    mIsGrabbing = 0;
    botw::abi::tail_call<void>(0x029bf874u, this);
#endif
}

BOTW_EXPORT(0x029bef14, &GiantWeaponGrabAS::destroy);
BOTW_EXPORT(0x029bf3b0, &GiantWeaponGrabAS::enter);
BOTW_EXPORT(0x029bfa74, &GiantWeaponGrabAS::leave);

} // namespace uking::behavior
