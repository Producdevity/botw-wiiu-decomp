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

[[maybe_unused]] u32 fwdHelper5_03b83a7c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 28u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 52u));
        writeGuestU8((v3 + 3u), static_cast<u8>(0x00000000u));
        writeGuestU8((v3 + 2u), static_cast<u8>(0x00000000u));
    }
    return c2;
}

[[maybe_unused]] u32 fwdHelper5_03b8679c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m13 = 0u;
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba1458u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000018u);
        writeGuestU32((a0 + 16u), 0x103c5750u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32(v1, 0x00000000u);
            writeGuestU32((v1 + 8u), 0x00000000u);
            writeGuestU32((v1 + 12u), 0x103c56d0u);
            writeGuestU32((v1 + 4u), 0x00000000u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c2, 0x00000000u);
                writeGuestU32((c2 + 8u), 0x00000000u);
                writeGuestU32((c2 + 12u), 0x103c56d0u);
                writeGuestU32((c2 + 4u), 0x00000000u);
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 36u), 0x103c5654u);
        [[maybe_unused]] u32 v4 = readGuestU32(0x1047f018u);
        writeGuestU32((a0 + 28u), a0);
        writeGuestU32((a0 + 32u), v4);
        writeGuestU8((a0 + 20u), static_cast<u8>(0x00000000u));
        m13 = m3;
        m14 = 0x00000000u;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000028u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        [[maybe_unused]] u32 m12 = a1;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ba1458u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c5 + 0x00000018u);
            writeGuestU32((c5 + 16u), 0x103c5750u);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32(v7, 0x00000000u);
                writeGuestU32((v7 + 8u), 0x00000000u);
                writeGuestU32((v7 + 12u), 0x103c56d0u);
                writeGuestU32((v7 + 4u), 0x00000000u);
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c8, 0x00000000u);
                    writeGuestU32((c8 + 8u), 0x00000000u);
                    writeGuestU32((c8 + 12u), 0x103c56d0u);
                    writeGuestU32((c8 + 4u), 0x00000000u);
                }
                m9 = c8;
            }
            writeGuestU32((c5 + 36u), 0x103c5654u);
            [[maybe_unused]] u32 v10 = readGuestU32(0x1047f018u);
            writeGuestU32((c5 + 28u), c5);
            writeGuestU32((c5 + 32u), v10);
            writeGuestU8((c5 + 20u), static_cast<u8>(0x00000000u));
            m11 = m9;
            m12 = 0x00000000u;
        }
        m13 = m11;
        m14 = m12;
        m15 = c5;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper5_03b8741c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047f018u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00001e38u, a0, 0x00000008u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(c1 + 0x000006c0u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a59d4u, v2, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((v2 + 12u), 0x103c59e0u);
            m4 = c3;
        }
        writeGuestU32(0x1047f020u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b87384u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047f018u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03b87aac(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 1748u));
        writeGuestU32(a0, 0x103c59f0u);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x0420cd64u, v0, 0xffffffffu, 0x00000148u, 0x03b8824cu,
                                     0x00000001u, 0x00000000u, 0x103c59f0u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            writeGuestU32((a0 + 1748u), 0x00000000u);
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = readGuestU8((a0 + 7729u));
        [[maybe_unused]] u32 m9 = m2;
        if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(0x1047f01cu);
            [[maybe_unused]] u32 m8 = v4;
            if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v5 = readGuestU32(v4);
                [[maybe_unused]] u32 v6 = readGuestU32((v5 + 12u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v6, v4, 0x00000003u);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                m8 = c7;
            }
            writeGuestU32(0x1047f01cu, 0x00000000u);
            m9 = m8;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03b9bc58u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m13 = c10;
        if (static_cast<s32>(v11) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        m14 = m13;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_03b88660(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000014u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 m2 = 0u;
    if (static_cast<s32>(c0) != static_cast<s32>(0u)) {
        writeGuestU32((c0 + 4u), 0x00000000u);
        writeGuestU32(c0, 0x00000000u);
        m2 = c0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c1 + 4u), 0x00000000u);
            writeGuestU32(c1, 0x00000000u);
        }
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(c0 + 0x00000008u);
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
        writeGuestU32((v3 + 4u), 0x00000000u);
        writeGuestU32(v3, 0x00000000u);
        m5 = v3;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c4 + 4u), 0x00000000u);
            writeGuestU32(c4, 0x00000000u);
        }
        m5 = c4;
    }
    writeGuestU8((c0 + 16u), static_cast<u8>(0x00000000u));
    return c0;
}

