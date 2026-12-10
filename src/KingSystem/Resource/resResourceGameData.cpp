// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/resResourceGameData.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kByamlTryGetBoolByKey = 0x0396c6c8u;
static constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
static constexpr u32 kSetIsOneTrigger = 0x0324d20cu;
static constexpr u32 kSetIsProgramReadable = 0x0324d17cu;
static constexpr u32 kSetIsProgramWritable = 0x0324d1acu;
static constexpr u32 kSetIsSave = 0x0324d1dcu;
static constexpr u32 kSetIsEventAssociated = 0x0324d23cu;
static constexpr u32 kSetResetType = 0x0324d26cu;
#endif
} // namespace

bool GameData::loadFlagProperties(gdt::FlagProperties* properties, const al::ByamlIter& iter) {
#if BOTW_GUEST_LAYOUT
    struct LocalFlags {
        be<bool> is_one_trigger;
        be<bool> is_program_readable;
        be<bool> is_program_writable;
        be<bool> is_save;
        be<bool> is_event_associated;
        u8 pad[3];
        be<s32> reset_type;
    };
    botw::GuestLocal<LocalFlags> locals;
    locals->is_one_trigger = false;
    locals->is_program_readable = false;
    locals->is_program_writable = false;
    locals->is_save = false;
    locals->is_event_associated = false;
    locals->reset_type = 0;

    u32 ok = 1u;
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_one_trigger,
                               botw::guest_rodata_cstr("IsOneTrigger"));
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_program_readable,
                               botw::guest_rodata_cstr("IsProgramReadable"));
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_program_writable,
                               botw::guest_rodata_cstr("IsProgramWritable"));
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_save,
                               botw::guest_rodata_cstr("IsSave"));
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_event_associated,
                               botw::guest_rodata_cstr("IsEventAssociated"));
    ok &= botw::abi::call<u32>(kByamlTryGetIntByKey, &iter, &locals->reset_type,
                               botw::guest_rodata_cstr("ResetType"));

    botw::abi::call<void>(kSetIsOneTrigger, properties, static_cast<bool>(locals->is_one_trigger));
    botw::abi::call<void>(kSetIsProgramReadable, properties,
                          static_cast<bool>(locals->is_program_readable));
    botw::abi::call<void>(kSetIsProgramWritable, properties,
                          static_cast<bool>(locals->is_program_writable));
    botw::abi::call<void>(kSetIsSave, properties, static_cast<bool>(locals->is_save));
    botw::abi::call<void>(kSetIsEventAssociated, properties,
                          static_cast<bool>(locals->is_event_associated));
    botw::abi::call<void>(kSetResetType, properties, static_cast<s32>(locals->reset_type));
    return (ok & 1u) != 0u;
#else
    (void)properties;
    (void)iter;
    return false;
#endif
}

BOTW_EXPORT(0x0323ef7c, &GameData::loadFlagProperties);

} // namespace ksys::res
