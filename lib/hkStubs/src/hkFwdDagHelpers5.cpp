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

[[maybe_unused]] u32 fwdHelper5_03e60c50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (((v0 << 1) | (v0 >> 31)) & 0x7ffffffeu);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03ee78fc(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 48u), 0xffffffffu);
        writeGuestU32((a0 + 68u), 0x00000000u);
        writeGuestU32((a0 + 60u), 0xffffffffu);
        writeGuestU32((a0 + 64u), 0x00000000u);
        writeGuestU32((a0 + 52u), 0xffffffffu);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000004cu);
        writeGuestU32((a0 + 56u), 0xffffffffu);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU8(v0, static_cast<u8>(0x00000003u));
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c1, static_cast<u8>(0x00000003u));
            }
            m2 = c1;
        }
        writeGuestU16((a0 + 74u), static_cast<u16>(0xffffbf80u));
        writeGuestU16((a0 + 72u), static_cast<u16>(0xffffbf80u));
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000050u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            writeGuestU32((c3 + 48u), 0xffffffffu);
            writeGuestU32((c3 + 68u), 0x00000000u);
            writeGuestU32((c3 + 60u), 0xffffffffu);
            writeGuestU32((c3 + 64u), 0x00000000u);
            writeGuestU32((c3 + 52u), 0xffffffffu);
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x0000004cu);
            writeGuestU32((c3 + 56u), 0xffffffffu);
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
                writeGuestU8(v4, static_cast<u8>(0x00000003u));
                m6 = v4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c5, static_cast<u8>(0x00000003u));
                }
                m6 = c5;
            }
            writeGuestU16((c3 + 74u), static_cast<u16>(0xffffbf80u));
            writeGuestU16((c3 + 72u), static_cast<u16>(0xffffbf80u));
            m7 = m6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03f0dae4(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f0b8acu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 =
        static_cast<u32>(static_cast<s32>(static_cast<s16>(readGuestU16((c0 + 12u)))));
    [[maybe_unused]] u32 m6 = v1;
    [[maybe_unused]] u32 m7 = 0xffffffffu;
    if (static_cast<s32>(v1) != static_cast<s32>(static_cast<u32>(-1))) {
        [[maybe_unused]] u32 v2 = readGuestU32(a0);
        [[maybe_unused]] u32 v3 = (v1 << 4);
        [[maybe_unused]] u32 v4 = (v2 + v3);
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 8u));
        m6 = v3;
        m7 = v5;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03f4a52c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 160u));
    [[maybe_unused]] u32 v1 = readGuestU32(v0);
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((v0 + 12u));
        [[maybe_unused]] u32 v3 = readGuestU32((v0 + 8u));
        [[maybe_unused]] u32 m4 = 0x00000000u;
        if (static_cast<s32>(v2) >= static_cast<s32>(v3)) {
            m4 = 0x00000001u;
        }
        m5 = m4;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 =
        botw::abi::call<u32>(0x03f41850u, v0, a1, a2, a3, a4, a5, a6, v1);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    [[maybe_unused]] u32 v7 = (m5 ^ 0x0001u);
    [[maybe_unused]] u32 v8 = (v7 & 0x000000ffu);
    return v8;
}

