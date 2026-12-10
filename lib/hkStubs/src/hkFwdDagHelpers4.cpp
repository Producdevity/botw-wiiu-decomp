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

[[maybe_unused]] u32 fwdHelper4_03cf0028(u32 a0) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000004u, 0x00000004u, 0x03cf02a0u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0420cbd8u, v1, 0x00000004u, 0x00000002u, 0x03cf0310u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000019u);
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper4_03e5f7a0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000008u);
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03f9c1c4u, v4, v3);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    return m6;
}

[[maybe_unused]] void fwdHelper4_03eb9118(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 44u));
    if (static_cast<s32>(a1) < static_cast<s32>(v0)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 164u));
        [[maybe_unused]] u32 m6 = a1;
        [[maybe_unused]] u32 m7 = v0;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = readGuestU32((a0 + 160u));
            [[maybe_unused]] u32 v4 = (a1 << 2);
            [[maybe_unused]] u32 v5 = readGuestU32(v4 + v3);
            m6 = v5;
            m7 = v3;
        }
        [[maybe_unused]] u32 m12 = v1;
        [[maybe_unused]] u32 m13 = a6;
        [[maybe_unused]] u32 m14 = v2;
        [[maybe_unused]] u32 m15 = 0x00000000u;
        if (static_cast<s32>(m6) != static_cast<s32>(static_cast<u32>(-1))) {
            [[maybe_unused]] u32 v8 = (v1 * m6);
            [[maybe_unused]] u32 v9 = readGuestU32((a0 + 280u));
            [[maybe_unused]] u32 v10 = (v8 << 2);
            [[maybe_unused]] u32 v11 = (v9 + v10);
            m12 = v8;
            m13 = v10;
            m14 = v9;
            m15 = v11;
        }
        writeGuestU32(m15, a2);
        return;
    }
    [[maybe_unused]] u32 v16 = (a1 - v0);
    [[maybe_unused]] u32 v17 = (v1 * v16);
    [[maybe_unused]] u32 v18 = readGuestU32((a0 + 304u));
    [[maybe_unused]] u32 v19 = (v17 << 2);
    writeGuestU32(v18 + v19, a2);
    return;
}

[[maybe_unused]] u32 fwdHelper4_03ee1568(u32 a0) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000001u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 44u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03f9c0b0u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper4_03efb7f0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(v1) < static_cast<s32>(a1)) {
        [[maybe_unused]] u32 v2 = (v1 << 1);
        [[maybe_unused]] u32 m3 = v2;
        if (static_cast<s32>(a1) > static_cast<s32>(v2)) {
            m3 = a1;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 =
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v7 = (v6 - a1);
    [[maybe_unused]] u32 v8 = static_cast<u32>(v7 + 0xffffffffu);
    [[maybe_unused]] u32 v9 = (a1 - v6);
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_03f4e2b0(u32 a0) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000005u);
        [[maybe_unused]] u32 m5 = m2;
        if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(a0, 0xfffffffeu);
        writeGuestU8((a0 + 4u), static_cast<u8>(0xffffffffu));
        writeGuestU8((a0 + 8u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 5u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 7u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 6u), static_cast<u8>(0x00000000u));
        m14 = m5;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v7 = static_cast<u32>(c6 + 0x00000004u);
            [[maybe_unused]] u32 m9 = c6;
            if (static_cast<s32>(v7) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c6 + 0x00000005u);
            [[maybe_unused]] u32 m12 = m9;
            if (static_cast<s32>(v10) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                m12 = c11;
            }
            writeGuestU32(c6, 0xfffffffeu);
            writeGuestU8((c6 + 4u), static_cast<u8>(0xffffffffu));
            writeGuestU8((c6 + 8u), static_cast<u8>(0x00000000u));
            writeGuestU8((c6 + 5u), static_cast<u8>(0x00000000u));
            writeGuestU8((c6 + 7u), static_cast<u8>(0x00000000u));
            writeGuestU8((c6 + 6u), static_cast<u8>(0x00000000u));
            m13 = m12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper4_03fedce0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(v1) < static_cast<s32>(a1)) {
        [[maybe_unused]] u32 v2 = (v1 << 1);
        [[maybe_unused]] u32 m3 = v2;
        if (static_cast<s32>(a1) > static_cast<s32>(v2)) {
            m3 = a1;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 =
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000008u, a4, v1, v0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v7 = (v6 - a1);
    [[maybe_unused]] u32 v8 = static_cast<u32>(v7 + 0xffffffffu);
    [[maybe_unused]] u32 v9 = (a1 - v6);
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_040468a4(u32 a0) {
    if (a0 <= 0x0023u) {
        [[maybe_unused]] u32 v0 = (a0 << 2);
        [[maybe_unused]] u32 v1 = readGuestU32(0x10405480u + v0);
        return v1;
    }
    if (a0 != 0xffffffffu) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = (a0 << 2);
    [[maybe_unused]] u32 v3 = readGuestU32(0x10405480u + v2);
    return v3;
}

[[maybe_unused]] u32 fwdHelper4_0406f8d8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 172u));
    if (static_cast<s32>(a1) >= static_cast<s32>(v0)) {
        [[maybe_unused]] u32 v1 = (a1 - v0);
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 176u));
        [[maybe_unused]] u32 v3 = (v1 << 2);
        [[maybe_unused]] u32 v4 = readGuestU32(v2 + v3);
        return v4;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(static_cast<s32>(a1) * 48);
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 168u));
    [[maybe_unused]] u32 v7 = readGuestU32(v5 + v6);
    return v7;
}

