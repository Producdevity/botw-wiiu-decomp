// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorTargetFindSpreadToTag.h"

namespace uking::behavior {

void TargetFindSpreadToTag::destroy(TargetFindSpreadToTag* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, &self->mSecondHandle);
    botw::abi::call<void>(0x0378da14u, &self->mFirstHandle);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029e2bb0, &TargetFindSpreadToTag::destroy);

} // namespace uking::behavior
