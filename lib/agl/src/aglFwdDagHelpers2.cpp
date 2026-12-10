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
[[maybe_unused]] u32 fwdHelper2_03a549c8(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000020u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a74684u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    writeGuestU32((a0 + 20u), m2);
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03a59bec(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 19608u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 - 1u);
    [[maybe_unused]] u32 m2 = a1;
    if (a1 >= v1) {
        m2 = 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(m2) * 12);
    [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 19416u);
    [[maybe_unused]] u32 v5 = (v4 + v3);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_03a5c52c(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x10263910u);
            writeGuestU32(a0, 0x10263a00u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), 0x10263910u);
                writeGuestU32(c0, 0x10263a00u);
            }
            m1 = c0;
        }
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
                writeGuestU32((c2 + 4u), 0x10263910u);
                writeGuestU32(c2, 0x10263a00u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x10263910u);
                    writeGuestU32(c3, 0x10263a00u);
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

[[maybe_unused]] u32 fwdHelper2_03a5ec60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 400u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 404u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 1972);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((m4 + 1188u));
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(v5) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v6 = readGuestU32(0x1047eb9cu);
        [[maybe_unused]] u32 v7 = readGuestU32((m4 + 1188u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 =
            botw::abi::call<u32>(0x03ac4e2cu, v6, v7, a2, a3, a4, a5, a6, v5);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        writeGuestU32((m4 + 1188u), 0x00000000u);
        writeGuestU8((m4 + 1965u), static_cast<u8>(0x00000001u));
        m9 = c8;
    }
    [[maybe_unused]] u32 v10 = readGuestU32((m4 + 1184u));
    [[maybe_unused]] u32 m13 = m9;
    if (static_cast<s32>(v10) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v11 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03ac4e2cu, v11, v10);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        writeGuestU32((m4 + 1184u), 0x00000000u);
        m13 = c12;
    }
    writeGuestU8((m4 + 1964u), static_cast<u8>(0x00000000u));
    return m13;
}

[[maybe_unused]] void fwdHelper2_03a60efc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                          u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 452u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 456u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 2128);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32((m5 + 20u), a2);
    writeGuestU32((m5 + 24u), a3);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03a64218(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m1 = 0u;
            if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(a0, 0x00000000u);
                writeGuestU32((a0 + 8u), 0x00000000u);
                writeGuestU32((a0 + 4u), 0x00000000u);
                m1 = a0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c0, 0x00000000u);
                    writeGuestU32((c0 + 8u), 0x00000000u);
                    writeGuestU32((c0 + 4u), 0x00000000u);
                }
                m1 = c0;
            }
            m6 = m1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m5 = c2;
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m4 = 0u;
                if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c2, 0x00000000u);
                    writeGuestU32((c2 + 8u), 0x00000000u);
                    writeGuestU32((c2 + 4u), 0x00000000u);
                    m4 = c2;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c3, 0x00000000u);
                        writeGuestU32((c3 + 8u), 0x00000000u);
                        writeGuestU32((c3 + 4u), 0x00000000u);
                    }
                    m4 = c3;
                }
                m5 = m4;
            }
            m6 = m5;
        }
        m16 = m6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m9 = 0u;
                if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c7, 0x00000000u);
                    writeGuestU32((c7 + 8u), 0x00000000u);
                    writeGuestU32((c7 + 4u), 0x00000000u);
                    m9 = c7;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c8 = 0u;
#endif
                    if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c8, 0x00000000u);
                        writeGuestU32((c8 + 8u), 0x00000000u);
                        writeGuestU32((c8 + 4u), 0x00000000u);
                    }
                    m9 = c8;
                }
                m14 = m9;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                [[maybe_unused]] u32 m13 = c10;
                if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m12 = 0u;
                    if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c10, 0x00000000u);
                        writeGuestU32((c10 + 8u), 0x00000000u);
                        writeGuestU32((c10 + 4u), 0x00000000u);
                        m12 = c10;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c11 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c11 = 0u;
#endif
                        if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32(c11, 0x00000000u);
                            writeGuestU32((c11 + 8u), 0x00000000u);
                            writeGuestU32((c11 + 4u), 0x00000000u);
                        }
                        m12 = c11;
                    }
                    m13 = m12;
                }
                m14 = m13;
            }
            m15 = m14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper2_03a64dfc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 m16 = a0;
    if (static_cast<s32>(a3) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU8(a1);
        [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v0)));
        [[maybe_unused]] u32 m3 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(static_cast<u32>(-1))) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bf6260u, a2, v1, a4);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = readGuestU8((a1 + 2u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v4)));
        [[maybe_unused]] u32 m9 = m3;
        if (static_cast<s32>(v5) != static_cast<s32>(static_cast<u32>(-1))) {
            [[maybe_unused]] u32 v6 = readGuestU8((a1 + 2u));
            [[maybe_unused]] u32 v7 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v6)));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03bf629cu, a2, v7, a4);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        [[maybe_unused]] u32 v10 = readGuestU8((a1 + 1u));
        [[maybe_unused]] u32 v11 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v10)));
        [[maybe_unused]] u32 m15 = m9;
        if (static_cast<s32>(v11) != static_cast<s32>(static_cast<u32>(-1))) {
            [[maybe_unused]] u32 v12 = readGuestU8((a1 + 1u));
            [[maybe_unused]] u32 v13 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v12)));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03bf62d8u, a2, v13, a4);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
    }
    return m16;
}

[[maybe_unused]] u32 fwdHelper2_03a64ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 v0 = readGuestU8(a1);
    [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v0)));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(static_cast<u32>(-1))) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bf6348u, a2, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU8(a1);
        [[maybe_unused]] u32 v4 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v3)));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bf65fcu, a3, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    [[maybe_unused]] u32 v7 = readGuestU8((a1 + 2u));
    [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v7)));
    [[maybe_unused]] u32 m15 = m6;
    if (static_cast<s32>(v8) != static_cast<s32>(static_cast<u32>(-1))) {
        [[maybe_unused]] u32 v9 = readGuestU8((a1 + 2u));
        [[maybe_unused]] u32 v10 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v9)));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03bf634cu, a2, v10);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 v12 = readGuestU8((a1 + 2u));
        [[maybe_unused]] u32 v13 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v12)));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03bf6600u, a3, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        m15 = c14;
    }
    [[maybe_unused]] u32 v16 = readGuestU8((a1 + 1u));
    [[maybe_unused]] u32 v17 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v16)));
    [[maybe_unused]] u32 m24 = m15;
    if (static_cast<s32>(v17) != static_cast<s32>(static_cast<u32>(-1))) {
        [[maybe_unused]] u32 v18 = readGuestU8((a1 + 1u));
        [[maybe_unused]] u32 v19 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v18)));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x03bf6350u, a2, v19);
#else
        [[maybe_unused]] const u32 c20 = 0u;
#endif
        [[maybe_unused]] u32 v21 = readGuestU8((a1 + 1u));
        [[maybe_unused]] u32 v22 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v21)));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x03bf6604u, a3, v22);
#else
        [[maybe_unused]] const u32 c23 = 0u;
#endif
        m24 = c23;
    }
    return m24;
}

[[maybe_unused]] u32 fwdHelper2_03a66900(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 172u));
    if (v0 == a1) {
        return 0x00000000u;
    }
    writeGuestU32((a0 + 172u), a1);
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper2_03a724f4(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x00000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x00000000u);
                writeGuestU32((c0 + 8u), 0x00000000u);
                writeGuestU32((c0 + 4u), 0x00000000u);
            }
            m1 = c0;
        }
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
                writeGuestU32(c2, 0x00000000u);
                writeGuestU32((c2 + 8u), 0x00000000u);
                writeGuestU32((c2 + 4u), 0x00000000u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c3, 0x00000000u);
                    writeGuestU32((c3 + 8u), 0x00000000u);
                    writeGuestU32((c3 + 4u), 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper2_03a73214(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU8((a0 + 932u));
        [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
        writeGuestU32((a0 + 1108u), 0x10362430u);
        [[maybe_unused]] u32 m6 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 1096u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 =
                botw::abi::call<u32>(0x03a4d6dcu, v2, a1, a2, a3, a4, a5, a6, 0x10362430u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 920u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a4d6dcu, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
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

[[maybe_unused]] u32 fwdHelper2_03a74514(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 932u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 v2 = (v1 ^ 0x0001u);
    [[maybe_unused]] u32 m12 = a0;
    if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
        [[maybe_unused]] u32 m11 = a0;
        if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 760u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 =
                botw::abi::call<u32>(0x03a7f58cu, v4, a1, a2, a3, a4, a5, v1, v2);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 936u);
            [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 760u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a7f264u, v7, a1, v6);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = readGuestU8((a0 + 932u));
            [[maybe_unused]] u32 v10 = (v9 | 0x0002u);
            writeGuestU8((a0 + 932u), static_cast<u8>(v10));
            m11 = c8;
        }
        m12 = m11;
    }
    return m12;
}

[[maybe_unused]] u32 fwdHelper2_03a7e48c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
    if (v0 == 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 36u));
        return v1;
    }
    if (v0 == 0x0005u) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 36u));
        return v2;
    }
    if (v0 != 0x0007u) {
        return 0x00000001u;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 36u));
    return v3;
}

