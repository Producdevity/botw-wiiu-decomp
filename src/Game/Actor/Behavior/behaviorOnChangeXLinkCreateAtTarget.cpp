// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateAtTarget.h"

namespace uking::behavior {

OnChangeXLinkCreateAtTarget*
OnChangeXLinkCreateAtTarget::construct(OnChangeXLinkCreateAtTarget* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<OnChangeXLinkCreateAtTarget*>(
            kOperatorNew, static_cast<u32>(sizeof(OnChangeXLinkCreateAtTarget)));
    }
    if (self) {
        botw::abi::call<void>(0x029ca99cu, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017eb4cu);
        self->mTargetUniqueName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mTargetUniqueName.mVtable = gptr<const void>::from_raw(0x10263910u);
        const auto* zero_vec = botw::guest_to_host<const be<u32>>(0x10549dd0u);
        auto* dst = reinterpret_cast<be<u32>*>(self->mTargetPos);
        dst[0] = zero_vec[0];
        dst[1] = zero_vec[1];
        dst[2] = zero_vec[2];
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void OnChangeXLinkCreateAtTarget::destroy(OnChangeXLinkCreateAtTarget* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029caa3cu, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool OnChangeXLinkCreateAtTarget::init_(sead::Heap* heap) {
    if (!Behavior::init_(heap))
        return false;
    botw::abi::call<void>(0x029cacd4u, this);
    return true;
}

void OnChangeXLinkCreateAtTarget::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029caa70u, this);
    getStaticParam(&mTargetUniqueName, "TargetUniqueName");
#endif
}

BOTW_EXPORT(0x029cabd0, &OnChangeXLinkCreateAtTarget::construct);
BOTW_EXPORT(0x029cac80, &OnChangeXLinkCreateAtTarget::destroy);
BOTW_EXPORT(0x029caf88, &OnChangeXLinkCreateAtTarget::init_);
BOTW_EXPORT(0x029cafec, &OnChangeXLinkCreateAtTarget::loadParams);

} // namespace uking::behavior
