// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCameraIndoorFlag.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct CameraIndoorTargetView {
    BOTW_PAD(0x00, 0xcb8);
    be<u32> mIndoorFlagHolder;
};
BOTW_CHECK_OFFSET(CameraIndoorTargetView, mIndoorFlagHolder, 0xcb8);
#endif
} // namespace

void CameraIndoorFlag::enter() {
#if BOTW_GUEST_LAYOUT
    auto* cam = botw::abi::call<CameraIndoorTargetView*>(0x029b25d8u, this);
    if (cam)
        botw::abi::call<void>(0x02c0f260u, &cam->mIndoorFlagHolder, 64);
#endif
}

void CameraIndoorFlag::leave() {
#if BOTW_GUEST_LAYOUT
    auto* cam = botw::abi::call<CameraIndoorTargetView*>(0x029b25d8u, this);
    if (cam)
        botw::abi::call<void>(0x02c0f2d0u, &cam->mIndoorFlagHolder, 64);
#endif
}

BOTW_EXPORT(0x029b2670, &CameraIndoorFlag::enter);
BOTW_EXPORT(0x029b26a4, &CameraIndoorFlag::leave);

} // namespace uking::behavior
