// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCameraTalkFlag.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct CameraStateView {
    BOTW_PAD(0x00, 0xcb8);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CameraStateView, mFlags, 0xcb8);
#endif
} // namespace

void CameraTalkFlag::enter() {
#if BOTW_GUEST_LAYOUT
    if (auto* cam = botw::abi::call<CameraStateView*>(0x029b27c0u, this))
        botw::abi::call<void>(0x02c0f260u, &cam->mFlags, 0x20u);
#endif
}

void CameraTalkFlag::leave() {
#if BOTW_GUEST_LAYOUT
    if (auto* cam = botw::abi::call<CameraStateView*>(0x029b27c0u, this))
        botw::abi::call<void>(0x02c0f2d0u, &cam->mFlags, 0x20u);
#endif
}

BOTW_EXPORT(0x029b2858, &CameraTalkFlag::enter);
BOTW_EXPORT(0x029b288c, &CameraTalkFlag::leave);

} // namespace uking::behavior
