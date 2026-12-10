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
[[maybe_unused]] u32 fwdHelper2_039a2154(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, a1);
            writeGuestU32((a0 + 4u), 0x10263910u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, a1);
                writeGuestU32((c0 + 4u), 0x10263910u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 8u), a2);
        writeGuestU32((a0 + 4u), 0x10263950u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(a2) > static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b0fbcu, a0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
        } else {
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x00000000u);
            m3 = m1;
        }
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
                writeGuestU32(c4, a1);
                writeGuestU32((c4 + 4u), 0x10263910u);
                m6 = c4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c5, a1);
                    writeGuestU32((c5 + 4u), 0x10263910u);
                }
                m6 = c5;
            }
            writeGuestU32((c4 + 8u), a2);
            writeGuestU32((c4 + 4u), 0x10263950u);
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(a2) > static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030b0fbcu, c4);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                m8 = c7;
            } else {
                writeGuestU32(c4, 0x00000000u);
                writeGuestU32((c4 + 8u), 0x00000000u);
                m8 = m6;
            }
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_039a5edc(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x10263910u);
            writeGuestU32(a0, 0x1034bd68u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), 0x10263910u);
                writeGuestU32(c0, 0x1034bd68u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x1034c25cu);
        writeGuestU32((a0 + 16u), 0x00000006u);
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32((c2 + 4u), 0x10263910u);
                writeGuestU32(c2, 0x1034bd68u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x10263910u);
                    writeGuestU32(c3, 0x1034bd68u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 24u), 0x00000000u);
            writeGuestU32((c2 + 20u), 0x00000000u);
            writeGuestU32((c2 + 12u), 0x00000000u);
            writeGuestU32((c2 + 8u), 0x1034c25cu);
            writeGuestU32((c2 + 16u), 0x00000006u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_039a985c(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 =
        botw::abi::call<u32>(0x039a9638u, a0, a1, 0x00000002u, 0x00000001u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 18144u));
    [[maybe_unused]] u32 v2 = (((v1 << 25) | (v1 >> 7)) & 0x00000001u);
    [[maybe_unused]] u32 v3 = (v2 ^ 0x0001u);
    [[maybe_unused]] u32 m6 = 0x00000001u;
    if (static_cast<s32>(v3) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = (((v1 << 26) | (v1 >> 6)) & 0x00000001u);
        [[maybe_unused]] u32 m5 = 0x00000001u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            m5 = 0x00000000u;
        }
        m6 = m5;
    }
    [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 16576u);
    [[maybe_unused]] u32 v8 = (m6 & 0x000000ffu);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a24a38u, v7, v8, a1);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    return c9;
}

[[maybe_unused]] u32 fwdHelper2_039ad3e4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m3 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), 0x10263910u);
        [[maybe_unused]] u32 v0 = readGuestU32(a1);
        writeGuestU32(a0, v0);
        m3 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c1 + 4u), 0x10263910u);
            [[maybe_unused]] u32 v2 = readGuestU32(a1);
            writeGuestU32(c1, v2);
        }
        m3 = c1;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_039b329c(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x1034c82cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03abd324u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x000001f0u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            writeGuestU32((c2 + 4u), 0x00000000u);
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 8u);
            writeGuestU32(c2, 0x1034c82cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03abd324u, v3);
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