[[maybe_unused]] u32 fwdHelper5_03f4e968(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m5 = v1;
    [[maybe_unused]] u32 m6 = a0;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, 0x105baf50u, a0, 0x00000030u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 4u));
        m5 = v4;
        m6 = c3;
    }
    [[maybe_unused]] u32 v7 = static_cast<u32>(static_cast<s32>(m5) * 48);
    [[maybe_unused]] u32 v8 = readGuestU32(a0);
    [[maybe_unused]] u32 v9 = (v8 + v7);
    [[maybe_unused]] u32 m17 = v7;
    [[maybe_unused]] u32 m18 = m6;
    [[maybe_unused]] u32 m19 = v8;
    if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v10 = static_cast<u32>(v9 + 0x00000004u);
        [[maybe_unused]] u32 m12 = m6;
        if (static_cast<s32>(v10) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            m12 = c11;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(v9 + 0x00000005u);
        [[maybe_unused]] u32 m15 = m12;
        if (static_cast<s32>(v13) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        writeGuestU32(v9, 0xfffffffeu);
        writeGuestU8((v9 + 4u), static_cast<u8>(0xffffffffu));
        writeGuestU8((v9 + 6u), static_cast<u8>(0x00000000u));
        writeGuestU8((v9 + 7u), static_cast<u8>(0x00000000u));
        writeGuestU8((v9 + 5u), static_cast<u8>(0x00000000u));
        writeGuestU8((v9 + 8u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v16 = readGuestU32(a0);
        m17 = 0x00000000u;
        m18 = m15;
        m19 = v16;
    }
    [[maybe_unused]] u32 v20 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v21 = static_cast<u32>(static_cast<s32>(v20) * 48);
    [[maybe_unused]] u32 v22 = static_cast<u32>(v20 + 1u);
    writeGuestU32((a0 + 4u), v22);
    [[maybe_unused]] u32 v23 = (m19 + v21);
    return v23;
}

[[maybe_unused]] u32 fwdHelper5_03f772b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m9 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m8 = a0;
            if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
                [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
                writeGuestU32((a0 + 4u), 0x00000000u);
                [[maybe_unused]] u32 m7 = a0;
                if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                    [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                    [[maybe_unused]] u32 v4 = readGuestU32(a0);
                    [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 =
                        botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, a6, v0);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    m7 = c6;
                }
                writeGuestU32(a0, 0x00000000u);
                writeGuestU32((a0 + 8u), 0x80000000u);
                m8 = m7;
            }
            m9 = m8;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_03f7733c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, a6, v0);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03f773b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, a6, v0);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03f77434(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03f77500(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m9 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m8 = a0;
            if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
                [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
                writeGuestU32((a0 + 4u), 0x00000000u);
                [[maybe_unused]] u32 m7 = a0;
                if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                    [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                    [[maybe_unused]] u32 v4 = readGuestU32(a0);
                    [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 =
                        botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, a6, v0);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    m7 = c6;
                }
                writeGuestU32(a0, 0x00000000u);
                writeGuestU32((a0 + 8u), 0x80000000u);
                m8 = m7;
            }
            m9 = m8;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_03f77584(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03f91d80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 36u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a0, a3, a2, a3, a4, a5, a6, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m6 = c2;
    if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v3 = readGuestU32(a3);
        [[maybe_unused]] u32 m4 = v3;
        if (static_cast<s32>(a2) < static_cast<s32>(v3)) {
            m4 = a2;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03f91d20u, c2, a1, m4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    [[maybe_unused]] u32 v7 = readGuestU32(a0);
    [[maybe_unused]] u32 v8 = readGuestU32((v7 + 44u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(v8, a0);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper5_03fa0da4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32(a1);
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 60u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a1, a0, a2, a3, a4, a5, v1, v0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c2;
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32(a2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f787e0u, c2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = readGuestU32((v3 + 52u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, a2, c4);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03fafc34(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03fafcb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03fafdac(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m10 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m9 = a0;
            if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
                [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
                writeGuestU32((a0 + 4u), 0x00000000u);
                [[maybe_unused]] u32 m8 = a0;
                if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                    [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                    [[maybe_unused]] u32 v4 = (v0 & 0x3fffffffu);
                    [[maybe_unused]] u32 v5 = readGuestU32(a0);
                    [[maybe_unused]] u32 v6 = static_cast<u32>(static_cast<s32>(v4) * 6);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c7 =
                        botw::abi::call<u32>(v3, 0x105baf54u, v5, v6, a3, a4, a5, v2, v4);
#else
                    [[maybe_unused]] const u32 c7 = 0u;
#endif
                    m8 = c7;
                }
                writeGuestU32(a0, 0x00000000u);
                writeGuestU32((a0 + 8u), 0x80000000u);
                m9 = m8;
            }
            m10 = m9;
        }
        m11 = m10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_03fafe34(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m7 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
            [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
            [[maybe_unused]] u32 v4 = readGuestU32(a0);
            [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 8u), 0x80000000u);
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03fafea8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m7 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
            [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
            [[maybe_unused]] u32 v4 = readGuestU32(a0);
            [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 8u), 0x80000000u);
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03faff1c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
            [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
            [[maybe_unused]] u32 v4 = (v0 & 0x3fffffffu);
            [[maybe_unused]] u32 v5 = readGuestU32(a0);
            [[maybe_unused]] u32 v6 = static_cast<u32>(static_cast<s32>(v4) * 5);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 =
                botw::abi::call<u32>(v3, 0x105baf54u, v5, v6, a3, a4, a5, v2, v4);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 8u), 0x80000000u);
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03fb046c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03fb04e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03fb05e4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m9 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m8 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = (v0 & 0x3fffffffu);
                [[maybe_unused]] u32 v5 = readGuestU32(a0);
                [[maybe_unused]] u32 v6 = static_cast<u32>(static_cast<s32>(v4) * 6);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v5, v6, a3, a4, a5, v2, v4);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                m8 = c7;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m9 = m8;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_03fb0664(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m7 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
            [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
            [[maybe_unused]] u32 v4 = readGuestU32(a0);
            [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 8u), 0x80000000u);
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03fb0750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
            [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
            [[maybe_unused]] u32 v4 = (v0 & 0x3fffffffu);
            [[maybe_unused]] u32 v5 = readGuestU32(a0);
            [[maybe_unused]] u32 v6 = static_cast<u32>(static_cast<s32>(v4) * 6);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 =
                botw::abi::call<u32>(v3, 0x105baf54u, v5, v6, a3, a4, a5, v2, v4);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 8u), 0x80000000u);
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03fb07c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m7 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
            [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
            [[maybe_unused]] u32 v4 = readGuestU32(a0);
            [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 8u), 0x80000000u);
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03fd1df8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
    writeGuestU32((a0 + 4u), 0x00000000u);
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32(a1);
        [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
        [[maybe_unused]] u32 v4 = readGuestU32(a0);
        [[maybe_unused]] u32 v5 = (v0 << 4);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v3, a1, v4, v5, a3, a4, a5, a6, v1);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    writeGuestU32(a0, 0x00000000u);
    writeGuestU32((a0 + 8u), 0x80000000u);
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03fecfc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m5 = a0;
    [[maybe_unused]] u32 m6 = v1;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, 0x105baf54u, a0, 0x00000004u, a3, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 4u));
        m5 = c3;
        m6 = v4;
    }
    [[maybe_unused]] u32 v7 = readGuestU32(a0);
    [[maybe_unused]] u32 v8 = (m6 << 2);
    [[maybe_unused]] u32 v9 = (v7 + v8);
    [[maybe_unused]] u32 m12 = m6;
    if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v10 = readGuestU32(a1);
        writeGuestU32(v9, v10);
        [[maybe_unused]] u32 v11 = readGuestU32((a0 + 4u));
        m12 = v11;
    }
    [[maybe_unused]] u32 v13 = static_cast<u32>(m12 + 1u);
    writeGuestU32((a0 + 4u), v13);
    return m5;
}

[[maybe_unused]] u32 fwdHelper5_03fed2d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 & 0x3fffffffu);
    [[maybe_unused]] u32 m5 = a0;
    [[maybe_unused]] u32 m6 = v1;
    if (v1 == v2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03f76650u, 0x105baf54u, a0, 0x00000008u, a3, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 4u));
        m5 = c3;
        m6 = v4;
    }
    [[maybe_unused]] u32 v7 = readGuestU32(a0);
    [[maybe_unused]] u32 v8 = (m6 << 3);
    [[maybe_unused]] u32 v9 = (v7 + v8);
    [[maybe_unused]] u32 m13 = m6;
    if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v10 = readGuestU32(a1);
        writeGuestU32(v9, v10);
        [[maybe_unused]] u32 v11 = readGuestU32((a1 + 4u));
        writeGuestU32((v9 + 4u), v11);
        [[maybe_unused]] u32 v12 = readGuestU32((a0 + 4u));
        m13 = v12;
    }
    [[maybe_unused]] u32 v14 = static_cast<u32>(m13 + 1u);
    writeGuestU32((a0 + 4u), v14);
    return m5;
}

