// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetThroughArrow.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct DamageCallbackOwnerView {
    BOTW_PAD(0x00, 0x1c);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(DamageCallbackOwnerView, mVtable, 0x1c);
#endif

struct RigidBodyView {
    BOTW_PAD(0x00, 0x50);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(RigidBodyView, mFlags, 0x50);

struct BodySetView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mBodyNum;
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<RigidBodyView>> mBodies;
};
BOTW_CHECK_OFFSET(BodySetView, mBodyNum, 0x0c);
BOTW_CHECK_OFFSET(BodySetView, mBodies, 0x14);

struct SwarmBodyEntry {
    BOTW_PAD(0x00, 0x08);
    gptr<RigidBodyView> mBody;
    BOTW_PAD(0x0c, 0x08);
};
BOTW_CHECK_SIZE(SwarmBodyEntry, 0x14);

struct SwarmBodiesView {
    BOTW_PAD(0x00, 0xf6c);
    sead::Buffer<SwarmBodyEntry> mEntries;
};
BOTW_CHECK_OFFSET(SwarmBodiesView, mEntries, 0xf6c);

constexpr u32 kThroughArrowFlag = 0x200u;

void setThroughArrow(RigidBodyView* body, bool on) {
    if (body == nullptr)
        return;
    const u32 flags = body->mFlags;
    body->mFlags = on ? (flags | kThroughArrowFlag) : (flags & ~kThroughArrowFlag);
}

/// Changes the flag of every body in the attack-through set and, for swarms, of each sub-body.
void setThroughArrowForBodies(const gptr<ksys::act::Actor>& actor, bool on) {
    auto* view = actorView(actor);
    const auto* set_name = botw::abi::call<const sead::SafeString*>(0x033a430cu);
    set_name->callAssureTermination();
    const auto* set = botw::abi::call<const BodySetView*>(0x037a7ef0u, view, set_name->cstr());
    if (set != nullptr) {
        const s32 count = set->mBodyNum;
        for (s32 i = 0; i < count; ++i) {
            if (i < static_cast<s32>(set->mBodyNum))
                setThroughArrow(detail::ptrOf(detail::ptrOf(set->mBodies)[i]), on);
        }
    }

    auto* swarm = dynamicCast<SwarmBodiesView, RuntimeType{0x104879bcu, 0x104879c8u, 0x1018217cu}>(
        actorView(actor));
    if (swarm != nullptr) {
        for (s32 i = 0; i < swarm->mEntries.size(); ++i)
            setThroughArrow(detail::ptrOf(swarm->mEntries[static_cast<u32>(i)].mBody), on);
    }
}

} // namespace

void SetThroughArrow::enter() {
    botw::abi::call<void>(0x029d4ca0u, this);
    botw::abi::call<void>(0x02c1b484u, actorView(mActor), &mThroughArrowNode[0]);
    setThroughArrowForBodies(mActor, true);
}

void SetThroughArrow::leave() {
    setThroughArrowForBodies(mActor, false);
    botw::abi::call<void>(0x02c1b4c0u, actorView(mActor), &mThroughArrowNode[0]);
    botw::abi::call<void>(0x029d4cf0u, this);
}

void SetThroughArrow::destroy(SetThroughArrow* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* owner = static_cast<DamageCallbackOwnerView*>(static_cast<void*>(self->mCallback.mOwner));
    self->mCallback.mVtable = gptr<const void>::from_raw(0x10182114u);
    if (owner) {
        const u32 unregister_fn = static_cast<u32>(owner->mVtable[0x64u / 4u]);
        botw::abi::call<void>(unregister_fn, owner, &self->mCallback);
    }
    botw::abi::call<void>(0x029d4c84u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029d9a6c, &SetThroughArrow::enter);
BOTW_EXPORT(0x029d9c08, &SetThroughArrow::leave);
BOTW_EXPORT(0x029d99e0, &SetThroughArrow::destroy);

} // namespace uking::behavior
