// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGanonBeastFirstMessage.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct RefObjView {
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x04, 0x10);
    be<s32> mRefCount;
};
BOTW_CHECK_OFFSET(RefObjView, mVtable, 0x00);
BOTW_CHECK_OFFSET(RefObjView, mRefCount, 0x14);
#endif
} // namespace

void GanonBeastFirstMessage::destroy(GanonBeastFirstMessage* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    if (self->mAtvUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(self->mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1017c290u;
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
                    *self->mAtvUnitHolder = gptr<void>::from_raw(0u);
                    const u32 dtor_fn = static_cast<u32>(obj->mVtable[7]);
                    botw::abi::call<void>(dtor_fn, obj, 3);
                }
            }
        }
        self->mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
    }
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void GanonBeastFirstMessage::leave() {
    const u8 active = mIsActive;
    if (*mResetOnLeaveParam != 0) {
        if (static_cast<s32>(mState) >= 2)
            mState = 5;
    }
    if (active == 0)
        return;
    if (static_cast<s32>(mState) > 4)
        return;
    *mMessageCounter = static_cast<s32>(*mMessageCounter) - 1;
    mIsActive = 0;
}

BOTW_EXPORT(0x029bc368, &GanonBeastFirstMessage::destroy);
BOTW_EXPORT(0x029bcac0, &GanonBeastFirstMessage::leave);

} // namespace uking::behavior
