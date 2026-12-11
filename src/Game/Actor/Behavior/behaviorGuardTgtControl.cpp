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

void GuardTgtControl::calc() {
#if BOTW_GUEST_LAYOUT
    const bool active = botw::abi::call<u32>(0x029c0974u, this) != 0u;
    if (active) {
        if (mIsActive == 0u) {
            mIsActive = 1u;
            const u32 fn = static_cast<u32>(mTargetNameVtable[0x1cu / 4u]);
            botw::abi::call<void>(fn, &mTargetNamePtr);
            botw::GuestLocal<sead::SafeString> name(static_cast<const char*>(mTargetNamePtr));
            botw::abi::call<void>(0x02c1a6bcu, static_cast<void*>(mActor), name.ptr());
        }
    } else if (mIsActive != 0u) {
        mIsActive = 0u;
        const u32 fn = static_cast<u32>(mTargetNameVtable[0x1cu / 4u]);
        botw::abi::call<void>(fn, &mTargetNamePtr);
        botw::GuestLocal<sead::SafeString> name(static_cast<const char*>(mTargetNamePtr));
        botw::abi::call<void>(0x02c1a8b0u, static_cast<void*>(mActor), name.ptr());
    }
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
BOTW_EXPORT(0x029c0a20, &GuardTgtControl::calc);
BOTW_EXPORT(0x029c0af8, &GuardTgtControl::leave);

} // namespace uking::behavior
