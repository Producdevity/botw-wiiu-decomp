// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBeastGanonWPPrincessShout.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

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

BeastGanonWPPrincessShout* BeastGanonWPPrincessShout::construct(BeastGanonWPPrincessShout* self,
                                                                const InitArg* arg) {
    if (!self) {
        self = static_cast<BeastGanonWPPrincessShout*>(action::detail::allocObject(0xa0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029dce50u, self, arg);
    action::detail::writeField<u32>(self, 0x48, 0u);
    action::detail::setVtable(self, 0x10, 0x10179658u);
    action::detail::writeField<u16>(self, 0x4c, 0u);
    action::detail::writeField<u32>(self, 0x50, 0u);
    for (s32 off = 0x54; off <= 0x94; off += 8) {
        action::detail::writeGuestPtr(self, off, 0x10263a00u);
        action::detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    action::detail::writeField<u32>(self, 0x9c, 0u);
    return self;
}

void BeastGanonWPPrincessShout::destroy(BeastGanonWPPrincessShout* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029dcf60u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool BeastGanonWPPrincessShout::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (mAtvUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x101795a4u;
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
                    *mAtvUnitHolder = gptr<void>::from_raw(0u);
                    const u32 dtor_fn = static_cast<u32>(obj->mVtable[7]);
                    botw::abi::call<void>(dtor_fn, obj, 3);
                }
            }
        }
        mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
    }
#endif
    return true;
}

BOTW_EXPORT(0x029b153c, &BeastGanonWPPrincessShout::construct);
BOTW_EXPORT(0x029b170c, &BeastGanonWPPrincessShout::destroy);
BOTW_EXPORT(0x029b1c04, &BeastGanonWPPrincessShout::updateForPreDelete);

} // namespace uking::behavior
