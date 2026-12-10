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
[[maybe_unused]] u32 fwdHelper2_03cea0c8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 368u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        return v0;
    }
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 16u);
    return v2;
}

[[maybe_unused]] u32 fwdHelper2_03e79604(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m4 = a0;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, 0x105baf54u, a0, 0x00000020u, a3, v2, a5, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v6 = readGuestU32(a0);
    [[maybe_unused]] u32 v7 = static_cast<u32>(v5 + 1u);
    [[maybe_unused]] u32 v8 = (v5 << 5);
    writeGuestU32((a0 + 4u), v7);
    [[maybe_unused]] u32 v9 = (v6 + v8);
    return v9;
}

[[maybe_unused]] u32 fwdHelper2_03e7c760(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v2 = (a1 * v0);
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 24u));
    [[maybe_unused]] u32 v4 = (v1 & 0x3fffffffu);
    [[maybe_unused]] u32 v5 = (v3 + v2);
    [[maybe_unused]] u32 m12 = a0;
    [[maybe_unused]] u32 m13 = v5;
    [[maybe_unused]] u32 m14 = v3;
    if (static_cast<s32>(v4) < static_cast<s32>(v5)) {
        [[maybe_unused]] u32 v6 = (v4 << 1);
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 20u);
        [[maybe_unused]] u32 m8 = v5;
        if (static_cast<s32>(v6) > static_cast<s32>(v5)) {
            m8 = v6;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 =
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, v7, m8, 0x00000004u, a4, a5, a6, v3);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 v10 = readGuestU32((a0 + 24u));
        [[maybe_unused]] u32 v11 = (v10 + v2);
        m12 = c9;
        m13 = v11;
        m14 = v10;
    }
    [[maybe_unused]] u32 v15 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 v16 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v17 = (v15 + a1);
    [[maybe_unused]] u32 v18 = (v16 & 0x3fffffffu);
    writeGuestU32((a0 + 24u), m13);
    [[maybe_unused]] u32 m25 = m12;
    [[maybe_unused]] u32 m26 = v17;
    if (static_cast<s32>(v18) < static_cast<s32>(v17)) {
        [[maybe_unused]] u32 v19 = (v18 << 1);
        [[maybe_unused]] u32 v20 = static_cast<u32>(a0 + 8u);
        [[maybe_unused]] u32 m21 = v19;
        if (static_cast<s32>(v17) > static_cast<s32>(v19)) {
            m21 = v17;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 =
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, v20, m21, 0x00000090u);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = readGuestU32((a0 + 12u));
        [[maybe_unused]] u32 v24 = (v23 + a1);
        m25 = c22;
        m26 = v24;
    }
    [[maybe_unused]] u32 v27 = static_cast<u32>(static_cast<s32>(v15) * 144);
    [[maybe_unused]] u32 v28 = readGuestU32((a0 + 8u));
    writeGuestU32((a0 + 12u), m26);
    [[maybe_unused]] u32 v29 = (v28 + v27);
    return v29;
}

[[maybe_unused]] u32 fwdHelper2_03e83820(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU8(a0, static_cast<u8>(a1));
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU8(c0, static_cast<u8>(a1));
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03e83870(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = (a2 + v0);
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
                botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m6, 0x00000004u, v0, a5, a6, v1);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        m9 = m8;
    }
    [[maybe_unused]] u32 v10 = (a1 + a2);
    [[maybe_unused]] u32 v11 = readGuestU32(a0);
    [[maybe_unused]] u32 v12 = (a1 << 2);
    [[maybe_unused]] u32 v13 = (v10 << 2);
    [[maybe_unused]] u32 v14 = (v4 << 2);
    [[maybe_unused]] u32 v15 = (v11 + v12);
    [[maybe_unused]] u32 v16 = (v13 + v11);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03f91d48u, v16, v15, v14);
#else
    [[maybe_unused]] const u32 c17 = 0u;
#endif
    [[maybe_unused]] u32 v18 = readGuestU32(a0);
    writeGuestU32((a0 + 4u), v2);
    [[maybe_unused]] u32 v19 = (v18 + v12);
    return v19;
}

[[maybe_unused]] u32 fwdHelper2_03e83aa8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = (a2 + v0);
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
                botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m6, 0x00000090u, a4, v0, a6, v1);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        m9 = m8;
    }
    [[maybe_unused]] u32 v10 = static_cast<u32>(static_cast<s32>(a1) * 144);
    [[maybe_unused]] u32 v11 = (a1 + a2);
    [[maybe_unused]] u32 v12 = static_cast<u32>(static_cast<s32>(v11) * 144);
    [[maybe_unused]] u32 v13 = readGuestU32(a0);
    [[maybe_unused]] u32 v14 = static_cast<u32>(static_cast<s32>(v4) * 144);
    [[maybe_unused]] u32 v15 = (v12 + v13);
    [[maybe_unused]] u32 v16 = (v13 + v10);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03f91d48u, v15, v16, v14);
#else
    [[maybe_unused]] const u32 c17 = 0u;
#endif
    [[maybe_unused]] u32 v18 = readGuestU32(a0);
    writeGuestU32((a0 + 4u), v2);
    [[maybe_unused]] u32 v19 = (v18 + v10);
    return v19;
}

[[maybe_unused]] u32 fwdHelper2_03e94fb0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a1);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c0, a1);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03e97368(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 36u));
    [[maybe_unused]] u32 m5 = 0x00000001u;
    [[maybe_unused]] u32 m6 = a7;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 32u));
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 28u));
        [[maybe_unused]] u32 v3 = (v1 & 0x3fffffffu);
        [[maybe_unused]] u32 m4 = 0x00000001u;
        if (static_cast<s32>(v2) >= static_cast<s32>(v3)) {
            m4 = 0x00000000u;
        }
        m5 = m4;
        m6 = v2;
    }
    [[maybe_unused]] u32 v7 = (m5 & 0x000000ffu);
    return v7;
}

