// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenDlgRnd3.h"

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

void SimpleAtvUnitOpenDlgRnd3::destroy(SimpleAtvUnitOpenDlgRnd3* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029dcb94u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SimpleAtvUnitOpenDlgRnd3::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029dcc4cu, this);
    getStaticParam(&mLabelName2, "labelName2");
    getStaticParam(&mLabelName3, "labelName3");
#endif
}

bool SimpleAtvUnitOpenDlgRnd3::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (mAtvUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x10182bc4u;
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

BOTW_EXPORT(0x029dc8e8, &SimpleAtvUnitOpenDlgRnd3::destroy);
BOTW_EXPORT(0x029dc94c, &SimpleAtvUnitOpenDlgRnd3::loadParams);
BOTW_EXPORT(0x029dc9e0, &SimpleAtvUnitOpenDlgRnd3::updateForPreDelete);

} // namespace uking::behavior
