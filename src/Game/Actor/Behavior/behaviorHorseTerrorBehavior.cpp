// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseTerrorBehavior.h"

namespace uking::behavior {

void HorseTerrorBehavior::destroy(HorseTerrorBehavior* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0332cd24u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool HorseTerrorBehavior::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (auto* emitter = static_cast<void*>(mTerrorEmitter)) {
        if (botw::abi::call<s32>(0x03485c18u, emitter) != 0)
            return false;
    }
#endif
    return true;
}

BOTW_EXPORT(0x032dfee4, &HorseTerrorBehavior::destroy);
BOTW_EXPORT(0x032e0348, &HorseTerrorBehavior::updateForPreDelete);

} // namespace uking::behavior