[[maybe_unused]] u32 fwdHelper2_039b344c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 2472u));
    [[maybe_unused]] u32 m3 = 0x00000000u;
    [[maybe_unused]] u32 m4 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 2473u));
        [[maybe_unused]] u32 m2 = 0x00000000u;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
            m2 = 0x00000001u;
        }
        m3 = m2;
        m4 = v1;
    }
    [[maybe_unused]] u32 v5 = (m3 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_039b8f40(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 2468u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x00030000u);
    [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 12500u);
    [[maybe_unused]] u32 m5 = v2;
    if (a1 < 0x0008u) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(a1) * 196);
        [[maybe_unused]] u32 v4 = (v2 + v3);
        m5 = v4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_039b9558(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ad417cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU8((a0 + 36u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 32u), 0x103501b8u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000028u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ad417cu, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU8((c1 + 36u), static_cast<u8>(0x00000000u));
            writeGuestU32((c1 + 32u), 0x103501b8u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_039baac4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m23 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 6016u);
        writeGuestU32((a0 + 28u), 0x103500d8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(
            0x0420cd64u, v0, 0x00000008u, 0x00000038u, 0x039ba9d0u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 5568u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(
            0x0420cd64u, v2, 0x00000008u, 0x00000038u, 0x039ba9d0u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 4776u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(
            0x0420cd64u, v4, 0x00000008u, 0x00000058u, 0x039baa0cu, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 3976u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(
            0x0420cd64u, v6, 0x00000002u, 0x00000090u, 0x039baa48u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 3896u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(
            0x0420cd64u, v8, 0x00000004u, 0x00000010u, 0x039ba9e4u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 3592u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(
            0x0420cd64u, v10, 0x00000004u, 0x0000001cu, 0x039baab0u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 v12 = static_cast<u32>(a0 + 3240u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(
            0x0420cd64u, v12, 0x00000002u, 0x00000010u, 0x039baa20u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 v14 = static_cast<u32>(a0 + 3112u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(
            0x0420cd64u, v14, 0x00000003u, 0x00000010u, 0x039baa20u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 v16 = static_cast<u32>(a0 + 1780u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(
            0x0420cd64u, v16, 0x0000002au, 0x00000010u, 0x039ba9a8u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c17 = 0u;
#endif
        [[maybe_unused]] u32 v18 = static_cast<u32>(a0 + 1108u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(
            0x0420cd64u, v18, 0x0000002au, 0x00000010u, 0x039ba9a8u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c19 = 0u;
#endif
        [[maybe_unused]] u32 v20 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m22 = c19;
        if (static_cast<s32>(v20) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c21 = 0u;
#endif
            m22 = c21;
        }
        m23 = m22;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper2_039bd9f4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 4u));
    [[maybe_unused]] u32 v1 = (((v0 << 29) | (v0 >> 3)) & 0x00000001u);
    [[maybe_unused]] u32 m5 = 0x00000001u;
    [[maybe_unused]] u32 m6 = v1;
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 20u));
        [[maybe_unused]] u32 m4 = 0x00000001u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000001u)) {
            [[maybe_unused]] u32 m3 = 0x00000001u;
            if (static_cast<s32>(v2) != static_cast<s32>(0x00000002u)) {
                m3 = 0x00000000u;
            }
            m4 = m3;
        }
        m5 = m4;
        m6 = v2;
    }
    [[maybe_unused]] u32 v7 = (m5 & 0x000000ffu);
    return v7;
}

[[maybe_unused]] u32 fwdHelper2_039c5c94(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 2144u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 2148u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 980);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 =
        botw::abi::call<u32>(0x039be3c0u, a0, m4, a2, a3, a4, a5, a6, v0);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 496u));
    [[maybe_unused]] u32 v7 = static_cast<u32>(v6 + 16884u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a9301cu, v7, 0xffffffffu);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    return c8;
}

[[maybe_unused]] u32 fwdHelper2_039c7468(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a2) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 1608u);
        [[maybe_unused]] u32 m3 = v0;
        if (a1 < 0x0002u) {
            [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(a1) * 160);
            [[maybe_unused]] u32 v2 = (v0 + v1);
            m3 = v2;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03aee148u, m3, a2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 1928u);
    [[maybe_unused]] u32 m9 = v6;
    if (a1 < 0x0002u) {
        [[maybe_unused]] u32 v7 = (a1 << 2);
        [[maybe_unused]] u32 v8 = (v6 + v7);
        m9 = v8;
    }
    writeGuestU32(m9, a2);
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_039c843c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 28u), 0x1027a664u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b6ff0u, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            [[maybe_unused]] u32 v1 = (a1 & 0x00000001u);
            [[maybe_unused]] u32 m3 = c0;
            if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                m3 = c2;
            }
            m7 = m3;
        } else {
            writeGuestU32((a0 + 28u), 0x103509dcu);
            [[maybe_unused]] u32 v4 = (a1 & 0x00000001u);
            [[maybe_unused]] u32 m6 = a0;
            if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                m6 = c5;
            }
            m7 = m6;
        }
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_039cfdf8(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039b329cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 496u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ad4ed0u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32(0x10352a5cu);
        writeGuestU32((a0 + 540u), 0x00000000u);
        writeGuestU32((a0 + 568u), v3);
        writeGuestU32((a0 + 520u), 0x10352ab0u);
        writeGuestU32((a0 + 564u), 0x00000000u);
        writeGuestU32(a0, 0x10352a68u);
        writeGuestU32((a0 + 576u), 0x00000000u);
        writeGuestU32((a0 + 556u), 0x00000000u);
        writeGuestU32((a0 + 536u), 0x00000000u);
        writeGuestU32((a0 + 572u), 0x00000000u);
        writeGuestU32((a0 + 532u), 0x00000000u);
        writeGuestU32((a0 + 552u), 0x00000000u);
        writeGuestU32((a0 + 580u), 0x00000000u);
        writeGuestU32((a0 + 560u), 0x00000000u);
        writeGuestU32((a0 + 584u), 0x00000000u);
        writeGuestU32((a0 + 524u), 0x00000000u);
        writeGuestU32((a0 + 528u), 0x00000000u);
        writeGuestU32((a0 + 548u), 0x00000000u);
        writeGuestU32((a0 + 544u), 0x00000000u);
        m10 = c2;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000024cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x039b329cu, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 496u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03ad4ed0u, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            [[maybe_unused]] u32 v8 = readGuestU32(0x10352a5cu);
            writeGuestU32((c4 + 540u), 0x00000000u);
            writeGuestU32((c4 + 568u), v8);
            writeGuestU32((c4 + 520u), 0x10352ab0u);
            writeGuestU32((c4 + 564u), 0x00000000u);
            writeGuestU32(c4, 0x10352a68u);
            writeGuestU32((c4 + 576u), 0x00000000u);
            writeGuestU32((c4 + 556u), 0x00000000u);
            writeGuestU32((c4 + 536u), 0x00000000u);
            writeGuestU32((c4 + 572u), 0x00000000u);
            writeGuestU32((c4 + 532u), 0x00000000u);
            writeGuestU32((c4 + 552u), 0x00000000u);
            writeGuestU32((c4 + 580u), 0x00000000u);
            writeGuestU32((c4 + 560u), 0x00000000u);
            writeGuestU32((c4 + 584u), 0x00000000u);
            writeGuestU32((c4 + 524u), 0x00000000u);
            writeGuestU32((c4 + 528u), 0x00000000u);
            writeGuestU32((c4 + 548u), 0x00000000u);
            writeGuestU32((c4 + 544u), 0x00000000u);
            m9 = c7;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_039d1294(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039cf7ecu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 540u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b28890u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x039cf888u, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c4;
    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 548u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a5cc1cu, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x039cf850u, a0);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 m11 = c8;
    if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v9 = readGuestU32((a0 + 544u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a5df04u, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x039cf824u, a0);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
    [[maybe_unused]] u32 m15 = c12;
    if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v13 = readGuestU32((a0 + 556u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a5ef8cu, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        m15 = c14;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper2_039d13b8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039cf794u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 528u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b365c8u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x039cf7c0u, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c4;
    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 532u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b3d648u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x039cf888u, a0);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 m11 = c8;
    if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v9 = readGuestU32((a0 + 548u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a5cd7cu, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_039d3c68(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 892u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 652u);
    return v1;
}

[[maybe_unused]] u32 fwdHelper2_039d3c84(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 892u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 652u);
    return v1;
}

[[maybe_unused]] u32 fwdHelper2_039d5df8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039d5d50u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 924u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b07154u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x039d3cfcu, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c4;
    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 900u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b01294u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x039d3d28u, a0);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 m11 = c8;
    if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v9 = readGuestU32((a0 + 904u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03980998u, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_039d6d28(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039d3d60u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m8 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 520u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ae4aa0u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32((a1 + 520u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03ae4aecu, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = readGuestU8(a1);
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 908u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a697f4u, v6, v5, c2, c4);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_039d8348(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32(a0, 0x00000001u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03af14d0u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 36u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x00000000u);
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000028u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 4u);
            writeGuestU32(c2, 0x00000001u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03af14d0u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c2 + 28u), 0x00000000u);
            writeGuestU32((c2 + 36u), 0x00000000u);
            writeGuestU32((c2 + 32u), 0x00000000u);
            m5 = c4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_039da6e8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 532u));
    [[maybe_unused]] u32 m2 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03aa06a0u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x039d9944u, a0);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 m6 = c3;
    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 552u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03aba698u, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x039d9954u, a0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    [[maybe_unused]] u32 m10 = c7;
    if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 556u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03ab6750u, v8);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        m10 = c9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper2_039e2044(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03bf8bd0u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU32((a0 + 128u), 0x00000000u);
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_039e24e4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039e2174u, a0, a1, a3, a4);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c0;
    if (static_cast<s32>(a2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a2 + 12u));
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 4u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03bf9d9cu, v1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_039e6c54(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8(a0);
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x039e6a24u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU8(a0);
        [[maybe_unused]] u32 v4 = (v3 & 0xfffffffeu);
        writeGuestU8(a0, static_cast<u8>(v4));
        m5 = c2;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_039f2b14(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 80u));
    [[maybe_unused]] u32 v1 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
    [[maybe_unused]] u32 m2 = 0x00000001u;
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        m2 = 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = (m2 & 0x000000ffu);
    return v3;
}

[[maybe_unused]] u32 fwdHelper2_039f5fd0(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b2c334u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 24u), 0x103546bcu);
        writeGuestU32((a0 + 28u), 0x10354484u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000cc8u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b2c334u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 24u), 0x103546bcu);
            writeGuestU32((c1 + 28u), 0x10354484u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_039f6030(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b2c334u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 24u), 0x103548b4u);
        writeGuestU32((a0 + 28u), 0x103544f4u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000cc8u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b2c334u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 24u), 0x103548b4u);
            writeGuestU32((c1 + 28u), 0x103544f4u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_039f6b24(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000224u, a0, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04211384u, c0, 0x00000224u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b2e87cu, c0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((c0 + 24u), 0x103547ecu);
        writeGuestU32((c0 + 28u), 0x103544bcu);
        m3 = c2;
    }
    return c0;
}

[[maybe_unused]] u32 fwdHelper2_039f6bc8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000224u, a0, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04211384u, c0, 0x00000224u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b2e87cu, c0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((c0 + 24u), 0x103549e4u);
        writeGuestU32((c0 + 28u), 0x1035452cu);
        m3 = c2;
    }
    return c0;
}

[[maybe_unused]] u32 fwdHelper2_039f6c34(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000208u, a0, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = 0u;
    [[maybe_unused]] u32 m3 = 0u;
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        m2 = c0;
        m3 = 0x00000000u;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x039f70e8u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((c0 + 24u), 0x10354becu);
        writeGuestU32((c0 + 28u), 0x10354cccu);
        m2 = c1;
        m3 = c0;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_039f6c9c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000208u, a0, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = 0u;
    [[maybe_unused]] u32 m3 = 0u;
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        m2 = c0;
        m3 = 0x00000000u;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x039f7314u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((c0 + 24u), 0x10354d04u);
        writeGuestU32((c0 + 28u), 0x10354de4u);
        m2 = c1;
        m3 = c0;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_039f780c(u32 a0) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32(a0, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a777d8u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 364u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a75964u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 428u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a82f34u, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        writeGuestU32((a0 + 808u), 0x00000500u);
        writeGuestU32((a0 + 812u), 0x000002d0u);
        m14 = c5;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000330u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v7 = static_cast<u32>(c6 + 4u);
            writeGuestU32(c6, 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a777d8u, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = static_cast<u32>(c6 + 364u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a75964u, v9);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 v11 = static_cast<u32>(c6 + 428u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a82f34u, v11);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            writeGuestU32((c6 + 808u), 0x00000500u);
            writeGuestU32((c6 + 812u), 0x000002d0u);
            m13 = c12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper2_039fda98(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28232u));
    [[maybe_unused]] u32 v1 = (((v0 << 26) | (v0 >> 6)) & 0x00000001u);
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = (((v0 << 15) | (v0 >> 17)) & 0x00000001u);
        [[maybe_unused]] u32 m10 = a0;
        if (static_cast<s32>(v2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x039fcb90u, a0, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 m8 = c3;
            if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v4 = readGuestU32((a0 + 28232u));
                [[maybe_unused]] u32 v5 = (v4 & 0x00000001u);
                [[maybe_unused]] u32 m7 = c3;
                if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x039fd9dcu, a0, a1);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    m7 = c6;
                }
                m8 = m7;
            }
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x039fcd0cu, a0);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            m10 = c9;
        }
        m11 = m10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_039fffa0(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x10263910u);
            writeGuestU32(a0, 0x103554f4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), 0x10263910u);
                writeGuestU32(c0, 0x103554f4u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 8u), 0x103558acu);
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32((c2 + 4u), 0x10263910u);
                writeGuestU32(c2, 0x103554f4u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x10263910u);
                    writeGuestU32(c3, 0x103554f4u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 8u), 0x103558acu);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03a00168(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 m2 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x039854c4u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32(a0, 0x00000000u);
        m2 = c1;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper2_03a001ac(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v3 = (v1 & 0xfffffffeu);
    [[maybe_unused]] u32 v4 = readGuestU32((a0 + 12u));
    writeGuestU32((a0 + 32u), v3);
    [[maybe_unused]] u32 v5 = (v4 * v2);
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 24u), 0x00000000u);
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 m8 = v0;
    if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 16u));
        writeGuestU32((a0 + 28u), 0x00000000u);
        m8 = v7;
    }
    [[maybe_unused]] u32 v9 = readGuestU32((a0 + 4u));
    if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), 0x00000000u);
    }
    [[maybe_unused]] u32 v10 = readGuestU32((a0 + 8u));
    if (static_cast<s32>(v10) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 8u), 0x00000000u);
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 =
        botw::abi::call<u32>(0x03a00168u, a0, a1, a2, a3, a4, a5, v10, v3);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
    [[maybe_unused]] u32 v12 = readGuestU32((a0 + 36u));
    [[maybe_unused]] u32 m14 = v12;
    if (static_cast<s32>(v12) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e6d0u, v12);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        writeGuestU32((a0 + 36u), 0x00000000u);
        m14 = c13;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper2_03a00798(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb668u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v3 =
        static_cast<u32>(static_cast<s32>(static_cast<s16>(readGuestU16((a0 + 8u)))));
    if (static_cast<s32>(v3) < static_cast<s32>(v2)) {
        [[maybe_unused]] u32 v4 =
            static_cast<u32>(static_cast<s32>(static_cast<s16>(readGuestU16((a0 + 8u)))));
        [[maybe_unused]] u32 v5 = static_cast<u32>(v4 + 1u);
        writeGuestU16((a0 + 8u), static_cast<u16>(v5));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bb69cu, v0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        return v4;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030bb69cu, v0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    return 0xffffffffu;
}

[[maybe_unused]] u32 fwdHelper2_03a02ab8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 28u), 0x1035648cu);
        writeGuestU32((a0 + 452u), 0x103564c4u);
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 28u), 0x1035614cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a98038u, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m4 = m1;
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