[[maybe_unused]] u32 fwdHelper2_03a7e804(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 152u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 - 59u);
    [[maybe_unused]] u32 m2 = 0x00000001u;
    if (v1 > 0x0003u) {
        m2 = 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = (m2 & 0x000000ffu);
    return v3;
}

[[maybe_unused]] u32 fwdHelper2_03a7fb8c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 152u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a81fc4u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m5 = c1;
    [[maybe_unused]] u32 m6 = 0x00000000u;
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU16((a0 + 152u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a81fecu, v2);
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

[[maybe_unused]] u32 fwdHelper2_03a7fee4(u32 a0) {
    [[maybe_unused]] u32 m28 = 0u;
    [[maybe_unused]] u32 m29 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 812u), 0x10362a00u);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m1 = 0u;
            if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((a0 + 4u), 0x00000000u);
                writeGuestU32(a0, 0x00000000u);
                writeGuestU32((a0 + 8u), 0x00000000u);
                m1 = a0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c0 + 4u), 0x00000000u);
                    writeGuestU32(c0, 0x00000000u);
                    writeGuestU32((c0 + 8u), 0x00000000u);
                }
                m1 = c0;
            }
            m6 = m1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m5 = c2;
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m4 = 0u;
                if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c2 + 4u), 0x00000000u);
                    writeGuestU32(c2, 0x00000000u);
                    writeGuestU32((c2 + 8u), 0x00000000u);
                    m4 = c2;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c3 + 4u), 0x00000000u);
                        writeGuestU32(c3, 0x00000000u);
                        writeGuestU32((c3 + 8u), 0x00000000u);
                    }
                    m4 = c3;
                }
                m5 = m4;
            }
            m6 = m5;
        }
        writeGuestU32((a0 + 16u), 0x00000000u);
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 20u);
        writeGuestU32((a0 + 12u), 0x0000001du);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a75964u, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a82f34u, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 464u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a7732cu, v11);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        writeGuestU8((a0 + 808u), static_cast<u8>(0x00000000u));
        m28 = c12;
        m29 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000330u);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 m27 = c13;
        if (static_cast<s32>(c13) != static_cast<s32>(0u)) {
            writeGuestU32((c13 + 812u), 0x10362a00u);
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(c13) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m15 = 0u;
                if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c13 + 4u), 0x00000000u);
                    writeGuestU32(c13, 0x00000000u);
                    writeGuestU32((c13 + 8u), 0x00000000u);
                    m15 = c13;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c14 = 0u;
#endif
                    if (static_cast<s32>(c14) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c14 + 4u), 0x00000000u);
                        writeGuestU32(c14, 0x00000000u);
                        writeGuestU32((c14 + 8u), 0x00000000u);
                    }
                    m15 = c14;
                }
                m20 = m15;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c16 = 0u;
#endif
                [[maybe_unused]] u32 m19 = c16;
                if (static_cast<s32>(c16) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m18 = 0u;
                    if (static_cast<s32>(c16) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c16 + 4u), 0x00000000u);
                        writeGuestU32(c16, 0x00000000u);
                        writeGuestU32((c16 + 8u), 0x00000000u);
                        m18 = c16;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c17 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c17 = 0u;
#endif
                        if (static_cast<s32>(c17) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c17 + 4u), 0x00000000u);
                            writeGuestU32(c17, 0x00000000u);
                            writeGuestU32((c17 + 8u), 0x00000000u);
                        }
                        m18 = c17;
                    }
                    m19 = m18;
                }
                m20 = m19;
            }
            writeGuestU32((c13 + 16u), 0x00000000u);
            [[maybe_unused]] u32 v21 = static_cast<u32>(c13 + 20u);
            writeGuestU32((c13 + 12u), 0x0000001du);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a75964u, v21);
#else
            [[maybe_unused]] const u32 c22 = 0u;
#endif
            [[maybe_unused]] u32 v23 = static_cast<u32>(c13 + 84u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x03a82f34u, v23);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            [[maybe_unused]] u32 v25 = static_cast<u32>(c13 + 464u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c26 = botw::abi::call<u32>(0x03a7732cu, v25);
#else
            [[maybe_unused]] const u32 c26 = 0u;
#endif
            writeGuestU8((c13 + 808u), static_cast<u8>(0x00000000u));
            m27 = c26;
        }
        m28 = m27;
        m29 = c13;
    }
    return m29;
}

[[maybe_unused]] u32 fwdHelper2_03a842bc(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 176u), 0x10362af0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a841bcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a84220u, c0);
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

[[maybe_unused]] u32 fwdHelper2_03a84e18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1688u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 v2 = (v1 ^ 0x0001u);
    [[maybe_unused]] u32 m19 = v0;
    [[maybe_unused]] u32 m20 = a0;
    if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
        [[maybe_unused]] u32 m12 = a0;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = readGuestU32((a0 + 540u));
            [[maybe_unused]] u32 m7 = a0;
            if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 540u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 =
                    botw::abi::call<u32>(0x03a4d6dcu, v5, a1, a2, a3, a4, a5, v1, v2);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            [[maybe_unused]] u32 v8 = readGuestU32((a0 + 552u));
            [[maybe_unused]] u32 m11 = m7;
            if (static_cast<s32>(v8) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 552u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a4d6dcu, v9);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                m11 = c10;
            }
            m12 = m11;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 540u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a4d6c8u, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 552u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03a4d6c8u, v15);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = readGuestU8((a0 + 1688u));
        [[maybe_unused]] u32 v18 = (v17 & 0x00000078u);
        writeGuestU8((a0 + 1688u), static_cast<u8>(v18));
        m19 = v18;
        m20 = c16;
    }
    return m20;
}

[[maybe_unused]] u32 fwdHelper2_03a8585c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1688u));
    [[maybe_unused]] u32 v1 = (((v0 << 29) | (v0 >> 3)) & 0x00000001u);
    [[maybe_unused]] u32 m16 = v1;
    [[maybe_unused]] u32 m17 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 984u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a775ecu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 564u));
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v5 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ac4e2cu, v5, v4);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 728u));
        [[maybe_unused]] u32 m11 = m7;
        if (static_cast<s32>(v8) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v9 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03ac4e2cu, v9, v8);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
        }
        writeGuestU32((a0 + 564u), 0x00000000u);
        [[maybe_unused]] u32 v12 = static_cast<u32>(a0 + 732u);
        writeGuestU32((a0 + 728u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03a4d6c8u, v12);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 v14 = readGuestU8((a0 + 1688u));
        [[maybe_unused]] u32 v15 = (v14 & 0x0087u);
        writeGuestU8((a0 + 1688u), static_cast<u8>(v15));
        m16 = v14;
        m17 = c13;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper2_03a877e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU8((a0 + 168u));
        writeGuestU32((a0 + 212u), 0x10363aa4u);
        [[maybe_unused]] u32 m4 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 m3 = v1;
            if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(
                    0x03a84ea0u, v1, 0x00000003u, a2, a3, a4, a5, a6, 0x10363aa4u);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                writeGuestU32((a0 + 4u), 0x00000000u);
                m3 = c2;
            }
            m4 = m3;
        }
        [[maybe_unused]] u32 v5 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m7 = m4;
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

[[maybe_unused]] u32 fwdHelper2_03a92740(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a92558u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) < static_cast<s32>(0x00000000u)) {
        return 0xffffffffu;
    }
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m5 = v2;
    if (a1 < v1) {
        [[maybe_unused]] u32 v3 = (a1 << 2);
        [[maybe_unused]] u32 v4 = (v2 + v3);
        m5 = v4;
    }
    [[maybe_unused]] u32 v6 = readGuestU16(m5);
    [[maybe_unused]] u32 v7 = (c0 - v6);
    return v7;
}

