// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorInvalidateCondition.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorCondHolderView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorCondHolderView, mVtable, 0xe8);

struct CondCtrlView {
    BOTW_PAD(0x00, 0x0c);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x10, 0xc8);
    u8 mFlags;
};
BOTW_CHECK_OFFSET(CondCtrlView, mVtable, 0x0c);
BOTW_CHECK_OFFSET(CondCtrlView, mFlags, 0xd8);
#endif
} // namespace

void InvalidateCondition::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorCondHolderView*>(static_cast<void*>(mActor));
    auto* guard1 = botw::guest_to_host<be<u32>>(0x10485ce0u);
    auto* rtti1 = botw::guest_to_host<be<u32>>(0x10485ce4u);
    if (static_cast<u32>(*guard1) == 0u) {
        *guard1 = 1u;
        *rtti1 = 0x1017d304u;
    }
    if (!actor)
        return;
    const u32 check_act = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_act, actor, rtti1) == 0)
        return;
    const u32 get_ctrl = static_cast<u32>(actor->mVtable[0x4fc / 4]);
    auto* ctrl = botw::abi::call<CondCtrlView*>(get_ctrl, actor);
    auto* guard2 = botw::guest_to_host<be<u32>>(0x1048651cu);
    auto* rtti2 = botw::guest_to_host<be<u32>>(0x10486520u);
    if (static_cast<u32>(*guard2) == 0u) {
        *guard2 = 1u;
        *rtti2 = 0x1017d2f4u;
    }
    if (ctrl) {
        const u32 check_ctrl = static_cast<u32>(ctrl->mVtable[3]);
        if (botw::abi::call<s32>(check_ctrl, ctrl, rtti2) == 0)
            ctrl = nullptr;
    }
    if (*mDisableBit0 != 0u)
        ctrl->mFlags = static_cast<u8>(ctrl->mFlags | 0x1u);
    if (*mDisableBit1 != 0u)
        ctrl->mFlags = static_cast<u8>(ctrl->mFlags | 0x2u);
    if (*mDisableBit2 != 0u)
        ctrl->mFlags = static_cast<u8>(ctrl->mFlags | 0x4u);
#endif
}

void InvalidateCondition::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorCondHolderView*>(static_cast<void*>(mActor));
    auto* guard1 = botw::guest_to_host<be<u32>>(0x10485ce0u);
    auto* rtti1 = botw::guest_to_host<be<u32>>(0x10485ce4u);
    if (static_cast<u32>(*guard1) == 0u) {
        *guard1 = 1u;
        *rtti1 = 0x1017d304u;
    }
    if (!actor)
        return;
    const u32 check_act = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_act, actor, rtti1) == 0)
        return;
    const u32 get_ctrl = static_cast<u32>(actor->mVtable[0x4fc / 4]);
    auto* ctrl = botw::abi::call<CondCtrlView*>(get_ctrl, actor);
    auto* guard2 = botw::guest_to_host<be<u32>>(0x1048651cu);
    auto* rtti2 = botw::guest_to_host<be<u32>>(0x10486520u);
    if (static_cast<u32>(*guard2) == 0u) {
        *guard2 = 1u;
        *rtti2 = 0x1017d2f4u;
    }
    if (ctrl) {
        const u32 check_ctrl = static_cast<u32>(ctrl->mVtable[3]);
        if (botw::abi::call<s32>(check_ctrl, ctrl, rtti2) == 0)
            ctrl = nullptr;
    }
    if (*mDisableBit0 != 0u)
        ctrl->mFlags = static_cast<u8>(ctrl->mFlags & ~0x1u);
    if (*mDisableBit1 != 0u)
        ctrl->mFlags = static_cast<u8>(ctrl->mFlags & ~0x2u);
    if (*mDisableBit2 != 0u)
        ctrl->mFlags = static_cast<u8>(ctrl->mFlags & ~0x4u);
#endif
}

BOTW_EXPORT(0x029c3af8, &InvalidateCondition::enter);
BOTW_EXPORT(0x029c3c48, &InvalidateCondition::leave);

} // namespace uking::behavior