[[maybe_unused]] u32 fwdHelper2_03a05198(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 1464u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac4e2cu, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 1464u), 0x00000000u);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03a05230(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 1456u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac4e2cu, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 1456u), 0x00000000u);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03a0d2a4(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 788u), 0x10356e4cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a7732cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 344u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a75964u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 408u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a82f34u, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m12 = c4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000318u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
            writeGuestU32((c5 + 788u), 0x10356e4cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a7732cu, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c5 + 344u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a75964u, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = static_cast<u32>(c5 + 408u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a82f34u, v9);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_03a0d9c0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 2056u));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 2884u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03af1244u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 52u);
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 2884u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(0x03af129cu, v4, 0x00000000u, 0x00000001u, v3);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03a0f3e0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 28u), 0x103579b0u);
        writeGuestU32((a0 + 476u), 0x103579e8u);
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 28u), 0x10357670u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a980e4u, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m4 = m1;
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

[[maybe_unused]] u32 fwdHelper2_03a1160c(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x10263910u);
            writeGuestU32(a0, 0x10357ff0u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), 0x10263910u);
                writeGuestU32(c0, 0x10357ff0u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x103583a8u);
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32((c2 + 4u), 0x10263910u);
                writeGuestU32(c2, 0x10357ff0u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x10263910u);
                    writeGuestU32(c3, 0x10357ff0u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 12u), 0x00000000u);
            writeGuestU32((c2 + 8u), 0x103583a8u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03a12680(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 780u));
    [[maybe_unused]] u32 v1 = (((v0 << 30) | (v0 >> 2)) & 0x00000001u);
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 820u));
        m3 = v2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03a126a8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 784u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = v0;
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            m3 = 0x00000001u;
        }
        m4 = v2;
        m5 = m3;
    }
    [[maybe_unused]] u32 v6 = (m5 & 0x000000ffu);
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_03a14680(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 780u));
    [[maybe_unused]] u32 v1 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
    [[maybe_unused]] u32 v2 = (v1 ^ 0x0001u);
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = (((v0 << 29) | (v0 >> 3)) & 0x00000001u);
        [[maybe_unused]] u32 v4 = (v3 ^ 0x0001u);
        [[maybe_unused]] u32 m6 = a0;
        if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a12720u, a0);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        m7 = m6;
    }
    [[maybe_unused]] u32 v8 = readGuestU32((a0 + 784u));
    [[maybe_unused]] u32 v9 = (v8 & 0xffffff7fu);
    writeGuestU32((a0 + 784u), v9);
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03a173e0(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00034020u, a2, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a16eccu, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 24u));
    writeGuestU32((a0 + 20u), m2);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a16f8cu, m2, a1, v3, a2, a3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper2_03a1b1c8(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x10359450u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 28u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000003u, 0x00000034u, 0x03a1baecu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 188u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb49cu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m10 = c3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x000000f8u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            writeGuestU32(c4, 0x10359450u);
            [[maybe_unused]] u32 v5 = static_cast<u32>(c4 + 28u);
            writeGuestU32((c4 + 24u), 0x00000000u);
            writeGuestU32((c4 + 20u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x0420cbd8u, v5, 0x00000003u, 0x00000034u, 0x03a1baecu);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c4 + 188u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030bb49cu, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_03a1c260(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 20u);
        writeGuestU32(a0, 0x10359cf4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000001u, 0x00000060u, 0x03a7c1dcu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000074u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 20u);
            writeGuestU32(c2, 0x10359cf4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 =
                botw::abi::call<u32>(0x0420cbd8u, v3, 0x00000001u, 0x00000060u, 0x03a7c1dcu);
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

[[maybe_unused]] u32 fwdHelper2_03a1f6f4(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU8(a0, static_cast<u8>(0x00000000u));
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c0, static_cast<u8>(0x00000000u));
            }
            m1 = c0;
        }
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000005u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU8(c2, static_cast<u8>(0x00000000u));
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c3, static_cast<u8>(0x00000000u));
                }
                m4 = c3;
            }
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03a21288(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 176u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x039e0cecu, v0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        if (static_cast<s32>(a1) == static_cast<s32>(0x00000000u)) {
            if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
                return 0x00000001u;
            }
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 176u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x039e0ca4u, v2, a0);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            return c3;
        }
        [[maybe_unused]] u32 v4 = readGuestU8((a0 + 196u));
        if (static_cast<s32>(v4) == static_cast<s32>(0x00000000u)) {
            if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
                return 0x00000001u;
            }
            [[maybe_unused]] u32 v5 = readGuestU32((a0 + 176u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x039e0ca4u, v5, a0);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            return c6;
        }
        [[maybe_unused]] u32 v7 = readGuestU8((a0 + 48u));
        if (static_cast<s32>(v7) == static_cast<s32>(0x00000000u)) {
            if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
                return 0x00000001u;
            }
            [[maybe_unused]] u32 v8 = readGuestU32((a0 + 176u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x039e0ca4u, v8, a0);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            return c9;
        }
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            return 0x00000001u;
        }
        [[maybe_unused]] u32 v10 = readGuestU32((a0 + 176u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x039e0c60u, v10, a0);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        return c11;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03a23c6c(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x10263910u);
            writeGuestU32(a0, 0x1035ae4cu);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), 0x10263910u);
                writeGuestU32(c0, 0x1035ae4cu);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x1035aeb0u);
        writeGuestU32((a0 + 20u), 0xffffffffu);
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32((c2 + 4u), 0x10263910u);
                writeGuestU32(c2, 0x1035ae4cu);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x10263910u);
                    writeGuestU32(c3, 0x1035ae4cu);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 28u), 0x00000000u);
            writeGuestU32((c2 + 24u), 0x00000000u);
            writeGuestU32((c2 + 12u), 0x00000000u);
            writeGuestU32((c2 + 8u), 0x1035aeb0u);
            writeGuestU32((c2 + 20u), 0xffffffffu);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03a26258(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a27300u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU16((a0 + 30u));
        writeGuestU32((a0 + 48u), 0x00000000u);
        [[maybe_unused]] u32 v2 = (v1 | 0x2000u);
        writeGuestU32((a0 + 44u), 0x00000000u);
        writeGuestU16((a0 + 30u), static_cast<u16>(v2));
        writeGuestU32((a0 + 16u), 0x1035b190u);
        writeGuestU32((a0 + 56u), 0x00000000u);
        writeGuestU32((a0 + 52u), 0x00000000u);
        m8 = c0;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a27300u, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = readGuestU16((c3 + 30u));
            writeGuestU32((c3 + 48u), 0x00000000u);
            [[maybe_unused]] u32 v6 = (v5 | 0x2000u);
            writeGuestU32((c3 + 44u), 0x00000000u);
            writeGuestU16((c3 + 30u), static_cast<u16>(v6));
            writeGuestU32((c3 + 16u), 0x1035b190u);
            writeGuestU32((c3 + 56u), 0x00000000u);
            writeGuestU32((c3 + 52u), 0x00000000u);
            m7 = c4;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03a28cc4(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a288a4u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 16u), 0x1035b580u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000044u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a288a4u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 16u), 0x1035b580u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a28fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), a1);
        writeGuestU32((a0 + 12u), a3);
        writeGuestU32(a0, 0x1035b794u);
        writeGuestU32((a0 + 8u), a2);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 4u), a1);
            writeGuestU32((c0 + 12u), a3);
            writeGuestU32(c0, 0x1035b794u);
            writeGuestU32((c0 + 8u), a2);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03a29a78(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a26258u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 16u), 0x1035b7c4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a2706cu, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU16((a0 + 30u));
        [[maybe_unused]] u32 v3 = (v2 | 0x0020u);
        writeGuestU16((a0 + 30u), static_cast<u16>(v3));
        m10 = c1;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a26258u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 16u), 0x1035b7c4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a2706cu, c4);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = readGuestU16((c4 + 30u));
            [[maybe_unused]] u32 v8 = (v7 | 0x0020u);
            writeGuestU16((c4 + 30u), static_cast<u16>(v8));
            m9 = c6;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_03a2b294(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a26258u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 16u), 0x1035baf0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a2706cu, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a26258u, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((c2 + 16u), 0x1035baf0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a2706cu, c2);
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