[[maybe_unused]] u32 fwdHelper5_03b906d8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047f028u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x000006e8u, a0, 0x00000008u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(c1 + 0x000006c0u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a59d4u, v2, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((v2 + 12u), 0x103c615cu);
            m4 = c3;
        }
        writeGuestU32(0x1047f030u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b90660u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047f028u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03b93cc4(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba1458u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000014u);
        writeGuestU32((a0 + 16u), 0x103c643cu);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32((v1 + 8u), 0x00000000u);
            writeGuestU32((v1 + 12u), 0x103c63b4u);
            writeGuestU32(v1, 0x00000000u);
            writeGuestU32((v1 + 4u), 0x00000000u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c2 + 8u), 0x00000000u);
                writeGuestU32((c2 + 12u), 0x103c63b4u);
                writeGuestU32(c2, 0x00000000u);
                writeGuestU32((c2 + 4u), 0x00000000u);
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 32u), 0x103c5f74u);
        [[maybe_unused]] u32 v4 = readGuestU32(0x1047f028u);
        writeGuestU32((a0 + 24u), a0);
        writeGuestU32((a0 + 28u), v4);
        m12 = m3;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ba1458u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c5 + 0x00000014u);
            writeGuestU32((c5 + 16u), 0x103c643cu);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32((v7 + 8u), 0x00000000u);
                writeGuestU32((v7 + 12u), 0x103c63b4u);
                writeGuestU32(v7, 0x00000000u);
                writeGuestU32((v7 + 4u), 0x00000000u);
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 8u), 0x00000000u);
                    writeGuestU32((c8 + 12u), 0x103c63b4u);
                    writeGuestU32(c8, 0x00000000u);
                    writeGuestU32((c8 + 4u), 0x00000000u);
                }
                m9 = c8;
            }
            writeGuestU32((c5 + 32u), 0x103c5f74u);
            [[maybe_unused]] u32 v10 = readGuestU32(0x1047f028u);
            writeGuestU32((c5 + 24u), c5);
            writeGuestU32((c5 + 28u), v10);
            m11 = m9;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_03b93d78(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 8u);
    if (v0 >= 0x0002u) {
        [[maybe_unused]] u32 v2 = readGuestU32(v1);
        if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
            return 0x00000000u;
        }
        if (v0 >= 0x0002u) {
            [[maybe_unused]] u32 v3 = readGuestU32(v1);
            [[maybe_unused]] u32 v4 = readGuestU8((v3 + 92u));
            if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m7 = v3;
                [[maybe_unused]] u32 m8 = v1;
                if (v0 < 0x0002u) {
                    [[maybe_unused]] u32 v5 = (v0 << 2);
                    [[maybe_unused]] u32 v6 = (v1 + v5);
                    m7 = v5;
                    m8 = v6;
                }
                [[maybe_unused]] u32 v9 = readGuestU32(m8);
                [[maybe_unused]] u32 v10 = static_cast<u32>(v9 + 96u);
                return v10;
            }
            return 0x00000000u;
        }
        [[maybe_unused]] u32 v11 = (v0 << 2);
        [[maybe_unused]] u32 v12 = readGuestU32(v1 + v11);
        [[maybe_unused]] u32 v13 = readGuestU8((v12 + 92u));
        if (static_cast<s32>(v13) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m16 = v12;
            [[maybe_unused]] u32 m17 = v1;
            if (v0 < 0x0002u) {
                [[maybe_unused]] u32 v14 = (v0 << 2);
                [[maybe_unused]] u32 v15 = (v1 + v14);
                m16 = v14;
                m17 = v15;
            }
            [[maybe_unused]] u32 v18 = readGuestU32(m17);
            [[maybe_unused]] u32 v19 = static_cast<u32>(v18 + 96u);
            return v19;
        }
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v20 = (v0 << 2);
    [[maybe_unused]] u32 v21 = readGuestU32(v20 + v1);
    if (static_cast<s32>(v21) != static_cast<s32>(0x00000000u)) {
        if (v0 >= 0x0002u) {
            [[maybe_unused]] u32 v22 = readGuestU32(v1);
            [[maybe_unused]] u32 v23 = readGuestU8((v22 + 92u));
            if (static_cast<s32>(v23) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m26 = v22;
                [[maybe_unused]] u32 m27 = v1;
                if (v0 < 0x0002u) {
                    [[maybe_unused]] u32 v24 = (v0 << 2);
                    [[maybe_unused]] u32 v25 = (v1 + v24);
                    m26 = v24;
                    m27 = v25;
                }
                [[maybe_unused]] u32 v28 = readGuestU32(m27);
                [[maybe_unused]] u32 v29 = static_cast<u32>(v28 + 96u);
                return v29;
            }
            return 0x00000000u;
        }
        [[maybe_unused]] u32 v30 = (v0 << 2);
        [[maybe_unused]] u32 v31 = readGuestU32(v1 + v30);
        [[maybe_unused]] u32 v32 = readGuestU8((v31 + 92u));
        if (static_cast<s32>(v32) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m35 = v31;
            [[maybe_unused]] u32 m36 = v1;
            if (v0 < 0x0002u) {
                [[maybe_unused]] u32 v33 = (v0 << 2);
                [[maybe_unused]] u32 v34 = (v1 + v33);
                m35 = v33;
                m36 = v34;
            }
            [[maybe_unused]] u32 v37 = readGuestU32(m36);
            [[maybe_unused]] u32 v38 = static_cast<u32>(v37 + 96u);
            return v38;
        }
        return 0x00000000u;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_03b97080(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (a1 < v0) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(a1) * 12);
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v3 = (v2 + v1);
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 8u));
        m5 = v4;
    }
    return m5;
}

[[maybe_unused]] f32 fwdHelper5_03b970a8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    if (a1 >= v0) {
        return 0.0f;
    }
    [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 12);
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v4 = (v3 + v2);
    [[maybe_unused]] u32 v5 = readGuestU32((v4 + 8u));
    f32 out = 0.0f;
    std::memcpy(&out, &v5, sizeof(out));
    return out;
}

[[maybe_unused]] u32 fwdHelper5_03b970d4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    if (a1 >= v0) {
        return 0x103c66adu;
    }
    [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(a1) * 12);
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v3 = (v2 + v1);
    [[maybe_unused]] u32 v4 = readGuestU32((v3 + 8u));
    return v4;
}

[[maybe_unused]] u32 fwdHelper5_03ba01e8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 80u));
    [[maybe_unused]] u32 v1 = (((v0 << 2) | (v0 >> 30)) & 0x00000004u);
    [[maybe_unused]] u32 v2 = (a0 + v1);
    [[maybe_unused]] u32 v3 = readGuestU32((v2 + 16u));
    [[maybe_unused]] u32 m6 = 0x00000000u;
    [[maybe_unused]] u32 m7 = v3;
    if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = readGuestU8((v3 + 16u));
        [[maybe_unused]] u32 m5 = 0x00000000u;
        if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
            m5 = 0x00000001u;
        }
        m6 = m5;
        m7 = v4;
    }
    [[maybe_unused]] u32 v8 = (m6 & 0x000000ffu);
    return v8;
}