[[maybe_unused]] u32 fwdHelper2_03e9746c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 36u));
    [[maybe_unused]] u32 m5 = 0x00000001u;
    [[maybe_unused]] u32 m6 = a7;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 20u));
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v3 = (v1 & 0x3fffffffu);
        [[maybe_unused]] u32 m4 = 0x00000001u;
        if (static_cast<s32>(v2) >= static_cast<s32>(v3)) {
            m4 = 0x00000000u;
        }
        m5 = m4;
        m6 = v2;
    }
    [[maybe_unused]] u32 v7 = (m5 & 0x000000ffu);
    return v7;
}

[[maybe_unused]] u32 fwdHelper2_03eafae0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU8(a0, static_cast<u8>(a1));
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU8(c0, static_cast<u8>(a1));
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03eafc28(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU8(a0, static_cast<u8>(a1));
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU8(c0, static_cast<u8>(a1));
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03eb3b94(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU8(a0, static_cast<u8>(a1));
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU8(c0, static_cast<u8>(a1));
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03edfcf8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ef84acu, v0, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 12u));
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03ef8510u, v3, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    writeGuestU32((a0 + 36u), 0x00000000u);
    writeGuestU32((a0 + 44u), 0xffffffffu);
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03eef33c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU8(a0, static_cast<u8>(a1));
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU8(c0, static_cast<u8>(a1));
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03ef9a7c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m4 = a1;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, a1, a0, 0x0000000cu, a3, v2, a5, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v6 = static_cast<u32>(static_cast<s32>(v5) * 12);
    [[maybe_unused]] u32 v7 = readGuestU32(a0);
    [[maybe_unused]] u32 v8 = static_cast<u32>(v5 + 1u);
    writeGuestU32((a0 + 4u), v8);
    [[maybe_unused]] u32 v9 = (v7 + v6);
    return v9;
}

[[maybe_unused]] u32 fwdHelper2_03f45940(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 8u), a1);
        writeGuestU32(a0, a2);
        writeGuestU32((a0 + 4u), a3);
        if (static_cast<s32>(a3) == static_cast<s32>(static_cast<u32>(-1))) {
            [[maybe_unused]] u32 m3 = 0u;
            if (static_cast<s32>(a2) != static_cast<s32>(0x00000001u)) {
                [[maybe_unused]] u32 v0 = readGuestU32((a1 + 12u));
                [[maybe_unused]] u32 v1 = static_cast<u32>(v0 - 1u);
                writeGuestU32((a0 + 4u), v1);
                m3 = v1;
            } else {
                [[maybe_unused]] u32 v2 = readGuestU32(a1);
                writeGuestU32((a0 + 4u), v2);
                m3 = v2;
            }
        }
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c4 + 8u), a1);
            writeGuestU32(c4, a2);
            writeGuestU32((c4 + 4u), a3);
            if (static_cast<s32>(a3) == static_cast<s32>(static_cast<u32>(-1))) {
                [[maybe_unused]] u32 m8 = 0u;
                if (static_cast<s32>(a2) != static_cast<s32>(0x00000001u)) {
                    [[maybe_unused]] u32 v5 = readGuestU32((a1 + 12u));
                    [[maybe_unused]] u32 v6 = static_cast<u32>(v5 - 1u);
                    writeGuestU32((c4 + 4u), v6);
                    m8 = v6;
                } else {
                    [[maybe_unused]] u32 v7 = readGuestU32(a1);
                    writeGuestU32((c4 + 4u), v7);
                    m8 = v7;
                }
            }
        }
        m9 = c4;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03f70a64(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m4 = a0;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, 0x105baf54u, a0, 0x00000010u, a3, v2, a5, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v6 = readGuestU32(a0);
    [[maybe_unused]] u32 v7 = static_cast<u32>(v5 + 1u);
    [[maybe_unused]] u32 v8 = (v5 << 4);
    writeGuestU32((a0 + 4u), v7);
    [[maybe_unused]] u32 v9 = (v6 + v8);
    return v9;
}

[[maybe_unused]] u32 fwdHelper2_03f767e8() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        m5 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(c0) != static_cast<s32>(0u)) {
            writeGuestU32(c0, 0x103fe8a4u);
            writeGuestU32((c0 + 4u), 0xffff0001u);
            m2 = c0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c1, 0x103fe8a4u);
                writeGuestU32((c1 + 4u), 0xffff0001u);
            }
            m2 = c1;
        }
        [[maybe_unused]] u32 m4 = m2;
        if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        writeGuestU32(c0, 0x103fc394u);
        m5 = c0;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03f923b8(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), a2);
        writeGuestU32(a0, a1);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 4u), a2);
            writeGuestU32(c0, a1);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03fa3430(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = a1;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a1);
        m1 = v0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0420ceb4u, m1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0420ce94u, c2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03e5bdf0u, v4, c3, 0x00000000u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 fwdHelper2_03fc2be0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m4 = a1;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, a1, a0, 0x00000010u, a3, v2, a5, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v6 = readGuestU32(a0);
    [[maybe_unused]] u32 v7 = static_cast<u32>(v5 + 1u);
    writeGuestU32((a0 + 4u), v7);
    [[maybe_unused]] u32 v8 = (v5 << 4);
    [[maybe_unused]] u32 v9 = (v6 + v8);
    return v9;
}

[[maybe_unused]] u32 fwdHelper2_03fc2e9c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m4 = a0;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, 0x105baf54u, a0, 0x00000010u, a3, v2, a5, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v6 = readGuestU32(a0);
    [[maybe_unused]] u32 v7 = static_cast<u32>(v5 + 1u);
    writeGuestU32((a0 + 4u), v7);
    [[maybe_unused]] u32 v8 = (v5 << 4);
    [[maybe_unused]] u32 v9 = (v6 + v8);
    return v9;
}