[[maybe_unused]] u32 fwdHelper2_03a2b454(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a26258u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 16u), 0x1035bc7cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a2706cu, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a26258u, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((c2 + 16u), 0x1035bc7cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a2706cu, c2);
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

[[maybe_unused]] u32 fwdHelper2_03a2b900(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a28f2cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32(0x1035bdd4u);
        [[maybe_unused]] u32 v2 = readGuestU32(0x1035bdccu);
        writeGuestU32((a0 + 20u), 0x00000000u);
        [[maybe_unused]] u32 v3 = readGuestU32(0x1035bdd8u);
        writeGuestU8((a0 + 72u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 40u), v2);
        writeGuestU32((a0 + 56u), v3);
        writeGuestU32((a0 + 44u), v2);
        [[maybe_unused]] u32 v4 = readGuestU32(0x1035bdd0u);
        writeGuestU32((a0 + 60u), v1);
        writeGuestU32((a0 + 68u), v1);
        writeGuestU32((a0 + 48u), v4);
        writeGuestU32((a0 + 36u), v2);
        writeGuestU32((a0 + 32u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x1035be48u);
        writeGuestU32((a0 + 64u), v1);
        writeGuestU32((a0 + 52u), v1);
        writeGuestU32((a0 + 28u), 0x00000000u);
        m12 = c0;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000004cu);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a28f2cu, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = readGuestU32(0x1035bdd4u);
            [[maybe_unused]] u32 v8 = readGuestU32(0x1035bdccu);
            writeGuestU32((c5 + 20u), 0x00000000u);
            [[maybe_unused]] u32 v9 = readGuestU32(0x1035bdd8u);
            writeGuestU8((c5 + 72u), static_cast<u8>(0x00000001u));
            writeGuestU32((c5 + 40u), v8);
            writeGuestU32((c5 + 56u), v9);
            writeGuestU32((c5 + 44u), v8);
            [[maybe_unused]] u32 v10 = readGuestU32(0x1035bdd0u);
            writeGuestU32((c5 + 60u), v7);
            writeGuestU32((c5 + 68u), v7);
            writeGuestU32((c5 + 48u), v10);
            writeGuestU32((c5 + 36u), v8);
            writeGuestU32((c5 + 32u), 0x00000000u);
            writeGuestU32((c5 + 24u), 0x00000000u);
            writeGuestU32((c5 + 16u), 0x1035be48u);
            writeGuestU32((c5 + 64u), v7);
            writeGuestU32((c5 + 52u), v7);
            writeGuestU32((c5 + 28u), 0x00000000u);
            m11 = c6;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_03a2c378(u32 a0) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m4 = 0u;
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a26258u, a0);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            writeGuestU8((a0 + 60u), static_cast<u8>(0x00000000u));
            writeGuestU32((a0 + 64u), 0x00000000u);
            writeGuestU8((a0 + 61u), static_cast<u8>(0x00000001u));
            writeGuestU32((a0 + 16u), 0x1035b42cu);
            m4 = c0;
            m5 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000044u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            [[maybe_unused]] u32 m3 = c1;
            if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a26258u, c1);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                writeGuestU8((c1 + 60u), static_cast<u8>(0x00000000u));
                writeGuestU32((c1 + 64u), 0x00000000u);
                writeGuestU8((c1 + 61u), static_cast<u8>(0x00000001u));
                writeGuestU32((c1 + 16u), 0x1035b42cu);
                m3 = c2;
            }
            m4 = m3;
            m5 = c1;
        }
        writeGuestU32((a0 + 68u), 0x00000000u);
        writeGuestU8((a0 + 76u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 16u), 0x1035beb8u);
        writeGuestU32((a0 + 72u), 0x00000000u);
        m14 = m4;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000050u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m11 = 0u;
            [[maybe_unused]] u32 m12 = 0u;
            if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a26258u, c6);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                writeGuestU8((c6 + 60u), static_cast<u8>(0x00000000u));
                writeGuestU32((c6 + 64u), 0x00000000u);
                writeGuestU8((c6 + 61u), static_cast<u8>(0x00000001u));
                writeGuestU32((c6 + 16u), 0x1035b42cu);
                m11 = c7;
                m12 = c6;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000044u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                [[maybe_unused]] u32 m10 = c8;
                if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a26258u, c8);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    writeGuestU8((c8 + 60u), static_cast<u8>(0x00000000u));
                    writeGuestU32((c8 + 64u), 0x00000000u);
                    writeGuestU8((c8 + 61u), static_cast<u8>(0x00000001u));
                    writeGuestU32((c8 + 16u), 0x1035b42cu);
                    m10 = c9;
                }
                m11 = m10;
                m12 = c8;
            }
            writeGuestU32((c6 + 68u), 0x00000000u);
            writeGuestU8((c6 + 76u), static_cast<u8>(0x00000000u));
            writeGuestU32((c6 + 16u), 0x1035beb8u);
            writeGuestU32((c6 + 72u), 0x00000000u);
            m13 = m11;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper2_03a2dbc4(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a28f2cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x1035c314u);
        writeGuestU32((a0 + 40u), 0x00000000u);
        writeGuestU32((a0 + 36u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        [[maybe_unused]] u32 v1 = readGuestU32(0x10549db0u);
        writeGuestU32((a0 + 44u), v1);
        [[maybe_unused]] u32 v2 = readGuestU32(0x10549db4u);
        writeGuestU32((a0 + 48u), v2);
        m8 = c0;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000034u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a28f2cu, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c3 + 20u), 0x00000000u);
            writeGuestU32((c3 + 16u), 0x1035c314u);
            writeGuestU32((c3 + 40u), 0x00000000u);
            writeGuestU32((c3 + 36u), 0x00000000u);
            writeGuestU32((c3 + 32u), 0x00000000u);
            writeGuestU32((c3 + 28u), 0x00000000u);
            writeGuestU32((c3 + 24u), 0x00000000u);
            [[maybe_unused]] u32 v5 = readGuestU32(0x10549db0u);
            writeGuestU32((c3 + 44u), v5);
            [[maybe_unused]] u32 v6 = readGuestU32(0x10549db4u);
            writeGuestU32((c3 + 48u), v6);
            m7 = c4;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03a2ec34(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
    [[maybe_unused]] u32 m2 = a0;
    if (a1 == v0) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a2de18u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 40u));
    [[maybe_unused]] u32 m4 = v3;
    if (a1 == v3) {
        writeGuestU32((a0 + 40u), 0x00000000u);
        m4 = 0x00000000u;
    }
    return m2;
}

[[maybe_unused]] void fwdHelper2_03a2f224(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32(a1);
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 12u);
    [[maybe_unused]] u32 m4 = v0;
    [[maybe_unused]] u32 m5 = v1;
    if (v0 < 0x0002u) {
        [[maybe_unused]] u32 v2 = (v0 << 2);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32(m5, a2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03a306a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 =
        botw::abi::call<u32>(0x03a30258u, a0, v0, a1, a2, 0x00000000u, 0xffffffffu, a4);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m8 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m7 = c1;
        if (static_cast<s32>(a3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 84u));
            [[maybe_unused]] u32 v3 = (v2 & 0x00000001u);
            [[maybe_unused]] u32 m6 = c1;
            if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32((a0 + 12u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a305a8u, a0, v4);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                m6 = c5;
            }
            m7 = m6;
        }
        m8 = m7;
    }
    return c1;
}