[[maybe_unused]] u32 fwdHelper5_03ba0660(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b9e7e0u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU8((c1 + 80u));
    [[maybe_unused]] u32 m13 = c1;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m12 = c1;
        if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ba0284u, a0, 0x103c7100u, a1);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 m11 = c3;
            if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v4 = readGuestU32((a0 + 24u));
                writeU8(stackBuf.ptr()->data() + 12u, static_cast<u8>(0x00000000u));
                writeU32(stackBuf.ptr()->data() + 16u, 0x103c6facu);
                writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
                [[maybe_unused]] u32 v5 = readGuestU32((v4 + 12u));
                [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03ba1f30u, v5, v6, a1);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                [[maybe_unused]] u32 m10 = c7;
                if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03ba03d8u, a0, v8);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    m10 = c9;
                }
                m11 = m10;
            }
            m12 = m11;
        }
        m13 = m12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_03ba9428(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m19 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 72u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb668u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 68u));
        [[maybe_unused]] u32 m13 = v2;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = readGuestU32((v2 + 12u));
            [[maybe_unused]] u32 v4 = (a1 + v3);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e978u, v2, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 m12 = c5;
            if (static_cast<s32>(c5) >= static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v6 = readGuestU32((a0 + 68u));
                [[maybe_unused]] u32 v7 = readGuestU32((v6 + 12u));
                [[maybe_unused]] u32 v8 = (a1 + v7);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e808u, v8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                [[maybe_unused]] u32 v10 = readGuestU32((v6 + 8u));
                [[maybe_unused]] u32 v11 = static_cast<u32>(v10 - 1u);
                writeGuestU32((v6 + 8u), v11);
                m12 = c9;
            }
            m13 = m12;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030bb69cu, v0);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03ba934cu, a0);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m18 = c15;
        if (static_cast<s32>(c15) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03bb14f0u, c15);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03ba8cf0u, c16, a0);
#else
            [[maybe_unused]] const u32 c17 = 0u;
#endif
            m18 = c17;
        }
        m19 = m18;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03ba94dc(u32 a0) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU8((a0 + 4u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x103c87d8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bab888u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 72u);
        writeGuestU32((a0 + 68u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb49cu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 132u), 0x00000000u);
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 140u);
        writeGuestU32((a0 + 136u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bd6dd8u, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        writeGuestU32((a0 + 244u), 0x00000000u);
        writeGuestU32((a0 + 248u), 0x00000000u);
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x000000fcu);
        writeGuestU32((a0 + 240u), 0x00000000u);
        [[maybe_unused]] u32 m8 = 0u;
        if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
            writeGuestU8(v6, static_cast<u8>(0x00000000u));
            m8 = v6;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c7, static_cast<u8>(0x00000000u));
            }
            m8 = c7;
        }
        writeGuestU32((a0 + 256u), 0x00000000u);
        m20 = m8;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000104u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            writeGuestU8((c9 + 4u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 8u);
            writeGuestU32(c9, 0x103c87d8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03bab888u, v10);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = static_cast<u32>(c9 + 72u);
            writeGuestU32((c9 + 68u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x030bb49cu, v12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            writeGuestU32((c9 + 132u), 0x00000000u);
            [[maybe_unused]] u32 v14 = static_cast<u32>(c9 + 140u);
            writeGuestU32((c9 + 136u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03bd6dd8u, v14);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            writeGuestU32((c9 + 244u), 0x00000000u);
            writeGuestU32((c9 + 248u), 0x00000000u);
            [[maybe_unused]] u32 v16 = static_cast<u32>(c9 + 0x000000fcu);
            writeGuestU32((c9 + 240u), 0x00000000u);
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(v16) != static_cast<s32>(0u)) {
                writeGuestU8(v16, static_cast<u8>(0x00000000u));
                m18 = v16;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c17 = 0u;
#endif
                if (static_cast<s32>(c17) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c17, static_cast<u8>(0x00000000u));
                }
                m18 = c17;
            }
            writeGuestU32((c9 + 256u), 0x00000000u);
            m19 = m18;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_03bada6c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bad768u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32((c0 + 4u));
    if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = readGuestU32((v1 + 12u));
    [[maybe_unused]] u32 v3 = (v1 + v2);
    [[maybe_unused]] u32 v4 = static_cast<u32>(c0 + 4u);
    [[maybe_unused]] u32 v5 = readGuestU32((v3 + 8u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bde8d4u, v4);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    if (static_cast<s32>(c6) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v7 = (c6 + v5);
    return v7;
}

[[maybe_unused]] u32 fwdHelper5_03baf7bc(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bac594u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03baded0u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03baefe4u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03baf064u, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03baf44cu, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03baf474u, a0);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03baf5c4u, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03baf754u, a0);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 v9 = readGuestU32((a0 + 352u));
    [[maybe_unused]] u32 m13 = v9;
    if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v10 = readGuestU32((a0 + 24u));
        [[maybe_unused]] u32 v11 = readGuestU32((a0 + 20u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03baa890u, v9, v11, v10);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        m13 = c12;
    }
    [[maybe_unused]] u32 v14 = readGuestU32((a0 + 216u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03badbf0u, a0);
#else
    [[maybe_unused]] const u32 c15 = 0u;
#endif
    [[maybe_unused]] u32 v16 = readGuestU32(v14);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03be8f08u, v16);
#else
    [[maybe_unused]] const u32 c17 = 0u;
#endif
    return c17;
}

[[maybe_unused]] u32 fwdHelper5_03bb0168(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m22 = 0u;
    [[maybe_unused]] u32 m23 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU8((a0 + 84u), static_cast<u8>(0x00000001u));
        writeGuestU32(a0, 0x103c8a14u);
        writeGuestU32((a0 + 88u), 0x00000000u);
        writeGuestU32((a0 + 40u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x00000000u);
        writeGuestU32((a0 + 64u), 0x00000000u);
        writeGuestU8((a0 + 21u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 48u), 0x00000000u);
        writeGuestU32((a0 + 60u), 0x00000000u);
        writeGuestU32((a0 + 76u), 0x00000000u);
        writeGuestU32((a0 + 36u), 0x00000000u);
        writeGuestU8((a0 + 85u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 96u), 0x00000000u);
        writeGuestU32((a0 + 44u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 68u), 0x00000000u);
        writeGuestU32((a0 + 52u), 0x00000000u);
        writeGuestU32((a0 + 92u), 0x00000000u);
        writeGuestU32((a0 + 56u), 0x00000000u);
        writeGuestU8((a0 + 20u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 24u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000064u);
        writeGuestU32((a0 + 80u), 0x00000000u);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m2 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((v0 + 4u), 0x10263910u);
                writeGuestU32(v0, 0x103c89e0u);
                m2 = v0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(
                    0x0308e578u, 0x00000008u, a1, a2, a3, a4, a5, 0x103c8a14u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c1 = 0u;
#endif
                if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c1 + 4u), 0x10263910u);
                    writeGuestU32(c1, 0x103c89e0u);
                }
                m2 = c1;
            }
            m7 = m2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(
                0x0308e578u, 0x00000008u, a1, a2, a3, a4, a5, 0x103c8a14u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 m6 = c3;
            if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m5 = 0u;
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x10263910u);
                    writeGuestU32(c3, 0x103c89e0u);
                    m5 = c3;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                    [[maybe_unused]] const u32 c4 = 0u;
#endif
                    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c4 + 4u), 0x10263910u);
                        writeGuestU32(c4, 0x103c89e0u);
                    }
                    m5 = c4;
                }
                m6 = m5;
            }
            m7 = m6;
        }
        writeGuestU32((a0 + 116u), 0x00000000u);
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 132u);
        writeGuestU32((a0 + 124u), 0x00000000u);
        writeGuestU32((a0 + 128u), 0x00000000u);
        writeGuestU32((a0 + 112u), 0x00000000u);
        writeGuestU32((a0 + 120u), 0x00000000u);
        writeGuestU32((a0 + 108u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03be0bdcu, v8, 0x00000000u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        writeGuestU32((a0 + 144u), 0x00000000u);
        writeGuestU32((a0 + 148u), 0x00000000u);
        writeGuestU32((a0 + 164u), 0x00000000u);
        writeGuestU32((a0 + 140u), 0x00000000u);
        writeGuestU32((a0 + 136u), 0x00000000u);
        writeGuestU32((a0 + 152u), 0x00000000u);
        writeGuestU32((a0 + 160u), 0x00000000u);
        writeGuestU32((a0 + 156u), 0x00000000u);
        writeGuestU32((a0 + 172u), 0x00000000u);
        writeGuestU32((a0 + 168u), 0x00000000u);
        m22 = c9;
        m23 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x000000b0u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m21 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
            writeGuestU8((c10 + 84u), static_cast<u8>(0x00000001u));
            writeGuestU32(c10, 0x103c8a14u);
            writeGuestU32((c10 + 88u), 0x00000000u);
            writeGuestU32((c10 + 40u), 0x00000000u);
            writeGuestU32((c10 + 32u), 0x00000000u);
            writeGuestU32((c10 + 64u), 0x00000000u);
            writeGuestU8((c10 + 21u), static_cast<u8>(0x00000000u));
            writeGuestU32((c10 + 48u), 0x00000000u);
            writeGuestU32((c10 + 60u), 0x00000000u);
            writeGuestU32((c10 + 76u), 0x00000000u);
            writeGuestU32((c10 + 36u), 0x00000000u);
            writeGuestU8((c10 + 85u), static_cast<u8>(0x00000000u));
            writeGuestU32((c10 + 96u), 0x00000000u);
            writeGuestU32((c10 + 44u), 0x00000000u);
            writeGuestU32((c10 + 28u), 0x00000000u);
            writeGuestU32((c10 + 68u), 0x00000000u);
            writeGuestU32((c10 + 52u), 0x00000000u);
            writeGuestU32((c10 + 92u), 0x00000000u);
            writeGuestU32((c10 + 56u), 0x00000000u);
            writeGuestU8((c10 + 20u), static_cast<u8>(0x00000001u));
            writeGuestU32((c10 + 24u), 0x00000000u);
            [[maybe_unused]] u32 v11 = static_cast<u32>(c10 + 0x00000064u);
            writeGuestU32((c10 + 80u), 0x00000000u);
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(v11) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m13 = 0u;
                if (static_cast<s32>(v11) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((v11 + 4u), 0x10263910u);
                    writeGuestU32(v11, 0x103c89e0u);
                    m13 = v11;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                    [[maybe_unused]] const u32 c12 = 0u;
#endif
                    if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c12 + 4u), 0x10263910u);
                        writeGuestU32(c12, 0x103c89e0u);
                    }
                    m13 = c12;
                }
                m18 = m13;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c14 = 0u;
