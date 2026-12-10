// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateTrgDrop.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorAiCtrlView {
    BOTW_PAD(0x00, 0x390);
    gptr<void> mAiCtrl;
};
BOTW_CHECK_OFFSET(ActorAiCtrlView, mAiCtrl, 0x390);
#endif
} // namespace

void OnChangeXLinkCreateTrgDrop::destroy(OnChangeXLinkCreateTrgDrop* self, u32 flags) {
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

void OnChangeXLinkCreateTrgDrop::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029caa70u, this);
    const auto* actor = reinterpret_cast<const ActorAiCtrlView*>(static_cast<const void*>(mActor));
    botw::GuestCString cs("IsDrop");
    botw::GuestLocal<sead::SafeString> key(cs.cstr());
    botw::abi::call<void>(0x0315be34u, static_cast<void*>(actor->mAiCtrl), &mIsDrop, key.ptr());
#endif
}

BOTW_EXPORT(0x029cc394, &OnChangeXLinkCreateTrgDrop::destroy);
BOTW_EXPORT(0x029cc3f8, &OnChangeXLinkCreateTrgDrop::loadParams);

} // namespace uking::behavior
