// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Sound/sndMusicDefinition.h"

namespace ksys::snd {

namespace {

bool checkGuardedTypeInfo(const void* query, u32 guard_addr, u32 typeinfo_addr, u32 vtable_addr) {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
    auto* typeinfo = botw::guest_to_host<be<u32>>(typeinfo_addr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *typeinfo = vtable_addr;
    }
    return query == typeinfo;
#else
    (void)query;
    (void)guard_addr;
    (void)typeinfo_addr;
    (void)vtable_addr;
    return false;
#endif
}

} // namespace

bool MusicDefinition::checkDerivedRuntimeTypeInfo(const void* type_info) const {
    if (checkGuardedTypeInfo(type_info, 0x104941ccu, 0x104941d0u, 0x102db10cu))
        return true;
    if (checkGuardedTypeInfo(type_info, 0x10485eecu, 0x104868ecu, 0x102db084u))
        return true;
    return checkGuardedTypeInfo(type_info, 0x10485ee8u, 0x10486a8cu, 0x102db074u);
}

BOTW_EXPORT(0x0353b378, &MusicDefinition::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
