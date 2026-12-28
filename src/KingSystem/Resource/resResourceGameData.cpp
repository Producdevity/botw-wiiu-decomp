// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/resResourceGameData.h"

#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kByamlTryGetStringByKey = 0x0396c384u;
static constexpr u32 kByamlTryGetBoolByKey = 0x0396c6c8u;
static constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
static constexpr u32 kSetIsOneTrigger = 0x0324d20cu;
static constexpr u32 kSetIsProgramReadable = 0x0324d17cu;
static constexpr u32 kSetIsProgramWritable = 0x0324d1acu;
static constexpr u32 kSetIsSave = 0x0324d1dcu;
static constexpr u32 kSetIsEventAssociated = 0x0324d23cu;
static constexpr u32 kSetResetType = 0x0324d26cu;
#endif
} // namespace

bool GameData::loadDebugData(DebugData* data, const al::ByamlIter& iter) {
#if BOTW_GUEST_LAYOUT
    if (!data)
        return false;

    struct LocalDebug {
        gptr<const char> save_data_format;
        be<s32> data_num;
    };
    botw::GuestLocal<LocalDebug> locals;
    const char* const default_str = botw::guest_to_host<const char>(0x10298a88u);
    locals->save_data_format = default_str;
    locals->data_num = -1;

    const bool ok_str =
        iter.tryGetStringByKey(reinterpret_cast<const char**>(&locals->save_data_format),
                               botw::guest_to_host<const char>(0x10298a98u));
    const u32 ok_num = botw::abi::call<u32>(kByamlTryGetIntByKey, &iter, &locals->data_num,
                                            botw::guest_to_host<const char>(0x10298a8cu));

    {
        botw::GuestLocal<sead::SafeString> default_safe(default_str);
        botw::abi::call<void>(kSafeStringAssign, &data->save_data_format, default_safe.ptr());
    }

    void* heap = botw::abi::call<void*>(0x037d36acu);
    const u8 empty_ch = *botw::guest_to_host<const u8>(0x10263a00u);
    if (heap != nullptr) {
        botw::GuestLocal<sead::SafeString> tmp_str(locals->save_data_format);
        if (static_cast<u8>(tmp_str->mStringTop[0]) != empty_ch) {
            tmp_str->callAssureTermination();
            const char* const str = tmp_str->mStringTop;
            s32 len = 0;
            if (static_cast<u8>(str[0]) != empty_ch) {
                while (true) {
                    ++len;
                    if (len > sead::SafeString::kMaxLength) {
                        len = 0;
                        break;
                    }
                    if (static_cast<u8>(str[len]) == empty_ch)
                        break;
                }
            }
            void* alloc_heap = botw::abi::call<void*>(0x037d36acu);
            char* buf =
                botw::abi::call<char*>(0x0308e5b4u, static_cast<u32>(len + 1), alloc_heap, 4u);
            const char* const src = locals->save_data_format;
            for (s32 i = 0; i < len; ++i) {
                const char c = src[i];
                buf[i] = c;
                if (c == '\0') {
                    for (s32 j = i + 1; j < len; ++j)
                        buf[j] = '\0';
                    break;
                }
            }
            buf[len] = static_cast<char>(empty_ch);
            botw::GuestLocal<sead::SafeString> copied(buf);
            botw::abi::call<void>(kSafeStringAssign, &data->save_data_format, copied.ptr());
        }
    }

    data->data_num = locals->data_num;
    return ((ok_str ? 1u : 0u) & ok_num) != 0u;
#else
    (void)data;
    (void)iter;
    return false;
#endif
}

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

BOTW_EXPORT(0x0323ed68, &GameData::loadDebugData);
BOTW_EXPORT(0x0323ef7c, &GameData::loadFlagProperties);

} // namespace ksys::res