[[maybe_unused]] u32 fwdHelper5_03ff5ee0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x04046730u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04001010u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04037f8cu, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
    writeU8(stackBuf.ptr()->data() + 8u, static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0401a7f4u, a0, v3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x04004710u, a0);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0403692cu, a0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x040098ecu, a0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0403729cu, a0);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x04002b94u, a0);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0404edd4u, a0);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x04009044u, a0);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
    [[maybe_unused]] u8* v12 = stackBuf.ptr()->data() + 9u;
    writeU8(stackBuf.ptr()->data() + 9u, static_cast<u8>(0x00000001u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0401a7f4u, a0, v12);
#else
    [[maybe_unused]] const u32 c13 = 0u;
#endif
    [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 10u;
    writeU8(stackBuf.ptr()->data() + 10u, static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0401a7f4u, a0, v14);
#else
    [[maybe_unused]] const u32 c15 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x04043d18u, a0);
#else
    [[maybe_unused]] const u32 c16 = 0u;
#endif
    [[maybe_unused]] u8* v17 = stackBuf.ptr()->data() + 11u;
    writeU8(stackBuf.ptr()->data() + 11u, static_cast<u8>(0x00000001u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0401a7f4u, a0, v17);
#else
    [[maybe_unused]] const u32 c18 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x04033db0u, a0);
#else
    [[maybe_unused]] const u32 c19 = 0u;
#endif
    [[maybe_unused]] u8* v20 = stackBuf.ptr()->data() + 12u;
    writeU8(stackBuf.ptr()->data() + 12u, static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0401a7f4u, a0, v20);
#else
    [[maybe_unused]] const u32 c21 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x04011824u, a0);
#else
    [[maybe_unused]] const u32 c22 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x040144ccu, a0);
#else
    [[maybe_unused]] const u32 c23 = 0u;
#endif
    [[maybe_unused]] u8* v24 = stackBuf.ptr()->data() + 13u;
    writeU8(stackBuf.ptr()->data() + 13u, static_cast<u8>(0x00000001u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x0401a7f4u, a0, v24);
#else
    [[maybe_unused]] const u32 c25 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c26 = botw::abi::call<u32>(0x0401d2a8u, a0);
#else
    [[maybe_unused]] const u32 c26 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x04020a1cu, a0);
#else
    [[maybe_unused]] const u32 c27 = 0u;
#endif
    [[maybe_unused]] u32 v28 = readGuestU32(0x1048002cu);
    [[maybe_unused]] u32 m30 = c27;
    if (static_cast<s32>(v28) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(v28, a0);
#else
        [[maybe_unused]] const u32 c29 = 0u;
#endif
        m30 = c29;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c31 = botw::abi::call<u32>(0x0404fb30u, a0);
#else
    [[maybe_unused]] const u32 c31 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c32 = botw::abi::call<u32>(0x0403d3c0u, a0);
#else
    [[maybe_unused]] const u32 c32 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c33 = botw::abi::call<u32>(0x040402c8u, a0);
#else
    [[maybe_unused]] const u32 c33 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c34 =
        botw::abi::call<u32>(0x0403ed1cu, a0, 0x00000017u, 0x00000017u);
#else
    [[maybe_unused]] const u32 c34 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c35 = botw::abi::call<u32>(0x0404011cu, a0);
#else
    [[maybe_unused]] const u32 c35 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c36 = botw::abi::call<u32>(0x03ff6650u, a0);
#else
    [[maybe_unused]] const u32 c36 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c37 = botw::abi::call<u32>(0x03ff70dcu, a0);
#else
    [[maybe_unused]] const u32 c37 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c38 = botw::abi::call<u32>(0x0404c8acu, a0);
#else
    [[maybe_unused]] const u32 c38 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c39 = botw::abi::call<u32>(0x0404a088u, a0);
#else
    [[maybe_unused]] const u32 c39 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c40 = botw::abi::call<u32>(0x0404d5c8u, a0);
#else
    [[maybe_unused]] const u32 c40 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c41 = botw::abi::call<u32>(0x04047534u, a0);
#else
    [[maybe_unused]] const u32 c41 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c42 = botw::abi::call<u32>(0x0400bf5cu, a0);
#else
    [[maybe_unused]] const u32 c42 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c43 = botw::abi::call<u32>(0x0400ea24u, a0);
#else
    [[maybe_unused]] const u32 c43 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c44 = botw::abi::call<u32>(0x040113fcu, a0);
#else
    [[maybe_unused]] const u32 c44 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c45 = botw::abi::call<u32>(0x0403a1c4u, a0);
#else
    [[maybe_unused]] const u32 c45 = 0u;
#endif
    return c45;
}

[[maybe_unused]] u32 fwdHelper5_0401dfd4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 132u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 48u);
    [[maybe_unused]] u32 m12 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 128u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x04052c44u, v2, v3, v1, a1);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = readGuestU32(a0);
        [[maybe_unused]] u32 v6 = readGuestU32((v5 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v6, a0, 0x00000003u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m12 = c7;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x041196dcu, v2, v1, a1, a1);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = readGuestU32(a0);
        [[maybe_unused]] u32 v10 = readGuestU32((v9 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(v10, a0, 0x00000003u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        m12 = c11;
    }
    return m12;
}

[[maybe_unused]] u32 fwdHelper5_04080d08(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 92u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 88u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 12u));
    writeU16(stackBuf.ptr()->data() + 8u, static_cast<u16>(0x0000ffffu));
    writeU32(stackBuf.ptr()->data() + 32u, a1);
    [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x040a2c28u, v2, v3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 v5 = readGuestU16((v1 + 516u));
    [[maybe_unused]] u32 m8 = c4;
    if (static_cast<s32>(v5) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x040763a8u, v1, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    [[maybe_unused]] u32 v9 = readGuestU16((v0 + 516u));
    [[maybe_unused]] u32 m12 = m8;
    if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u8* v10 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x040763a8u, v0, v10);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        m12 = c11;
    }
    return m12;
}

