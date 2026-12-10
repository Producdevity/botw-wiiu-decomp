// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSandwormTeraPach.h"

namespace uking::behavior {

SandwormTeraPach* SandwormTeraPach::construct(SandwormTeraPach* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SandwormTeraPach*>(kOperatorNew,
                                                  static_cast<u32>(sizeof(SandwormTeraPach)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017fe10u);
        auto* bone = &self->mBoneName;
        if (!bone)
            bone = botw::abi::call<sead::SafeString*>(kOperatorNew, 8u);
        if (bone) {
            bone->mStringTop = gptr<const char>::from_raw(0x10263a00u);
            bone->mVtable = gptr<const void>::from_raw(0x10263910u);
        }
        botw::abi::call<void>(0x039886b4u, &self->mState);
        self->mRate = 1.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void SandwormTeraPach::destroy(SandwormTeraPach* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mState, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029d1610, &SandwormTeraPach::construct);
BOTW_EXPORT(0x029d16b8, &SandwormTeraPach::destroy);

} // namespace uking::behavior