[[maybe_unused]] u32 fwdHelper2_03a94618(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a92870u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 520u), 0x00000100u);
        writeGuestU32((a0 + 516u), 0x10364078u);
        writeGuestU32((a0 + 524u), 0x00000001u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000210u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a92870u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 520u), 0x00000100u);
            writeGuestU32((c1 + 516u), 0x10364078u);
            writeGuestU32((c1 + 524u), 0x00000001u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03a94710(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v0;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = (a1 << 2);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    [[maybe_unused]] u32 v6 = readGuestU16((m5 + 2u));
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_03a9d0dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1560u));
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 400u));
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 404u));
        [[maybe_unused]] u32 m5 = v2;
        if (a2 < v1) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(a2) * 4644);
            [[maybe_unused]] u32 v4 = (v2 + v3);
            m5 = v4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a9c964u, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = static_cast<u32>(m5 + 3492u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a9cbb0u, a0, a1, a2, a3, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a9ce60u, a0);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        writeGuestU8((m5 + 4640u), static_cast<u8>(0x00000001u));
        m10 = c9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper2_03aa2a24(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03abc3bcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a9d88cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 780u), 0x00000000u);
        writeGuestU32((a0 + 796u), 0x00000000u);
        writeGuestU32((a0 + 788u), 0x00000000u);
        writeGuestU32((a0 + 792u), 0x00000000u);
        writeGuestU32((a0 + 776u), 0x00000000u);
        writeGuestU32((a0 + 784u), 0x00000000u);
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000320u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03abc3bcu, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 32u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a9d88cu, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c3 + 780u), 0x00000000u);
            writeGuestU32((c3 + 796u), 0x00000000u);
            writeGuestU32((c3 + 788u), 0x00000000u);
            writeGuestU32((c3 + 792u), 0x00000000u);
            writeGuestU32((c3 + 776u), 0x00000000u);
            writeGuestU32((c3 + 784u), 0x00000000u);
            m7 = c6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03aa4f54(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 440u));
    [[maybe_unused]] u32 m13 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4272u));
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 4276u));
        [[maybe_unused]] u32 m5 = v2;
        if (a2 < v1) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(a2) * 380);
            [[maybe_unused]] u32 v4 = (v2 + v3);
            m5 = v4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 =
            botw::abi::call<u32>(0x03a82dc8u, m5, a4, a2, a3, a4, a5, v0, v1);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 4272u));
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 4276u));
        [[maybe_unused]] u32 m11 = v8;
        if (a2 < v7) {
            [[maybe_unused]] u32 v9 = static_cast<u32>(static_cast<s32>(a2) * 380);
            [[maybe_unused]] u32 v10 = (v8 + v9);
            m11 = v10;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03aa4dc8u, a0, a1, a2, a3, m11);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        m13 = c12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_03aa551c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 60u));
    [[maybe_unused]] u32 m5 = v0;
    [[maybe_unused]] u32 m6 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 76u));
        [[maybe_unused]] u32 m4 = 0x00000000u;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 92u));
            [[maybe_unused]] u32 m3 = 0x00000000u;
            if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
                m3 = 0x00000001u;
            }
            m4 = m3;
        }
        m5 = v1;
        m6 = m4;
    }
    [[maybe_unused]] u32 v7 = (m6 & 0x000000ffu);
    return v7;
}

[[maybe_unused]] u32 fwdHelper2_03aa55d0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 140u));
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 736u));
        [[maybe_unused]] u32 m4 = 0x00000000u;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 28u));
            [[maybe_unused]] u32 m3 = 0x00000000u;
            if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
                m3 = 0x00000001u;
            }
            m4 = m3;
        }
        m5 = m4;
    }
    [[maybe_unused]] u32 v6 = (m5 & 0x000000ffu);
    return v6;
}

[[maybe_unused]] u32 fwdHelper2_03aac034(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03abc3bcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03aa5f64u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 828u), 0x00000000u);
        writeGuestU32((a0 + 844u), 0x00000000u);
        writeGuestU32((a0 + 836u), 0x00000000u);
        writeGuestU32((a0 + 840u), 0x00000000u);
        writeGuestU32((a0 + 824u), 0x00000000u);
        writeGuestU32((a0 + 832u), 0x00000000u);
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000350u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03abc3bcu, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 32u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03aa5f64u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c3 + 828u), 0x00000000u);
            writeGuestU32((c3 + 844u), 0x00000000u);
            writeGuestU32((c3 + 836u), 0x00000000u);
            writeGuestU32((c3 + 840u), 0x00000000u);
            writeGuestU32((c3 + 824u), 0x00000000u);
            writeGuestU32((c3 + 832u), 0x00000000u);
            m7 = c6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03aad2b0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 2676u));
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 2648u));
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            m4 = 0x00000001u;
        } else {
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 2660u));
            [[maybe_unused]] u32 m3 = 0x00000000u;
            if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
                m3 = 0x00000001u;
            }
            m4 = m3;
        }
        m14 = v1;
        m15 = m4;
    } else {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 2688u));
        [[maybe_unused]] u32 m11 = v0;
        [[maybe_unused]] u32 m12 = 0x00000000u;
        [[maybe_unused]] u32 m13 = v5;
        if (static_cast<s32>(v5) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 2648u));
            [[maybe_unused]] u32 m9 = 0u;
            [[maybe_unused]] u32 m10 = 0u;
            if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
                m9 = 0x00000001u;
                m10 = v5;
            } else {
                [[maybe_unused]] u32 v7 = readGuestU32((a0 + 2660u));
                [[maybe_unused]] u32 m8 = 0x00000000u;
                if (static_cast<s32>(v7) != static_cast<s32>(0x00000000u)) {
                    m8 = 0x00000001u;
                }
                m9 = m8;
                m10 = v7;
            }
            m11 = v6;
            m12 = m9;
            m13 = m10;
        }
        m14 = m11;
        m15 = m12;
    }
    [[maybe_unused]] u32 v16 = (m15 & 0x000000ffu);
    return v16;
}

[[maybe_unused]] u32 fwdHelper2_03ab4418(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1184u));
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(a0);
        [[maybe_unused]] u32 v2 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ac4e2cu, v2, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU32(a0, 0x00000000u);
    writeGuestU8((a0 + 1184u), static_cast<u8>(0x00000000u));
    writeGuestU8((a0 + 1186u), static_cast<u8>(0x00000000u));
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03ab6f1c(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03abc3bcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ab4568u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 28u), 0x103692d0u);
        writeGuestU32((a0 + 264u), 0x103692f0u);
        writeGuestU32((a0 + 272u), 0x00000000u);
        writeGuestU32((a0 + 288u), 0x00000000u);
        writeGuestU32((a0 + 280u), 0x00000000u);
        writeGuestU32((a0 + 284u), 0x00000000u);
        writeGuestU32((a0 + 268u), 0x00000000u);
        writeGuestU32((a0 + 276u), 0x00000000u);
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000124u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03abc3bcu, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 32u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ab4568u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c3 + 28u), 0x103692d0u);
            writeGuestU32((c3 + 264u), 0x103692f0u);
            writeGuestU32((c3 + 272u), 0x00000000u);
            writeGuestU32((c3 + 288u), 0x00000000u);
            writeGuestU32((c3 + 280u), 0x00000000u);
            writeGuestU32((c3 + 284u), 0x00000000u);
            writeGuestU32((c3 + 268u), 0x00000000u);
            writeGuestU32((c3 + 276u), 0x00000000u);
            m7 = c6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03ab7460(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1192u));
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(a0);
        [[maybe_unused]] u32 v2 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ac4e2cu, v2, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU32(a0, 0x00000000u);
    writeGuestU8((a0 + 1192u), static_cast<u8>(0x00000000u));
    writeGuestU8((a0 + 1194u), static_cast<u8>(0x00000000u));
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03ab9390(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 1188u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac4e2cu, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    writeGuestU32((a0 + 1188u), 0x00000000u);
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03abaf2c(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03abc3bcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ab75f0u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 28u), 0x10369990u);
        writeGuestU32((a0 + 232u), 0x103699b0u);
        writeGuestU32((a0 + 240u), 0x00000000u);
        writeGuestU32((a0 + 256u), 0x00000000u);
        writeGuestU32((a0 + 248u), 0x00000000u);
        writeGuestU32((a0 + 252u), 0x00000000u);
        writeGuestU32((a0 + 236u), 0x00000000u);
        writeGuestU32((a0 + 244u), 0x00000000u);
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000104u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03abc3bcu, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 32u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ab75f0u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c3 + 28u), 0x10369990u);
            writeGuestU32((c3 + 232u), 0x103699b0u);
            writeGuestU32((c3 + 240u), 0x00000000u);
            writeGuestU32((c3 + 256u), 0x00000000u);
            writeGuestU32((c3 + 248u), 0x00000000u);
            writeGuestU32((c3 + 252u), 0x00000000u);
            writeGuestU32((c3 + 236u), 0x00000000u);
            writeGuestU32((c3 + 244u), 0x00000000u);
            m7 = c6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03abd270(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 60u));
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 81u));
        [[maybe_unused]] u32 m4 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ac4e2cu, v2, v0);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        writeGuestU32((a0 + 60u), 0x00000000u);
        writeGuestU8((a0 + 81u), static_cast<u8>(0x00000000u));
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03ac6a5c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ac69fcu, a3, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a7ad10u, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((c0 + 48u));
    [[maybe_unused]] u32 v3 = readGuestU32((c0 + 52u));
    [[maybe_unused]] u32 m5 = v3;
    if (v2 > 0x0012u) {
        [[maybe_unused]] u32 v4 = static_cast<u32>(v3 + 216u);
        m5 = v4;
    }
    [[maybe_unused]] u32 v6 = readGuestU32(m5);
    [[maybe_unused]] u32 m8 = m5;
    if (static_cast<s32>(v6) != static_cast<s32>(static_cast<u32>(-1))) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a788f8u, m5, a0, 0x00000004u, a4);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03ac5a08u, a0, c0, a1, a2, a5, a6);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    return c9;
}

