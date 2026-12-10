// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGuardTgtControl.h"

namespace uking::behavior {

void GuardTgtControl::enter() {
#if BOTW_GUEST_LAYOUT
    mIsActive = 0;
    const u32 fn = static_cast<u32>(mTargetNameVtable[0x1cu / 4u]);
    botw::abi::call<void>(fn, &mTargetNamePtr);
    botw::GuestLocal<sead::SafeString> name(static_cast<const char*>(mTargetNamePtr));
    botw::abi::call<void>(0x02c1a8b0u, static_cast<void*>(mActor), name.ptr());
#endif
}

void GuardTgtControl::leave() {
#if BOTW_GUEST_LAYOUT
    const u32 fn = static_cast<u32>(mTargetNameVtable[0x1cu / 4u]);
    botw::abi::call<void>(fn, &mTargetNamePtr);
    botw::GuestLocal<sead::SafeString> name(static_cast<const char*>(mTargetNamePtr));
    botw::abi::call<void>(0x02c1a8b0u, static_cast<void*>(mActor), name.ptr());
#endif
}

BOTW_EXPORT(0x029c0910, &GuardTgtControl::enter);
BOTW_EXPORT(0x029c0af8, &GuardTgtControl::leave);

} // namespace uking::behavior