[[maybe_unused]] u32 fwdHelper2_03fc3ae0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m3 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x103ffd74u);
        writeGuestU32(a0, a1);
        writeGuestU32((a0 + 4u), v0);
        m3 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x103ffd74u);
            writeGuestU32(c1, a1);
            writeGuestU32((c1 + 4u), v2);
        }
        m3 = c1;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03fc75a8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 m1 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        m1 = a0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03fd1f50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m4 = a1;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, a1, a0, 0x00000010u, a3, v2, a5, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v6 = readGuestU32(a0);
    [[maybe_unused]] u32 v7 = static_cast<u32>(v5 + 1u);
    writeGuestU32((a0 + 4u), v7);
    [[maybe_unused]] u32 v8 = (v5 << 4);
    [[maybe_unused]] u32 v9 = (v6 + v8);
    return v9;
}

[[maybe_unused]] u32 fwdHelper2_03fd4758(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), a2);
        writeGuestU32(a0, a1);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 4u), a2);
            writeGuestU32(c0, a1);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03fd485c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000002u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 1u);
        m3 = v2;
    }
    return v1;
}

[[maybe_unused]] u32 fwdHelper2_03fd4888(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000002u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 - 1u);
        m3 = v2;
    }
    return v1;
}

[[maybe_unused]] u32 fwdHelper2_03fec044(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a0);
        [[maybe_unused]] u32 v1 = ((a2 & ~0xfffffffeu) | (((a1 << 1) | (a1 >> 31)) & 0xfffffffeu));
        [[maybe_unused]] u32 v2 = ((v0 & ~0xc0000000u) | (((v1 << 30) | (v1 >> 2)) & 0xc0000000u));
        writeGuestU32(a0, v2);
        m8 = a0;
        m9 = v1;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = a2;
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(c3);
            [[maybe_unused]] u32 v5 =
                ((a2 & ~0xfffffffeu) | (((a1 << 1) | (a1 >> 31)) & 0xfffffffeu));
            [[maybe_unused]] u32 v6 =
                ((v4 & ~0xc0000000u) | (((v5 << 30) | (v5 >> 2)) & 0xc0000000u));
            writeGuestU32(c3, v6);
            m7 = v5;
        }
        m8 = c3;
        m9 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_03fec54c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000002u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 1u);
        m3 = v2;
    }
    [[maybe_unused]] u32 v4 = static_cast<u32>(v1 + 8u);
    [[maybe_unused]] u32 v5 = (m3 << 2);
    [[maybe_unused]] u32 v6 = (v4 + v5);
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_03fec574(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000002u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 - 1u);
        m3 = v2;
    }
    [[maybe_unused]] u32 v4 = static_cast<u32>(v1 + 8u);
    [[maybe_unused]] u32 v5 = (m3 << 2);
    [[maybe_unused]] u32 v6 = (v4 + v5);
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_03fecec4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 m1 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        m1 = a0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03fecf40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m4 = a0;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, 0x105baf54u, a0, 0x00000030u, a3, v2, a5, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v6 = readGuestU32(a0);
    [[maybe_unused]] u32 v7 = static_cast<u32>(v5 + 1u);
    writeGuestU32((a0 + 4u), v7);
    [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
    [[maybe_unused]] u32 v9 = (v6 + v8);
    return v9;
}

[[maybe_unused]] u32 fwdHelper2_03fed044(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 m1 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        m1 = a0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03fed590(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03fee1b8(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_04014910(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a1);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c0, a1);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_04029718(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000002u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_0407d7d0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 232u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000004u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 504u));
        return v1;
    }
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000005u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 504u));
    return v2;
}

