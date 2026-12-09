// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "codec/seadHashCRC32.h"

#include "botw/abi.h"
#include "botw/globals.h"

namespace sead {

be<u32>* HashCRC32::table() {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<be<u32>>(kTableAddr);
#else
    static be<u32> s_table[256]{};
    return s_table;
#endif
}

be<bool>& HashCRC32::initialized() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<bool>>(kInitializedAddr);
#else
    static be<bool> s_initialized = false;
    return s_initialized;
#endif
}

void HashCRC32::initialize() {
    be<u32>* tbl = table();
    for (u32 i = 0; i < 256u; ++i) {
        u32 val = i;
        for (u32 bit = 0; bit < 8u; ++bit) {
            if ((val & 1u) != 0u)
                val = (val >> 1u) ^ kPolynomial;
            else
                val >>= 1u;
        }
        tbl[i] = val;
    }
    initialized() = true;
}

u32 HashCRC32::calcHashWithContext(be<u32>* context, const void* ptr, u32 length) {
    if (!initialized())
        initialize();

    u32 hash = *context;
    if (length != 0u) {
        const be<u32>* tbl = table();
        const auto* data = static_cast<const u8*>(ptr);
        for (u32 i = 0; i < length; ++i)
            hash = (hash >> 8u) ^ static_cast<u32>(tbl[(hash ^ data[i]) & 0xFFu]);
        *context = hash;
    }
    return ~hash;
}

u32 HashCRC32::calcHash(const void* ptr, u32 length) {
    botw::GuestLocal<be<u32>> context(0xFFFFFFFFu);
    return calcHashWithContext(context.ptr(), ptr, length);
}

u32 HashCRC32::calcStringHashWithContext(be<u32>* context, const char* str) {
    if (!initialized())
        initialize();

    const auto* p = reinterpret_cast<const u8*>(str);
    u8 ch = *p;
    u32 hash = *context;
    if (ch != 0u) {
        const be<u32>* tbl = table();
        do {
            const u8 next = *++p;
            hash = (hash >> 8u) ^ static_cast<u32>(tbl[(hash ^ ch) & 0xFFu]);
            ch = next;
        } while (ch != 0u);
        *context = hash;
    }
    return ~hash;
}

u32 HashCRC32::calcStringHash(const char* str) {
    botw::GuestLocal<be<u32>> context(0xFFFFFFFFu);
    return calcStringHashWithContext(context.ptr(), str);
}

BOTW_EXPORT(0x030c5bb8, &HashCRC32::initialize);
BOTW_EXPORT(0x030c5c1c, &HashCRC32::calcHashWithContext);
BOTW_EXPORT(0x030c5c8c, &HashCRC32::calcHash);
BOTW_EXPORT(0x030c5cc0, &HashCRC32::calcStringHashWithContext);
BOTW_EXPORT(0x030c5d30, &HashCRC32::calcStringHash);

} // namespace sead