[[maybe_unused]] u32 fwdHelper5_041c5d64(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    if (static_cast<s32>(a1) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((v0 + 20u));
        [[maybe_unused]] u32 v2 = (v1 & 0xfffffffeu);
        [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 20u);
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 =
                botw::abi::call<u32>(0x041cb9d0u, v0, a1, a2, a3, a4, a5, a6, v2);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            return c4;
        }
        [[maybe_unused]] u32 v5 = readGuestU32(v3);
        [[maybe_unused]] u32 v6 = (v5 & 0xfffffffeu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 =
            botw::abi::call<u32>(0x03f99f74u, v6, a1, a2, a3, a4, a5, a6, v2);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 24u));
        if (static_cast<s32>(c7) == static_cast<s32>(0x00000000u)) {
            return v8;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x041cb9d0u, v8);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        return c9;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_04214a10(u32 a0) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m4 = 0u;
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b70fcu, a0);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            writeGuestU8((a0 + 20u), static_cast<u8>(0x00000000u));
            writeGuestU32(a0, 0x1027a4c4u);
            m4 = c0;
            m5 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            [[maybe_unused]] u32 m3 = c1;
            if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b70fcu, c1);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                writeGuestU8((c1 + 20u), static_cast<u8>(0x00000000u));
                writeGuestU32(c1, 0x1027a4c4u);
                m3 = c2;
            }
            m4 = m3;
            m5 = c1;
        }
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x00000024u);
        writeGuestU32(a0, 0x104185a4u);
        [[maybe_unused]] u32 m8 = 0u;
        if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
            writeGuestU32((v6 + 4u), 0x00000000u);
            writeGuestU32(v6, 0x00000000u);
            m8 = v6;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c7 + 4u), 0x00000000u);
                writeGuestU32(c7, 0x00000000u);
            }
            m8 = c7;
        }
        writeGuestU32((a0 + 48u), 0x00000000u);
        writeGuestU32((a0 + 44u), 0x00000000u);
        m20 = m8;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000034u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m14 = 0u;
            [[maybe_unused]] u32 m15 = 0u;
            if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030b70fcu, c9);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                writeGuestU8((c9 + 20u), static_cast<u8>(0x00000000u));
                writeGuestU32(c9, 0x1027a4c4u);
                m14 = c10;
                m15 = c9;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                [[maybe_unused]] u32 m13 = c11;
                if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030b70fcu, c11);
#else
                    [[maybe_unused]] const u32 c12 = 0u;
#endif
                    writeGuestU8((c11 + 20u), static_cast<u8>(0x00000000u));
                    writeGuestU32(c11, 0x1027a4c4u);
                    m13 = c12;
                }
                m14 = m13;
                m15 = c11;
            }
            writeGuestU32((c9 + 28u), 0x00000000u);
            writeGuestU32((c9 + 32u), 0x00000000u);
            writeGuestU32((c9 + 24u), 0x00000000u);
            [[maybe_unused]] u32 v16 = static_cast<u32>(c9 + 0x00000024u);
            writeGuestU32(c9, 0x104185a4u);
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(v16) != static_cast<s32>(0u)) {
                writeGuestU32((v16 + 4u), 0x00000000u);
                writeGuestU32(v16, 0x00000000u);
                m18 = v16;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c17 = 0u;
#endif
                if (static_cast<s32>(c17) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c17 + 4u), 0x00000000u);
                    writeGuestU32(c17, 0x00000000u);
                }
                m18 = c17;
            }
            writeGuestU32((c9 + 48u), 0x00000000u);
            writeGuestU32((c9 + 44u), 0x00000000u);
            m19 = m18;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_04214b28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 68u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a0, a1, a2, a3, a4, a5, a6, v0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) >= static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v3 = readGuestU32(a0);
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 60u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, a0, c2);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        return c5;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_04216774(u32 a0) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU32(a0, 0x10418748u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000014u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        [[maybe_unused]] u32 m7 = 0u;
        [[maybe_unused]] u32 m8 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m2 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
                writeGuestU32((v0 + 4u), v0);
                writeGuestU32((v0 + 8u), 0x00000000u);
                writeGuestU32(v0, v0);
                m2 = v0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c1 = 0u;
#endif
                if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c1 + 4u), c1);
                    writeGuestU32((c1 + 8u), 0x00000000u);
                    writeGuestU32(c1, c1);
                }
                m2 = c1;
            }
            writeGuestU32((v0 + 12u), 0xffffffffu);
            m7 = m2;
            m8 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 m6 = c3;
            if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m5 = 0u;
                if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
                    writeGuestU32((c3 + 4u), c3);
                    writeGuestU32((c3 + 8u), 0x00000000u);
                    writeGuestU32(c3, c3);
                    m5 = c3;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c4 = 0u;
#endif
                    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c4 + 4u), c4);
                        writeGuestU32((c4 + 8u), 0x00000000u);
                        writeGuestU32(c4, c4);
                    }
                    m5 = c4;
                }
                writeGuestU32((c3 + 12u), 0xffffffffu);
                m6 = m5;
            }
            m7 = m6;
            m8 = c3;
        }
        writeGuestU32((a0 + 32u), 0x00000004u);
        m20 = m7;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            writeGuestU32((c9 + 4u), 0x00000000u);
            writeGuestU32(c9, 0x10418748u);
            writeGuestU32((c9 + 12u), 0x00000000u);
            writeGuestU32((c9 + 16u), 0x00000000u);
            [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 0x00000014u);
            writeGuestU32((c9 + 8u), 0x00000000u);
            [[maybe_unused]] u32 m17 = 0u;
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m12 = 0u;
                if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
                    writeGuestU32((v10 + 4u), v10);
                    writeGuestU32((v10 + 8u), 0x00000000u);
                    writeGuestU32(v10, v10);
                    m12 = v10;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c11 = 0u;
