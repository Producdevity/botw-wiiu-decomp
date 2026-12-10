// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHitIceBlockBreak.h"

namespace uking::behavior {

void HitIceBlockBreak::calc() {
#if BOTW_GUEST_LAYOUT
    void* block = static_cast<void*>(mIceBlock);
    if (!block)
        return;
    botw::abi::tail_call<void>(0x029c14acu, this, block);
#endif
}

BOTW_EXPORT(0x029c15d0, &HitIceBlockBreak::calc);

} // namespace uking::behavior