[[maybe_unused]] u32 fwdHelper2_03a30730(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a30258u, a0, v0, a1, a2, a3, a4);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m8 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m7 = c1;
        if (static_cast<s32>(a5) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 84u));
            [[maybe_unused]] u32 v3 = (v2 & 0x00000001u);
            [[maybe_unused]] u32 m6 = c1;
            if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = readGuestU32((a0 + 12u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a305a8u, a0, v4);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                m6 = c5;
            }
            m7 = m6;
        }
        m8 = m7;
    }
    return c1;
}

[[maybe_unused]] u32 fwdHelper2_03a30ecc(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c4adc0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU8((a0 + 28u), static_cast<u8>(0x00000000u));
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c4adc0u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU8((c1 + 28u), static_cast<u8>(0x00000000u));
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a315d0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 76u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c540d4u, 0x00000058u, 0x00000004u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a2f540u, c1, v0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper2_03a339bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m17 = 0u;
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a3420cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 192u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x1035c72cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a47458u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0308e5a0u, 0x000001a8u, c1, 0x00000004u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m4 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a4c89cu, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        writeGuestU32((a0 + 192u), m4);
        [[maybe_unused]] u32 v5 = readGuestU32((a3 + 24u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a4c980u, m4, c1, a0, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m17 = c6;
        m18 = c1;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x000000c4u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        [[maybe_unused]] u32 m16 = a2;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a3420cu, c7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            writeGuestU32((c7 + 192u), 0x00000000u);
            writeGuestU32((c7 + 8u), 0x1035c72cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a47458u, c8);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 =
                botw::abi::call<u32>(0x0308e5a0u, 0x000001a8u, c9, 0x00000004u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 m12 = c10;
            if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a4c89cu, c10);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                m12 = c11;
            }
            writeGuestU32((c7 + 192u), m12);
            [[maybe_unused]] u32 v13 = readGuestU32((a3 + 24u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a4c980u, m12, c9, c7, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
            m16 = c9;
        }
        m17 = m15;
        m18 = m16;
        m19 = c7;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper2_03a33a80(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m15 = 0u;
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a34290u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035c72cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a47458u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0308e5a0u, 0x000001a8u, c1, 0x00000004u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m4 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a4c89cu, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        writeGuestU32((a0 + 192u), m4);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a4c980u, m4, c1, a0, a2);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m15 = c5;
        m16 = c1;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x000000c4u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        [[maybe_unused]] u32 m14 = a1;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a34290u, c6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((c6 + 8u), 0x1035c72cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a47458u, c7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 =
                botw::abi::call<u32>(0x0308e5a0u, 0x000001a8u, c8, 0x00000004u);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 m11 = c9;
            if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a4c89cu, c9);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                m11 = c10;
            }
            writeGuestU32((c6 + 192u), m11);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a4c980u, m11, c8, c6, a2);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
            m14 = c8;
        }
        m15 = m13;
        m16 = m14;
        m17 = c6;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper2_03a33d04(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m17 = 0u;
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a36144u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 216u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x1035c7e4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a47458u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0308e5a0u, 0x000001a8u, c1, 0x00000004u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m4 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a4c89cu, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        writeGuestU32((a0 + 216u), m4);
        [[maybe_unused]] u32 v5 = readGuestU32((a3 + 24u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a4c980u, m4, c1, a0, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m17 = c6;
        m18 = c1;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x000000dcu);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        [[maybe_unused]] u32 m16 = a2;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a36144u, c7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            writeGuestU32((c7 + 216u), 0x00000000u);
            writeGuestU32((c7 + 8u), 0x1035c7e4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a47458u, c8);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 =
                botw::abi::call<u32>(0x0308e5a0u, 0x000001a8u, c9, 0x00000004u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 m12 = c10;
            if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a4c89cu, c10);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                m12 = c11;
            }
            writeGuestU32((c7 + 216u), m12);
            [[maybe_unused]] u32 v13 = readGuestU32((a3 + 24u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a4c980u, m12, c9, c7, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
            m16 = c9;
        }
        m17 = m15;
        m18 = m16;
        m19 = c7;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper2_03a33dc8(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m15 = 0u;
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a361c8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 216u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x1035c7e4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a47458u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0308e5a0u, 0x000001a8u, c1, 0x00000004u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m4 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a4c89cu, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        writeGuestU32((a0 + 216u), m4);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a4c980u, m4, c1, a0, a2);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m15 = c5;
        m16 = c1;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x000000dcu);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        [[maybe_unused]] u32 m14 = a1;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a361c8u, c6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((c6 + 216u), 0x00000000u);
            writeGuestU32((c6 + 8u), 0x1035c7e4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a47458u, c7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 =
                botw::abi::call<u32>(0x0308e5a0u, 0x000001a8u, c8, 0x00000004u);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 m11 = c9;
            if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a4c89cu, c9);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                m11 = c10;
            }
            writeGuestU32((c6 + 216u), m11);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a4c980u, m11, c8, c6, a2);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
            m14 = c8;
        }
        m15 = m13;
        m16 = m14;
        m17 = c6;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper2_03a34054(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c48004u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035c894u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000b0u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c48004u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035c894u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a340d8(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c48088u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035c894u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000b0u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c48088u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035c894u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a3420c(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c48290u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035c944u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000c0u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c48290u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035c944u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a34290(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c48464u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035c944u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000c0u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c48464u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035c944u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a343c4(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c4952cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035c9fcu);
        [[maybe_unused]] u32 v1 = readGuestU32((a2 + 28u));
        writeGuestU32((a0 + 164u), v1);
        m6 = c0;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c4952cu, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((c2 + 8u), 0x1035c9fcu);
            [[maybe_unused]] u32 v4 = readGuestU32((a2 + 28u));
            writeGuestU32((c2 + 164u), v4);
            m5 = c3;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03a34440(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c49888u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 164u), a2);
        writeGuestU32((a0 + 8u), 0x1035c9fcu);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c49888u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 164u), a2);
            writeGuestU32((c1 + 8u), 0x1035c9fcu);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a345e8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a350bcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035caacu);
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 256u));
        writeGuestU32((a0 + 260u), 0x00000000u);
        writeGuestU32((a0 + 256u), v1);
        writeGuestU32((a0 + 264u), 0x00000000u);
        m6 = c0;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000010cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a350bcu, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((c2 + 8u), 0x1035caacu);
            [[maybe_unused]] u32 v4 = readGuestU32((a1 + 256u));
            writeGuestU32((c2 + 260u), 0x00000000u);
            writeGuestU32((c2 + 256u), v4);
            writeGuestU32((c2 + 264u), 0x00000000u);
            m5 = c3;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03a34a08(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c4952cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035cbecu);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000a4u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c4952cu, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035cbecu);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a34a7c(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c49888u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035cbecu);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000a4u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c49888u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035cbecu);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a350bc(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c4babcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035cd28u);
        [[maybe_unused]] u32 v1 = readGuestU32((a2 + 76u));
        [[maybe_unused]] u32 m4 = c0;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 32u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a34fb8u, a0, v2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        m12 = m4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000100u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03c4babcu, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c5 + 8u), 0x1035cd28u);
            [[maybe_unused]] u32 v7 = readGuestU32((a2 + 76u));
            [[maybe_unused]] u32 m10 = c6;
            if (static_cast<s32>(v7) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v8 = static_cast<u32>(v7 + 32u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a34fb8u, c5, v8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            m11 = m10;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_03a36144(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c4d230u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035ce70u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000d8u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c4d230u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035ce70u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a361c8(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c4d6e0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035ce70u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000d8u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c4d6e0u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035ce70u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a363a4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e620u);
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000030u, a0, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a59d4u, c1, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 12u), 0x1035d014u);
            m3 = c2;
        }
        writeGuestU32(0x1047e624u, c1);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a362fcu, c1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(0x1047e620u, m5);
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03a369c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = (a1 << 2);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    [[maybe_unused]] u32 v6 = readGuestU32(m5);
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_03a369e4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = (a1 << 2);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    [[maybe_unused]] u32 v6 = readGuestU32(m5);
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_03a37a70(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e628u);
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000030u, a0, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a59d4u, c1, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 12u), 0x1035d1fcu);
            m3 = c2;
        }
        writeGuestU32(0x1047e62cu, c1);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a3799cu, c1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(0x1047e628u, m5);
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03a38110(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
        writeGuestU32((a0 + 12u), 0x1035d20cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a38010u, v0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 24u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a42fa0u, v2, 0x00000002u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a5ab4u, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper2_03a38a28(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m6 = 0u;
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m1 = 0u;
            if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
                writeGuestU32((a0 + 4u), 0x00000000u);
                writeGuestU32((a0 + 8u), 0x10418838u);
                writeGuestU32(a0, 0x00000000u);
                m1 = a0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c0 + 4u), 0x00000000u);
                    writeGuestU32((c0 + 8u), 0x10418838u);
                    writeGuestU32(c0, 0x00000000u);
                }
                m1 = c0;
            }
            writeGuestU32((a0 + 8u), 0x1035d23cu);
            m6 = m1;
            m7 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m5 = c2;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m4 = 0u;
                if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                    writeGuestU32((c2 + 4u), 0x00000000u);
                    writeGuestU32((c2 + 8u), 0x10418838u);
                    writeGuestU32(c2, 0x00000000u);
                    m4 = c2;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c3 + 4u), 0x00000000u);
                        writeGuestU32((c3 + 8u), 0x10418838u);
                        writeGuestU32(c3, 0x00000000u);
                    }
                    m4 = c3;
                }
                writeGuestU32((c2 + 8u), 0x1035d23cu);
                m5 = m4;
            }
            m6 = m5;
            m7 = c2;
        }
        writeGuestU32((a0 + 8u), 0x1035d24cu);
        m18 = m6;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m15 = 0u;
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m10 = 0u;
                if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32((c8 + 8u), 0x10418838u);
                    writeGuestU32(c8, 0x00000000u);
                    m10 = c8;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c9 + 4u), 0x00000000u);
                        writeGuestU32((c9 + 8u), 0x10418838u);
                        writeGuestU32(c9, 0x00000000u);
                    }
                    m10 = c9;
                }
                writeGuestU32((c8 + 8u), 0x1035d23cu);
                m15 = m10;
                m16 = c8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                [[maybe_unused]] u32 m14 = c11;
                if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m13 = 0u;
                    if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
                        writeGuestU32((c11 + 4u), 0x00000000u);
                        writeGuestU32((c11 + 8u), 0x10418838u);
                        writeGuestU32(c11, 0x00000000u);
                        m13 = c11;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c12 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c12 = 0u;
