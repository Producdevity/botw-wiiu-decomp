// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOctarockConstraint.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct CharacterCtrlView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CharacterCtrlView, mFlags, 0xe8);
#endif
} // namespace

void OctarockConstraint::enter() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<CharacterCtrlView*>(0x037966a8u, static_cast<void*>(mActor)))
        ctrl->mFlags = static_cast<u32>(ctrl->mFlags) | 0xc00u;
#endif
}

void OctarockConstraint::leave() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<CharacterCtrlView*>(0x037966a8u, static_cast<void*>(mActor)))
        ctrl->mFlags = static_cast<u32>(ctrl->mFlags) & ~0xc00u;
#endif
}

BOTW_EXPORT(0x029c98e8, &OctarockConstraint::enter);
BOTW_EXPORT(0x029c9924, &OctarockConstraint::leave);

} // namespace uking::behavior