#endif
                    if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c11 + 4u), c11);
                        writeGuestU32((c11 + 8u), 0x00000000u);
                        writeGuestU32(c11, c11);
                    }
                    m12 = c11;
                }
                writeGuestU32((v10 + 12u), 0xffffffffu);
                m17 = m12;
                m18 = v10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c13 = 0u;
#endif
                [[maybe_unused]] u32 m16 = c13;
                if (static_cast<s32>(c13) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m15 = 0u;
                    if (static_cast<s32>(c13) != static_cast<s32>(0u)) {
                        writeGuestU32((c13 + 4u), c13);
                        writeGuestU32((c13 + 8u), 0x00000000u);
                        writeGuestU32(c13, c13);
                        m15 = c13;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c14 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c14 = 0u;
#endif
                        if (static_cast<s32>(c14) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c14 + 4u), c14);
                            writeGuestU32((c14 + 8u), 0x00000000u);
                            writeGuestU32(c14, c14);
                        }
                        m15 = c14;
                    }
                    writeGuestU32((c13 + 12u), 0xffffffffu);
                    m16 = m15;
                }
                m17 = m16;
                m18 = c13;
            }
            writeGuestU32((c9 + 32u), 0x00000004u);
            m19 = m17;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_04216a28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x104187c8u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU8((a0 + 32u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU32(a0, 0x104187ccu);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000024u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 20u), v0);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32(v1, 0x10263a00u);
            writeGuestU32((v1 + 4u), 0x10263910u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0308e578u, 0x00000008u, a1, a2, a3, a4, a5, a6, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c2, 0x10263a00u);
                writeGuestU32((c2 + 4u), 0x10263910u);
            }
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x0000002cu);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU32(v4, 0x10263a00u);
            writeGuestU32((v4 + 4u), 0x10263910u);
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c5, 0x10263a00u);
                writeGuestU32((c5 + 4u), 0x10263910u);
            }
            m6 = c5;
        }
        writeGuestU32((a0 + 56u), 0x00000000u);
        writeGuestU32((a0 + 52u), 0x00000000u);
        writeGuestU8((a0 + 60u), static_cast<u8>(0x00000000u));
        m16 = m6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v8 = readGuestU32(0x104187c8u);
            writeGuestU32((c7 + 24u), 0x00000000u);
            writeGuestU32((c7 + 28u), 0x00000000u);
            writeGuestU32((c7 + 16u), 0x00000000u);
            writeGuestU8((c7 + 32u), static_cast<u8>(0x00000001u));
            writeGuestU32((c7 + 8u), 0x00000000u);
            writeGuestU32((c7 + 4u), 0x00000000u);
            writeGuestU32(c7, 0x104187ccu);
            [[maybe_unused]] u32 v9 = static_cast<u32>(c7 + 0x00000024u);
            writeGuestU32((c7 + 12u), 0x00000000u);
            writeGuestU32((c7 + 20u), v8);
            [[maybe_unused]] u32 m11 = 0u;
            if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
                writeGuestU32(v9, 0x10263a00u);
                writeGuestU32((v9 + 4u), 0x10263910u);
                m11 = v9;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c10, 0x10263a00u);
                    writeGuestU32((c10 + 4u), 0x10263910u);
                }
                m11 = c10;
            }
            [[maybe_unused]] u32 v12 = static_cast<u32>(c7 + 0x0000002cu);
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                writeGuestU32(v12, 0x10263a00u);
                writeGuestU32((v12 + 4u), 0x10263910u);
                m14 = v12;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c13 = 0u;
#endif
                if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c13, 0x10263a00u);
                    writeGuestU32((c13 + 4u), 0x10263910u);
                }
                m14 = c13;
            }
            writeGuestU32((c7 + 56u), 0x00000000u);
            writeGuestU32((c7 + 52u), 0x00000000u);
            writeGuestU8((c7 + 60u), static_cast<u8>(0x00000000u));
            m15 = m14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_0421832c(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 44u), 0x00000000u);
        writeGuestU32((a0 + 48u), 0x00000000u);
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 56u), 0x00000000u);
        writeGuestU32((a0 + 52u), 0x00000000u);
        writeGuestU32((a0 + 40u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000009cu);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 4u), 0x00000000u);
            writeGuestU32(v0, 0x00000000u);
            writeGuestU32((v0 + 8u), 0x00000000u);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c1 + 4u), 0x00000000u);
                writeGuestU32(c1, 0x00000000u);
                writeGuestU32((c1 + 8u), 0x00000000u);
            }
            m2 = c1;
        }
        writeGuestU32((a0 + 184u), 0x00000000u);
        writeGuestU32((a0 + 168u), 0x00000000u);
        writeGuestU32((a0 + 176u), 0x00000000u);
        writeGuestU32((a0 + 180u), 0x00000000u);
        writeGuestU32((a0 + 172u), 0x00000000u);
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x000000bcu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            writeGuestU32((c3 + 44u), 0x00000000u);
            writeGuestU32((c3 + 48u), 0x00000000u);
            writeGuestU32(c3, 0x00000000u);
            writeGuestU32((c3 + 56u), 0x00000000u);
            writeGuestU32((c3 + 52u), 0x00000000u);
            writeGuestU32((c3 + 40u), 0x00000000u);
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x0000009cu);
            writeGuestU32((c3 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
                writeGuestU32((v4 + 4u), 0x00000000u);
                writeGuestU32(v4, 0x00000000u);
                writeGuestU32((v4 + 8u), 0x00000000u);
                m6 = v4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c5 + 4u), 0x00000000u);
                    writeGuestU32(c5, 0x00000000u);
                    writeGuestU32((c5 + 8u), 0x00000000u);
                }
                m6 = c5;
            }
            writeGuestU32((c3 + 184u), 0x00000000u);
            writeGuestU32((c3 + 168u), 0x00000000u);
            writeGuestU32((c3 + 176u), 0x00000000u);
            writeGuestU32((c3 + 180u), 0x00000000u);
            writeGuestU32((c3 + 172u), 0x00000000u);
            m7 = m6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] void fwdHelper5_04255f90(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 v2 = (v1 + v0);
    [[maybe_unused]] u32 m5 = v0;
    if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v3 = readGuestU8(a1);
        writeGuestU8(v2, static_cast<u8>(v3));
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 4u));
        m5 = v4;
    }
    [[maybe_unused]] u32 v6 = static_cast<u32>(m5 + 1u);
    writeGuestU32((a0 + 4u), v6);
    return;
}