#endif
                        if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c12 + 4u), 0x00000000u);
                            writeGuestU32((c12 + 8u), 0x10418838u);
                            writeGuestU32(c12, 0x00000000u);
                        }
                        m13 = c12;
                    }
                    writeGuestU32((c11 + 8u), 0x1035d23cu);
                    m14 = m13;
                }
                m15 = m14;
                m16 = c11;
            }
            writeGuestU32((c8 + 8u), 0x1035d24cu);
            m17 = m15;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper2_03a38ad0(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04216fecu, v0, a2);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) < static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a38bf4u, a1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        return c2;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m6 = c1;
    [[maybe_unused]] u32 m7 = 0x00000000u;
    if (c1 < v3) {
        [[maybe_unused]] u32 v4 = readGuestU32(a0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x04217108u, v4, c1);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
        m7 = c5;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x042173acu, a0, c1);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 v9 = (c8 >> 1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a38c34u, a1, v9, m7);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
    return c10;
}

[[maybe_unused]] u32 fwdHelper2_03a38c34(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), a1);
        writeGuestU32(a0, a2);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 4u), a1);
            writeGuestU32(c0, a2);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03a38d4c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a1);
        writeGuestU32(a0, v0);
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 4u));
        writeGuestU32((a0 + 4u), v1);
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = readGuestU32(a1);
            writeGuestU32(c2, v3);
            [[maybe_unused]] u32 v4 = readGuestU32((a1 + 4u));
            writeGuestU32((c2 + 4u), v4);
        }
        m5 = c2;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a3b2f4(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 8u), a2);
        writeGuestU32((a0 + 4u), a1);
        writeGuestU32(a0, 0x1035d3dcu);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 8u), a2);
            writeGuestU32((c0 + 4u), a1);
            writeGuestU32(c0, 0x1035d3dcu);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03a3c12c(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x1035d504u);
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x00000000u);
            writeGuestU32(a0, 0x00000000u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), 0x00000000u);
                writeGuestU32(c0, 0x00000000u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 8u), 0x00000000u);
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            writeGuestU32((c2 + 12u), 0x1035d504u);
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32((c2 + 4u), 0x00000000u);
                writeGuestU32(c2, 0x00000000u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x00000000u);
                    writeGuestU32(c3, 0x00000000u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 8u), 0x00000000u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03a3c554(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 16u), 0x1035d708u);
        [[maybe_unused]] u32 m6 = 0u;
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m1 = 0u;
            if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
                writeGuestU32(a0, a0);
                writeGuestU32((a0 + 4u), a0);
                writeGuestU32((a0 + 8u), 0x00000000u);
                m1 = a0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(
                    0x0308e578u, 0x0000000cu, a1, a2, a3, a4, a5, a6, 0x1035d708u);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c0, c0);
                    writeGuestU32((c0 + 4u), c0);
                    writeGuestU32((c0 + 8u), 0x00000000u);
                }
                m1 = c0;
            }
            writeGuestU32((a0 + 12u), 0xffffffffu);
            m6 = m1;
            m7 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0308e578u, 0x00000010u, a1, a2, a3, a4, a5, a6, 0x1035d708u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m5 = c2;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m4 = 0u;
                if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                    writeGuestU32(c2, c2);
                    writeGuestU32((c2 + 4u), c2);
                    writeGuestU32((c2 + 8u), 0x00000000u);
                    m4 = c2;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c3, c3);
                        writeGuestU32((c3 + 4u), c3);
                        writeGuestU32((c3 + 8u), 0x00000000u);
                    }
                    m4 = c3;
                }
                writeGuestU32((c2 + 12u), 0xffffffffu);
                m5 = m4;
            }
            m6 = m5;
            m7 = c2;
        }
        writeGuestU32((a0 + 12u), 0x00000010u);
        m18 = m6;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            writeGuestU32((c8 + 16u), 0x1035d708u);
            [[maybe_unused]] u32 m15 = 0u;
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m10 = 0u;
                if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                    writeGuestU32(c8, c8);
                    writeGuestU32((c8 + 4u), c8);
                    writeGuestU32((c8 + 8u), 0x00000000u);
                    m10 = c8;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c9, c9);
                        writeGuestU32((c9 + 4u), c9);
                        writeGuestU32((c9 + 8u), 0x00000000u);
                    }
                    m10 = c9;
                }
                writeGuestU32((c8 + 12u), 0xffffffffu);
                m15 = m10;
                m16 = c8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                [[maybe_unused]] u32 m14 = c11;
                if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m13 = 0u;
                    if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
                        writeGuestU32(c11, c11);
                        writeGuestU32((c11 + 4u), c11);
                        writeGuestU32((c11 + 8u), 0x00000000u);
                        m13 = c11;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c12 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c12 = 0u;
#endif
                        if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32(c12, c12);
                            writeGuestU32((c12 + 4u), c12);
                            writeGuestU32((c12 + 8u), 0x00000000u);
                        }
                        m13 = c12;
                    }
                    writeGuestU32((c11 + 12u), 0xffffffffu);
                    m14 = m13;
                }
                m15 = m14;
                m16 = c11;
            }
            writeGuestU32((c8 + 12u), 0x00000010u);
            m17 = m15;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper2_03a3cf10(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 32u), a3);
        writeGuestU32((a0 + 28u), a2);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32(a0, a1);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 32u), a3);
            writeGuestU32((c0 + 28u), a2);
            writeGuestU32((c0 + 24u), 0x00000000u);
            writeGuestU32(c0, a1);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03a3e8ac(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 150u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v0)));
    [[maybe_unused]] u32 m7 = 0x00000001u;
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000001u)) {
        [[maybe_unused]] u32 v2 = readGuestU8((a0 + 149u));
        [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v2)));
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v1) <= static_cast<s32>(0x00000001u)) {
            m6 = 0x00000000u;
        } else {
            [[maybe_unused]] u32 m5 = 0x00000001u;
            if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m4 = 0x00000001u;
                if (static_cast<s32>(v1) != static_cast<s32>(0x00000003u)) {
                    m4 = 0x00000000u;
                }
                m5 = m4;
            }
            m6 = m5;
        }
        m7 = m6;
    }
    [[maybe_unused]] u32 v8 = (m7 & 0x000000ffu);
    return v8;
}

[[maybe_unused]] u32 fwdHelper2_03a416ec(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b9f39cu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b9f3f4u, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] void fwdHelper2_03a42aa8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 m3 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = (v1 + a1);
        m3 = v2;
    }
    writeGuestU8(m3, static_cast<u8>(0xffffffffu));
    return;
}

