// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantDownReaction.h"

namespace uking::behavior {

void GiantDownReaction::enter() {
    mFlag38 = 0;
    mTimer = -1.0f;
}

BOTW_EXPORT(0x029bd3e4, &GiantDownReaction::enter);

void GiantDownReaction::destroy(GiantDownReaction* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, &self->mPartNames[0], 3u, 8u, 0x029bd840u, 0u, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029bd36c, &GiantDownReaction::destroy);

GiantDownReaction* GiantDownReaction::construct(GiantDownReaction* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<GiantDownReaction*>(kOperatorNew,
                                                   static_cast<u32>(sizeof(GiantDownReaction)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017c604u);
        self->mParam14 = gptr<const be<s32>>::from_raw(0u);
        self->mBaseName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mBaseName.mVtable = gptr<const void>::from_raw(0x10263910u);
        botw::abi::call<void>(0x0420cbd8u, &self->mPartNames[0], 3u, 8u, 0x029bd854u);
        self->mFlag38 = 0;
        self->mTimer = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029bd288, &GiantDownReaction::construct);

} // namespace uking::behavior