[[maybe_unused]] u32 fwdHelper5_04257724(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = 0x00000002u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 - 1u);
        m3 = v2;
    }
    [[maybe_unused]] u32 v4 = (m3 << 2);
    [[maybe_unused]] u32 v5 = (v1 + v4);
    [[maybe_unused]] u32 v6 = readGuestU32((v5 + 20u));
    [[maybe_unused]] u32 v7 = (v6 & 0x00000003u);
    [[maybe_unused]] u32 v8 = (v6 & 0xfffffffcu);
    return v8;
}

[[maybe_unused]] u32 fwdHelper5_042647a4(u32 a0) {
    [[maybe_unused]] u32 m13 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 144u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 88u);
        [[maybe_unused]] u32 v3 = static_cast<u32>(v2 + 0x00000028u);
        [[maybe_unused]] u32 m12 = c1;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = readGuestU32((a0 + 136u));
            [[maybe_unused]] u32 v5 = (v4 & 0x80000000u);
            writeGuestU32((a0 + 132u), 0x00000000u);
            [[maybe_unused]] u32 m11 = c1;
            if (static_cast<s32>(v5) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v6 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v7 = readGuestU32((v6 + 44u));
                [[maybe_unused]] u32 v8 = readGuestU32((a0 + 128u));
                [[maybe_unused]] u32 v9 = (v4 << 4);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(v7, 0x105baf54u, v8, v9);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                m11 = c10;
            }
            writeGuestU32((a0 + 128u), 0x00000000u);
            writeGuestU32((a0 + 136u), 0x80000000u);
            m12 = m11;
        }
        m13 = m12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_04273564(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_04275818(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
        [[maybe_unused]] u32 m9 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 20u));
            [[maybe_unused]] u32 v2 = (v1 & 0x80000000u);
            writeGuestU32((a0 + 16u), 0x00000000u);
            [[maybe_unused]] u32 m8 = a0;
            if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v3 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v4 = readGuestU32((v3 + 44u));
                [[maybe_unused]] u32 v5 = readGuestU32((a0 + 12u));
                [[maybe_unused]] u32 v6 = (v1 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 =
                    botw::abi::call<u32>(v4, 0x105baf54u, v5, v6, a3, a4, a5, a6, v3);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                m8 = c7;
            }
            writeGuestU32((a0 + 12u), 0x00000000u);
            writeGuestU32((a0 + 20u), 0x80000000u);
            m9 = m8;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_04275ed4(u32 a0) {
    [[maybe_unused]] u32 m23 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04270b04u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m22 = c1;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000014u);
            [[maybe_unused]] u32 m11 = c1;
            if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v3 = readGuestU32((a0 + 28u));
                [[maybe_unused]] u32 v4 = (v3 & 0x80000000u);
                writeGuestU32((a0 + 24u), 0x00000000u);
                [[maybe_unused]] u32 m10 = c1;
                if (static_cast<s32>(v4) == static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v5 = readGuestU32(0x105baf54u);
                    [[maybe_unused]] u32 v6 = readGuestU32((v5 + 44u));
                    [[maybe_unused]] u32 v7 = readGuestU32((a0 + 20u));
                    [[maybe_unused]] u32 v8 = (v3 << 4);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(v6, 0x105baf54u, v7, v8);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    m10 = c9;
                }
                writeGuestU32((a0 + 20u), 0x00000000u);
                writeGuestU32((a0 + 28u), 0x80000000u);
                m11 = m10;
            }
            [[maybe_unused]] u32 v12 = static_cast<u32>(a0 + 0x00000008u);
            [[maybe_unused]] u32 m21 = m11;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v13 = readGuestU32((a0 + 16u));
                [[maybe_unused]] u32 v14 = (v13 & 0x80000000u);
                writeGuestU32((a0 + 12u), 0x00000000u);
                [[maybe_unused]] u32 m20 = m11;
                if (static_cast<s32>(v14) == static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v15 = readGuestU32(0x105baf54u);
                    [[maybe_unused]] u32 v16 = readGuestU32((v15 + 44u));
                    [[maybe_unused]] u32 v17 = readGuestU32((a0 + 8u));
                    [[maybe_unused]] u32 v18 = (v13 << 4);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c19 =
                        botw::abi::call<u32>(v16, 0x105baf54u, v17, v18);
#else
                    [[maybe_unused]] const u32 c19 = 0u;
#endif
                    m20 = c19;
                }
                writeGuestU32((a0 + 8u), 0x00000000u);
                writeGuestU32((a0 + 16u), 0x80000000u);
                m21 = m20;
            }
            m22 = m21;
        }
        m23 = m22;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper5_0428e428(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    writeGuestU8((a0 + 21u), static_cast<u8>(0x00000001u));
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(v0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 12u));
    if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 16u));
        writeGuestU32(v3, v4);
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper5_0428e9d4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 3);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_0428eaa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_0428eb6c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 3);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_0428ebe8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 3);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_0428ec64(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_0428ece0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 3);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042a9834(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042a9944(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042a9a60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042a9b70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042a9c48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042a9d14(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042a9dec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042a9eb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042aa398(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042aa414(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042aa490(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042aa5a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042aa61c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042aa698(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042aa720(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042aa7f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042aa8c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042aa99c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 5);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042aaa68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 m13 = a7;
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a7;
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v3 = (v2 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v5 = (v2 & 0x3fffffffu);
                [[maybe_unused]] u32 v6 = readGuestU32((v4 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32(a0);
                [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 48);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v5, v3, v4);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m11 = 0x80000000u;
            m12 = m10;
        }
        m13 = m11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_042ab718(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 2);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042c6bd4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0xffffffffu);
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 12u));
    writeU16(stackBuf.ptr()->data() + 10u, static_cast<u16>(0x00000000u));
    [[maybe_unused]] u32 v3 = (v2 & 0x3fffffffu);
    writeU16(stackBuf.ptr()->data() + 12u, static_cast<u16>(0x00000000u));
    writeU16(stackBuf.ptr()->data() + 14u, static_cast<u16>(0x00000000u));
    writeGuestU32((a0 + 8u), 0x00000000u);
    writeU16(stackBuf.ptr()->data() + 8u, static_cast<u16>(a1));
    [[maybe_unused]] u32 m7 = 0x00000000u;
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(
            0x03f76650u, 0x105baf54u, v4, 0x00000008u, a3, a4, v2, v0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 8u));
        m7 = v6;
        m8 = c5;
    }
    [[maybe_unused]] u32 v9 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v10 = (m7 << 3);
    [[maybe_unused]] u32 v11 = (v9 + v10);
    [[maybe_unused]] u32 m17 = v10;
    [[maybe_unused]] u32 m18 = v9;
    [[maybe_unused]] u32 m19 = m7;
    if (static_cast<s32>(v11) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v12 = readU16(stackBuf.ptr()->data() + 8u);
        writeGuestU16(v11, static_cast<u16>(v12));
        [[maybe_unused]] u32 v13 = readU16(stackBuf.ptr()->data() + 10u);
        writeGuestU16((v11 + 2u), static_cast<u16>(v13));
        [[maybe_unused]] u32 v14 = readU16(stackBuf.ptr()->data() + 12u);
        writeGuestU16((v11 + 4u), static_cast<u16>(v14));
        [[maybe_unused]] u32 v15 = readU16(stackBuf.ptr()->data() + 14u);
        writeGuestU16((v11 + 6u), static_cast<u16>(v15));
        [[maybe_unused]] u32 v16 = readGuestU32((a0 + 8u));
        m17 = v14;
        m18 = v15;
        m19 = v16;
    }
    [[maybe_unused]] u32 v20 = static_cast<u32>(m19 + 1u);
    writeGuestU32((a0 + 8u), v20);
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_042db8c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000010u);
        [[maybe_unused]] u32 m9 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 24u));
            [[maybe_unused]] u32 v2 = (v1 & 0x80000000u);
            writeGuestU32((a0 + 20u), 0x00000000u);
            [[maybe_unused]] u32 m8 = a0;
            if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v3 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v4 = readGuestU32((v3 + 44u));
                [[maybe_unused]] u32 v5 = readGuestU32((a0 + 16u));
                [[maybe_unused]] u32 v6 = (((v1 << 1) | (v1 >> 31)) & 0x7ffffffeu);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 =
                    botw::abi::call<u32>(v4, 0x105baf54u, v5, v6, a3, a4, a5, a6, v3);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                m8 = c7;
            }
            writeGuestU32((a0 + 16u), 0x00000000u);
            writeGuestU32((a0 + 24u), 0x80000000u);
            m9 = m8;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_042e6af8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (v0 << 4);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_042e7200(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 m12 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000050u);
        [[maybe_unused]] u32 m11 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 84u));
            [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 0xffffffffu);
            [[maybe_unused]] u32 v3 = readGuestU32((a0 + 88u));
            [[maybe_unused]] u32 v4 = (v3 & 0x80000000u);
            writeGuestU32((a0 + 84u), 0x00000000u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v4) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v5 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v6 = readGuestU32((v5 + 44u));
                [[maybe_unused]] u32 v7 = readGuestU32((a0 + 80u));
                [[maybe_unused]] u32 v8 = (v3 << 3);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(v6, 0x105baf54u, v7, v8, a3, a4, v3, v0);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            writeGuestU32((a0 + 80u), 0x00000000u);
            writeGuestU32((a0 + 88u), 0x80000000u);
            m11 = m10;
        }
        m12 = m11;
    }
    return m12;
}