[[maybe_unused]] u32 fwdHelper2_03a42f58(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1046c8f4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b80f0u, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32(a0, 0x00000000u);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03a43304(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 28u), 0x1027a664u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b6ff0u, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            [[maybe_unused]] u32 v1 = (a1 & 0x00000001u);
            [[maybe_unused]] u32 m3 = c0;
            if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                m3 = c2;
            }
            m7 = m3;
        } else {
            writeGuestU32((a0 + 28u), 0x1035defcu);
            [[maybe_unused]] u32 v4 = (a1 & 0x00000001u);
            [[maybe_unused]] u32 m6 = a0;
            if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                m6 = c5;
            }
            m7 = m6;
        }
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_03a43648(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030be71cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 304u), 0x1035df40u);
        writeGuestU32((a0 + 320u), 0x1035df78u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000001f4u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030be71cu, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 304u), 0x1035df40u);
            writeGuestU32((c1 + 320u), 0x1035df78u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a49978(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 169u));
    [[maybe_unused]] u32 m2 = v0;
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a49120u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU8((a0 + 169u), static_cast<u8>(0x00000000u));
        m2 = 0x00000000u;
        m3 = c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c4a098u, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper2_03a49a68(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c49164u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035e5a8u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000a4u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c49164u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035e5a8u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a49aec(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c491d8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035e5a8u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000a4u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c491d8u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1035e5a8u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a49e0c(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c49d3cu, a0, 0x1035e6acu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8(a1);
        [[maybe_unused]] u32 v2 = (v1 | 0x0010u);
        writeGuestU8(a1, static_cast<u8>(v2));
    }
    return c0;
}

[[maybe_unused]] u32 fwdHelper2_03a4a168(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 344u));
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 344u));
        [[maybe_unused]] u32 v2 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ac4e2cu, v2, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 344u), 0x00000000u);
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03a4a1b4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m12 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 168u));
        writeGuestU32((a0 + 8u), 0x1035e75cu);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d0u, v0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            writeGuestU32((a0 + 168u), 0x00000000u);
            m2 = c1;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a4a168u, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 412u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a774c4u, v4, 0x00000002u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 348u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a75b14u, v6, 0x00000002u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03c49a34u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m11 = c8;
        if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
        }
        m12 = m11;
    }
    return m12;
}

[[maybe_unused]] u32 fwdHelper2_03a4be4c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 176u));
        writeGuestU32((a0 + 8u), 0x1035e84cu);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d0u, v0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            writeGuestU32((a0 + 176u), 0x00000000u);
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 420u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a774c4u, v3, 0x00000002u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 356u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a75b14u, v5, 0x00000002u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03c49a34u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m10 = c7;
        if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            m10 = c9;
        }
        m11 = m10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_03a4bedc(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 68u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU8((a0 + 69u));
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = readGuestU8((a1 + 23u));
            writeGuestU8((a1 + 23u), static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c4a098u, a0);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU8((a1 + 23u), static_cast<u8>(v3));
            m5 = c4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03a4c3ac(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a3420cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU8((a0 + 196u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 8u), 0x1035e8fcu);
        writeGuestU32((a0 + 192u), 0x00000000u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000c8u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a3420cu, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU8((c1 + 196u), static_cast<u8>(0x00000000u));
            writeGuestU32((c1 + 8u), 0x1035e8fcu);
            writeGuestU32((c1 + 192u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a4c43c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a34290u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035e8fcu);
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 192u));
        writeGuestU32((a0 + 192u), v1);
        [[maybe_unused]] u32 v2 = readGuestU8((a1 + 196u));
        writeGuestU8((a0 + 196u), static_cast<u8>(v2));
        m8 = c0;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x000000c8u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a34290u, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c3 + 8u), 0x1035e8fcu);
            [[maybe_unused]] u32 v5 = readGuestU32((a1 + 192u));
            writeGuestU32((c3 + 192u), v5);
            [[maybe_unused]] u32 v6 = readGuestU8((a1 + 196u));
            writeGuestU8((c3 + 196u), static_cast<u8>(v6));
            m7 = c4;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03a4c624(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a36144u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU8((a0 + 220u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 8u), 0x1035e9b4u);
        writeGuestU32((a0 + 216u), 0x00000000u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000000e0u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a36144u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU8((c1 + 220u), static_cast<u8>(0x00000000u));
            writeGuestU32((c1 + 8u), 0x1035e9b4u);
            writeGuestU32((c1 + 216u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a4c6b4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a361c8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1035e9b4u);
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 216u));
        writeGuestU32((a0 + 216u), v1);
        [[maybe_unused]] u32 v2 = readGuestU8((a1 + 220u));
        writeGuestU8((a0 + 220u), static_cast<u8>(v2));
        m8 = c0;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x000000e0u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a361c8u, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c3 + 8u), 0x1035e9b4u);
            [[maybe_unused]] u32 v5 = readGuestU32((a1 + 216u));
            writeGuestU32((c3 + 216u), v5);
            [[maybe_unused]] u32 v6 = readGuestU8((a1 + 220u));
            writeGuestU8((c3 + 220u), static_cast<u8>(v6));
            m7 = c4;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03a4c89c(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32((a0 + 420u), 0x1035eae0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a75964u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 68u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a7732cu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU16((a0 + 412u), static_cast<u16>(0x00000000u));
        writeGuestU16((a0 + 414u), static_cast<u16>(0x00000000u));
        writeGuestU16((a0 + 416u), static_cast<u16>(0x00000003u));
        writeGuestU8((a0 + 418u), static_cast<u8>(0xffffffffu));
        m10 = c3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x000001a8u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            writeGuestU32(c4, 0x00000000u);
            [[maybe_unused]] u32 v5 = static_cast<u32>(c4 + 4u);
            writeGuestU32((c4 + 420u), 0x1035eae0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a75964u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c4 + 68u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a7732cu, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            writeGuestU16((c4 + 412u), static_cast<u16>(0x00000000u));
            writeGuestU16((c4 + 414u), static_cast<u16>(0x00000000u));
            writeGuestU16((c4 + 416u), static_cast<u16>(0x00000003u));
            writeGuestU8((c4 + 418u), static_cast<u8>(0xffffffffu));
            m9 = c8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_03a4da8c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 24u), 0x1035eb30u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a4d9d8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 16u));
        [[maybe_unused]] u32 v2 = (((v1 << 31) | (v1 >> 1)) & 0x00000001u);
        [[maybe_unused]] u32 m7 = c0;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = readGuestU32((a0 + 8u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a53438u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = readGuestU32((a0 + 8u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e6d0u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((a0 + 8u), 0x00000000u);
            m7 = c6;
        }
        [[maybe_unused]] u32 v8 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m10 = m7;
        if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            m10 = c9;
        }
        m11 = m10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_03a4fb18(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m2 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d4u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU32(a0, 0x00000000u);
        m2 = c1;
    }
    return m2;
}

} // namespace

