// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckHorseTakenOut.h"

namespace uking::query {

s32 CheckHorseTakenOut::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> active_key(botw::guest_rodata_cstr("Horse_ActiveIndex"));
    const s32 active = botw::abi::call<s32>(0x02e1c400u, active_key.ptr(), 0);
    if (active < 0)
        return 2;
    botw::GuestLocal<sead::SafeString> selected_key(botw::guest_rodata_cstr("Horse_SelectedIndex"));
    const s32 selected = botw::abi::call<s32>(0x02e1c400u, selected_key.ptr(), 0);
    return active == selected ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a641f0, &CheckHorseTakenOut::doQuery);

} // namespace uking::query