[[maybe_unused]] u32 fwdHelper2_03ac8b44(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 864u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 1668u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac5958u, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 864u), 0x00000000u);
        m3 = c2;
    }
    [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 1668u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03ac5978u, v4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] void fwdHelper2_03ac9454(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m0 = 0x00000005u;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        m0 = 0x00000003u;
    }
    writeGuestU32((a0 + 1660u), m0);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03ac9814(u32 a0) {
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
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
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
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03aca3f8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 16u), 0x1036afa4u);
        writeGuestU32((a0 + 52u), 0x1036afb4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03aca288u, a0, 0x00000000u);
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
        m4 = m3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03acacdc(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03aca5a8u, a0, 0x00000003u, a1);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 148u), 0x1036af5cu);
        writeGuestU32((a0 + 16u), 0x1036afa4u);
        writeGuestU32((a0 + 52u), 0x1036afb4u);
        writeGuestU32((a0 + 152u), 0x00000000u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000009cu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03aca5a8u, c1, 0x00000003u, a1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 148u), 0x1036af5cu);
            writeGuestU32((c1 + 16u), 0x1036afa4u);
            writeGuestU32((c1 + 52u), 0x1036afb4u);
            writeGuestU32((c1 + 152u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03acdd70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 64u));
        writeGuestU32((a0 + 8u), 0x1036b518u);
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x03acdce0u, a0, 0x00000000u, a2, a3, a4, a5, a6, 0x1036b518u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m5 = c1;
        } else {
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 60u));
            [[maybe_unused]] u32 m4 = a0;
            if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(
                    0x03acdce0u, a0, 0x00000000u, a2, a3, a4, a5, a6, 0x1036b518u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                m4 = c3;
            }
            m5 = m4;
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

[[maybe_unused]] u32 fwdHelper2_03ad417c(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x1036cadcu);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ad4148u, a0, 0x10549fecu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
            writeGuestU32((c1 + 12u), 0x00000000u);
            writeGuestU32((c1 + 8u), 0x00000000u);
            writeGuestU32((c1 + 4u), 0x00000000u);
            writeGuestU32((c1 + 32u), 0x1036cadcu);
            writeGuestU32((c1 + 24u), 0x00000000u);
            writeGuestU32(c1, 0x00000000u);
            writeGuestU32((c1 + 20u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ad4148u, c1, 0x10549fecu);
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

[[maybe_unused]] u32 fwdHelper2_03ade3b0(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 1144u), 0x1036cfbcu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000003u, 0x0000015cu, 0x03a84854u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 1060u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x0420cbd8u, v2, 0x00000003u, 0x0000001cu, 0x03ade818u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m10 = c3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000047cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = static_cast<u32>(c4 + 16u);
            writeGuestU32((c4 + 1144u), 0x1036cfbcu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x0420cbd8u, v5, 0x00000003u, 0x0000015cu, 0x03a84854u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c4 + 1060u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 =
                botw::abi::call<u32>(0x0420cbd8u, v7, 0x00000003u, 0x0000001cu, 0x03ade818u);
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

[[maybe_unused]] u32 fwdHelper2_03ade42c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ec38u);
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x0000047cu, a0, 0x00000004u);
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
            writeGuestU32((c1 + 12u), 0x1036cfacu);
            m3 = c2;
        }
        writeGuestU32(0x1047ec3cu, c1);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03ade3b0u, c1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(0x1047ec38u, m5);
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03ae245c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 25u));
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 26u));
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 53u));
            [[maybe_unused]] u32 v3 = readGuestU32((a0 + 48u));
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 596u);
            [[maybe_unused]] u32 v5 = readGuestU32((a0 + 1664u));
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 32u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 =
                botw::abi::call<u32>(0x03ae1d70u, a0, a1, v5, v6, v4, v3, v2);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU8((a0 + 53u), static_cast<u8>(0x00000000u));
            writeGuestU8((a0 + 25u), static_cast<u8>(0x00000000u));
            m8 = c7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03ae3f44(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 2176u), 0x1036d8acu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x0000000cu, 0x000000b4u, 0x03a840fcu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000884u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 16u);
            writeGuestU32((c2 + 2176u), 0x1036d8acu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 =
                botw::abi::call<u32>(0x0420cbd8u, v3, 0x0000000cu, 0x000000b4u, 0x03a840fcu);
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

[[maybe_unused]] u32 fwdHelper2_03ae3fa8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ec50u);
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000884u, a0, 0x00000004u);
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
            writeGuestU32((c1 + 12u), 0x1036d89cu);
            m3 = c2;
        }
        writeGuestU32(0x1047ec54u, c1);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03ae3f44u, c1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(0x1047ec50u, m5);
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03ae44f4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x1036d95cu);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1047ec78u);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03aea028u, v0, a0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a5ab4u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m6 = c3;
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
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03ae4760(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 80u));
    [[maybe_unused]] u32 v1 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
    [[maybe_unused]] u32 m12 = a0;
    if (v1 != a1) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 20u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x03aea31cu, v2, a1, a2, a3, a4, a5, a6, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU16((a0 + 80u));
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 20u));
        [[maybe_unused]] u32 m11 = 0u;
        if (static_cast<s32>(a1) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v6 = (v4 & 0xfffdu);
            [[maybe_unused]] u32 v7 = (v6 | 0x0020u);
            writeGuestU16((a0 + 80u), static_cast<u16>(v7));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03aea324u, v5);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m11 = c8;
        } else {
            [[maybe_unused]] u32 v9 = (v4 | 0x0022u);
            writeGuestU16((a0 + 80u), static_cast<u16>(v9));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03aea324u, v5);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
        }
        m12 = m11;
    }
    return m12;
}

[[maybe_unused]] u32 fwdHelper2_03ae48d4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 88u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v0)));
    [[maybe_unused]] u32 m8 = a0;
    if (v1 != a1) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 20u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03aea31cu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU16((a0 + 80u));
        writeGuestU8((a0 + 88u), static_cast<u8>(a1));
        [[maybe_unused]] u32 v5 = (v4 | 0x0020u);
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 20u));
        writeGuestU16((a0 + 80u), static_cast<u16>(v5));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03aea324u, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_03ae4938(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 120u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 124u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 1044);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03aeac0cu, m4, a2);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] u32 m6 = a2;
    if (static_cast<s32>(c5) == static_cast<s32>(0x00000000u)) {
        m6 = 0x00000000u;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03ae83a0(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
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
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03aea618(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x00000000u);
            writeGuestU32((a0 + 8u), 0x00000000u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x00000000u);
                writeGuestU32((c0 + 8u), 0x00000000u);
                writeGuestU32((c0 + 4u), 0x00000000u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308ea24u, a0, 0x00000100u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m10 = c3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000040cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
                writeGuestU32(c4, 0x00000000u);
                writeGuestU32((c4 + 8u), 0x00000000u);
                writeGuestU32((c4 + 4u), 0x00000000u);
                m6 = c4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c5, 0x00000000u);
                    writeGuestU32((c5 + 8u), 0x00000000u);
                    writeGuestU32((c5 + 4u), 0x00000000u);
                }
                m6 = c5;
            }
            [[maybe_unused]] u32 v7 = static_cast<u32>(c4 + 12u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308ea24u, c4, 0x00000100u, v7);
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

