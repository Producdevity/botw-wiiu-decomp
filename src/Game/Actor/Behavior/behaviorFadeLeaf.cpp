// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorFadeLeaf.h"

namespace uking::behavior {

bool FadeLeaf::init_(sead::Heap*) {
    for (s32 i = 0; i < 6; ++i)
        mLeafIndices[i] = -1;
    return true;
}

BOTW_EXPORT(0x029bac40, &FadeLeaf::init_);

FadeLeaf* FadeLeaf::construct(FadeLeaf* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<FadeLeaf*>(kOperatorNew, static_cast<u32>(sizeof(FadeLeaf)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017bea8u);
        self->mParam0 = gptr<void>::from_raw(0u);
        self->mParam1 = gptr<void>::from_raw(0u);
        self->mRate = 1.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029babb0, &FadeLeaf::construct);

} // namespace uking::behavior
