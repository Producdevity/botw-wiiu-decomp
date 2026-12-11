// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorForceConfront.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SoundBgmMgrView {
    BOTW_PAD(0x00, 0xd9b);
    u8 mConfrontCounts[4];
};
BOTW_CHECK_OFFSET(SoundBgmMgrView, mConfrontCounts, 0xd9b);
#endif
} // namespace

void ForceConfront::enter() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046378cu);
    if (!mgr_addr)
        return;
    auto* mgr = botw::guest_to_host<SoundBgmMgrView>(mgr_addr);
    const u32 core = botw::abi::call<u32>(0x04005070u);
    const u32 idx = *botw::guest_to_host<const be<u32>>(0x1054aba0u + core * 4u);
    const u32 slot = idx < 4u ? idx : 0u;
    mgr->mConfrontCounts[slot] = static_cast<u8>(mgr->mConfrontCounts[slot] + 1u);
#endif
}

void ForceConfront::leave() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046378cu);
    if (!mgr_addr)
        return;
    auto* mgr = botw::guest_to_host<SoundBgmMgrView>(mgr_addr);
    const u32 core = botw::abi::call<u32>(0x04005070u);
    const u32 idx = *botw::guest_to_host<const be<u32>>(0x1054aba0u + core * 4u);
    const u32 slot = idx < 4u ? idx : 0u;
    mgr->mConfrontCounts[slot] = static_cast<u8>(mgr->mConfrontCounts[slot] - 1u);
#endif
}

BOTW_EXPORT(0x029bb420, &ForceConfront::enter);
BOTW_EXPORT(0x029bb490, &ForceConfront::leave);

} // namespace uking::behavior
