// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseAttackBehavior.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct HorsePhysicsActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mPhysics;
};
BOTW_CHECK_OFFSET(HorsePhysicsActorView, mPhysics, 0x3a0);
#endif
} // namespace

void HorseAttackBehavior::destroy(HorseAttackBehavior* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mTracker3[0], 2u);
    botw::abi::call<void>(0x039883bcu, &self->mTracker2[0], 2u);
    botw::abi::call<void>(0x039883bcu, &self->mTracker1[0], 2u);
    botw::abi::call<void>(0x039883bcu, &self->mTracker0[0], 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void HorseAttackBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03988318u, &mTracker2[4]);
    botw::abi::call<void>(0x03988318u, &mTracker0[4]);
    botw::abi::call<void>(0x03988318u, &mTracker1[4]);
    botw::abi::call<void>(0x03988318u, &mTracker3[4]);
    const auto* actor = reinterpret_cast<const HorsePhysicsActorView*>(static_cast<void*>(mActor));
    const u32 body_key = botw::abi::call<u32>(0x02c1960cu);
    const u32 body = botw::abi::call<u32>(0x034bcbbcu, actor->mPhysics.raw(), body_key);
    if (body == 0u)
        return;
    if (*mRemoveBodyOnLeave != 0) {
        botw::abi::call<void>(0x034a9b38u, body);
        return;
    }
    const u32 shape = botw::abi::call<u32>(0x034a9a10u, body, &mAttackBodyName);
    if (shape != 0u)
        botw::abi::call<void>(0x03485f68u, shape);
#endif
}

void HorseAttackBehavior::enter() { mAttackState = 0u; }

BOTW_EXPORT(0x029c1820, &HorseAttackBehavior::enter);

BOTW_EXPORT(0x029c17a0, &HorseAttackBehavior::destroy);
BOTW_EXPORT(0x029c2350, &HorseAttackBehavior::leave);

} // namespace uking::behavior