[[maybe_unused]] u32 fwdHelper2_03aea998(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 12u), a3);
        writeGuestU8((a0 + 8u), static_cast<u8>(a2));
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0xffffffffu);
        writeGuestU8((a0 + 36u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 40u), a1);
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 12u), a3);
            writeGuestU8((c0 + 8u), static_cast<u8>(a2));
            writeGuestU32((c0 + 16u), 0x00000000u);
            writeGuestU32((c0 + 20u), 0xffffffffu);
            writeGuestU8((c0 + 36u), static_cast<u8>(0x00000001u));
            writeGuestU32((c0 + 24u), 0x00000000u);
            writeGuestU32((c0 + 32u), 0x00000000u);
            writeGuestU32((c0 + 28u), 0x00000000u);
            writeGuestU32((c0 + 40u), a1);
            writeGuestU32(c0, 0x00000000u);
            writeGuestU32((c0 + 4u), 0x00000000u);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03aebca0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1793u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 1664u));
    [[maybe_unused]] u32 v2 = readGuestU32(a0);
    if (v1 >= v2) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 1668u));
    [[maybe_unused]] u32 v4 = readGuestU32((a0 + 4u));
    if (v3 < v4) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(0x03aeb728u, a0, 0x00000000u, a1, 0x00000000u, a2, a3, a4, a5);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        return 0x00000001u;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03aed070(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 68u);
        writeGuestU16((a0 + 2u), static_cast<u16>(0x00000000u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bf6638u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03aed030u, a0, 0x00000010u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03aed03cu, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m10 = c3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000006cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = static_cast<u32>(c4 + 68u);
            writeGuestU16((c4 + 2u), static_cast<u16>(0x00000000u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bf6638u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03aed030u, c4, 0x00000010u);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03aed03cu, c4);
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

[[maybe_unused]] u32 fwdHelper2_03aed0d4(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 68u);
        writeGuestU16((a0 + 2u), static_cast<u16>(0x00000000u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bf6638u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03aed030u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03aed03cu, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m10 = c3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000006cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = static_cast<u32>(c4 + 68u);
            writeGuestU16((c4 + 2u), static_cast<u16>(0x00000000u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bf6638u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03aed030u, c4);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03aed03cu, c4);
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

[[maybe_unused]] u32 fwdHelper2_03aed9c0(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32(a0, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000010u, 0x00000010u, 0x03aee0d0u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 260u), 0x00000000u);
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000108u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 4u);
            writeGuestU32(c2, 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 =
                botw::abi::call<u32>(0x0420cbd8u, v3, 0x00000010u, 0x00000010u, 0x03aee0d0u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c2 + 260u), 0x00000000u);
            m5 = c4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03aee3d8(u32 a0) {
    [[maybe_unused]] u32 m24 = 0u;
    [[maybe_unused]] u32 m25 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m1 = 0u;
            if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((a0 + 4u), 0x00000000u);
                writeGuestU32(a0, 0x00000000u);
                writeGuestU32((a0 + 8u), 0x00000000u);
                m1 = a0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c0 + 4u), 0x00000000u);
                    writeGuestU32(c0, 0x00000000u);
                    writeGuestU32((c0 + 8u), 0x00000000u);
                }
                m1 = c0;
            }
            m6 = m1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m5 = c2;
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m4 = 0u;
                if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c2 + 4u), 0x00000000u);
                    writeGuestU32(c2, 0x00000000u);
                    writeGuestU32((c2 + 8u), 0x00000000u);
                    m4 = c2;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c3 + 4u), 0x00000000u);
                        writeGuestU32(c3, 0x00000000u);
                        writeGuestU32((c3 + 8u), 0x00000000u);
                    }
                    m4 = c3;
                }
                m5 = m4;
            }
            m6 = m5;
        }
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 12u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a7e38cu, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 176u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a82f34u, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m24 = c10;
        m25 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000022cu);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m23 = c11;
        if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m13 = 0u;
                if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c11 + 4u), 0x00000000u);
                    writeGuestU32(c11, 0x00000000u);
                    writeGuestU32((c11 + 8u), 0x00000000u);
                    m13 = c11;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c12 = 0u;
#endif
                    if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c12 + 4u), 0x00000000u);
                        writeGuestU32(c12, 0x00000000u);
                        writeGuestU32((c12 + 8u), 0x00000000u);
                    }
                    m13 = c12;
                }
                m18 = m13;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c14 = 0u;
#endif
                [[maybe_unused]] u32 m17 = c14;
                if (static_cast<s32>(c14) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m16 = 0u;
                    if (static_cast<s32>(c14) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c14 + 4u), 0x00000000u);
                        writeGuestU32(c14, 0x00000000u);
                        writeGuestU32((c14 + 8u), 0x00000000u);
                        m16 = c14;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c15 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c15 = 0u;
#endif
                        if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c15 + 4u), 0x00000000u);
                            writeGuestU32(c15, 0x00000000u);
                            writeGuestU32((c15 + 8u), 0x00000000u);
                        }
                        m16 = c15;
                    }
                    m17 = m16;
                }
                m18 = m17;
            }
            [[maybe_unused]] u32 v19 = static_cast<u32>(c11 + 16u);
            writeGuestU32((c11 + 12u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x03a7e38cu, v19);
#else
            [[maybe_unused]] const u32 c20 = 0u;
#endif
            [[maybe_unused]] u32 v21 = static_cast<u32>(c11 + 176u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a82f34u, v21);
#else
            [[maybe_unused]] const u32 c22 = 0u;
#endif
            m23 = c22;
        }
        m24 = m23;
        m25 = c11;
    }
    return m25;
}

[[maybe_unused]] void fwdHelper2_03af35f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                          u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 40u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = (a1 << 2);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32(m5, a2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03af39f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 3172);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b26f18u, m4, a2, a3, a4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03af36b0u, a0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    return c6;
}

[[maybe_unused]] u32 fwdHelper2_03af6de8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 76);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU16(m4);
    [[maybe_unused]] u32 v6 = (v5 & 0x00000001u);
    return v6;
}

[[maybe_unused]] void fwdHelper2_03af6e0c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                          u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 76);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32((m5 + 4u), a2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03af7bf8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 100);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU8(m4);
    [[maybe_unused]] u32 v6 = (v5 & 0x00000001u);
    return v6;
}

[[maybe_unused]] void fwdHelper2_03af7c1c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                          u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 100);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32((m5 + 4u), a2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03af8a70(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 1152);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU8(m4);
    [[maybe_unused]] u32 v6 = (v5 & 0x00000001u);
    return v6;
}

[[maybe_unused]] void fwdHelper2_03af8a94(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                          u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 1152);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32((m5 + 4u), a2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03afd56c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 76);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU16(m4);
    [[maybe_unused]] u32 v6 = (v5 & 0x00000001u);
    return v6;
}

[[maybe_unused]] void fwdHelper2_03afd590(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                          u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 76);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32((m5 + 4u), a2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03afe3a4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 100);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU8(m4);
    [[maybe_unused]] u32 v6 = (v5 & 0x00000001u);
    return v6;
}

[[maybe_unused]] void fwdHelper2_03afe3c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                          u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 100);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32((m5 + 4u), a2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03aff240(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 1152);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU8(m4);
    [[maybe_unused]] u32 v6 = (v5 & 0x00000001u);
    return v6;
}

