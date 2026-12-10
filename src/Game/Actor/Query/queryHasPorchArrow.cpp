// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasPorchArrow.h"

namespace uking::query {

s32 HasPorchArrow::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> normal_arrow(botw::guest_rodata_cstr("NormalArrow"));
    botw::GuestLocal<sead::SafeString> fire_arrow(botw::guest_rodata_cstr("FireArrow"));
    botw::GuestLocal<sead::SafeString> ice_arrow(botw::guest_rodata_cstr("IceArrow"));
    botw::GuestLocal<sead::SafeString> electric_arrow(botw::guest_rodata_cstr("ElectricArrow"));
    botw::GuestLocal<sead::SafeString> bomb_arrow(botw::guest_rodata_cstr("BombArrow_A"));
    botw::GuestLocal<sead::SafeString> ancient_arrow(botw::guest_rodata_cstr("AncientArrow"));

    s32 total = botw::abi::call<s32>(0x033922f0u, normal_arrow.ptr());
    total += botw::abi::call<s32>(0x033922f0u, fire_arrow.ptr());
    total += botw::abi::call<s32>(0x033922f0u, ice_arrow.ptr());
    total += botw::abi::call<s32>(0x033922f0u, electric_arrow.ptr());
    total += botw::abi::call<s32>(0x033922f0u, bomb_arrow.ptr());
    total += botw::abi::call<s32>(0x033922f0u, ancient_arrow.ptr());

    return total < static_cast<s32>(*mCheckNum) ? 1 : 0;
#else
    return 0;
#endif
}

void HasPorchArrow::loadParams() { getDynamicParam(&mCheckNum, "CheckNum"); }

void HasPorchArrow::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckNum");
}

BOTW_EXPORT(0x02a8d24c, &HasPorchArrow::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a8d34c, void (HasPorchArrow::*)(const evfl::QueryArg&),
                     &HasPorchArrow::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8d390, void (HasPorchArrow::*)(), &HasPorchArrow::loadParams);

} // namespace uking::query
