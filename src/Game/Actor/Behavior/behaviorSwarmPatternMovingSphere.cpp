// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternMovingSphere.h"

namespace uking::behavior {

SwarmPatternMovingSphere* SwarmPatternMovingSphere::construct(SwarmPatternMovingSphere* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SwarmPatternMovingSphere*>(
            kOperatorNew, static_cast<u32>(sizeof(SwarmPatternMovingSphere)));
    if (self) {
        botw::abi::call<void>(0x029df130u, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10183c04u);
        auto* center = &self->mCenter;
        if (!center)
            center = botw::abi::call<sead::Vector3f*>(kOperatorNew, 12u);
        if (center) {
            center->x = 0.0f;
            center->y = 0.0f;
            center->z = 0.0f;
        }
        auto* velocity = &self->mVelocity;
        if (!velocity)
            velocity = botw::abi::call<sead::Vector3f*>(kOperatorNew, 12u);
        if (velocity) {
            velocity->x = 0.0f;
            velocity->y = 0.0f;
            velocity->z = 0.0f;
        }
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void SwarmPatternMovingSphere::destroy(SwarmPatternMovingSphere* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029df1c0u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029e1240, &SwarmPatternMovingSphere::construct);
BOTW_EXPORT(0x029e12f8, &SwarmPatternMovingSphere::destroy);

} // namespace uking::behavior