[[maybe_unused]] void fwdHelper2_03aff264(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                          u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = a7;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 1152);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    writeGuestU32((m5 + 4u), a2);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03b00db0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 824u));
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(a0);
        [[maybe_unused]] u32 v2 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ac4e2cu, v2, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU32(a0, 0x00000000u);
    writeGuestU8((a0 + 824u), static_cast<u8>(0x00000000u));
    writeGuestU8((a0 + 825u), static_cast<u8>(0x00000000u));
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03b07468(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1188u));
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(a0);
        [[maybe_unused]] u32 v2 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ac4e2cu, v2, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU32(a0, 0x00000000u);
    writeGuestU8((a0 + 1188u), static_cast<u8>(0x00000000u));
    writeGuestU8((a0 + 1189u), static_cast<u8>(0x00000000u));
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03b0cccc(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 68u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 80u);
        writeGuestU32((a0 + 28u), 0x10370894u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(
            0x0420cd64u, v1, 0x00000002u, 0x0000000cu, 0x03b14c88u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b14c88u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m6 = c3;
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
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03b11108(u32 a0) {
    [[maybe_unused]] u32 m22 = 0u;
    [[maybe_unused]] u32 m23 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m9 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v0 = readGuestU32(0x10549ddcu);
            writeGuestU32(a0, v0);
            [[maybe_unused]] u32 v1 = readGuestU32(0x10549de0u);
            [[maybe_unused]] u32 v2 = readGuestU32(0x10370708u);
            writeGuestU32((a0 + 4u), v1);
            [[maybe_unused]] u32 v3 = readGuestU32(0x10549de4u);
            writeGuestU32((a0 + 12u), v2);
            writeGuestU32((a0 + 8u), v3);
            m9 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v5 = readGuestU32(0x10549ddcu);
                writeGuestU32(c4, v5);
                [[maybe_unused]] u32 v6 = readGuestU32(0x10549de0u);
                [[maybe_unused]] u32 v7 = readGuestU32(0x10370708u);
                writeGuestU32((c4 + 4u), v6);
                [[maybe_unused]] u32 v8 = readGuestU32(0x10549de4u);
                writeGuestU32((c4 + 12u), v7);
                writeGuestU32((c4 + 8u), v8);
            }
            m9 = c4;
        }
        m22 = m9;
        m23 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m21 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v11 = readGuestU32(0x10549ddcu);
                writeGuestU32(c10, v11);
                [[maybe_unused]] u32 v12 = readGuestU32(0x10549de0u);
                [[maybe_unused]] u32 v13 = readGuestU32(0x10370708u);
                writeGuestU32((c10 + 4u), v12);
                [[maybe_unused]] u32 v14 = readGuestU32(0x10549de4u);
                writeGuestU32((c10 + 12u), v13);
                writeGuestU32((c10 + 8u), v14);
                m20 = c10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v16 = readGuestU32(0x10549ddcu);
                    writeGuestU32(c15, v16);
                    [[maybe_unused]] u32 v17 = readGuestU32(0x10549de0u);
                    [[maybe_unused]] u32 v18 = readGuestU32(0x10370708u);
                    writeGuestU32((c15 + 4u), v17);
                    [[maybe_unused]] u32 v19 = readGuestU32(0x10549de4u);
                    writeGuestU32((c15 + 12u), v18);
                    writeGuestU32((c15 + 8u), v19);
                }
                m20 = c15;
            }
            m21 = m20;
        }
        m22 = m21;
        m23 = c10;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper2_03b12094(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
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
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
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

[[maybe_unused]] u32 fwdHelper2_03b12104(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b12094u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0420cbd8u, v1, 0x00000002u, 0x0000000cu, 0x03b12094u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 40u);
        writeGuestU32((a0 + 36u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 =
            botw::abi::call<u32>(0x0420cbd8u, v3, 0x00000008u, 0x0000000cu, 0x03b14da4u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = readGuestU32(0x10370e48u);
        [[maybe_unused]] u32 v6 = readGuestU32(0x10370e50u);
        writeGuestU32((a0 + 136u), v5);
        writeGuestU32((a0 + 140u), v6);
        m16 = c4;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000090u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03b12094u, c7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = static_cast<u32>(c7 + 12u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 =
                botw::abi::call<u32>(0x0420cbd8u, v9, 0x00000002u, 0x0000000cu, 0x03b12094u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 v11 = static_cast<u32>(c7 + 40u);
            writeGuestU32((c7 + 36u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 =
                botw::abi::call<u32>(0x0420cbd8u, v11, 0x00000008u, 0x0000000cu, 0x03b14da4u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            [[maybe_unused]] u32 v13 = readGuestU32(0x10370e48u);
            [[maybe_unused]] u32 v14 = readGuestU32(0x10370e50u);
            writeGuestU32((c7 + 136u), v13);
            writeGuestU32((c7 + 140u), v14);
            m15 = c12;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper2_03b15664(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 324u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac4e2cu, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 324u), 0x00000000u);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03b15720(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 1096u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac4e2cu, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 1096u), 0x00000000u);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03b15768(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 1480u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac4e2cu, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 1480u), 0x00000000u);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03b2458c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
        writeGuestU32((a0 + 8u), 0x10372740u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d0u, v0);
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

[[maybe_unused]] u32 fwdHelper2_03b24e98(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b24510u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x10372818u);
        [[maybe_unused]] u32 v1 = readGuestU32(0x10549dd0u);
        writeGuestU32((a0 + 12u), v1);
        [[maybe_unused]] u32 v2 = readGuestU32(0x10549dd4u);
        [[maybe_unused]] u32 v3 = readGuestU32(0x1037273cu);
        writeGuestU32((a0 + 16u), v2);
        [[maybe_unused]] u32 v4 = readGuestU32(0x10549dd8u);
        writeGuestU32((a0 + 24u), v3);
        writeGuestU32((a0 + 20u), v4);
        writeGuestU32((a0 + 28u), v3);
        m12 = c0;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b24510u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c5 + 8u), 0x10372818u);
            [[maybe_unused]] u32 v7 = readGuestU32(0x10549dd0u);
            writeGuestU32((c5 + 12u), v7);
            [[maybe_unused]] u32 v8 = readGuestU32(0x10549dd4u);
            [[maybe_unused]] u32 v9 = readGuestU32(0x1037273cu);
            writeGuestU32((c5 + 16u), v8);
            [[maybe_unused]] u32 v10 = readGuestU32(0x10549dd8u);
            writeGuestU32((c5 + 24u), v9);
            writeGuestU32((c5 + 20u), v10);
            writeGuestU32((c5 + 28u), v9);
            m11 = c6;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_03b27080(u32 a0) {
    [[maybe_unused]] u32 m22 = 0u;
    [[maybe_unused]] u32 m23 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m9 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v0 = readGuestU32(0x10549ddcu);
            writeGuestU32(a0, v0);
            [[maybe_unused]] u32 v1 = readGuestU32(0x10549de0u);
            [[maybe_unused]] u32 v2 = readGuestU32(0x103728acu);
            writeGuestU32((a0 + 4u), v1);
            [[maybe_unused]] u32 v3 = readGuestU32(0x10549de4u);
            writeGuestU32((a0 + 12u), v2);
            writeGuestU32((a0 + 8u), v3);
            m9 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v5 = readGuestU32(0x10549ddcu);
                writeGuestU32(c4, v5);
                [[maybe_unused]] u32 v6 = readGuestU32(0x10549de0u);
                [[maybe_unused]] u32 v7 = readGuestU32(0x103728acu);
                writeGuestU32((c4 + 4u), v6);
                [[maybe_unused]] u32 v8 = readGuestU32(0x10549de4u);
                writeGuestU32((c4 + 12u), v7);
                writeGuestU32((c4 + 8u), v8);
            }
            m9 = c4;
        }
        m22 = m9;
        m23 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m21 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v11 = readGuestU32(0x10549ddcu);
                writeGuestU32(c10, v11);
                [[maybe_unused]] u32 v12 = readGuestU32(0x10549de0u);
                [[maybe_unused]] u32 v13 = readGuestU32(0x103728acu);
                writeGuestU32((c10 + 4u), v12);
                [[maybe_unused]] u32 v14 = readGuestU32(0x10549de4u);
                writeGuestU32((c10 + 12u), v13);
                writeGuestU32((c10 + 8u), v14);
                m20 = c10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v16 = readGuestU32(0x10549ddcu);
                    writeGuestU32(c15, v16);
                    [[maybe_unused]] u32 v17 = readGuestU32(0x10549de0u);
                    [[maybe_unused]] u32 v18 = readGuestU32(0x103728acu);
                    writeGuestU32((c15 + 4u), v17);
                    [[maybe_unused]] u32 v19 = readGuestU32(0x10549de4u);
                    writeGuestU32((c15 + 12u), v18);
                    writeGuestU32((c15 + 8u), v19);
                }
                m20 = c15;
            }
            m21 = m20;
        }
        m22 = m21;
        m23 = c10;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper2_03b2c52c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 8u), a1);
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU32(a0, 0x00000000u);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 8u), a1);
            writeGuestU32((c0 + 4u), 0x00000000u);
            writeGuestU32(c0, 0x00000000u);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03b312e8(u32 a0) {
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
        writeGuestU32((c0 + 24u), 0x10373474u);
        writeGuestU32((c0 + 28u), 0x10372ea4u);
        m3 = c2;
    }
    return c0;
}

[[maybe_unused]] u32 fwdHelper2_03b3bf4c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac4e2cu, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 32u), 0x00000000u);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03b3cc3c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 996u));
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ac4e2cu, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 996u), 0x00000000u);
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03b4a010(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a83618u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 44u), 0x00000001u);
        writeGuestU32((a0 + 40u), 0x10378228u);
        writeGuestU32((a0 + 48u), 0x00000020u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000034u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a83618u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 44u), 0x00000001u);
            writeGuestU32((c1 + 40u), 0x10378228u);
            writeGuestU32((c1 + 48u), 0x00000020u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03b4abb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 124u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b4aac4u, v0, a2);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU8((a0 + 118u), static_cast<u8>(a4));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a81f2cu, a2);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    writeGuestU8((a0 + 119u), static_cast<u8>(c2));
    writeGuestU32(a0, a1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b485b8u, a2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    writeGuestU32((a0 + 20u), c3);
    writeGuestU32((a0 + 24u), a5);
    [[maybe_unused]] u32 m17 = 0u;
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    [[maybe_unused]] u32 m20 = 0u;
    if (a2 < 0x003bu) {
        [[maybe_unused]] u32 v4 = readGuestU8((a0 + 118u));
        writeGuestU32((a0 + 36u), 0x00000000u);
        [[maybe_unused]] u32 v5 = (v4 & 0x00000001u);
        writeGuestU32((a0 + 44u), 0x00000000u);
        [[maybe_unused]] u32 v6 = (a3 & 0x000000ffu);
        writeGuestU32((a0 + 48u), v5);
        writeGuestU32((a0 + 16u), v6);
        writeGuestU32((a0 + 52u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x00000001u);
        m17 = v5;
        m18 = 0x00000001u;
        m19 = v4;
        m20 = v6;
    } else {
        [[maybe_unused]] u32 m13 = 0u;
        [[maybe_unused]] u32 m14 = 0u;
        [[maybe_unused]] u32 m15 = 0u;
        [[maybe_unused]] u32 m16 = 0u;
        if (a2 > 0x003cu) {
            [[maybe_unused]] u32 v7 = readGuestU8((a0 + 118u));
            writeGuestU32((a0 + 36u), 0x00000000u);
            [[maybe_unused]] u32 v8 = (v7 & 0x00000001u);
            writeGuestU32((a0 + 44u), 0x00000000u);
            [[maybe_unused]] u32 v9 = (a3 & 0x000000ffu);
            writeGuestU32((a0 + 48u), v8);
            writeGuestU32((a0 + 16u), v9);
            writeGuestU32((a0 + 52u), 0x00000000u);
            writeGuestU32((a0 + 28u), 0x00000001u);
            m13 = v8;
            m14 = 0x00000001u;
            m15 = v7;
            m16 = v9;
        } else {
            [[maybe_unused]] u32 v10 = readGuestU8((a0 + 118u));
            writeGuestU32((a0 + 52u), 0x00000000u);
            [[maybe_unused]] u32 v11 = (v10 & 0x00000001u);
            writeGuestU32((a0 + 44u), 0x00000000u);
            writeGuestU32((a0 + 28u), 0x00000005u);
            writeGuestU32((a0 + 48u), v11);
            [[maybe_unused]] u32 v12 = (a3 & 0x000000ffu);
            writeGuestU32((a0 + 36u), 0x00000000u);
            writeGuestU32((a0 + 16u), v12);
            m13 = v11;
            m14 = 0x00000005u;
            m15 = v10;
            m16 = v12;
        }
        m17 = m13;
        m18 = m14;
        m19 = m15;
        m20 = m16;
    }
    return c3;
}

[[maybe_unused]] u32 fwdHelper2_03b4ae04(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0x103a3ee8u);
        writeGuestU32((a0 + 40u), 0x103a3ef8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b280a4u, a0, 0x00000000u);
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
        m4 = m3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03b4b2c8(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x10263910u);
            writeGuestU32(a0, 0x103a4018u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), 0x10263910u);
                writeGuestU32(c0, 0x103a4018u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x103a4098u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00000000u);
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
                writeGuestU32(c2, 0x103a4018u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x10263910u);
                    writeGuestU32(c3, 0x103a4018u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 12u), 0x00000000u);
            writeGuestU32((c2 + 8u), 0x103a4098u);
            writeGuestU32((c2 + 20u), 0x00000000u);
            writeGuestU32((c2 + 24u), 0x00000000u);
            writeGuestU32((c2 + 16u), 0x00000000u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03b4cdbc(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308ead0u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308ead0u, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 48u));
    [[maybe_unused]] u32 m11 = m5;
    if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308ead0u, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 52u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308ead0u, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_03b4e354(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 2024u));
    [[maybe_unused]] u32 v1 = (((v0 << 23) | (v0 >> 9)) & 0x00000001u);
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 1960u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b4dc0cu, a0, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 2024u));
        [[maybe_unused]] u32 v5 = (v4 & 0xfffffdffu);
        writeGuestU32((a0 + 2024u), v5);
        m6 = c3;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03b50104(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 36u), 0x103a4d50u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000003u, 0x0000000cu, 0x03b502a0u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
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
            writeGuestU32((c1 + 36u), 0x103a4d50u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0420cbd8u, c1, 0x00000003u, 0x0000000cu, 0x03b502a0u);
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