[[maybe_unused]] u32 fwdHelper2_0409a7c0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU8(a0, static_cast<u8>(a1));
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU8(c0, static_cast<u8>(a1));
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_040b8ee0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(a1 + 1u);
    [[maybe_unused]] u32 m3 = 0x00000200u;
    if (v1 == v0) {
        [[maybe_unused]] u32 v2 = readGuestU16(a0);
        m3 = v2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_040b9238(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_040b92b4(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_040f4c2c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a1);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c0, a1);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_040f7900(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = v0;
    [[maybe_unused]] u32 m4 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0402ad5cu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32(a0);
        m3 = c1;
        m4 = v2;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(m4 + 112u);
    writeGuestU32(a0, v5);
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_040f7bdc(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = v0;
    [[maybe_unused]] u32 m4 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0402eb10u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32(a0);
        m3 = c1;
        m4 = v2;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(m4 + 96u);
    writeGuestU32(a0, v5);
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_040f7f78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m4 = a0;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, 0x105baf54u, a0, 0x00000010u, a3, v2, a5, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v6 = readGuestU32(a0);
    [[maybe_unused]] u32 v7 = static_cast<u32>(v5 + 1u);
    writeGuestU32((a0 + 4u), v7);
    [[maybe_unused]] u32 v8 = (v5 << 4);
    [[maybe_unused]] u32 v9 = (v6 + v8);
    return v9;
}

[[maybe_unused]] u32 fwdHelper2_041bca44(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_041c9bf8(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10413304u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_041cdf8c(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9bf30u, v0, a2, 0x00000000u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 24u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03fa55bcu, c1, a1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return c1;
}

[[maybe_unused]] u32 fwdHelper2_041cef10(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a1 + 20u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 12u));
        [[maybe_unused]] u32 v2 = static_cast<u32>(v1 - 10u);
        [[maybe_unused]] u32 m4 = 0x00000000u;
        if (v2 < 0x0002u) {
            [[maybe_unused]] u32 v3 = readGuestU16((a1 + 62u));
            m4 = v3;
        }
        if (static_cast<s32>(v1) > static_cast<s32>(0x0000000au)) {
            [[maybe_unused]] u32 m5 = 0x00000000u;
            if (static_cast<s32>(v1) == static_cast<s32>(0x0000000bu)) {
                m5 = 0x00000040u;
            }
            [[maybe_unused]] u32 v6 = (m5 * a2);
            [[maybe_unused]] u32 v7 = (a1 + m4);
            [[maybe_unused]] u32 v8 = static_cast<u32>(v7 + 64u);
            [[maybe_unused]] u32 v9 = (v8 + v6);
            return v9;
        }
        [[maybe_unused]] u32 v10 = (a1 + m4);
        [[maybe_unused]] u32 v11 = (0x00000030u * a2);
        [[maybe_unused]] u32 v12 = static_cast<u32>(v10 + 64u);
        [[maybe_unused]] u32 v13 = (v12 + v11);
        return v13;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_041cef80(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a1 + 20u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 12u));
        [[maybe_unused]] u32 v2 = static_cast<u32>(v1 - 10u);
        [[maybe_unused]] u32 m4 = 0x00000000u;
        if (v2 < 0x0002u) {
            [[maybe_unused]] u32 v3 = readGuestU16((a1 + 62u));
            m4 = v3;
        }
        if (static_cast<s32>(v1) > static_cast<s32>(0x0000000au)) {
            [[maybe_unused]] u32 m5 = 0x00000040u;
            if (static_cast<s32>(v1) != static_cast<s32>(0x0000000bu)) {
                m5 = 0x00000000u;
            }
            [[maybe_unused]] u32 v6 = (m5 * a2);
            [[maybe_unused]] u32 v7 = (a1 + m4);
            [[maybe_unused]] u32 v8 = static_cast<u32>(v7 + 64u);
            [[maybe_unused]] u32 v9 = (v8 + v6);
            return v9;
        }
        [[maybe_unused]] u32 v10 = (0x00000030u * a2);
        [[maybe_unused]] u32 v11 = (a1 + m4);
        [[maybe_unused]] u32 v12 = static_cast<u32>(v11 + 64u);
        [[maybe_unused]] u32 v13 = (v12 + v10);
        return v13;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_041cfe0c(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9bf30u, v0, a2, 0x00000000u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 24u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03fa55bcu, c1, a1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return c1;
}

[[maybe_unused]] u32 fwdHelper2_041e8a40(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf50u, a0, m3, 0x00000001u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_041f8d28(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000009u)) {
        return 0x00000008u;
    }
    if (static_cast<s32>(v0) != static_cast<s32>(0x0000000au)) {
        return 0x00000004u;
    }
    return 0x00000008u;
}

[[maybe_unused]] u32 fwdHelper2_0420ce94(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m1 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        m1 = a0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_042124a8(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a1 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030beae0u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 36u), a1);
        writeGuestU32((a0 + 16u), 0x10418040u);
        writeGuestU32((a0 + 40u), a2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x042127f0u, a2);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = readGuestU32((a1 + 12u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030beae0u, c3, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c3 + 36u), a1);
            writeGuestU32((c3 + 16u), 0x10418040u);
            writeGuestU32((c3 + 40u), a2);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x042127f0u, a2);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_0421252c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 32u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030beb90u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 36u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030beb90u, v2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            if (static_cast<s32>(c3) == static_cast<s32>(0x00000000u)) {
                writeGuestU32((a0 + 24u), 0x00000000u);
                writeGuestU32((a0 + 20u), 0x00000000u);
                writeGuestU32((a0 + 28u), 0x00000000u);
            }
            m4 = c3;
        }
    } else {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 40u));
        [[maybe_unused]] u32 v6 = static_cast<u32>(v5 + 168u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030bb668u, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030beb90u, a0);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = readGuestU32((a0 + 36u));
        [[maybe_unused]] u32 m16 = 0u;
        if (static_cast<s32>(c8) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030bebbcu, v9);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x030bb69cu, v6);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            m16 = c11;
        } else {
            [[maybe_unused]] u32 v12 = readGuestU32((a0 + 28u));
            [[maybe_unused]] u32 v13 = readGuestU32((a0 + 20u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030beba0u, v9, v13, v12);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x030bb69cu, v6);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            m16 = c15;
        }
        [[maybe_unused]] u32 v17 = readGuestU32((a0 + 40u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0421285cu, v17);
#else
        [[maybe_unused]] const u32 c18 = 0u;
#endif
        writeGuestU8((a0 + 32u), static_cast<u8>(0x00000000u));
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_04212988(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 168u);
        writeGuestU32((a0 + 24u), 0x10418078u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb614u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bbd6cu, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_04212f74(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x030a949cu, a0, a1, a2, a3, a4, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 148u), a5);
        writeGuestU32((a0 + 156u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x10418284u);
        writeGuestU32((a0 + 164u), 0x00000000u);
        writeGuestU32((a0 + 152u), 0x00000000u);
        writeGuestU32((a0 + 168u), 0x00000000u);
        writeGuestU32((a0 + 160u), 0x00000000u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000acu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x030a949cu, c1, a1, a2, a3, a4, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 148u), a5);
            writeGuestU32((c1 + 156u), 0x00000000u);
            writeGuestU32((c1 + 12u), 0x10418284u);
            writeGuestU32((c1 + 164u), 0x00000000u);
            writeGuestU32((c1 + 152u), 0x00000000u);
            writeGuestU32((c1 + 168u), 0x00000000u);
            writeGuestU32((c1 + 160u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_04213678(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 152u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 156u));
    [[maybe_unused]] u32 v2 = (v0 + v1);
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (a1 >= v0) {
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (a1 < v2) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_042136a4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c3;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030bb69cu, v2);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_042136f0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x10418284u);
        writeGuestU32((a0 + 24u), 0x104181ecu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a98a8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030a96a8u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_042146a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 292u));
    [[maybe_unused]] u32 m18 = a0;
    if (static_cast<s32>(v0) >= static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a1 - 1u);
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 288u));
        [[maybe_unused]] u32 v3 = (v1 & 0x00000001u);
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 280u));
        [[maybe_unused]] u32 m6 = v4;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = (v4 + v2);
            m6 = v5;
        }
        [[maybe_unused]] u32 v7 = (v1 * v2);
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 284u));
        [[maybe_unused]] u32 v9 = (v8 - v7);
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 152u);
        [[maybe_unused]] u32 m11 = v9;
        if (v2 < v9) {
            m11 = v2;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 =
            botw::abi::call<u32>(0x04215778u, v10, m6, m11, a3, a4, a5, v7, v0);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c12;
        if (static_cast<s32>(c12) <= static_cast<s32>(0x00000000u)) {
            if (static_cast<s32>(c12) < static_cast<s32>(0x00000000u)) {
                writeGuestU32((a0 + 292u), c12);
            }
            [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 176u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030deb24u, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        [[maybe_unused]] u32 v16 = static_cast<u32>(a0 + 228u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x030deb24u, v16);
#else
        [[maybe_unused]] const u32 c17 = 0u;
#endif
        m18 = c17;
    }
    return m18;
}

[[maybe_unused]] u32 fwdHelper2_04214748(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 76u), 0x1041839cu);
        writeGuestU32((a0 + 28u), 0x104183b4u);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8f4u);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030b777cu, v0, a0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a5ab4u, v3, 0x00000000u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_042147cc(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 228u);
        writeGuestU32((a0 + 24u), 0x1041842cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030dea80u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 176u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030dea80u, v2, 0x00000002u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030bbd6cu, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_04216f7c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0421760cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0421760cu, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper2_042172e8(u32 a0, u32 a1, u32 a2) {
    writeGuestU32(0x104809e0u, a2);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x042175e8u, 0x042172d4u, 0x042172e4u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04216eccu, a1);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(a0, c1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04216fc0u, c1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m11 = 0u;
    [[maybe_unused]] u32 m12 = 0u;
    if (static_cast<s32>(c2) >= static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), c2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x042175e8u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = (c2 >> 31);
        [[maybe_unused]] u32 v5 = (v4 ^ 0x0001u);
        writeGuestU32(0x104809e0u, 0x00000000u);
        m11 = v4;
        m12 = v5;
    } else {
        [[maybe_unused]] u32 v6 = readGuestU32(a0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x04216f7cu, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x042175e8u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = (c2 >> 31);
        writeGuestU32(0x104809e0u, 0x00000000u);
        [[maybe_unused]] u32 v10 = (v9 ^ 0x0001u);
        m11 = v9;
        m12 = v10;
    }
    return m12;
}

[[maybe_unused]] u32 fwdHelper2_042183cc(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32((a0 + 584u), 0x1041a7b8u);
        writeGuestU32(a0, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000003u, 0x000000bcu, 0x0421832cu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 580u), 0x00000000u);
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000024cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 4u);
            writeGuestU32((c2 + 584u), 0x1041a7b8u);
            writeGuestU32(c2, 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 =
                botw::abi::call<u32>(0x0420cbd8u, v3, 0x00000003u, 0x000000bcu, 0x0421832cu);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c2 + 580u), 0x00000000u);
            m5 = c4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_04228508(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10422830u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_0423e6f8(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x103f40ccu);
        writeGuestU32((a0 + 8u), 0x103f4184u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_0423f820(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10424cc0u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04255690(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a1);
        [[maybe_unused]] u32 v1 = (v0 & 0x00000003u);
        writeGuestU32((a0 + 4u), v1);
        [[maybe_unused]] u32 v2 = (v0 & 0xfffffffcu);
        writeGuestU32(a0, v2);
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(a1);
            [[maybe_unused]] u32 v5 = (v4 & 0x00000003u);
            writeGuestU32((c3 + 4u), v5);
            [[maybe_unused]] u32 v6 = (v4 & 0xfffffffcu);
            writeGuestU32(c3, v6);
        }
        m7 = c3;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_04255710(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000002u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 1u);
        m3 = v2;
    }
    [[maybe_unused]] u32 v4 = static_cast<u32>(v1 + 8u);
    [[maybe_unused]] u32 v5 = (m3 << 2);
    [[maybe_unused]] u32 v6 = (v4 + v5);
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_04255f08(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU8(a0, static_cast<u8>(a1));
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU8(c0, static_cast<u8>(a1));
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] void fwdHelper2_04257480(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m2 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000002u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 1u);
        m2 = v1;
    }
    writeGuestU32((a0 + 4u), m2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_04257568(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000002u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 1u);
        m3 = v2;
    }
    return v1;
}

