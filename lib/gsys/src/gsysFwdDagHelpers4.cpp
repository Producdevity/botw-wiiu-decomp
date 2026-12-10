// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include <array>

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

[[maybe_unused]] u32 fwdHelper4_039cc9b4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x0000452cu);
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 0x0000452cu);
    if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 17708u);
    return v3;
}

[[maybe_unused]] u32 fwdHelper4_039cca2c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x00001240u);
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 0x00001240u);
    if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 0x00001240u);
    if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v4 = static_cast<u32>(v3 + 496u);
    return v4;
}

[[maybe_unused]] u32 fwdHelper4_039ccab4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x00003bd0u);
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 0x00003bd0u);
    if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 0x00003bd0u);
    if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v4 = static_cast<u32>(v3 + 496u);
    return v4;
}

[[maybe_unused]] u32 fwdHelper4_039ccb30(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 11048u);
    [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 0x000003f0u);
    if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 11048u);
    [[maybe_unused]] u32 v4 = static_cast<u32>(v3 + 0x000003f0u);
    if (static_cast<s32>(v4) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(v0 + 12056u);
    return v5;
}

[[maybe_unused]] u32 fwdHelper4_039f7c88(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    [[maybe_unused]] u32 m5 = v0;
    if (a1 < v0) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
        [[maybe_unused]] u32 v2 = (a1 << 2);
        [[maybe_unused]] u32 v3 = readGuestU32(v2 + v1);
        m4 = v3;
        m5 = v2;
    }
    [[maybe_unused]] u32 v6 = static_cast<u32>(m4 + 428u);
    return v6;
}

[[maybe_unused]] u32 fwdHelper4_03a000cc(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m15 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 24932u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030dfefcu, v0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x000060e0u);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 24824u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030dea80u, v3, 0x00000002u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 224u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(
            0x0420cd64u, v6, 0x00000400u, 0x00000018u, 0x03a00078u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 0x0000005cu);
        [[maybe_unused]] u32 m11 = c7;
        if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 116u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030dea80u, v9, 0x00000002u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
        }
        [[maybe_unused]] u32 v12 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m14 = m11;
        if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            m14 = c13;
        }
        m15 = m14;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper4_03a10c80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m16 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 856u));
        writeGuestU32((a0 + 112u), 0x103582d8u);
        writeGuestU32((a0 + 32u), 0x10358388u);
        writeGuestU32((a0 + 116u), 0x10358398u);
        [[maybe_unused]] u32 m2 = 0x10358398u;
        [[maybe_unused]] u32 m3 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x0308e6d0u, v0, a1, a2, a3, a4, a5, 0x103582d8u, 0x10358388u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            writeGuestU32((a0 + 856u), 0x00000000u);
            m2 = 0x00000000u;
            m3 = c1;
        }
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x0000035cu);
        [[maybe_unused]] u32 m7 = m3;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 884u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030dea80u, v5, 0x00000002u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 124u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(
            0x0420cd64u, v8, 0x00000006u, 0x00000054u, 0x03a14cacu, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 120u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a10c54u, v10, 0x00000002u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030a05e8u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 v13 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m15 = c12;
        if (static_cast<s32>(v13) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
    }
    return m16;
}

[[maybe_unused]] u32 fwdHelper4_03a1aff0(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c0aa3cu, a1);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5a0u, 0x00000030u, a2, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x039e3524u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 8u));
        if (static_cast<s32>(v4) < static_cast<s32>(v5)) {
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 12u));
            [[maybe_unused]] u32 v7 = (v4 << 2);
            writeGuestU32(v7 + v6, m3);
            [[maybe_unused]] u32 v8 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v9 = static_cast<u32>(v8 + 1u);
            writeGuestU32((a0 + 4u), v9);
        }
        [[maybe_unused]] u32 m12 = m3;
        if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x039e37acu, m3, a1);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x039e37fcu, m3, a2, a3);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            m12 = c11;
        }
        return m3;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper4_03a49db4(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c49d3cu, a0, 0x1035e698u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((c0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU32(c0 + v1);
        if (static_cast<s32>(v2) == static_cast<s32>(0x000000ffu)) {
            [[maybe_unused]] u32 v3 = readGuestU8(a1);
            [[maybe_unused]] u32 v4 = (v3 | 0x0008u);
            writeGuestU8(a1, static_cast<u8>(v4));
        }
    }
    return c0;
}

} // namespace

BOTW_EXPORT(0x039cc9b4, &fwdHelper4_039cc9b4);
BOTW_EXPORT(0x039cca2c, &fwdHelper4_039cca2c);
BOTW_EXPORT(0x039ccab4, &fwdHelper4_039ccab4);
BOTW_EXPORT(0x039ccb30, &fwdHelper4_039ccb30);
BOTW_EXPORT(0x039f7c88, &fwdHelper4_039f7c88);
BOTW_EXPORT(0x03a000cc, &fwdHelper4_03a000cc);
BOTW_EXPORT(0x03a10c80, &fwdHelper4_03a10c80);
BOTW_EXPORT(0x03a1aff0, &fwdHelper4_03a1aff0);
BOTW_EXPORT(0x03a49db4, &fwdHelper4_03a49db4);