[[maybe_unused]] u32 fwdHelper5_04319bec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 340u));
    [[maybe_unused]] u32 m9 = v0;
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 344u));
        [[maybe_unused]] u32 v2 = (v1 & 0x80000000u);
        writeGuestU32((a0 + 340u), 0x00000000u);
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = readGuestU32(0x105baf54u);
            [[maybe_unused]] u32 v4 = readGuestU32((v3 + 44u));
            [[maybe_unused]] u32 v5 = readGuestU32((a0 + 336u));
            [[maybe_unused]] u32 v6 = (v1 << 2);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 =
                botw::abi::call<u32>(v4, 0x105baf54u, v5, v6, a3, a4, a5, v2);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        writeGuestU32((a0 + 336u), 0x00000000u);
        writeGuestU32((a0 + 344u), 0x80000000u);
        m9 = 0x80000000u;
        m10 = m8;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0407f4d8u, a0);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
    return c11;
}

[[maybe_unused]] u32 fwdHelper5_0433e278(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            [[maybe_unused]] u32 v1 = (v0 & 0x80000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x105baf54u);
                [[maybe_unused]] u32 v3 = readGuestU32((v2 + 44u));
                [[maybe_unused]] u32 v4 = readGuestU32(a0);
                [[maybe_unused]] u32 v5 = (((v0 << 1) | (v0 >> 31)) & 0x7ffffffeu);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(v3, 0x105baf54u, v4, v5, a3, a4, a5, v0, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x80000000u);
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

} // namespace

