// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAwarenessScale.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AwarenessActorView {
    BOTW_PAD(0x00, 0x38c);
    gptr<void> mAwareness;
    gptr<void> mSub390;
};
BOTW_CHECK_OFFSET(AwarenessActorView, mAwareness, 0x38c);
BOTW_CHECK_OFFSET(AwarenessActorView, mSub390, 0x390);

struct ActionNodeView {
    BOTW_PAD(0x00, 0x0c);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActionNodeView, mVtable, 0x0c);

bool forwardChildFlag(AwarenessScale* self, u32 slot_index) {
    const auto* self_view = reinterpret_cast<const ActionNodeView*>(self);
    const u32 get_child_fn = static_cast<u32>(self_view->mVtable[0xd4u / 4u]);
    auto* child = botw::abi::call<ActionNodeView*>(get_child_fn, self);
    const u32 query_fn = static_cast<u32>(child->mVtable[slot_index]);
    return botw::abi::call<bool>(query_fn, child);
}
#endif
} // namespace

void AwarenessScale::destroy(AwarenessScale* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x037b7d90u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void AwarenessScale::enter_(void* arg) {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const AwarenessActorView*>(static_cast<void*>(mActor));
    const u32 awareness = actor->mAwareness.raw();
    if (awareness != 0u) {
        for (s32 i = 0; i < 4; ++i)
            mSavedScales[i] = botw::abi::call<f32>(0x0317f9fcu, awareness, i);
        botw::abi::call<void>(0x0317f94cu, awareness, static_cast<f32>(*mScale));
    }
    botw::abi::call<void>(0x037b8284u, this, 0x100d2414u, arg);
#else
    (void)arg;
#endif
}

void AwarenessScale::leave_() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const AwarenessActorView*>(static_cast<void*>(mActor));
    const u32 awareness = actor->mAwareness.raw();
    if (awareness == 0u)
        return;
    for (s32 i = 0; i < 4; ++i)
        botw::abi::call<void>(0x0317f9b4u, awareness, i, static_cast<f32>(mSavedScales[i]));
#endif
}

void AwarenessScale::loadParams_() {
#if BOTW_GUEST_LAYOUT
    callParamLookup(&mScale, 0x030e9be0u, "Scale");
#endif
}

void AwarenessScale::handlePendingChildChange_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x037b7e9cu, this, static_cast<u32>(static_cast<u16>(mChildIdx)),
                               0u);
#endif
}

void* AwarenessScale::getChild(u32 idx) {
#if BOTW_GUEST_LAYOUT
    const u32 offset = idx < static_cast<u32>(mChildCount) ? (idx << 2) : 0u;
    const u32 elem_addr = mChildren.raw() + offset;
    return static_cast<void*>(*botw::guest_to_host<const gptr<void>>(elem_addr));
#else
    (void)idx;
    return nullptr;
#endif
}

void AwarenessScale::postLeave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x037b7cd4u, this, 0xffffu);
#endif
}

bool AwarenessScale::checkDerivedRuntimeTypeInfo(const void* info) const {
#if BOTW_GUEST_LAYOUT
    const u32 target = botw::host_to_guest(info);

    auto* guard0 = botw::guest_to_host<be<u32>>(0x1048b550u);
    auto* rtti0 = botw::guest_to_host<be<u32>>(0x1048b554u);
    if (static_cast<u32>(*guard0) == 0u) {
        *guard0 = 1u;
        *rtti0 = 0x100d2404u;
    }
    if (target == 0x1048b554u)
        return true;

    auto* guard1 = botw::guest_to_host<be<u32>>(0x10485ed8u);
    auto* rtti1 = botw::guest_to_host<be<u32>>(0x10486e88u);
    if (static_cast<u32>(*guard1) == 0u) {
        *guard1 = 1u;
        *rtti1 = 0x100d23f4u;
    }
    if (target == 0x10486e88u)
        return true;

    auto* guard2 = botw::guest_to_host<be<u32>>(0x10485ed0u);
    auto* rtti2 = botw::guest_to_host<be<u32>>(0x10486d38u);
    if (static_cast<u32>(*guard2) == 0u) {
        *guard2 = 1u;
        *rtti2 = 0x100d23e4u;
    }
    return target == 0x10486d38u;
#else
    (void)info;
    return false;
#endif
}

void AwarenessScaleBehavior::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const AwarenessActorView*>(static_cast<void*>(mActor));
    const u32 awareness = actor->mAwareness.raw();
    if (awareness == 0u)
        return;

    const f32 threshold = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x10179114u));
    for (s32 i = 0; i < 4; ++i) {
        const f32 scale = static_cast<f32>(*mScaleParams[i]);
        if (scale > threshold) {
            const f32 cur = botw::abi::call<f32>(0x0317f9fcu, awareness, i);
            botw::abi::call<void>(0x0317f9b4u, awareness, i,
                                  cur * static_cast<f32>(*mScaleParams[i]));
        } else {
            botw::abi::call<void>(0x0317f7bcu, awareness, i);
        }
    }
#endif
}

void AwarenessScaleBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const AwarenessActorView*>(static_cast<void*>(mActor));
    if (botw::abi::call<s32>(0x0315aec8u, actor->mSub390.get()) != 0)
        return;
    const auto* actor2 = reinterpret_cast<const AwarenessActorView*>(static_cast<void*>(mActor));
    const u32 awareness = actor2->mAwareness.raw();
    if (awareness == 0u)
        return;

    const f32 threshold = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x10179114u));
    for (s32 i = 0; i < 4; ++i) {
        const f32 scale = static_cast<f32>(*mScaleParams[i]);
        if (scale > threshold) {
            const f32 cur = botw::abi::call<f32>(0x0317f9fcu, awareness, i);
            botw::abi::call<void>(0x0317f9b4u, awareness, i,
                                  cur / static_cast<f32>(*mScaleParams[i]));
        } else {
            botw::abi::call<void>(0x0317f700u, awareness, i);
        }
    }
#endif
}

bool AwarenessScale::isChangeable() {
#if BOTW_GUEST_LAYOUT
    return forwardChildFlag(this, 0x34u / 4u);
#else
    return false;
#endif
}

bool AwarenessScale::isFinished() {
#if BOTW_GUEST_LAYOUT
    return forwardChildFlag(this, 0x2cu / 4u);
#else
    return false;
#endif
}

bool AwarenessScale::isFailed() {
#if BOTW_GUEST_LAYOUT
    return forwardChildFlag(this, 0x24u / 4u);
#else
    return false;
#endif
}

BOTW_EXPORT(0x02507664, &AwarenessScale::destroy);
BOTW_EXPORT(0x025076c0, &AwarenessScale::enter_);
BOTW_EXPORT(0x02507774, &AwarenessScale::leave_);
BOTW_EXPORT(0x02507804, &AwarenessScale::loadParams_);
BOTW_EXPORT(0x025078b8, &AwarenessScale::handlePendingChildChange_);
BOTW_EXPORT(0x025078cc, &AwarenessScale::getChild);
BOTW_EXPORT(0x025078f4, &AwarenessScale::postLeave);
BOTW_EXPORT(0x02507900, &AwarenessScale::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025079bc, &AwarenessScale::isChangeable);
BOTW_EXPORT(0x025079f8, &AwarenessScale::isFinished);
BOTW_EXPORT(0x02507a34, &AwarenessScale::isFailed);
BOTW_EXPORT(0x029afe18, &AwarenessScaleBehavior::enter);
BOTW_EXPORT(0x029afedc, &AwarenessScaleBehavior::leave);

} // namespace uking::behavior
