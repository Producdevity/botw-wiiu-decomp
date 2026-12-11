// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorForceFixed.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct RigidBodyView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(RigidBodyView, mFlags, 0xe8);

struct CharCtrlView {
    BOTW_PAD(0x00, 0x50);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CharCtrlView, mFlags, 0x50);

struct FixedActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<CharCtrlView> mCharCtrl;
};
BOTW_CHECK_OFFSET(FixedActorView, mCharCtrl, 0xf4);
#endif
} // namespace

void ForceFixed::enter() {
#if BOTW_GUEST_LAYOUT
    auto* rb = botw::abi::call<RigidBodyView*>(0x037966a8u, mActor.raw());
    if (rb) {
        mPrevFixedFlagA = static_cast<u8>((static_cast<u32>(rb->mFlags) >> 10) & 1u);
        mPrevFixedFlagB = static_cast<u8>((static_cast<u32>(rb->mFlags) >> 11) & 1u);
        mPrevFixedFlagC = static_cast<u8>((static_cast<u32>(rb->mFlags) >> 2) & 1u);
        rb->mFlags = static_cast<u32>(rb->mFlags) | 0x0c00u;
        botw::abi::call<void>(0x0344e880u, rb, 1u);
        return;
    }
    const auto* actor = reinterpret_cast<const FixedActorView*>(static_cast<void*>(mActor));
    auto* ctrl = static_cast<CharCtrlView*>(actor->mCharCtrl);
    if (!ctrl)
        return;
    mPrevCharFixed = (static_cast<u32>(ctrl->mFlags) & 0x00040000u) != 0u ? 1u : 0u;
    botw::abi::call<void>(0x0348da08u, ctrl, 1u, 0u);
#endif
}

void ForceFixed::calc() {
#if BOTW_GUEST_LAYOUT
    auto* rb = botw::abi::call<RigidBodyView*>(0x037966a8u, mActor.raw());
    if (rb) {
        u32 flags = static_cast<u32>(rb->mFlags);
        if ((flags & 0x0400u) == 0u) {
            flags = static_cast<u32>(rb->mFlags) | 0x0400u;
            rb->mFlags = flags;
        }
        if ((flags & 0x0800u) == 0u) {
            flags = static_cast<u32>(rb->mFlags) | 0x0800u;
            rb->mFlags = flags;
        }
        if ((flags & 0x0004u) == 0u)
            botw::abi::call<void>(0x0344e880u, rb, 1u);
        return;
    }
    const auto* actor = reinterpret_cast<const FixedActorView*>(static_cast<void*>(mActor));
    auto* ctrl = static_cast<CharCtrlView*>(actor->mCharCtrl);
    if (!ctrl)
        return;
    if ((static_cast<u32>(ctrl->mFlags) & 0x00040000u) == 0u)
        botw::abi::call<void>(0x0348da08u, ctrl, 1u, 0u);
#endif
}

BOTW_EXPORT(0x029bbe10, &ForceFixed::enter);
BOTW_EXPORT(0x029bbec4, &ForceFixed::calc);

void ForceFixed::leave() {
#if BOTW_GUEST_LAYOUT
    auto* rb = botw::abi::call<RigidBodyView*>(0x037966a8u, mActor.raw());
    if (rb) {
        u32 flags = static_cast<u32>(rb->mFlags);
        if (mPrevFixedFlagA != 0)
            flags |= 0x0400u;
        else
            flags &= ~0x0400u;
        rb->mFlags = flags;
        if (mPrevFixedFlagB != 0)
            flags |= 0x0800u;
        else
            flags &= ~0x0800u;
        rb->mFlags = flags;
        botw::abi::call<void>(0x0344e880u, rb, static_cast<u32>(mPrevFixedFlagC));
        return;
    }
    const auto* actor = reinterpret_cast<const FixedActorView*>(static_cast<void*>(mActor));
    auto* ctrl = static_cast<CharCtrlView*>(actor->mCharCtrl);
    if (!ctrl)
        return;
    botw::abi::call<void>(0x0348da08u, ctrl, static_cast<u32>(mPrevCharFixed), 1u);
#endif
}

BOTW_EXPORT(0x029bbf7c, &ForceFixed::leave);

} // namespace uking::behavior