#endif
                [[maybe_unused]] u32 m17 = c14;
                if (static_cast<s32>(c14) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m16 = 0u;
                    if (static_cast<s32>(c14) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c14 + 4u), 0x10263910u);
                        writeGuestU32(c14, 0x103c89e0u);
                        m16 = c14;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c15 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c15 = 0u;
#endif
                        if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c15 + 4u), 0x10263910u);
                            writeGuestU32(c15, 0x103c89e0u);
                        }
                        m16 = c15;
                    }
                    m17 = m16;
                }
                m18 = m17;
            }
            writeGuestU32((c10 + 116u), 0x00000000u);
            [[maybe_unused]] u32 v19 = static_cast<u32>(c10 + 132u);
            writeGuestU32((c10 + 124u), 0x00000000u);
            writeGuestU32((c10 + 128u), 0x00000000u);
            writeGuestU32((c10 + 112u), 0x00000000u);
            writeGuestU32((c10 + 120u), 0x00000000u);
            writeGuestU32((c10 + 108u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x03be0bdcu, v19, 0x00000000u);
#else
            [[maybe_unused]] const u32 c20 = 0u;
#endif
            writeGuestU32((c10 + 144u), 0x00000000u);
            writeGuestU32((c10 + 148u), 0x00000000u);
            writeGuestU32((c10 + 164u), 0x00000000u);
            writeGuestU32((c10 + 140u), 0x00000000u);
            writeGuestU32((c10 + 136u), 0x00000000u);
            writeGuestU32((c10 + 152u), 0x00000000u);
            writeGuestU32((c10 + 160u), 0x00000000u);
            writeGuestU32((c10 + 156u), 0x00000000u);
            writeGuestU32((c10 + 172u), 0x00000000u);
            writeGuestU32((c10 + 168u), 0x00000000u);
            m21 = c20;
        }
        m22 = m21;
        m23 = c10;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper5_03bb02ac(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047f05cu);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x000000b0u, a0, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(c1 + 0x00000004u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a59d4u, v2, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((v2 + 12u), 0x103c8a78u);
            m4 = c3;
        }
        writeGuestU32(0x1047f060u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bb0168u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047f05cu, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03bb1644(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 8u), 0x103c8ac4u);
        writeGuestU32((a0 + 12u), 0x103c8adcu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bb163cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 24u));
        [[maybe_unused]] u32 m5 = v1;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU32((v1 + 16u));
            [[maybe_unused]] u32 v3 = readGuestU32((v2 + 12u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(v3, v1, 0x00000003u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((a0 + 24u), 0x00000000u);
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m8 = m5;
        if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03bb1884(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(v0);
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 68u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU8((a0 + 8u), static_cast<u8>(0x00000000u));
    writeGuestU32((a0 + 4u), 0x00000000u);
    return m4;
}

[[maybe_unused]] u32 fwdHelper5_03bb1fa4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047f064u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000060u, a0, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(c1 + 0x00000004u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a59d4u, v2, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((v2 + 12u), 0x103c8d60u);
            m4 = c3;
        }
        writeGuestU32(0x1047f068u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bb1eacu, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047f064u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03bb35c4(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 112u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb7f0u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32((a0 + 108u), 0x00000000u);
    writeGuestU8((a0 + 104u), static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bb7f8u, v0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 100u));
    [[maybe_unused]] u32 m7 = v3;
    if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = readGuestU32(v3);
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 68u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, v3);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03bb3424u, a0);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 m10 = c8;
    if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03bb34f4u, a0);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 100u), 0x00000000u);
        }
        m10 = c9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_03bb3988(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 112u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb7f0u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU8((a0 + 104u));
    [[maybe_unused]] u32 m13 = c1;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 100u));
        [[maybe_unused]] u32 m7 = v3;
        if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(v3);
            [[maybe_unused]] u32 v5 = readGuestU32((v4 + 68u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, v3);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 108u));
        writeGuestU8((a0 + 104u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 100u), v8);
        writeGuestU32((a0 + 108u), 0x00000000u);
        [[maybe_unused]] u32 m12 = v8;
        if (static_cast<s32>(v8) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v9 = readGuestU32(v8);
            [[maybe_unused]] u32 v10 = readGuestU32((v9 + 60u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(v10, v8);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            m12 = c11;
        }
        m13 = m12;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030bb7f8u, v0);
#else
    [[maybe_unused]] const u32 c14 = 0u;
#endif
    return c14;
}