[[maybe_unused]] u32 fwdHelper2_04257594(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000002u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 - 1u);
        m3 = v2;
    }
    return v1;
}

[[maybe_unused]] u32 fwdHelper2_042575c0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000002u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 - 1u);
        m3 = v2;
    }
    [[maybe_unused]] u32 v4 = static_cast<u32>(v1 + 8u);
    [[maybe_unused]] u32 v5 = (m3 << 2);
    [[maybe_unused]] u32 v6 = (v4 + v5);
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_0425766c(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a1);
        [[maybe_unused]] u32 v0 = readGuestU32(a2);
        writeGuestU32((a0 + 4u), v0);
        [[maybe_unused]] u32 v1 = readGuestU32((a2 + 4u));
        writeGuestU32((a0 + 8u), v1);
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c2, a1);
            [[maybe_unused]] u32 v3 = readGuestU32(a2);
            writeGuestU32((c2 + 4u), v3);
            [[maybe_unused]] u32 v4 = readGuestU32((a2 + 4u));
            writeGuestU32((c2 + 8u), v4);
        }
        m5 = c2;
    }
    return m5;
}

[[maybe_unused]] void fwdHelper2_0425a85c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m2 = 0x00000002u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(v0 - 1u);
        m2 = v1;
    }
    writeGuestU32((a0 + 4u), m2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_0426b1b4(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_04276d60(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10431a84u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_042793e8(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x1043423cu);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04279458(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10434264u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_0428fd80(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9bf30u, v0, a2, 0x00000000u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 24u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03fa55bcu, c1, a1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return c1;
}

[[maybe_unused]] u32 fwdHelper2_04290c18(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32(a0, 0x10439d88u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_0429105c(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x1043a0a8u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04299fb4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a1);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c0, a1);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_0429a090(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a1);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c0, a1);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_042c3be8(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_042c4b18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = (v0 + a1);
    [[maybe_unused]] u32 v3 = (v1 & 0x3fffffffu);
    [[maybe_unused]] u32 m9 = a0;
    [[maybe_unused]] u32 m10 = v2;
    [[maybe_unused]] u32 m11 = a5;
    if (static_cast<s32>(v3) < static_cast<s32>(v2)) {
        [[maybe_unused]] u32 v4 = (v3 << 1);
        [[maybe_unused]] u32 m5 = v2;
        if (static_cast<s32>(v4) > static_cast<s32>(v2)) {
            m5 = v4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 =
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m5, 0x00000010u, a4, a5, v3);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v8 = (v7 + a1);
        m9 = c6;
        m10 = v8;
        m11 = v7;
    }
    [[maybe_unused]] u32 v12 = readGuestU32(a0);
    [[maybe_unused]] u32 v13 = (v0 << 4);
    writeGuestU32((a0 + 4u), m10);
    [[maybe_unused]] u32 v14 = (v12 + v13);
    return v14;
}

[[maybe_unused]] u32 fwdHelper2_042d7b98(u32 a0, u32 a1) {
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
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m3, 0x00000002u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    writeGuestU32((a0 + 4u), a1);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_042dc568(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x1040382cu);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_042dcc40(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 228u));
    [[maybe_unused]] u32 m3 = v0;
    if (static_cast<s32>(v0) < static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04044bb0u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 228u), c2);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_042def2c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 188u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 192u));
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 1u);
        [[maybe_unused]] u32 v3 = (v1 & 0x3fffffffu);
        [[maybe_unused]] u32 m10 = v2;
        [[maybe_unused]] u32 m11 = a0;
        [[maybe_unused]] u32 m12 = v0;
        if (static_cast<s32>(v3) < static_cast<s32>(v2)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 184u);
            [[maybe_unused]] u32 v5 = (v3 << 1);
            [[maybe_unused]] u32 m6 = v5;
            if (static_cast<s32>(v2) > static_cast<s32>(v5)) {
                m6 = v2;
            }
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 =
                botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, v4, m6, 0x00000070u, a4, v0, v3);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u32 v8 = readGuestU32((a0 + 188u));
            [[maybe_unused]] u32 v9 = static_cast<u32>(v8 + 1u);
            m10 = v9;
            m11 = c7;
            m12 = v8;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(static_cast<s32>(v0) * 112);
        [[maybe_unused]] u32 v14 = readGuestU32((a0 + 184u));
        writeGuestU32((a0 + 188u), m10);
        [[maybe_unused]] u32 v15 = (v14 + v13);
        return v15;
    }
    [[maybe_unused]] u32 v16 = static_cast<u32>(a0 + 32u);
    writeGuestU32((a0 + 184u), v16);
    writeGuestU32((a0 + 188u), 0x00000001u);
    writeGuestU32((a0 + 192u), 0x80000001u);
    return v16;
}