[[maybe_unused]] u32 fwdHelper4_0406fa0c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 172u));
    if (static_cast<s32>(a1) >= static_cast<s32>(v0)) {
        [[maybe_unused]] u32 v1 = (a1 - v0);
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 176u));
        [[maybe_unused]] u32 v3 = (v1 << 2);
        [[maybe_unused]] u32 v4 = readGuestU32(v2 + v3);
        return v4;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(static_cast<s32>(a1) * 48);
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 168u));
    [[maybe_unused]] u32 v7 = readGuestU32(v5 + v6);
    return v7;
}

[[maybe_unused]] u32 fwdHelper4_040d8b34(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 1u);
    [[maybe_unused]] u32 v3 = (v1 & 0x3fffffffu);
    [[maybe_unused]] u32 v4 = (v0 - a1);
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(v2) > static_cast<s32>(v3)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v3) < static_cast<s32>(v2)) {
            [[maybe_unused]] u32 v5 = (v3 << 1);
            [[maybe_unused]] u32 m6 = v5;
            if (static_cast<s32>(v2) > static_cast<s32>(v5)) {
                m6 = v2;
            }
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 =
                botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m6, 0x00000004u, a4, a5, a6, v0);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        m9 = m8;
    }
    [[maybe_unused]] u32 v10 = readGuestU32(a0);
    [[maybe_unused]] u32 v11 = (a1 << 2);
    [[maybe_unused]] u32 v12 = (v10 + v11);
    [[maybe_unused]] u32 v13 = (v4 << 2);
    [[maybe_unused]] u32 v14 = static_cast<u32>(v12 + 4u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03f91d48u, v14, v12, v13);
#else
    [[maybe_unused]] const u32 c15 = 0u;
#endif
    [[maybe_unused]] u32 v16 = readGuestU32(a2);
    [[maybe_unused]] u32 v17 = readGuestU32(a0);
    writeGuestU32(v17 + v11, v16);
    writeGuestU32((a0 + 4u), v2);
    return c15;
}