[[maybe_unused]] u32 fwdHelper5_03bbaa4c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x103ccc80u);
        writeGuestU32((a0 + 4u), 0x103ccca8u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x00000000u);
        writeGuestU8((a0 + 9u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 36u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000128u);
        writeGuestU8((a0 + 8u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32(v0, 0x00000000u);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x0308e578u, 0x00000004u, a1, a2, a3, a4, a5, a6, 0x103ccc80u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c1, 0x00000000u);
            }
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x0000012cu);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(0x103ccc50u);
            writeGuestU32((v3 + 4u), v4);
            writeGuestU32(v3, v4);
            m7 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v6 = readGuestU32(0x103ccc50u);
                writeGuestU32((c5 + 4u), v6);
                writeGuestU32(c5, v6);
            }
            m7 = c5;
        }
        m18 = m7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000134u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            writeGuestU32(c8, 0x103ccc80u);
            writeGuestU32((c8 + 4u), 0x103ccca8u);
            writeGuestU32((c8 + 28u), 0x00000000u);
            writeGuestU32((c8 + 20u), 0x00000000u);
            writeGuestU32((c8 + 32u), 0x00000000u);
            writeGuestU8((c8 + 9u), static_cast<u8>(0x00000000u));
            writeGuestU32((c8 + 24u), 0x00000000u);
            writeGuestU32((c8 + 36u), 0x00000000u);
            writeGuestU32((c8 + 12u), 0x00000000u);
            writeGuestU32((c8 + 16u), 0x00000000u);
            [[maybe_unused]] u32 v9 = static_cast<u32>(c8 + 0x00000128u);
            writeGuestU8((c8 + 8u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 m11 = 0u;
            if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
                writeGuestU32(v9, 0x00000000u);
                m11 = v9;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c10, 0x00000000u);
                }
                m11 = c10;
            }
            [[maybe_unused]] u32 v12 = static_cast<u32>(c8 + 0x0000012cu);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v13 = readGuestU32(0x103ccc50u);
                writeGuestU32((v12 + 4u), v13);
                writeGuestU32(v12, v13);
                m16 = v12;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c14 = 0u;
#endif
                if (static_cast<s32>(c14) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v15 = readGuestU32(0x103ccc50u);
                    writeGuestU32((c14 + 4u), v15);
                    writeGuestU32(c14, v15);
                }
                m16 = c14;
            }
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03bbb0b4(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 24u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e9e8u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m6 = v2;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((v2 + 12u));
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 36u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, v2);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        writeGuestU32((a0 + 4u), 0x00000000u);
        m6 = c5;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03bbb034u, a0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    return c7;
}

