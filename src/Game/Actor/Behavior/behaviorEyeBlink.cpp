// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEyeBlink.h"

namespace uking::behavior {

EyeBlink* EyeBlink::construct(EyeBlink* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<EyeBlink*>(kOperatorNew, static_cast<u32>(sizeof(EyeBlink)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017bd7cu);
        self->mParam0 = gptr<void>::from_raw(0u);
        self->mParam1 = gptr<void>::from_raw(0u);
        self->mParam2 = gptr<void>::from_raw(0u);
        self->mNameA.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mNameA.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mNameB.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mNameB.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mParam3 = gptr<void>::from_raw(0u);
        self->mTimer = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029ba35c, &EyeBlink::construct);

} // namespace uking::behavior