[[maybe_unused]] u32 fwdHelper4_041c8318(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000006u);
        [[maybe_unused]] u32 m5 = m2;
        if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03f9c1c4u, v7, v6);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        m9 = c8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper4_041ca370(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000008u);
        writeGuestU32(a0, 0x104135f4u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_041fbc50(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 96u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03f9bde0u, v1, a1, v0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03f9a288u, a1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 96u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03f9b7e8u, v5, c3, v4);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 92u));
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v9 = (v7 & 0x3fffffffu);
        [[maybe_unused]] u32 m13 = v8;
        [[maybe_unused]] u32 m14 = c6;
        if (v8 == v9) {
            [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 =
                botw::abi::call<u32>(0x03f76650u, 0x105baf54u, v10, 0x00000004u, v9, v7);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = readGuestU32((a0 + 88u));
            m13 = v12;
            m14 = c11;
        }
        [[maybe_unused]] u32 v15 = readGuestU32((a0 + 84u));
        [[maybe_unused]] u32 v16 = (m13 << 2);
        writeGuestU32(v15 + v16, c3);
        [[maybe_unused]] u32 v17 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v18 = static_cast<u32>(v17 + 1u);
        writeGuestU32((a0 + 88u), v18);
        m20 = m14;
        m21 = v4;
    } else {
        [[maybe_unused]] u32 v19 = readU32(stackBuf.ptr()->data() + 8u);
        m20 = c2;
        m21 = v19;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper4_041fdb94(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 96u);
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03f9bde0u, v0, a1, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m19 = c2;
    [[maybe_unused]] u32 m20 = a1;
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03f9a288u, a1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 96u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03f9b7e8u, v5, c3, v4);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 92u));
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v9 = (v7 & 0x3fffffffu);
        [[maybe_unused]] u32 m13 = v8;
        [[maybe_unused]] u32 m14 = c6;
        if (v8 == v9) {
            [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 =
                botw::abi::call<u32>(0x03f76650u, 0x105baf54u, v10, 0x00000004u);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = readGuestU32((a0 + 88u));
            m13 = v12;
            m14 = c11;
        }
        [[maybe_unused]] u32 v15 = readGuestU32((a0 + 84u));
        [[maybe_unused]] u32 v16 = (m13 << 2);
        writeGuestU32(v15 + v16, c3);
        [[maybe_unused]] u32 v17 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v18 = static_cast<u32>(v17 + 1u);
        writeGuestU32((a0 + 88u), v18);
        m19 = m14;
        m20 = c3;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper4_041fdc3c(u32 a0, u32 a1, u32 a2) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 96u);
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03f9bde0u, v0, a2, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m26 = 0u;
    [[maybe_unused]] u32 m27 = 0u;
    [[maybe_unused]] u32 m28 = 0u;
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03f9a288u, a2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 96u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03f9b7e8u, v5, c3, v4);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 92u));
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v9 = (v7 & 0x3fffffffu);
        [[maybe_unused]] u32 m13 = v8;
        [[maybe_unused]] u32 m14 = c6;
        if (v8 == v9) {
            [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 =
                botw::abi::call<u32>(0x03f76650u, 0x105baf54u, v10, 0x00000004u);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = readGuestU32((a0 + 88u));
            m13 = v12;
            m14 = c11;
        }
        [[maybe_unused]] u32 v15 = readGuestU32((a0 + 84u));
        [[maybe_unused]] u32 v16 = (m13 << 2);
        writeGuestU32(v15 + v16, c3);
        [[maybe_unused]] u32 v17 = readGuestU32((a0 + 88u));
        [[maybe_unused]] u32 v18 = static_cast<u32>(v17 + 1u);
        writeGuestU32((a0 + 88u), v18);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x03f787e0u, a1);
#else
        [[maybe_unused]] const u32 c19 = 0u;
#endif
        [[maybe_unused]] u32 v20 = static_cast<u32>(a0 + 152u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x03f9b7e8u, v20, c19, v4);
#else
        [[maybe_unused]] const u32 c21 = 0u;
#endif
        m26 = c21;
        m27 = v4;
        m28 = c3;
    } else {
        [[maybe_unused]] u32 v22 = readU32(stackBuf.ptr()->data() + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x03f787e0u, a1);
#else
        [[maybe_unused]] const u32 c23 = 0u;
#endif
        [[maybe_unused]] u32 v24 = static_cast<u32>(a0 + 152u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x03f9b7e8u, v24, c23, v22);
#else
        [[maybe_unused]] const u32 c25 = 0u;
#endif
        m26 = c25;
        m27 = v22;
        m28 = a2;
    }
    return m26;
}