[[maybe_unused]] u32 fwdHelper2_042ec830(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = (v0 + a1);
    [[maybe_unused]] u32 v3 = (v1 & 0x3fffffffu);
    [[maybe_unused]] u32 m9 = a0;
    [[maybe_unused]] u32 m10 = v2;
    [[maybe_unused]] u32 m11 = a6;
    if (static_cast<s32>(v3) < static_cast<s32>(v2)) {
        [[maybe_unused]] u32 v4 = (v3 << 1);
        [[maybe_unused]] u32 m5 = v2;
        if (static_cast<s32>(v4) > static_cast<s32>(v2)) {
            m5 = v4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 =
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m5, 0x00000001u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v8 = (v7 + a1);
        m9 = c6;
        m10 = v8;
        m11 = v7;
    }
    [[maybe_unused]] u32 v12 = readGuestU32(a0);
    writeGuestU32((a0 + 4u), m10);
    [[maybe_unused]] u32 v13 = (v12 + v0);
    return v13;
}

[[maybe_unused]] u32 fwdHelper2_042ecab4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = (v0 + a1);
    [[maybe_unused]] u32 v3 = (v1 & 0x3fffffffu);
    [[maybe_unused]] u32 m9 = a0;
    [[maybe_unused]] u32 m10 = v2;
    [[maybe_unused]] u32 m11 = a5;
    if (static_cast<s32>(v3) < static_cast<s32>(v2)) {
        [[maybe_unused]] u32 v4 = (v3 << 1);
        [[maybe_unused]] u32 m5 = v2;
        if (static_cast<s32>(v4) > static_cast<s32>(v2)) {
            m5 = v4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 =
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m5, 0x00000002u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v8 = (v7 + a1);
        m9 = c6;
        m10 = v8;
        m11 = v7;
    }
    [[maybe_unused]] u32 v12 = readGuestU32(a0);
    [[maybe_unused]] u32 v13 = (v0 << 1);
    writeGuestU32((a0 + 4u), m10);
    [[maybe_unused]] u32 v14 = (v12 + v13);
    return v14;
}

[[maybe_unused]] u32 fwdHelper2_042ecb44(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = (v0 + a1);
    [[maybe_unused]] u32 v3 = (v1 & 0x3fffffffu);
    [[maybe_unused]] u32 m9 = a0;
    [[maybe_unused]] u32 m10 = v2;
    [[maybe_unused]] u32 m11 = a5;
    if (static_cast<s32>(v3) < static_cast<s32>(v2)) {
        [[maybe_unused]] u32 v4 = (v3 << 1);
        [[maybe_unused]] u32 m5 = v2;
        if (static_cast<s32>(v4) > static_cast<s32>(v2)) {
            m5 = v4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 =
            botw::abi::call<u32>(0x03f7657cu, 0x105baf54u, a0, m5, 0x0000000cu, a4, a5, v3);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v8 = (v7 + a1);
        m9 = c6;
        m10 = v8;
        m11 = v7;
    }
    [[maybe_unused]] u32 v12 = static_cast<u32>(static_cast<s32>(v0) * 12);
    [[maybe_unused]] u32 v13 = readGuestU32(a0);
    writeGuestU32((a0 + 4u), m10);
    [[maybe_unused]] u32 v14 = (v13 + v12);
    return v14;
}

[[maybe_unused]] u32 fwdHelper2_04303460(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU16((a0 + 4u), static_cast<u16>(0xffffffffu));
        writeGuestU16((a0 + 20u), static_cast<u16>(0xffffffffu));
        writeGuestU16((a0 + 6u), static_cast<u16>(0xffffffffu));
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04303630(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU16((a0 + 6u), static_cast<u16>(0xffffffffu));
        writeGuestU16((a0 + 4u), static_cast<u16>(0xffffffffu));
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_043036ec(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU16((a0 + 6u), static_cast<u16>(0xffffffffu));
        writeGuestU16((a0 + 4u), static_cast<u16>(0xffffffffu));
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_043037e8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m3 = a0;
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
        if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x1044506cu);
            writeGuestU32((a0 + 36u), v2);
            writeGuestU32((a0 + 24u), v2);
            writeGuestU32((a0 + 32u), v2);
            writeGuestU32((a0 + 28u), v2);
        }
        m3 = m1;
    }
    return m3;
}

[[maybe_unused]] void fwdHelper2_04308034(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU8(a1);
    [[maybe_unused]] u32 v1 = (v0 & 0x000000ffu);
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        writeGuestU32((a2 + 4u), 0x00000000u);
        writeGuestU32(a2, 0x00000000u);
        return;
    }
    writeGuestU32((a2 + 4u), 0x00000006u);
    writeGuestU32(a2, 0x00000030u);
    return;
}