BOTW_EXPORT(0x039a2154, &fwdHelper2_039a2154);
BOTW_EXPORT(0x039a5edc, &fwdHelper2_039a5edc);
BOTW_EXPORT(0x039a985c, &fwdHelper2_039a985c);
BOTW_EXPORT(0x039ad3e4, &fwdHelper2_039ad3e4);
BOTW_EXPORT(0x039b329c, &fwdHelper2_039b329c);
BOTW_EXPORT(0x039b344c, &fwdHelper2_039b344c);
BOTW_EXPORT(0x039b8f40, &fwdHelper2_039b8f40);
BOTW_EXPORT(0x039b9558, &fwdHelper2_039b9558);
BOTW_EXPORT(0x039baac4, &fwdHelper2_039baac4);
BOTW_EXPORT(0x039bd9f4, &fwdHelper2_039bd9f4);
BOTW_EXPORT(0x039c5c94, &fwdHelper2_039c5c94);
BOTW_EXPORT(0x039c7468, &fwdHelper2_039c7468);
BOTW_EXPORT(0x039c843c, &fwdHelper2_039c843c);
BOTW_EXPORT(0x039cfdf8, &fwdHelper2_039cfdf8);
BOTW_EXPORT(0x039d1294, &fwdHelper2_039d1294);
BOTW_EXPORT(0x039d13b8, &fwdHelper2_039d13b8);
BOTW_EXPORT(0x039d3c68, &fwdHelper2_039d3c68);
BOTW_EXPORT(0x039d3c84, &fwdHelper2_039d3c84);
BOTW_EXPORT(0x039d5df8, &fwdHelper2_039d5df8);
BOTW_EXPORT(0x039d6d28, &fwdHelper2_039d6d28);
BOTW_EXPORT(0x039d8348, &fwdHelper2_039d8348);
BOTW_EXPORT(0x039da6e8, &fwdHelper2_039da6e8);
BOTW_EXPORT(0x039e2044, &fwdHelper2_039e2044);
BOTW_EXPORT(0x039e24e4, &fwdHelper2_039e24e4);
BOTW_EXPORT(0x039e6c54, &fwdHelper2_039e6c54);
BOTW_EXPORT(0x039f2b14, &fwdHelper2_039f2b14);
BOTW_EXPORT(0x039f5fd0, &fwdHelper2_039f5fd0);
BOTW_EXPORT(0x039f6030, &fwdHelper2_039f6030);
BOTW_EXPORT(0x039f6b24, &fwdHelper2_039f6b24);
BOTW_EXPORT(0x039f6bc8, &fwdHelper2_039f6bc8);
BOTW_EXPORT(0x039f6c34, &fwdHelper2_039f6c34);
BOTW_EXPORT(0x039f6c9c, &fwdHelper2_039f6c9c);
BOTW_EXPORT(0x039f780c, &fwdHelper2_039f780c);
BOTW_EXPORT(0x039fda98, &fwdHelper2_039fda98);
BOTW_EXPORT(0x039fffa0, &fwdHelper2_039fffa0);
BOTW_EXPORT(0x03a00168, &fwdHelper2_03a00168);
BOTW_EXPORT(0x03a001ac, &fwdHelper2_03a001ac);
BOTW_EXPORT(0x03a00798, &fwdHelper2_03a00798);
BOTW_EXPORT(0x03a02ab8, &fwdHelper2_03a02ab8);
BOTW_EXPORT(0x03a05198, &fwdHelper2_03a05198);
BOTW_EXPORT(0x03a05230, &fwdHelper2_03a05230);
BOTW_EXPORT(0x03a0d2a4, &fwdHelper2_03a0d2a4);
BOTW_EXPORT(0x03a0d9c0, &fwdHelper2_03a0d9c0);
BOTW_EXPORT(0x03a0f3e0, &fwdHelper2_03a0f3e0);
BOTW_EXPORT(0x03a1160c, &fwdHelper2_03a1160c);
BOTW_EXPORT(0x03a12680, &fwdHelper2_03a12680);
BOTW_EXPORT(0x03a126a8, &fwdHelper2_03a126a8);
BOTW_EXPORT(0x03a14680, &fwdHelper2_03a14680);
BOTW_EXPORT(0x03a173e0, &fwdHelper2_03a173e0);
BOTW_EXPORT(0x03a1b1c8, &fwdHelper2_03a1b1c8);
BOTW_EXPORT(0x03a1c260, &fwdHelper2_03a1c260);
BOTW_EXPORT(0x03a1f6f4, &fwdHelper2_03a1f6f4);
BOTW_EXPORT(0x03a21288, &fwdHelper2_03a21288);
BOTW_EXPORT(0x03a23c6c, &fwdHelper2_03a23c6c);
BOTW_EXPORT(0x03a26258, &fwdHelper2_03a26258);
BOTW_EXPORT(0x03a28cc4, &fwdHelper2_03a28cc4);
BOTW_EXPORT(0x03a28fc4, &fwdHelper2_03a28fc4);
BOTW_EXPORT(0x03a29a78, &fwdHelper2_03a29a78);
BOTW_EXPORT(0x03a2b294, &fwdHelper2_03a2b294);
BOTW_EXPORT(0x03a2b454, &fwdHelper2_03a2b454);
BOTW_EXPORT(0x03a2b900, &fwdHelper2_03a2b900);
BOTW_EXPORT(0x03a2c378, &fwdHelper2_03a2c378);
BOTW_EXPORT(0x03a2dbc4, &fwdHelper2_03a2dbc4);
BOTW_EXPORT(0x03a2ec34, &fwdHelper2_03a2ec34);
BOTW_EXPORT(0x03a2f224, &fwdHelper2_03a2f224);
BOTW_EXPORT(0x03a306a8, &fwdHelper2_03a306a8);
BOTW_EXPORT(0x03a30730, &fwdHelper2_03a30730);
BOTW_EXPORT(0x03a30ecc, &fwdHelper2_03a30ecc);
BOTW_EXPORT(0x03a315d0, &fwdHelper2_03a315d0);
BOTW_EXPORT(0x03a339bc, &fwdHelper2_03a339bc);
BOTW_EXPORT(0x03a33a80, &fwdHelper2_03a33a80);
BOTW_EXPORT(0x03a33d04, &fwdHelper2_03a33d04);
BOTW_EXPORT(0x03a33dc8, &fwdHelper2_03a33dc8);
BOTW_EXPORT(0x03a34054, &fwdHelper2_03a34054);
BOTW_EXPORT(0x03a340d8, &fwdHelper2_03a340d8);
BOTW_EXPORT(0x03a3420c, &fwdHelper2_03a3420c);
BOTW_EXPORT(0x03a34290, &fwdHelper2_03a34290);
BOTW_EXPORT(0x03a343c4, &fwdHelper2_03a343c4);
BOTW_EXPORT(0x03a34440, &fwdHelper2_03a34440);
BOTW_EXPORT(0x03a345e8, &fwdHelper2_03a345e8);
BOTW_EXPORT(0x03a34a08, &fwdHelper2_03a34a08);
BOTW_EXPORT(0x03a34a7c, &fwdHelper2_03a34a7c);
BOTW_EXPORT(0x03a350bc, &fwdHelper2_03a350bc);
BOTW_EXPORT(0x03a36144, &fwdHelper2_03a36144);
BOTW_EXPORT(0x03a361c8, &fwdHelper2_03a361c8);
BOTW_EXPORT(0x03a363a4, &fwdHelper2_03a363a4);
BOTW_EXPORT(0x03a369c4, &fwdHelper2_03a369c4);
BOTW_EXPORT(0x03a369e4, &fwdHelper2_03a369e4);
BOTW_EXPORT(0x03a37a70, &fwdHelper2_03a37a70);
BOTW_EXPORT(0x03a38110, &fwdHelper2_03a38110);
BOTW_EXPORT(0x03a38a28, &fwdHelper2_03a38a28);
BOTW_EXPORT(0x03a38ad0, &fwdHelper2_03a38ad0);
BOTW_EXPORT(0x03a38c34, &fwdHelper2_03a38c34);
BOTW_EXPORT(0x03a38d4c, &fwdHelper2_03a38d4c);
BOTW_EXPORT(0x03a3b2f4, &fwdHelper2_03a3b2f4);
BOTW_EXPORT(0x03a3c12c, &fwdHelper2_03a3c12c);
BOTW_EXPORT(0x03a3c554, &fwdHelper2_03a3c554);
BOTW_EXPORT(0x03a3cf10, &fwdHelper2_03a3cf10);
BOTW_EXPORT(0x03a3e8ac, &fwdHelper2_03a3e8ac);
BOTW_EXPORT(0x03a416ec, &fwdHelper2_03a416ec);
BOTW_EXPORT(0x03a42aa8, &fwdHelper2_03a42aa8);
BOTW_EXPORT(0x03a42f58, &fwdHelper2_03a42f58);
BOTW_EXPORT(0x03a43304, &fwdHelper2_03a43304);
BOTW_EXPORT(0x03a43648, &fwdHelper2_03a43648);
BOTW_EXPORT(0x03a49978, &fwdHelper2_03a49978);
BOTW_EXPORT(0x03a49a68, &fwdHelper2_03a49a68);
BOTW_EXPORT(0x03a49aec, &fwdHelper2_03a49aec);
BOTW_EXPORT(0x03a49e0c, &fwdHelper2_03a49e0c);
BOTW_EXPORT(0x03a4a168, &fwdHelper2_03a4a168);
BOTW_EXPORT(0x03a4a1b4, &fwdHelper2_03a4a1b4);
BOTW_EXPORT(0x03a4be4c, &fwdHelper2_03a4be4c);
BOTW_EXPORT(0x03a4bedc, &fwdHelper2_03a4bedc);
BOTW_EXPORT(0x03a4c3ac, &fwdHelper2_03a4c3ac);
BOTW_EXPORT(0x03a4c43c, &fwdHelper2_03a4c43c);
BOTW_EXPORT(0x03a4c624, &fwdHelper2_03a4c624);
BOTW_EXPORT(0x03a4c6b4, &fwdHelper2_03a4c6b4);
BOTW_EXPORT(0x03a4c89c, &fwdHelper2_03a4c89c);
BOTW_EXPORT(0x03a4da8c, &fwdHelper2_03a4da8c);
BOTW_EXPORT(0x03a4fb18, &fwdHelper2_03a4fb18);