[[maybe_unused]] u32 fwdHelper5_03bbfc6c(u32 a0) {
    [[maybe_unused]] u32 m32 = 0u;
    [[maybe_unused]] u32 m33 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32(a0, 0x103cd6b0u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU8((a0 + 4u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000010u);
        writeGuestU8((a0 + 5u), static_cast<u8>(0x00000000u));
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
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 36u);
        writeGuestU32((a0 + 32u), v9);
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 0x00000028u);
        writeGuestU32((a0 + 36u), 0x103cd4d4u);
        [[maybe_unused]] u32 m12 = 0u;
        if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
            writeGuestU32((v10 + 4u), 0x00000000u);
            writeGuestU32(v10, 0x00000000u);
            m12 = v10;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c11 + 4u), 0x00000000u);
                writeGuestU32(c11, 0x00000000u);
            }
            m12 = c11;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 48u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03bab888u, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        writeGuestU32((a0 + 116u), 0x00000000u);
        writeGuestU32((a0 + 112u), 0x00000000u);
        m32 = c14;
        m33 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000078u);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m31 = c15;
        if (static_cast<s32>(c15) != static_cast<s32>(0u)) {
            writeGuestU32((c15 + 8u), 0x00000000u);
            writeGuestU32(c15, 0x103cd6b0u);
            writeGuestU32((c15 + 12u), 0x00000000u);
            writeGuestU8((c15 + 4u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v16 = static_cast<u32>(c15 + 0x00000010u);
            writeGuestU8((c15 + 5u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 m23 = 0u;
            [[maybe_unused]] u32 m24 = 0u;
            if (static_cast<s32>(v16) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m18 = 0u;
                if (static_cast<s32>(v16) != static_cast<s32>(0u)) {
                    writeGuestU32((v16 + 4u), v16);
                    writeGuestU32((v16 + 8u), 0x00000000u);
                    writeGuestU32(v16, v16);
                    m18 = v16;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c17 = 0u;
#endif
                    if (static_cast<s32>(c17) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c17 + 4u), c17);
                        writeGuestU32((c17 + 8u), 0x00000000u);
                        writeGuestU32(c17, c17);
                    }
                    m18 = c17;
                }
                writeGuestU32((v16 + 12u), 0xffffffffu);
                m23 = m18;
                m24 = v16;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c19 = 0u;
#endif
                [[maybe_unused]] u32 m22 = c19;
                if (static_cast<s32>(c19) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m21 = 0u;
                    if (static_cast<s32>(c19) != static_cast<s32>(0u)) {
                        writeGuestU32((c19 + 4u), c19);
                        writeGuestU32((c19 + 8u), 0x00000000u);
                        writeGuestU32(c19, c19);
                        m21 = c19;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c20 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c20 = 0u;
#endif
                        if (static_cast<s32>(c20) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c20 + 4u), c20);
                            writeGuestU32((c20 + 8u), 0x00000000u);
                            writeGuestU32(c20, c20);
                        }
                        m21 = c20;
                    }
                    writeGuestU32((c19 + 12u), 0xffffffffu);
                    m22 = m21;
                }
                m23 = m22;
                m24 = c19;
            }
            [[maybe_unused]] u32 v25 = static_cast<u32>(c15 + 36u);
            writeGuestU32((c15 + 32u), v25);
            [[maybe_unused]] u32 v26 = static_cast<u32>(c15 + 0x00000028u);
            writeGuestU32((c15 + 36u), 0x103cd4d4u);
            [[maybe_unused]] u32 m28 = 0u;
            if (static_cast<s32>(v26) != static_cast<s32>(0u)) {
                writeGuestU32((v26 + 4u), 0x00000000u);
                writeGuestU32(v26, 0x00000000u);
                m28 = v26;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c27 = 0u;
#endif
                if (static_cast<s32>(c27) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c27 + 4u), 0x00000000u);
                    writeGuestU32(c27, 0x00000000u);
                }
                m28 = c27;
            }
            [[maybe_unused]] u32 v29 = static_cast<u32>(c15 + 48u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c30 = botw::abi::call<u32>(0x03bab888u, v29);
#else
            [[maybe_unused]] const u32 c30 = 0u;
#endif
            writeGuestU32((c15 + 116u), 0x00000000u);
            writeGuestU32((c15 + 112u), 0x00000000u);
            m31 = c30;
        }
        m32 = m31;
        m33 = c15;
    }
    return m33;
}

[[maybe_unused]] u32 fwdHelper5_03bbfe30(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 44u));
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 40u));
        [[maybe_unused]] u32 v2 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a9eb8u, v2, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((c3 + 12u));
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 60u));
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 44u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, c3, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        writeGuestU32((a0 + 40u), 0x00000000u);
        writeGuestU32((a0 + 44u), 0x00000000u);
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03bc0a20(u32 a0, u32 a1) {
    if (static_cast<s32>(a0) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x0000001cu, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc3ae0u, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e5a0u, 0x00000010u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((c1 + 24u));
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, c1, 0x00000003u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        return 0x00000000u;
    }
    [[maybe_unused]] u32 m14 = 0u;
    if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
        writeGuestU32(c2, c2);
        writeGuestU32((c2 + 8u), 0x00000000u);
        writeGuestU32((c2 + 4u), c2);
        writeGuestU32((c2 + 12u), 0x0000016cu);
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 244u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03bbfc18u, v6, c1, c2);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m14 = c7;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m13 = 0u;
        if (static_cast<s32>(c8) == static_cast<s32>(0x00000000u)) {
            writeGuestU32((c2 + 12u), 0x0000016cu);
            [[maybe_unused]] u32 v9 = readGuestU32((a0 + 244u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03bbfc18u, v9, c1, c2);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m13 = c10;
        } else {
            writeGuestU32(c8, c8);
            writeGuestU32((c8 + 8u), 0x00000000u);
            writeGuestU32((c8 + 4u), c8);
            writeGuestU32((c2 + 12u), 0x0000016cu);
            [[maybe_unused]] u32 v11 = readGuestU32((a0 + 244u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03bbfc18u, v11, c1, c2);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        m14 = m13;
    }
    return c1;
}

[[maybe_unused]] u32 fwdHelper5_03bc14c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 4u));
    [[maybe_unused]] u32 m9 = 0u;
    [[maybe_unused]] u32 m10 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        m9 = a0;
        m10 = 0x00000000u;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x03bbffb8u, a0, a1, a2, a3, a4, a5, a6, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m7 = 0u;
        [[maybe_unused]] u32 m8 = 0u;
        if (static_cast<s32>(c1) == static_cast<s32>(0u)) {
            m7 = c1;
            m8 = 0x00000000u;
        } else {
            [[maybe_unused]] u32 v2 = readGuestU32(0x104915ecu);
            if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
                writeGuestU32(0x104915ecu, 0x00000001u);
                writeGuestU32(0x10497a20u, 0x103cd67cu);
            }
            [[maybe_unused]] u32 v3 = readGuestU32((c1 + 8u));
            [[maybe_unused]] u32 v4 = readGuestU32((v3 + 28u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, c1, 0x10497a20u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 m6 = c1;
            if (static_cast<s32>(c5) == static_cast<s32>(0x00000000u)) {
                m6 = 0x00000000u;
            }
            m7 = c5;
            m8 = m6;
        }
        m9 = m7;
        m10 = m8;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_03bc2220(u32 a0) {
    [[maybe_unused]] u32 m34 = 0u;
    [[maybe_unused]] u32 m35 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bbe8bcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32(0x103cd6f8u);
        writeGuestU32((a0 + 56u), 0x103cd7e0u);
        writeGuestU32((a0 + 276u), v1);
        writeGuestU32((a0 + 8u), 0x103cd700u);
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000118u);
        writeGuestU32((a0 + 80u), 0x103cd808u);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU8(v2, static_cast<u8>(0x000000ffu));
            m4 = v2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c3, static_cast<u8>(0x000000ffu));
            }
            m4 = c3;
        }
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000120u);
        writeGuestU32((a0 + 284u), 0x00000000u);
        [[maybe_unused]] u32 m12 = 0u;
        [[maybe_unused]] u32 m13 = 0u;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m7 = 0u;
            if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
                writeGuestU32((v5 + 4u), v5);
                writeGuestU32((v5 + 8u), 0x00000000u);
                writeGuestU32(v5, v5);
                m7 = v5;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c6 + 4u), c6);
                    writeGuestU32((c6 + 8u), 0x00000000u);
                    writeGuestU32(c6, c6);
                }
                m7 = c6;
            }
            writeGuestU32((v5 + 12u), 0xffffffffu);
            m12 = m7;
            m13 = v5;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 m11 = c8;
            if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m10 = 0u;
                if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                    writeGuestU32((c8 + 4u), c8);
                    writeGuestU32((c8 + 8u), 0x00000000u);
                    writeGuestU32(c8, c8);
                    m10 = c8;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c9 + 4u), c9);
                        writeGuestU32((c9 + 8u), 0x00000000u);
                        writeGuestU32(c9, c9);
                    }
                    m10 = c9;
                }
                writeGuestU32((c8 + 12u), 0xffffffffu);
                m11 = m10;
            }
            m12 = m11;
            m13 = c8;
        }
        [[maybe_unused]] u32 v14 = static_cast<u32>(a0 + 304u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x030bb49cu, v14);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        writeGuestU32((a0 + 300u), 0x0000016cu);
        m34 = c15;
        m35 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x0000016cu);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 m33 = c16;
        if (static_cast<s32>(c16) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03bbe8bcu, c16);
