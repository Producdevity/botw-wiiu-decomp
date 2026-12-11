// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetRagdollBodyForceKeyframed.h"

namespace uking::behavior {

void SetRagdollBodyForceKeyframed::destroy(SetRagdollBodyForceKeyframed* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, &self->mBodyNames[0], 2u, 8u, 0x029d904cu, 0u, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SetRagdollBodyForceKeyframed::enter() {
#if BOTW_GUEST_LAYOUT
    for (s32 i = 0; i < 2; ++i) {
        if (mBodyNames[i].cstr()[0] != '\0')
            botw::abi::call<void>(0x02959e74u, mActor.raw(), &mBodyNames[i], 1u);
    }
#endif
}

void SetRagdollBodyForceKeyframed::leave() {
#if BOTW_GUEST_LAYOUT
    for (s32 i = 0; i < 2; ++i) {
        if (mBodyNames[i].cstr()[0] != '\0')
            botw::abi::call<void>(0x02959e74u, mActor.raw(), &mBodyNames[i], 0u);
    }
#endif
}

BOTW_EXPORT(0x029d8d10, &SetRagdollBodyForceKeyframed::destroy);
BOTW_EXPORT(0x029d8d80, &SetRagdollBodyForceKeyframed::enter);
BOTW_EXPORT(0x029d8e28, &SetRagdollBodyForceKeyframed::leave);

} // namespace uking::behavior
