// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorXLinkCreateForSandworm.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ModelActorView {
    BOTW_PAD(0x00, 0x330);
    gptr<void> mModelBind;
};
BOTW_CHECK_OFFSET(ModelActorView, mModelBind, 0x330);
#endif
} // namespace

void XLinkCreateForSandworm::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ModelActorView*>(static_cast<void*>(mActor));
    const u32 model_bind = actor->mModelBind.raw();
    if (model_bind != 0u && mBoneKey.cstr()[0] != '\0')
        botw::abi::call<void>(0x0398863cu, &mBoneHandle, model_bind, &mBoneKey);
    botw::abi::call<void>(0x029cc980u, this);
    botw::abi::call<void>(0x029e3e90u, this);
#endif
}

void XLinkCreateForSandworm::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029ccb88u, this);
    getStaticParam(&mPosType, "PosType");
    getStaticParam(&mBoneKey, "BoneKey");
#endif
}

void XLinkCreateForSandworm::destroy(XLinkCreateForSandworm* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mStateA, 2u);
    botw::abi::call<void>(0x029cc964u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void XLinkCreateForSandworm::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029cca00u, this);
    botw::abi::call<void>(0x029e3e90u, this);
#endif
}

void XLinkCreateForSandworm::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029ccb84u, this);
    mStateB = -1;
    mStateA = -1;
#endif
}

BOTW_EXPORT(0x029e3cf8, &XLinkCreateForSandworm::destroy);
BOTW_EXPORT(0x029e3f38, &XLinkCreateForSandworm::calc);
BOTW_EXPORT(0x029e3f6c, &XLinkCreateForSandworm::leave);

BOTW_EXPORT(0x029e3ecc, &XLinkCreateForSandworm::enter);
BOTW_EXPORT(0x029e3fa4, &XLinkCreateForSandworm::loadParams);

} // namespace uking::behavior
