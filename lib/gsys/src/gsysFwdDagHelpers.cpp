// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u32 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline u64 readU64(const u8* p) { return *reinterpret_cast<const be<u64>*>(p); }
[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }
[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<be<u64>*>(p) = v; }
[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u64>>(addr);
#else
    (void)addr;
    return 0ull;
#endif
}
[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] u32 fwdHelper_039a2984(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a4db98u, a0, a2, a3, a4, a5);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a4d844u, a1, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m5 = c1;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m4 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a4d844u, c2, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper_039c7e1c(u32 a0, u32 a1) {
    if (a1 < 0x0002u) {
        return 0x00000000u;
    }
    if (a1 > 0x0003u) {
        return 0x00000000u;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper_039c7e3c(u32 a0, u32 a1) {
    if (a1 > 0x0002u) {
        return 0x00000000u;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper_03a0001c(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 36u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000003u, 0x00000002u, 0x039fe508u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 36u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 =
                botw::abi::call<u32>(0x0420cbd8u, v3, 0x00000003u, 0x00000002u, 0x039fe508u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper_03a10d78(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000006u, 0x00000054u, 0x03a10b0cu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000001f8u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0420cbd8u, c1, 0x00000006u, 0x00000054u, 0x03a10b0cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper_03a1264c(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 124u);
        return v0;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 208u);
        return v1;
    }
    if (a1 <= 0x0004u) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 292u);
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03a40628(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000058u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a2f540u, c0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_03a4fac0(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(a1) > static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = (a1 << 2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e5b4u, v0, a2, a3);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a4fa9cu, a0, a1, c1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

} // namespace

BOTW_EXPORT(0x039a2984, &fwdHelper_039a2984);
BOTW_EXPORT(0x039c7e1c, &fwdHelper_039c7e1c);
BOTW_EXPORT(0x039c7e3c, &fwdHelper_039c7e3c);
BOTW_EXPORT(0x03a0001c, &fwdHelper_03a0001c);
BOTW_EXPORT(0x03a10d78, &fwdHelper_03a10d78);
BOTW_EXPORT(0x03a1264c, &fwdHelper_03a1264c);
BOTW_EXPORT(0x03a40628, &fwdHelper_03a40628);
BOTW_EXPORT(0x03a4fac0, &fwdHelper_03a4fac0);