BOTW_EXPORT(0x03e60c50, &fwdHelper5_03e60c50);
BOTW_EXPORT(0x03ee78fc, &fwdHelper5_03ee78fc);
BOTW_EXPORT(0x03f0dae4, &fwdHelper5_03f0dae4);
BOTW_EXPORT(0x03f4a52c, &fwdHelper5_03f4a52c);
BOTW_EXPORT(0x03f4e968, &fwdHelper5_03f4e968);
BOTW_EXPORT(0x03f772b8, &fwdHelper5_03f772b8);
BOTW_EXPORT(0x03f7733c, &fwdHelper5_03f7733c);
BOTW_EXPORT(0x03f773b8, &fwdHelper5_03f773b8);
BOTW_EXPORT(0x03f77434, &fwdHelper5_03f77434);
BOTW_EXPORT(0x03f77500, &fwdHelper5_03f77500);
BOTW_EXPORT(0x03f77584, &fwdHelper5_03f77584);
BOTW_EXPORT(0x03f91d80, &fwdHelper5_03f91d80);
BOTW_EXPORT(0x03fa0da4, &fwdHelper5_03fa0da4);
BOTW_EXPORT(0x03fafc34, &fwdHelper5_03fafc34);
BOTW_EXPORT(0x03fafcb0, &fwdHelper5_03fafcb0);
BOTW_EXPORT(0x03fafdac, &fwdHelper5_03fafdac);
BOTW_EXPORT(0x03fafe34, &fwdHelper5_03fafe34);
BOTW_EXPORT(0x03fafea8, &fwdHelper5_03fafea8);
BOTW_EXPORT(0x03faff1c, &fwdHelper5_03faff1c);
BOTW_EXPORT(0x03fb046c, &fwdHelper5_03fb046c);
BOTW_EXPORT(0x03fb04e8, &fwdHelper5_03fb04e8);
BOTW_EXPORT(0x03fb05e4, &fwdHelper5_03fb05e4);
BOTW_EXPORT(0x03fb0664, &fwdHelper5_03fb0664);
BOTW_EXPORT(0x03fb0750, &fwdHelper5_03fb0750);
BOTW_EXPORT(0x03fb07c8, &fwdHelper5_03fb07c8);
BOTW_EXPORT(0x03fd1df8, &fwdHelper5_03fd1df8);
BOTW_EXPORT(0x03fecfc0, &fwdHelper5_03fecfc0);
BOTW_EXPORT(0x03fed2d0, &fwdHelper5_03fed2d0);
BOTW_EXPORT(0x03ff5ee0, &fwdHelper5_03ff5ee0);
BOTW_EXPORT(0x0401dfd4, &fwdHelper5_0401dfd4);
BOTW_EXPORT(0x04080d08, &fwdHelper5_04080d08);
BOTW_EXPORT(0x041c5d64, &fwdHelper5_041c5d64);
BOTW_EXPORT(0x04214a10, &fwdHelper5_04214a10);
BOTW_EXPORT(0x04214b28, &fwdHelper5_04214b28);
BOTW_EXPORT(0x04216774, &fwdHelper5_04216774);
BOTW_EXPORT(0x04216a28, &fwdHelper5_04216a28);
BOTW_EXPORT(0x0421832c, &fwdHelper5_0421832c);
BOTW_EXPORT(0x04255f90, &fwdHelper5_04255f90);
BOTW_EXPORT(0x04257724, &fwdHelper5_04257724);
BOTW_EXPORT(0x042647a4, &fwdHelper5_042647a4);
BOTW_EXPORT(0x04273564, &fwdHelper5_04273564);
BOTW_EXPORT(0x04275818, &fwdHelper5_04275818);
BOTW_EXPORT(0x04275ed4, &fwdHelper5_04275ed4);
BOTW_EXPORT(0x0428e428, &fwdHelper5_0428e428);
BOTW_EXPORT(0x0428e9d4, &fwdHelper5_0428e9d4);
BOTW_EXPORT(0x0428eaa0, &fwdHelper5_0428eaa0);
BOTW_EXPORT(0x0428eb6c, &fwdHelper5_0428eb6c);
BOTW_EXPORT(0x0428ebe8, &fwdHelper5_0428ebe8);
BOTW_EXPORT(0x0428ec64, &fwdHelper5_0428ec64);
BOTW_EXPORT(0x0428ece0, &fwdHelper5_0428ece0);
BOTW_EXPORT(0x042a9834, &fwdHelper5_042a9834);
BOTW_EXPORT(0x042a9944, &fwdHelper5_042a9944);
BOTW_EXPORT(0x042a9a60, &fwdHelper5_042a9a60);
BOTW_EXPORT(0x042a9b70, &fwdHelper5_042a9b70);
BOTW_EXPORT(0x042a9c48, &fwdHelper5_042a9c48);
BOTW_EXPORT(0x042a9d14, &fwdHelper5_042a9d14);
BOTW_EXPORT(0x042a9dec, &fwdHelper5_042a9dec);
BOTW_EXPORT(0x042a9eb8, &fwdHelper5_042a9eb8);
BOTW_EXPORT(0x042aa398, &fwdHelper5_042aa398);
BOTW_EXPORT(0x042aa414, &fwdHelper5_042aa414);
BOTW_EXPORT(0x042aa490, &fwdHelper5_042aa490);
BOTW_EXPORT(0x042aa5a0, &fwdHelper5_042aa5a0);
BOTW_EXPORT(0x042aa61c, &fwdHelper5_042aa61c);
BOTW_EXPORT(0x042aa698, &fwdHelper5_042aa698);
BOTW_EXPORT(0x042aa720, &fwdHelper5_042aa720);
BOTW_EXPORT(0x042aa7f8, &fwdHelper5_042aa7f8);
BOTW_EXPORT(0x042aa8c4, &fwdHelper5_042aa8c4);
BOTW_EXPORT(0x042aa99c, &fwdHelper5_042aa99c);
BOTW_EXPORT(0x042aaa68, &fwdHelper5_042aaa68);
BOTW_EXPORT(0x042ab718, &fwdHelper5_042ab718);
BOTW_EXPORT(0x042c6bd4, &fwdHelper5_042c6bd4);
BOTW_EXPORT(0x042db8c8, &fwdHelper5_042db8c8);
BOTW_EXPORT(0x042e6af8, &fwdHelper5_042e6af8);
BOTW_EXPORT(0x042e7200, &fwdHelper5_042e7200);
BOTW_EXPORT(0x04319bec, &fwdHelper5_04319bec);
BOTW_EXPORT(0x0433e278, &fwdHelper5_0433e278);