[[maybe_unused]] u32 fwdHelper4_04223ad8(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000002u);
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000003u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x00000002u);
            [[maybe_unused]] u32 m6 = c3;
            if (static_cast<s32>(v4) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                m6 = c5;
            }
            m7 = m6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper4_04227618(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000002u);
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000003u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x00000002u);
            [[maybe_unused]] u32 m6 = c3;
            if (static_cast<s32>(v4) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                m6 = c5;
            }
            m7 = m6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper4_0423d14c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m29 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10425bbcu);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000014u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 24u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 0x0000001cu);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 16u;
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 36u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03f9c1c4u, v15, v14);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 0x00000028u);
        [[maybe_unused]] u32 m19 = c16;
        if (static_cast<s32>(v17) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            m19 = c18;
        }
        [[maybe_unused]] u8* v20 = stackBuf.ptr()->data() + 20u;
        [[maybe_unused]] u32 v21 = static_cast<u32>(a0 + 48u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03f9c1c4u, v21, v20);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = static_cast<u32>(a0 + 0x00000034u);
        [[maybe_unused]] u32 m25 = c22;
        if (static_cast<s32>(v23) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            m25 = c24;
        }
        [[maybe_unused]] u8* v26 = stackBuf.ptr()->data() + 24u;
        [[maybe_unused]] u32 v27 = static_cast<u32>(a0 + 60u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x03f9c1c4u, v27, v26);
#else
        [[maybe_unused]] const u32 c28 = 0u;
#endif
        m29 = c28;
    }
    return m29;
}

[[maybe_unused]] u32 fwdHelper4_0423d31c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m17 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10425c70u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000010u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 16u;
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03f9c1c4u, v15, v14);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        m17 = c16;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper4_0423d4b0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m17 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10425d14u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 0x00000020u);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 16u;
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03f9c1c4u, v15, v14);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        m17 = c16;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper4_0423de0c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m32 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10425f18u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000014u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 24u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 0x0000001cu);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 16u;
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 36u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03f9c1c4u, v15, v14);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 0x00000028u);
        [[maybe_unused]] u32 m19 = c16;
        if (static_cast<s32>(v17) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            m19 = c18;
        }
        [[maybe_unused]] u8* v20 = stackBuf.ptr()->data() + 20u;
        [[maybe_unused]] u32 v21 = static_cast<u32>(a0 + 48u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03f9c1c4u, v21, v20);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = static_cast<u32>(a0 + 0x00000034u);
        [[maybe_unused]] u32 m25 = c22;
        if (static_cast<s32>(v23) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            m25 = c24;
        }
        [[maybe_unused]] u8* v26 = stackBuf.ptr()->data() + 24u;
        [[maybe_unused]] u32 v27 = static_cast<u32>(a0 + 60u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x03f9c1c4u, v27, v26);
#else
        [[maybe_unused]] const u32 c28 = 0u;
#endif
        [[maybe_unused]] u32 v29 = static_cast<u32>(a0 + 0x00000044u);
        [[maybe_unused]] u32 m31 = c28;
        if (static_cast<s32>(v29) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c30 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c30 = 0u;
#endif
            m31 = c30;
        }
        m32 = m31;
    }
    return m32;
}

[[maybe_unused]] u32 fwdHelper4_0423e19c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m26 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x1045ca64u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000010u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 0x0000001cu);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 16u;
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03f9c1c4u, v15, v14);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 0x00000024u);
        [[maybe_unused]] u32 m19 = c16;
        if (static_cast<s32>(v17) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            m19 = c18;
        }
        [[maybe_unused]] u8* v20 = stackBuf.ptr()->data() + 20u;
        [[maybe_unused]] u32 v21 = static_cast<u32>(a0 + 44u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03f9c1c4u, v21, v20);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = static_cast<u32>(a0 + 0x00000030u);
        [[maybe_unused]] u32 m25 = c22;
        if (static_cast<s32>(v23) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            m25 = c24;
        }
        m26 = m25;
    }
    return m26;
}

[[maybe_unused]] u32 fwdHelper4_0423ea98(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000008u);
        writeGuestU32(a0, 0x10426124u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        [[maybe_unused]] u8* v5 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03f9c1c4u, v6, v5);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper4_0423ed8c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x104262e4u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper4_0423ef00(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m35 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x1042637cu);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000010u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 16u;
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03f9c1c4u, v15, v14);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 0x00000024u);
        [[maybe_unused]] u32 m19 = c16;
        if (static_cast<s32>(v17) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            m19 = c18;
        }
        [[maybe_unused]] u8* v20 = stackBuf.ptr()->data() + 20u;
        [[maybe_unused]] u32 v21 = static_cast<u32>(a0 + 44u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03f9c1c4u, v21, v20);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = static_cast<u32>(a0 + 0x00000030u);
        [[maybe_unused]] u32 m25 = c22;
        if (static_cast<s32>(v23) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            m25 = c24;
        }
        [[maybe_unused]] u8* v26 = stackBuf.ptr()->data() + 24u;
        [[maybe_unused]] u32 v27 = static_cast<u32>(a0 + 56u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x03f9c1c4u, v27, v26);
