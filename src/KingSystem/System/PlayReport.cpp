// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys {

class PlayReport {
  public:
    static constexpr u32 kSafeStringVtable = 0x10263910u;
    static constexpr u32 kNullCharAddr = 0x10263a00u;
    static constexpr u32 kMemcpy = 0x04004fd0u;

    bool setEventId(sead::BufferedSafeString& event_id);

    be<u8> mIsValid;
    BOTW_PAD(0x01, 0x07);
    sead::BufferedSafeString mEventId;
};
BOTW_CHECK_OFFSET(PlayReport, mIsValid, 0x00);
BOTW_CHECK_OFFSET(PlayReport, mEventId, 0x08);

bool PlayReport::setEventId(sead::BufferedSafeString& event_id) {
#if BOTW_GUEST_LAYOUT
    if (static_cast<u8>(mIsValid) == 0u)
        return false;

    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);

    const auto call_assure_term = [](const void* str_obj) {
        const u32 vtbl = static_cast<u32>(
            *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(str_obj) + 4));
        const u32 fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x1cu));
        botw::abi::call<void>(fn, str_obj);
    };

    const auto calc_len = [nul](u32 cstr_addr) -> s32 {
        if (*botw::guest_to_host<const u8>(cstr_addr) == nul)
            return 0;
        s32 len = 0;
        while (true) {
            ++len;
            if (len > 0x80000)
                return 0;
            if (*botw::guest_to_host<const u8>(cstr_addr + static_cast<u32>(len)) == nul)
                return len;
        }
    };

    botw::GuestLocal<sead::SafeString> from_chars(sead::SafeString::fromGuestAddr(0x102cdc34u));
    botw::GuestLocal<sead::SafeString> to_chars(sead::SafeString::fromGuestAddr(0x102cdc50u));

    call_assure_term(&event_id);
    const s32 event_len = calc_len(event_id.mStringTop.raw());

    call_assure_term(from_chars.ptr());
    s32 map_len = calc_len(from_chars->mStringTop.raw());

    call_assure_term(to_chars.ptr());
    const s32 to_len = calc_len(to_chars->mStringTop.raw());
    if (map_len > to_len)
        map_len = to_len;

    call_assure_term(from_chars.ptr());
    const u32 from_addr = from_chars->mStringTop.raw();
    call_assure_term(to_chars.ptr());
    const u32 to_addr = to_chars->mStringTop.raw();
    const u32 str_addr = event_id.mStringTop.raw();

    if (event_len > 0) {
        for (s32 i = 0; i < event_len; ++i) {
            const u8 ch = *botw::guest_to_host<const u8>(str_addr + static_cast<u32>(i));
            for (s32 j = 0; j < map_len; ++j) {
                if (ch == *botw::guest_to_host<const u8>(from_addr + static_cast<u32>(j))) {
                    *botw::guest_to_host<u8>(str_addr + static_cast<u32>(i)) =
                        *botw::guest_to_host<const u8>(to_addr + static_cast<u32>(j));
                    break;
                }
            }
        }
    }

    const u32 dst_addr = mEventId.mStringTop.raw();
    call_assure_term(&event_id);
    const u32 src_addr = event_id.mStringTop.raw();
    if (dst_addr != src_addr) {
        call_assure_term(&event_id);
        s32 copy_len = calc_len(event_id.mStringTop.raw());
        const s32 buf_size = static_cast<s32>(mEventId.mBufferSize);
        if (copy_len >= buf_size)
            copy_len = buf_size - 1;
        botw::abi::call<void>(kMemcpy, botw::guest_to_host<void>(dst_addr),
                              botw::guest_to_host<const void>(src_addr), static_cast<u32>(copy_len),
                              0u);
        *botw::guest_to_host<u8>(dst_addr + static_cast<u32>(copy_len)) = nul;
    }
    return true;
#else
    (void)event_id;
    return false;
#endif
}

BOTW_EXPORT(0x034db59c, &PlayReport::setEventId);

} // namespace ksys