#else
            [[maybe_unused]] const u32 c17 = 0u;
#endif
            [[maybe_unused]] u32 v18 = readGuestU32(0x103cd6f8u);
            writeGuestU32((c16 + 56u), 0x103cd7e0u);
            writeGuestU32((c16 + 276u), v18);
            writeGuestU32((c16 + 8u), 0x103cd700u);
            [[maybe_unused]] u32 v19 = static_cast<u32>(c16 + 0x00000118u);
            writeGuestU32((c16 + 80u), 0x103cd808u);
            [[maybe_unused]] u32 m21 = 0u;
            if (static_cast<s32>(v19) != static_cast<s32>(0u)) {
                writeGuestU8(v19, static_cast<u8>(0x000000ffu));
                m21 = v19;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c20 = 0u;
#endif
                if (static_cast<s32>(c20) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c20, static_cast<u8>(0x000000ffu));
                }
                m21 = c20;
            }
            [[maybe_unused]] u32 v22 = static_cast<u32>(c16 + 0x00000120u);
            writeGuestU32((c16 + 284u), 0x00000000u);
            [[maybe_unused]] u32 m29 = 0u;
            [[maybe_unused]] u32 m30 = 0u;
            if (static_cast<s32>(v22) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m24 = 0u;
                if (static_cast<s32>(v22) != static_cast<s32>(0u)) {
                    writeGuestU32((v22 + 4u), v22);
                    writeGuestU32((v22 + 8u), 0x00000000u);
                    writeGuestU32(v22, v22);
                    m24 = v22;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c23 = 0u;
#endif
                    if (static_cast<s32>(c23) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c23 + 4u), c23);
                        writeGuestU32((c23 + 8u), 0x00000000u);
                        writeGuestU32(c23, c23);
                    }
                    m24 = c23;
                }
                writeGuestU32((v22 + 12u), 0xffffffffu);
                m29 = m24;
                m30 = v22;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c25 = 0u;
#endif
                [[maybe_unused]] u32 m28 = c25;
                if (static_cast<s32>(c25) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m27 = 0u;
                    if (static_cast<s32>(c25) != static_cast<s32>(0u)) {
                        writeGuestU32((c25 + 4u), c25);
                        writeGuestU32((c25 + 8u), 0x00000000u);
                        writeGuestU32(c25, c25);
                        m27 = c25;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c26 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c26 = 0u;
#endif
                        if (static_cast<s32>(c26) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c26 + 4u), c26);
                            writeGuestU32((c26 + 8u), 0x00000000u);
                            writeGuestU32(c26, c26);
                        }
                        m27 = c26;
                    }
                    writeGuestU32((c25 + 12u), 0xffffffffu);
                    m28 = m27;
                }
                m29 = m28;
                m30 = c25;
            }
            [[maybe_unused]] u32 v31 = static_cast<u32>(c16 + 304u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c32 = botw::abi::call<u32>(0x030bb49cu, v31);
#else
            [[maybe_unused]] const u32 c32 = 0u;
#endif
            writeGuestU32((c16 + 300u), 0x0000016cu);
            m33 = c32;
        }
        m34 = m33;
        m35 = c16;
    }
    return m35;
}

[[maybe_unused]] u32 fwdHelper5_03bc2888(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
    [[maybe_unused]] u32 m5 = v0;
    [[maybe_unused]] u32 m6 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(v0);
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 20u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m4 = 0x00000000u;
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            m4 = 0x00000001u;
        }
        m5 = c3;
        m6 = m4;
    }
    [[maybe_unused]] u32 v7 = (m6 & 0x000000ffu);
    return v7;
}

[[maybe_unused]] u32 fwdHelper5_03bc7224(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0x103cdedcu);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m2 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(v0, 0x00000000u);
                writeGuestU32((v0 + 8u), 0x00000000u);
                writeGuestU32((v0 + 4u), 0x00000000u);
                m2 = v0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c1 = 0u;
#endif
                if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c1, 0x00000000u);
                    writeGuestU32((c1 + 8u), 0x00000000u);
                    writeGuestU32((c1 + 4u), 0x00000000u);
                }
                m2 = c1;
            }
            m7 = m2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 m6 = c3;
            if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m5 = 0u;
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c3, 0x00000000u);
                    writeGuestU32((c3 + 8u), 0x00000000u);
                    writeGuestU32((c3 + 4u), 0x00000000u);
                    m5 = c3;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c4 = 0u;