#else
        [[maybe_unused]] const u32 c28 = 0u;
#endif
        [[maybe_unused]] u32 v29 = static_cast<u32>(a0 + 0x0000003cu);
        [[maybe_unused]] u32 m31 = c28;
        if (static_cast<s32>(v29) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c30 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c30 = 0u;
#endif
            m31 = c30;
        }
        [[maybe_unused]] u8* v32 = stackBuf.ptr()->data() + 28u;
        [[maybe_unused]] u32 v33 = static_cast<u32>(a0 + 68u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c34 = botw::abi::call<u32>(0x03f9c1c4u, v33, v32);
#else
        [[maybe_unused]] const u32 c34 = 0u;
#endif
        m35 = c34;
    }
    return m35;
}

[[maybe_unused]] u32 fwdHelper4_0423f244(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, a1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c1c4u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000004u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_0423f2a4(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, a1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c1c4u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000004u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_0423f304(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, a1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c1c4u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000004u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_042406f4(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m29 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10426b98u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000010u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 16u;
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03f9c1c4u, v15, v14);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 0x00000020u);
        [[maybe_unused]] u32 m19 = c16;
        if (static_cast<s32>(v17) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            m19 = c18;
        }
        [[maybe_unused]] u8* v20 = stackBuf.ptr()->data() + 20u;
        [[maybe_unused]] u32 v21 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03f9c1c4u, v21, v20);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = static_cast<u32>(a0 + 0x0000002cu);
        [[maybe_unused]] u32 m25 = c22;
        if (static_cast<s32>(v23) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            m25 = c24;
        }
        [[maybe_unused]] u8* v26 = stackBuf.ptr()->data() + 24u;
        [[maybe_unused]] u32 v27 = static_cast<u32>(a0 + 52u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x03f9c1c4u, v27, v26);
#else
        [[maybe_unused]] const u32 c28 = 0u;
#endif
        m29 = c28;
    }
    return m29;
}

[[maybe_unused]] u32 fwdHelper4_04240a24(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m29 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10426c40u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000010u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 16u;
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03f9c1c4u, v15, v14);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 0x00000024u);
        [[maybe_unused]] u32 m19 = c16;
        if (static_cast<s32>(v17) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            m19 = c18;
        }
        [[maybe_unused]] u8* v20 = stackBuf.ptr()->data() + 20u;
        [[maybe_unused]] u32 v21 = static_cast<u32>(a0 + 44u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03f9c1c4u, v21, v20);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = static_cast<u32>(a0 + 0x00000030u);
        [[maybe_unused]] u32 m25 = c22;
        if (static_cast<s32>(v23) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            m25 = c24;
        }
        [[maybe_unused]] u8* v26 = stackBuf.ptr()->data() + 24u;
        [[maybe_unused]] u32 v27 = static_cast<u32>(a0 + 56u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x03f9c1c4u, v27, v26);
#else
        [[maybe_unused]] const u32 c28 = 0u;
#endif
        m29 = c28;
    }
    return m29;
}

