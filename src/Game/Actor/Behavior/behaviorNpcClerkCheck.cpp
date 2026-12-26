// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNpcClerkCheck.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

void NpcClerkCheck::calc() {
    auto* actor = actorView(mActor);
    ActorAccess clerk;
    botw::abi::call<void>(0x0339ab14u, clerk.ptr(), actor);

    botw::GuestCString attention("Buy");
    botw::GuestLocal<sead::SafeString> name(attention.cstr());
    if (clerk.hasProc() && botw::abi::call<u32>(0x0202d418u, clerk.ptr()) != 0u)
        botw::abi::call<void>(0x0339bd18u, actor, name.ptr());
    else
        botw::abi::call<void>(0x0339bd38u, actor, name.ptr());
}

BOTW_EXPORT(0x029c9524, &NpcClerkCheck::calc);

} // namespace uking::behavior