#endif
                    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c4, 0x00000000u);
                        writeGuestU32((c4 + 8u), 0x00000000u);
                        writeGuestU32((c4 + 4u), 0x00000000u);
                    }
                    m5 = c4;
                }
                m6 = m5;
            }
            m7 = m6;
        }
        writeGuestU32((a0 + 16u), 0xffffffffu);
        m18 = m7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v9 = static_cast<u32>(c8 + 0x00000004u);
            writeGuestU32(c8, 0x103cdedcu);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m11 = 0u;
                if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(v9, 0x00000000u);
                    writeGuestU32((v9 + 8u), 0x00000000u);
                    writeGuestU32((v9 + 4u), 0x00000000u);
                    m11 = v9;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c10 = 0u;
#endif
                    if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c10, 0x00000000u);
                        writeGuestU32((c10 + 8u), 0x00000000u);
                        writeGuestU32((c10 + 4u), 0x00000000u);
                    }
                    m11 = c10;
                }
                m16 = m11;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
                [[maybe_unused]] u32 m15 = c12;
                if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m14 = 0u;
                    if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c12, 0x00000000u);
                        writeGuestU32((c12 + 8u), 0x00000000u);
                        writeGuestU32((c12 + 4u), 0x00000000u);
                        m14 = c12;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c13 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c13 = 0u;
#endif
                        if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32(c13, 0x00000000u);
                            writeGuestU32((c13 + 8u), 0x00000000u);
                            writeGuestU32((c13 + 4u), 0x00000000u);
                        }
                        m14 = c13;
                    }
                    m15 = m14;
                }
                m16 = m15;
            }
            writeGuestU32((c8 + 16u), 0xffffffffu);
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03bcfb54(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m6 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            writeGuestU32(a0, 0x103ce5b8u);
            [[maybe_unused]] u32 m4 = 0x103ce5b8u;
            [[maybe_unused]] u32 m5 = v0;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v1 = readGuestU32((v0 + 4u));
                [[maybe_unused]] u32 v2 = readGuestU32((v1 + 12u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 =
                    botw::abi::call<u32>(v2, v0, 0x00000003u, a2, a3, a4, a5, a6, v1);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                writeGuestU32((a0 + 8u), 0x00000000u);
                m4 = 0x00000000u;
                m5 = c3;
            }
            m6 = m5;
        }
        [[maybe_unused]] u32 v7 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m9 = m6;
        if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_03bcfc5c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m6 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            writeGuestU32(a0, 0x103ce678u);
            [[maybe_unused]] u32 m4 = 0x103ce678u;
            [[maybe_unused]] u32 m5 = v0;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v1 = readGuestU32((v0 + 4u));
                [[maybe_unused]] u32 v2 = readGuestU32((v1 + 12u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 =
                    botw::abi::call<u32>(v2, v0, 0x00000003u, a2, a3, a4, a5, a6, v1);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                writeGuestU32((a0 + 8u), 0x00000000u);
                m4 = 0x00000000u;
                m5 = c3;
            }
            m6 = m5;
        }
        [[maybe_unused]] u32 v7 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m9 = m6;
        if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        m10 = m9;
    }
    return m10;
}

} // namespace

BOTW_EXPORT(0x03b83a7c, &fwdHelper5_03b83a7c);
BOTW_EXPORT(0x03b8679c, &fwdHelper5_03b8679c);
BOTW_EXPORT(0x03b8741c, &fwdHelper5_03b8741c);
BOTW_EXPORT(0x03b87aac, &fwdHelper5_03b87aac);
BOTW_EXPORT(0x03b88660, &fwdHelper5_03b88660);
BOTW_EXPORT(0x03b906d8, &fwdHelper5_03b906d8);
BOTW_EXPORT(0x03b93cc4, &fwdHelper5_03b93cc4);
BOTW_EXPORT(0x03b93d78, &fwdHelper5_03b93d78);
BOTW_EXPORT(0x03b97080, &fwdHelper5_03b97080);
BOTW_EXPORT(0x03b970a8, &fwdHelper5_03b970a8);
BOTW_EXPORT(0x03b970d4, &fwdHelper5_03b970d4);
BOTW_EXPORT(0x03ba01e8, &fwdHelper5_03ba01e8);
BOTW_EXPORT(0x03ba0660, &fwdHelper5_03ba0660);
BOTW_EXPORT(0x03ba9428, &fwdHelper5_03ba9428);
BOTW_EXPORT(0x03ba94dc, &fwdHelper5_03ba94dc);
BOTW_EXPORT(0x03bada6c, &fwdHelper5_03bada6c);
BOTW_EXPORT(0x03baf7bc, &fwdHelper5_03baf7bc);
BOTW_EXPORT(0x03bb0168, &fwdHelper5_03bb0168);
BOTW_EXPORT(0x03bb02ac, &fwdHelper5_03bb02ac);
BOTW_EXPORT(0x03bb1644, &fwdHelper5_03bb1644);
BOTW_EXPORT(0x03bb1884, &fwdHelper5_03bb1884);
BOTW_EXPORT(0x03bb1fa4, &fwdHelper5_03bb1fa4);
BOTW_EXPORT(0x03bb35c4, &fwdHelper5_03bb35c4);
BOTW_EXPORT(0x03bb3988, &fwdHelper5_03bb3988);
BOTW_EXPORT(0x03bbaa4c, &fwdHelper5_03bbaa4c);
BOTW_EXPORT(0x03bbb0b4, &fwdHelper5_03bbb0b4);
BOTW_EXPORT(0x03bbfc6c, &fwdHelper5_03bbfc6c);
BOTW_EXPORT(0x03bbfe30, &fwdHelper5_03bbfe30);
BOTW_EXPORT(0x03bc0a20, &fwdHelper5_03bc0a20);
BOTW_EXPORT(0x03bc14c0, &fwdHelper5_03bc14c0);
BOTW_EXPORT(0x03bc2220, &fwdHelper5_03bc2220);
BOTW_EXPORT(0x03bc2888, &fwdHelper5_03bc2888);
BOTW_EXPORT(0x03bc7224, &fwdHelper5_03bc7224);
BOTW_EXPORT(0x03bcfb54, &fwdHelper5_03bcfb54);
BOTW_EXPORT(0x03bcfc5c, &fwdHelper5_03bcfc5c);
