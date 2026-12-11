// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorDisableContactLayer.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ContactFilterHolderView {
    BOTW_PAD(0x00, 0x3c);
    gptr<void> mFilter;
};
BOTW_CHECK_OFFSET(ContactFilterHolderView, mFilter, 0x3c);

struct ContactCharCtrlView {
    BOTW_PAD(0x00, 0x64);
    gptr<ContactFilterHolderView> mHolder;
};
BOTW_CHECK_OFFSET(ContactCharCtrlView, mHolder, 0x64);

struct ContactActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<ContactCharCtrlView> mCharCtrl;
};
BOTW_CHECK_OFFSET(ContactActorView, mCharCtrl, 0xf4);
#endif
} // namespace

void DisableContactLayer::enter() {
#if BOTW_GUEST_LAYOUT
    const u32 rb = botw::abi::call<u32>(0x037966a8u, mActor.raw());
    if (rb != 0u) {
        botw::GuestLocal<be<u32>> layer_id(static_cast<u32>(mLayerId));
        botw::abi::call<void>(0x0344ba94u, rb, layer_id.ptr());
        if (*mIgnoreContactPoint != 0) {
            auto* holder = botw::abi::call<ContactFilterHolderView*>(0x0344e750u, rb);
            if (holder)
                holder->mFilter = gptr<void>(&mContactFilter[0]);
        }
        return;
    }
    const auto* actor = reinterpret_cast<const ContactActorView*>(static_cast<void*>(mActor));
    auto* ctrl = static_cast<ContactCharCtrlView*>(actor->mCharCtrl);
    if (!ctrl)
        return;
    botw::GuestLocal<be<u32>> layer_id(static_cast<u32>(mLayerId));
    botw::abi::call<void>(0x034878b0u, ctrl, layer_id.ptr());
    if (*mIgnoreContactPoint != 0) {
        auto* holder = static_cast<ContactFilterHolderView*>(ctrl->mHolder);
        if (holder)
            holder->mFilter = gptr<void>(&mContactFilter[0]);
    }
#endif
}

void DisableContactLayer::leave() {
#if BOTW_GUEST_LAYOUT
    const u32 rb = botw::abi::call<u32>(0x037966a8u, mActor.raw());
    if (rb != 0u) {
        botw::GuestLocal<be<u32>> layer_id(static_cast<u32>(mLayerId));
        botw::abi::call<void>(0x0344baccu, rb, layer_id.ptr());
        if (*mIgnoreContactPoint != 0) {
            auto* holder = botw::abi::call<ContactFilterHolderView*>(0x0344e750u, rb);
            if (holder)
                holder->mFilter = gptr<void>::from_raw(0u);
        }
        return;
    }
    const auto* actor = reinterpret_cast<const ContactActorView*>(static_cast<void*>(mActor));
    auto* ctrl = static_cast<ContactCharCtrlView*>(actor->mCharCtrl);
    if (!ctrl)
        return;
    botw::GuestLocal<be<u32>> layer_id(static_cast<u32>(mLayerId));
    botw::abi::call<void>(0x0348792cu, ctrl, layer_id.ptr());
    if (*mIgnoreContactPoint != 0) {
        auto* holder = static_cast<ContactFilterHolderView*>(ctrl->mHolder);
        if (holder)
            holder->mFilter = gptr<void>::from_raw(0u);
    }
#endif
}

BOTW_EXPORT(0x029b67b8, &DisableContactLayer::enter);
BOTW_EXPORT(0x029b689c, &DisableContactLayer::leave);

} // namespace uking::behavior