[[maybe_unused]] u32 fwdHelper2_0430f45c(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x1044a6c0u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_0430ff88(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x1044afe4u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04310414(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x1044b3e0u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_043270b0(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10450ae8u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04327250(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10450c9cu);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04327690(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10452360u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_043280c4(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10452f28u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_0432b1ec(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10454628u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_0433280c(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10458310u);
        writeGuestU32((a0 + 8u), 0x10458348u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_043330b8(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x104584f0u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_043331ec(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10458618u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04333638(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x104587a8u);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_0433376c(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x104588bcu);
        m2 = m1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_04333ee0(u32 a0) {
    [[maybe_unused]] u32 m2 = a0;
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
        writeGuestU32(a0, 0x10458b78u);
        m2 = m1;
    }
    return m2;
}

} // namespace

BOTW_EXPORT(0x03cea0c8, &fwdHelper2_03cea0c8);
BOTW_EXPORT(0x03e79604, &fwdHelper2_03e79604);
BOTW_EXPORT(0x03e7c760, &fwdHelper2_03e7c760);
BOTW_EXPORT(0x03e83820, &fwdHelper2_03e83820);
BOTW_EXPORT(0x03e83870, &fwdHelper2_03e83870);
BOTW_EXPORT(0x03e83aa8, &fwdHelper2_03e83aa8);
BOTW_EXPORT(0x03e94fb0, &fwdHelper2_03e94fb0);
BOTW_EXPORT(0x03e97368, &fwdHelper2_03e97368);
BOTW_EXPORT(0x03e9746c, &fwdHelper2_03e9746c);
BOTW_EXPORT(0x03eafae0, &fwdHelper2_03eafae0);
BOTW_EXPORT(0x03eafc28, &fwdHelper2_03eafc28);
BOTW_EXPORT(0x03eb3b94, &fwdHelper2_03eb3b94);
BOTW_EXPORT(0x03edfcf8, &fwdHelper2_03edfcf8);
BOTW_EXPORT(0x03eef33c, &fwdHelper2_03eef33c);
BOTW_EXPORT(0x03ef9a7c, &fwdHelper2_03ef9a7c);
BOTW_EXPORT(0x03f45940, &fwdHelper2_03f45940);
BOTW_EXPORT(0x03f70a64, &fwdHelper2_03f70a64);
BOTW_EXPORT(0x03f767e8, &fwdHelper2_03f767e8);
BOTW_EXPORT(0x03f923b8, &fwdHelper2_03f923b8);
BOTW_EXPORT(0x03fa3430, &fwdHelper2_03fa3430);
BOTW_EXPORT(0x03fc2be0, &fwdHelper2_03fc2be0);
BOTW_EXPORT(0x03fc2e9c, &fwdHelper2_03fc2e9c);
BOTW_EXPORT(0x03fc3ae0, &fwdHelper2_03fc3ae0);
BOTW_EXPORT(0x03fc75a8, &fwdHelper2_03fc75a8);
BOTW_EXPORT(0x03fd1f50, &fwdHelper2_03fd1f50);
BOTW_EXPORT(0x03fd4758, &fwdHelper2_03fd4758);
BOTW_EXPORT(0x03fd485c, &fwdHelper2_03fd485c);
BOTW_EXPORT(0x03fd4888, &fwdHelper2_03fd4888);
BOTW_EXPORT(0x03fec044, &fwdHelper2_03fec044);
BOTW_EXPORT(0x03fec54c, &fwdHelper2_03fec54c);
BOTW_EXPORT(0x03fec574, &fwdHelper2_03fec574);
BOTW_EXPORT(0x03fecec4, &fwdHelper2_03fecec4);
BOTW_EXPORT(0x03fecf40, &fwdHelper2_03fecf40);
BOTW_EXPORT(0x03fed044, &fwdHelper2_03fed044);
BOTW_EXPORT(0x03fed590, &fwdHelper2_03fed590);
BOTW_EXPORT(0x03fee1b8, &fwdHelper2_03fee1b8);
BOTW_EXPORT(0x04014910, &fwdHelper2_04014910);
BOTW_EXPORT(0x04029718, &fwdHelper2_04029718);
BOTW_EXPORT(0x0407d7d0, &fwdHelper2_0407d7d0);
BOTW_EXPORT(0x0409a7c0, &fwdHelper2_0409a7c0);
BOTW_EXPORT(0x040b8ee0, &fwdHelper2_040b8ee0);
BOTW_EXPORT(0x040b9238, &fwdHelper2_040b9238);
BOTW_EXPORT(0x040b92b4, &fwdHelper2_040b92b4);
BOTW_EXPORT(0x040f4c2c, &fwdHelper2_040f4c2c);
BOTW_EXPORT(0x040f7900, &fwdHelper2_040f7900);
BOTW_EXPORT(0x040f7bdc, &fwdHelper2_040f7bdc);
BOTW_EXPORT(0x040f7f78, &fwdHelper2_040f7f78);
BOTW_EXPORT(0x041bca44, &fwdHelper2_041bca44);
BOTW_EXPORT(0x041c9bf8, &fwdHelper2_041c9bf8);
BOTW_EXPORT(0x041cdf8c, &fwdHelper2_041cdf8c);
BOTW_EXPORT(0x041cef10, &fwdHelper2_041cef10);
BOTW_EXPORT(0x041cef80, &fwdHelper2_041cef80);
BOTW_EXPORT(0x041cfe0c, &fwdHelper2_041cfe0c);
BOTW_EXPORT(0x041e8a40, &fwdHelper2_041e8a40);
BOTW_EXPORT(0x041f8d28, &fwdHelper2_041f8d28);
BOTW_EXPORT(0x0420ce94, &fwdHelper2_0420ce94);
BOTW_EXPORT(0x042124a8, &fwdHelper2_042124a8);
BOTW_EXPORT(0x0421252c, &fwdHelper2_0421252c);
BOTW_EXPORT(0x04212988, &fwdHelper2_04212988);
BOTW_EXPORT(0x04212f74, &fwdHelper2_04212f74);
BOTW_EXPORT(0x04213678, &fwdHelper2_04213678);
BOTW_EXPORT(0x042136a4, &fwdHelper2_042136a4);
BOTW_EXPORT(0x042136f0, &fwdHelper2_042136f0);
BOTW_EXPORT(0x042146a8, &fwdHelper2_042146a8);
BOTW_EXPORT(0x04214748, &fwdHelper2_04214748);
BOTW_EXPORT(0x042147cc, &fwdHelper2_042147cc);
BOTW_EXPORT(0x04216f7c, &fwdHelper2_04216f7c);
BOTW_EXPORT(0x042172e8, &fwdHelper2_042172e8);
BOTW_EXPORT(0x042183cc, &fwdHelper2_042183cc);
BOTW_EXPORT(0x04228508, &fwdHelper2_04228508);
BOTW_EXPORT(0x0423e6f8, &fwdHelper2_0423e6f8);
BOTW_EXPORT(0x0423f820, &fwdHelper2_0423f820);
BOTW_EXPORT(0x04255690, &fwdHelper2_04255690);
BOTW_EXPORT(0x04255710, &fwdHelper2_04255710);
BOTW_EXPORT(0x04255f08, &fwdHelper2_04255f08);
BOTW_EXPORT(0x04257480, &fwdHelper2_04257480);
BOTW_EXPORT(0x04257568, &fwdHelper2_04257568);
BOTW_EXPORT(0x04257594, &fwdHelper2_04257594);
BOTW_EXPORT(0x042575c0, &fwdHelper2_042575c0);
BOTW_EXPORT(0x0425766c, &fwdHelper2_0425766c);
BOTW_EXPORT(0x0425a85c, &fwdHelper2_0425a85c);
BOTW_EXPORT(0x0426b1b4, &fwdHelper2_0426b1b4);
BOTW_EXPORT(0x04276d60, &fwdHelper2_04276d60);
BOTW_EXPORT(0x042793e8, &fwdHelper2_042793e8);
BOTW_EXPORT(0x04279458, &fwdHelper2_04279458);
BOTW_EXPORT(0x0428fd80, &fwdHelper2_0428fd80);
BOTW_EXPORT(0x04290c18, &fwdHelper2_04290c18);
BOTW_EXPORT(0x0429105c, &fwdHelper2_0429105c);
BOTW_EXPORT(0x04299fb4, &fwdHelper2_04299fb4);
BOTW_EXPORT(0x0429a090, &fwdHelper2_0429a090);
BOTW_EXPORT(0x042c3be8, &fwdHelper2_042c3be8);
BOTW_EXPORT(0x042c4b18, &fwdHelper2_042c4b18);
BOTW_EXPORT(0x042d7b98, &fwdHelper2_042d7b98);
BOTW_EXPORT(0x042dc568, &fwdHelper2_042dc568);
BOTW_EXPORT(0x042dcc40, &fwdHelper2_042dcc40);
BOTW_EXPORT(0x042def2c, &fwdHelper2_042def2c);
BOTW_EXPORT(0x042ec830, &fwdHelper2_042ec830);
BOTW_EXPORT(0x042ecab4, &fwdHelper2_042ecab4);
BOTW_EXPORT(0x042ecb44, &fwdHelper2_042ecb44);
BOTW_EXPORT(0x04303460, &fwdHelper2_04303460);
BOTW_EXPORT(0x04303630, &fwdHelper2_04303630);
BOTW_EXPORT(0x043036ec, &fwdHelper2_043036ec);
BOTW_EXPORT(0x043037e8, &fwdHelper2_043037e8);
BOTW_EXPORT(0x04308034, &fwdHelper2_04308034);
BOTW_EXPORT(0x0430f45c, &fwdHelper2_0430f45c);
BOTW_EXPORT(0x0430ff88, &fwdHelper2_0430ff88);
BOTW_EXPORT(0x04310414, &fwdHelper2_04310414);
BOTW_EXPORT(0x043270b0, &fwdHelper2_043270b0);
BOTW_EXPORT(0x04327250, &fwdHelper2_04327250);
BOTW_EXPORT(0x04327690, &fwdHelper2_04327690);
BOTW_EXPORT(0x043280c4, &fwdHelper2_043280c4);
BOTW_EXPORT(0x0432b1ec, &fwdHelper2_0432b1ec);
BOTW_EXPORT(0x0433280c, &fwdHelper2_0433280c);
BOTW_EXPORT(0x043330b8, &fwdHelper2_043330b8);
BOTW_EXPORT(0x043331ec, &fwdHelper2_043331ec);
BOTW_EXPORT(0x04333638, &fwdHelper2_04333638);
BOTW_EXPORT(0x0433376c, &fwdHelper2_0433376c);
BOTW_EXPORT(0x04333ee0, &fwdHelper2_04333ee0);