[[maybe_unused]] u32 fwdHelper2_03b56a0c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 372u));
    [[maybe_unused]] u32 m2 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b5b6b8u, v0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 372u), 0x00000000u);
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 704u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03b65500u, v3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 796u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b65500u, v5);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    return c6;
}

[[maybe_unused]] u32 fwdHelper2_03b638ac(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x00000000u);
            writeGuestU32((a0 + 8u), 0x103a5718u);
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
                writeGuestU32((c0 + 8u), 0x103a5718u);
                writeGuestU32(c0, 0x00000000u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 8u), 0x103a68c8u);
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x000000b8u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32((c2 + 4u), 0x00000000u);
                writeGuestU32((c2 + 8u), 0x103a5718u);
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
                    writeGuestU32((c3 + 8u), 0x103a5718u);
                    writeGuestU32(c3, 0x00000000u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 8u), 0x103a68c8u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03b65500(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m2 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b5b6b8u, v0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x00000000u);
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m5 = v3;
    if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03b5b6b8u, v3, 0x00000000u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        writeGuestU32((a0 + 12u), 0x00000000u);
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03b65e78(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m24 = 0u;
    [[maybe_unused]] u32 m25 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 2336u);
        writeGuestU32((a0 + 6176u), 0x103a67a8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000003u, 0x0000000cu, 0x03b679f4u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 2372u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x0420cbd8u, v2, 0x00000003u, 0x0000000cu, 0x03b679f4u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 4792u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(0x0420cbd8u, v4, 0x00000011u, 0x0000002cu, 0x03b67ad8u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 5540u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 =
            botw::abi::call<u32>(0x0420cbd8u, v6, 0x00000008u, 0x0000002cu, 0x03b67ad8u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        writeGuestU32((a0 + 104u), 0x00000000u);
        writeGuestU32((a0 + 116u), 0x00000000u);
        writeGuestU32((a0 + 108u), 0x00000000u);
        writeGuestU8((a0 + 6172u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 112u), 0x00000000u);
        writeGuestU32((a0 + 6064u), 0x00000000u);
        writeGuestU32((a0 + 6068u), 0x00000000u);
        [[maybe_unused]] u32 v8 = readGuestU32((a1 + 4u));
        [[maybe_unused]] u32 v9 = readGuestU32(a1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03b656d8u, a0, v9, v8, a1);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m24 = c10;
        m25 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00001828u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m23 = c11;
        if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v12 = static_cast<u32>(c11 + 2336u);
            writeGuestU32((c11 + 6176u), 0x103a67a8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 =
                botw::abi::call<u32>(0x0420cbd8u, v12, 0x00000003u, 0x0000000cu, 0x03b679f4u);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            [[maybe_unused]] u32 v14 = static_cast<u32>(c11 + 2372u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 =
                botw::abi::call<u32>(0x0420cbd8u, v14, 0x00000003u, 0x0000000cu, 0x03b679f4u);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            [[maybe_unused]] u32 v16 = static_cast<u32>(c11 + 4792u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 =
                botw::abi::call<u32>(0x0420cbd8u, v16, 0x00000011u, 0x0000002cu, 0x03b67ad8u);
#else
            [[maybe_unused]] const u32 c17 = 0u;
#endif
            [[maybe_unused]] u32 v18 = static_cast<u32>(c11 + 5540u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c19 =
                botw::abi::call<u32>(0x0420cbd8u, v18, 0x00000008u, 0x0000002cu, 0x03b67ad8u);
#else
            [[maybe_unused]] const u32 c19 = 0u;
#endif
            writeGuestU32((c11 + 104u), 0x00000000u);
            writeGuestU32((c11 + 116u), 0x00000000u);
            writeGuestU32((c11 + 108u), 0x00000000u);
            writeGuestU8((c11 + 6172u), static_cast<u8>(0x00000000u));
            writeGuestU32((c11 + 112u), 0x00000000u);
            writeGuestU32((c11 + 6064u), 0x00000000u);
            writeGuestU32((c11 + 6068u), 0x00000000u);
            [[maybe_unused]] u32 v20 = readGuestU32((a1 + 4u));
            [[maybe_unused]] u32 v21 = readGuestU32(a1);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03b656d8u, c11, v21, v20, a1);
#else
            [[maybe_unused]] const u32 c22 = 0u;
#endif
            m23 = c22;
        }
        m24 = m23;
        m25 = c11;
    }
    return m25;
}

[[maybe_unused]] u32 fwdHelper2_03b679f4(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x00000000u);
            writeGuestU32((a0 + 8u), 0x103a63c0u);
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
                writeGuestU32((c0 + 8u), 0x103a63c0u);
                writeGuestU32(c0, 0x00000000u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 8u), 0x103a68b0u);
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
                writeGuestU32((c2 + 8u), 0x103a63c0u);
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
                    writeGuestU32((c3 + 8u), 0x103a63c0u);
                    writeGuestU32(c3, 0x00000000u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 8u), 0x103a68b0u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03b67a70(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x00000000u);
            writeGuestU8((a0 + 8u), static_cast<u8>(0x00000000u));
            writeGuestU32((a0 + 4u), 0x00000000u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x00000000u);
                writeGuestU8((c0 + 8u), static_cast<u8>(0x00000000u));
                writeGuestU32((c0 + 4u), 0x00000000u);
            }
            m1 = c0;
        }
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
                writeGuestU32(c2, 0x00000000u);
                writeGuestU8((c2 + 8u), static_cast<u8>(0x00000000u));
                writeGuestU32((c2 + 4u), 0x00000000u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c3, 0x00000000u);
                    writeGuestU8((c3 + 8u), static_cast<u8>(0x00000000u));
                    writeGuestU32((c3 + 4u), 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper2_03b67b3c(u32 a0, u32 a1, u32 a2) {
    writeGuestU32((a0 + 44u), 0x00000000u);
    writeGuestU32((a0 + 28u), 0x00000000u);
    writeGuestU32((a0 + 8u), a1);
    writeGuestU32((a0 + 40u), 0x00000000u);
    writeGuestU32((a0 + 24u), 0x00000000u);
    writeGuestU32((a0 + 32u), 0x00000000u);
    writeGuestU32((a0 + 48u), 0x00000000u);
    writeGuestU32((a0 + 16u), 0x00000000u);
    writeGuestU32((a0 + 4u), 0x00000000u);
    writeGuestU32((a0 + 36u), 0x00000000u);
    writeGuestU32((a0 + 20u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b5b540u, a1, 0x00000100u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeGuestU32((a0 + 52u), c0);
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b5b540u, v1, 0x00000100u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    writeGuestU32((a0 + 56u), c2);
    [[maybe_unused]] u32 m5 = 0x00000000u;
    [[maybe_unused]] u32 m6 = c2;
    if (static_cast<s32>(a2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 8u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03b5b540u, v3, 0x00000100u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
        m6 = c4;
    }
    writeGuestU32((a0 + 60u), m5);
    writeGuestU32((a0 + 12u), 0x00000000u);
    writeGuestU8(a0, static_cast<u8>(0x00000001u));
    return m6;
}

} // namespace

BOTW_EXPORT(0x03a549c8, &fwdHelper2_03a549c8);
BOTW_EXPORT(0x03a59bec, &fwdHelper2_03a59bec);
BOTW_EXPORT(0x03a5c52c, &fwdHelper2_03a5c52c);
BOTW_EXPORT(0x03a5ec60, &fwdHelper2_03a5ec60);
BOTW_EXPORT(0x03a60efc, &fwdHelper2_03a60efc);
BOTW_EXPORT(0x03a64218, &fwdHelper2_03a64218);
BOTW_EXPORT(0x03a64dfc, &fwdHelper2_03a64dfc);
BOTW_EXPORT(0x03a64ea8, &fwdHelper2_03a64ea8);
BOTW_EXPORT(0x03a66900, &fwdHelper2_03a66900);
BOTW_EXPORT(0x03a724f4, &fwdHelper2_03a724f4);
BOTW_EXPORT(0x03a73214, &fwdHelper2_03a73214);
BOTW_EXPORT(0x03a74514, &fwdHelper2_03a74514);
BOTW_EXPORT(0x03a7e48c, &fwdHelper2_03a7e48c);
BOTW_EXPORT(0x03a7e804, &fwdHelper2_03a7e804);
BOTW_EXPORT(0x03a7fb8c, &fwdHelper2_03a7fb8c);
BOTW_EXPORT(0x03a7fee4, &fwdHelper2_03a7fee4);
BOTW_EXPORT(0x03a842bc, &fwdHelper2_03a842bc);
BOTW_EXPORT(0x03a84e18, &fwdHelper2_03a84e18);
BOTW_EXPORT(0x03a8585c, &fwdHelper2_03a8585c);
BOTW_EXPORT(0x03a877e0, &fwdHelper2_03a877e0);
BOTW_EXPORT(0x03a92740, &fwdHelper2_03a92740);
BOTW_EXPORT(0x03a94618, &fwdHelper2_03a94618);
BOTW_EXPORT(0x03a94710, &fwdHelper2_03a94710);
BOTW_EXPORT(0x03a9d0dc, &fwdHelper2_03a9d0dc);
BOTW_EXPORT(0x03aa2a24, &fwdHelper2_03aa2a24);
BOTW_EXPORT(0x03aa4f54, &fwdHelper2_03aa4f54);
BOTW_EXPORT(0x03aa551c, &fwdHelper2_03aa551c);
BOTW_EXPORT(0x03aa55d0, &fwdHelper2_03aa55d0);
BOTW_EXPORT(0x03aac034, &fwdHelper2_03aac034);
BOTW_EXPORT(0x03aad2b0, &fwdHelper2_03aad2b0);
BOTW_EXPORT(0x03ab4418, &fwdHelper2_03ab4418);
BOTW_EXPORT(0x03ab6f1c, &fwdHelper2_03ab6f1c);
BOTW_EXPORT(0x03ab7460, &fwdHelper2_03ab7460);
BOTW_EXPORT(0x03ab9390, &fwdHelper2_03ab9390);
BOTW_EXPORT(0x03abaf2c, &fwdHelper2_03abaf2c);
BOTW_EXPORT(0x03abd270, &fwdHelper2_03abd270);
BOTW_EXPORT(0x03ac6a5c, &fwdHelper2_03ac6a5c);
BOTW_EXPORT(0x03ac8b44, &fwdHelper2_03ac8b44);
BOTW_EXPORT(0x03ac9454, &fwdHelper2_03ac9454);
BOTW_EXPORT(0x03ac9814, &fwdHelper2_03ac9814);
BOTW_EXPORT(0x03aca3f8, &fwdHelper2_03aca3f8);
BOTW_EXPORT(0x03acacdc, &fwdHelper2_03acacdc);
BOTW_EXPORT(0x03acdd70, &fwdHelper2_03acdd70);
BOTW_EXPORT(0x03ad417c, &fwdHelper2_03ad417c);
BOTW_EXPORT(0x03ade3b0, &fwdHelper2_03ade3b0);
BOTW_EXPORT(0x03ade42c, &fwdHelper2_03ade42c);
BOTW_EXPORT(0x03ae245c, &fwdHelper2_03ae245c);
BOTW_EXPORT(0x03ae3f44, &fwdHelper2_03ae3f44);
BOTW_EXPORT(0x03ae3fa8, &fwdHelper2_03ae3fa8);
BOTW_EXPORT(0x03ae44f4, &fwdHelper2_03ae44f4);
BOTW_EXPORT(0x03ae4760, &fwdHelper2_03ae4760);
BOTW_EXPORT(0x03ae48d4, &fwdHelper2_03ae48d4);
BOTW_EXPORT(0x03ae4938, &fwdHelper2_03ae4938);
BOTW_EXPORT(0x03ae83a0, &fwdHelper2_03ae83a0);
BOTW_EXPORT(0x03aea618, &fwdHelper2_03aea618);
BOTW_EXPORT(0x03aea998, &fwdHelper2_03aea998);
BOTW_EXPORT(0x03aebca0, &fwdHelper2_03aebca0);
BOTW_EXPORT(0x03aed070, &fwdHelper2_03aed070);
BOTW_EXPORT(0x03aed0d4, &fwdHelper2_03aed0d4);
BOTW_EXPORT(0x03aed9c0, &fwdHelper2_03aed9c0);
BOTW_EXPORT(0x03aee3d8, &fwdHelper2_03aee3d8);
BOTW_EXPORT(0x03af35f0, &fwdHelper2_03af35f0);
BOTW_EXPORT(0x03af39f8, &fwdHelper2_03af39f8);
BOTW_EXPORT(0x03af6de8, &fwdHelper2_03af6de8);
BOTW_EXPORT(0x03af6e0c, &fwdHelper2_03af6e0c);
BOTW_EXPORT(0x03af7bf8, &fwdHelper2_03af7bf8);
BOTW_EXPORT(0x03af7c1c, &fwdHelper2_03af7c1c);
BOTW_EXPORT(0x03af8a70, &fwdHelper2_03af8a70);
BOTW_EXPORT(0x03af8a94, &fwdHelper2_03af8a94);
BOTW_EXPORT(0x03afd56c, &fwdHelper2_03afd56c);
BOTW_EXPORT(0x03afd590, &fwdHelper2_03afd590);
BOTW_EXPORT(0x03afe3a4, &fwdHelper2_03afe3a4);
BOTW_EXPORT(0x03afe3c8, &fwdHelper2_03afe3c8);
BOTW_EXPORT(0x03aff240, &fwdHelper2_03aff240);
BOTW_EXPORT(0x03aff264, &fwdHelper2_03aff264);
BOTW_EXPORT(0x03b00db0, &fwdHelper2_03b00db0);
BOTW_EXPORT(0x03b07468, &fwdHelper2_03b07468);
BOTW_EXPORT(0x03b0cccc, &fwdHelper2_03b0cccc);
BOTW_EXPORT(0x03b11108, &fwdHelper2_03b11108);
BOTW_EXPORT(0x03b12094, &fwdHelper2_03b12094);
BOTW_EXPORT(0x03b12104, &fwdHelper2_03b12104);
BOTW_EXPORT(0x03b15664, &fwdHelper2_03b15664);
BOTW_EXPORT(0x03b15720, &fwdHelper2_03b15720);
BOTW_EXPORT(0x03b15768, &fwdHelper2_03b15768);
BOTW_EXPORT(0x03b2458c, &fwdHelper2_03b2458c);
BOTW_EXPORT(0x03b24e98, &fwdHelper2_03b24e98);
BOTW_EXPORT(0x03b27080, &fwdHelper2_03b27080);
BOTW_EXPORT(0x03b2c52c, &fwdHelper2_03b2c52c);
BOTW_EXPORT(0x03b312e8, &fwdHelper2_03b312e8);
BOTW_EXPORT(0x03b3bf4c, &fwdHelper2_03b3bf4c);
BOTW_EXPORT(0x03b3cc3c, &fwdHelper2_03b3cc3c);
BOTW_EXPORT(0x03b4a010, &fwdHelper2_03b4a010);
BOTW_EXPORT(0x03b4abb0, &fwdHelper2_03b4abb0);
BOTW_EXPORT(0x03b4ae04, &fwdHelper2_03b4ae04);
BOTW_EXPORT(0x03b4b2c8, &fwdHelper2_03b4b2c8);
BOTW_EXPORT(0x03b4cdbc, &fwdHelper2_03b4cdbc);
BOTW_EXPORT(0x03b4e354, &fwdHelper2_03b4e354);
BOTW_EXPORT(0x03b50104, &fwdHelper2_03b50104);
BOTW_EXPORT(0x03b56a0c, &fwdHelper2_03b56a0c);
BOTW_EXPORT(0x03b638ac, &fwdHelper2_03b638ac);
BOTW_EXPORT(0x03b65500, &fwdHelper2_03b65500);
BOTW_EXPORT(0x03b65e78, &fwdHelper2_03b65e78);
BOTW_EXPORT(0x03b679f4, &fwdHelper2_03b679f4);
BOTW_EXPORT(0x03b67a70, &fwdHelper2_03b67a70);
BOTW_EXPORT(0x03b67b3c, &fwdHelper2_03b67b3c);