[[maybe_unused]] u32 fwdHelper4_04240d2c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10426cf8u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000010u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper4_042725f8(u32 a0) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x0000000du);
        [[maybe_unused]] u32 m5 = m2;
        if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper4_04272728(u32 a0) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        [[maybe_unused]] u32 v3 = static_cast<u32>(v2 + 0x00000020u);
        writeGuestU32(a0, 0x1042c7b0u);
        [[maybe_unused]] u32 m5 = m1;
        if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x0000002cu);
        [[maybe_unused]] u32 m8 = m5;
        if (static_cast<s32>(v6) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper4_04275d48(u32 a0) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000019u);
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x0000001au);
        [[maybe_unused]] u32 m5 = m2;
        if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper4_04277e34(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000008u);
        writeGuestU32(a0, 0x10432dfcu);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_0428d830(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, a1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c1c4u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x0000000cu);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_04303164(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000090u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_043034b0(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000002u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_0430351c(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000005u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_04306300(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000090u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_04306994(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000030u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_04306c04(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000090u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper4_04312a2c(u32 a0) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000010u);
        writeGuestU32(a0, 0x1040a5b8u);
        [[maybe_unused]] u32 m4 = m1;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

} // namespace

BOTW_EXPORT(0x03cf0028, &fwdHelper4_03cf0028);
BOTW_EXPORT(0x03e5f7a0, &fwdHelper4_03e5f7a0);
BOTW_EXPORT(0x03eb9118, &fwdHelper4_03eb9118);
BOTW_EXPORT(0x03ee1568, &fwdHelper4_03ee1568);
BOTW_EXPORT(0x03efb7f0, &fwdHelper4_03efb7f0);
BOTW_EXPORT(0x03f4e2b0, &fwdHelper4_03f4e2b0);
BOTW_EXPORT(0x03fedce0, &fwdHelper4_03fedce0);
BOTW_EXPORT(0x040468a4, &fwdHelper4_040468a4);
BOTW_EXPORT(0x0406f8d8, &fwdHelper4_0406f8d8);
BOTW_EXPORT(0x0406fa0c, &fwdHelper4_0406fa0c);
BOTW_EXPORT(0x040d8b34, &fwdHelper4_040d8b34);
BOTW_EXPORT(0x041c8318, &fwdHelper4_041c8318);
BOTW_EXPORT(0x041ca370, &fwdHelper4_041ca370);
BOTW_EXPORT(0x041fbc50, &fwdHelper4_041fbc50);
BOTW_EXPORT(0x041fdb94, &fwdHelper4_041fdb94);
BOTW_EXPORT(0x041fdc3c, &fwdHelper4_041fdc3c);
BOTW_EXPORT(0x04223ad8, &fwdHelper4_04223ad8);
BOTW_EXPORT(0x04227618, &fwdHelper4_04227618);
BOTW_EXPORT(0x0423d14c, &fwdHelper4_0423d14c);
BOTW_EXPORT(0x0423d31c, &fwdHelper4_0423d31c);
BOTW_EXPORT(0x0423d4b0, &fwdHelper4_0423d4b0);
BOTW_EXPORT(0x0423de0c, &fwdHelper4_0423de0c);
BOTW_EXPORT(0x0423e19c, &fwdHelper4_0423e19c);
BOTW_EXPORT(0x0423ea98, &fwdHelper4_0423ea98);
BOTW_EXPORT(0x0423ed8c, &fwdHelper4_0423ed8c);
BOTW_EXPORT(0x0423ef00, &fwdHelper4_0423ef00);
BOTW_EXPORT(0x0423f244, &fwdHelper4_0423f244);
BOTW_EXPORT(0x0423f2a4, &fwdHelper4_0423f2a4);
BOTW_EXPORT(0x0423f304, &fwdHelper4_0423f304);
BOTW_EXPORT(0x042406f4, &fwdHelper4_042406f4);
BOTW_EXPORT(0x04240a24, &fwdHelper4_04240a24);
BOTW_EXPORT(0x04240d2c, &fwdHelper4_04240d2c);
BOTW_EXPORT(0x042725f8, &fwdHelper4_042725f8);
BOTW_EXPORT(0x04272728, &fwdHelper4_04272728);
BOTW_EXPORT(0x04275d48, &fwdHelper4_04275d48);
BOTW_EXPORT(0x04277e34, &fwdHelper4_04277e34);
BOTW_EXPORT(0x0428d830, &fwdHelper4_0428d830);
BOTW_EXPORT(0x04303164, &fwdHelper4_04303164);
BOTW_EXPORT(0x043034b0, &fwdHelper4_043034b0);
BOTW_EXPORT(0x0430351c, &fwdHelper4_0430351c);
BOTW_EXPORT(0x04306300, &fwdHelper4_04306300);
BOTW_EXPORT(0x04306994, &fwdHelper4_04306994);
BOTW_EXPORT(0x04306c04, &fwdHelper4_04306c04);
BOTW_EXPORT(0x04312a2c, &fwdHelper4_04312a2c);
