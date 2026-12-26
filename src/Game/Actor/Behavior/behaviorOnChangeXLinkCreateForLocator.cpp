// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateForLocator.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct XLinkPoolView {
    BOTW_PAD(0x00, 0x0c);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(XLinkPoolView, mVtable, 0x0c);
#endif
} // namespace

void OnChangeXLinkCreateForLocator::destroy(OnChangeXLinkCreateForLocator* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* obj = static_cast<void*>(self->mLocator30);
    self->mVtable = gptr<const void>::from_raw(0x1017ec88u);
    if (obj) {
        auto* mgr = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x1046c8b0u));
        auto* pool = botw::abi::call<XLinkPoolView*>(0x030a9eb8u, mgr, obj);
        const u32 free_fn = static_cast<u32>(pool->mVtable[0x3c / 4]);
        botw::abi::call<void>(free_fn, pool, static_cast<void*>(self->mLocator30));
        self->mLocator2c = gptr<void>::from_raw(0u);
        self->mLocator30 = gptr<void>::from_raw(0u);
    }
    botw::abi::call<void>(0x029caa3cu, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void OnChangeXLinkCreateForLocator::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029caa70u, this);
    getStaticParam(&mEmitSourceType, "EmitSourceType");
    getStaticParam(&mTargetLocaterName, "TargetLocaterName");
#endif
}

BOTW_EXPORT(0x029cb1e0, &OnChangeXLinkCreateForLocator::destroy);
BOTW_EXPORT(0x029cbc88, &OnChangeXLinkCreateForLocator::loadParams);

} // namespace uking::behavior
