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
[[maybe_unused]] u32 fwdHelper5_039a1f64(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m28 = 0u;
    [[maybe_unused]] u32 m29 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, a1);
        [[maybe_unused]] u32 m11 = 0u;
        [[maybe_unused]] u32 m12 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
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
            [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 12u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308ea24u, v0, 0x00000100u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m11 = c4;
            m12 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000040cu);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 m10 = c5;
            if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m7 = 0u;
                if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
                    writeGuestU32((c5 + 4u), 0x00000000u);
                    writeGuestU32(c5, 0x00000000u);
                    writeGuestU32((c5 + 8u), 0x00000000u);
                    m7 = c5;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c6 + 4u), 0x00000000u);
                        writeGuestU32(c6, 0x00000000u);
                        writeGuestU32((c6 + 8u), 0x00000000u);
                    }
                    m7 = c6;
                }
                [[maybe_unused]] u32 v8 = static_cast<u32>(c5 + 12u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(0x0308ea24u, c5, 0x00000100u, v8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            m11 = m10;
            m12 = c5;
        }
        writeGuestU8((a0 + 1043u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 1044u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 1042u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 1048u), 0xffffffffu);
        writeGuestU32((a0 + 1052u), 0x00000000u);
        writeGuestU8((a0 + 1040u), static_cast<u8>(0x00000001u));
        m28 = m11;
        m29 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000420u);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 m27 = c13;
        if (static_cast<s32>(c13) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v14 = static_cast<u32>(c13 + 0x00000004u);
            writeGuestU32(c13, a1);
            [[maybe_unused]] u32 m25 = 0u;
            [[maybe_unused]] u32 m26 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m16 = 0u;
                if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                    writeGuestU32((v14 + 4u), 0x00000000u);
                    writeGuestU32(v14, 0x00000000u);
                    writeGuestU32((v14 + 8u), 0x00000000u);
                    m16 = v14;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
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
                [[maybe_unused]] u32 v17 = static_cast<u32>(v14 + 12u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c18 =
                    botw::abi::call<u32>(0x0308ea24u, v14, 0x00000100u, v17);
#else
                [[maybe_unused]] const u32 c18 = 0u;
#endif
                m25 = c18;
                m26 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x0000040cu);
#else
                [[maybe_unused]] const u32 c19 = 0u;
#endif
                [[maybe_unused]] u32 m24 = c19;
                if (static_cast<s32>(c19) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m21 = 0u;
                    if (static_cast<s32>(c19) != static_cast<s32>(0u)) {
                        writeGuestU32((c19 + 4u), 0x00000000u);
                        writeGuestU32(c19, 0x00000000u);
                        writeGuestU32((c19 + 8u), 0x00000000u);
                        m21 = c19;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c20 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c20 = 0u;
#endif
                        if (static_cast<s32>(c20) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c20 + 4u), 0x00000000u);
                            writeGuestU32(c20, 0x00000000u);
                            writeGuestU32((c20 + 8u), 0x00000000u);
                        }
                        m21 = c20;
                    }
                    [[maybe_unused]] u32 v22 = static_cast<u32>(c19 + 12u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c23 =
                        botw::abi::call<u32>(0x0308ea24u, c19, 0x00000100u, v22);
#else
                    [[maybe_unused]] const u32 c23 = 0u;
#endif
                    m24 = c23;
                }
                m25 = m24;
                m26 = c19;
            }
            writeGuestU8((c13 + 1043u), static_cast<u8>(0x00000000u));
            writeGuestU8((c13 + 1044u), static_cast<u8>(0x00000000u));
            writeGuestU8((c13 + 1042u), static_cast<u8>(0x00000001u));
            writeGuestU32((c13 + 1048u), 0xffffffffu);
            writeGuestU32((c13 + 1052u), 0x00000000u);
            writeGuestU8((c13 + 1040u), static_cast<u8>(0x00000001u));
            m27 = m25;
        }
        m28 = m27;
        m29 = c13;
    }
    return m29;
}

[[maybe_unused]] u32 fwdHelper5_039a2b48(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047dc38u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000200u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1034b8a0u);
            m4 = c3;
        }
        writeGuestU32(0x1047dc3cu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x039a29f4u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047dc38u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_039a40ec(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m100 = 0u;
    [[maybe_unused]] u32 m101 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        [[maybe_unused]] u32 m47 = 0u;
        [[maybe_unused]] u32 m48 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m21 = 0u;
            [[maybe_unused]] u32 m22 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m7 = 0u;
                if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 12u);
                    writeGuestU32(v0, v1);
                    writeGuestU32((v0 + 8u), 0x00000020u);
                    writeGuestU32((v0 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c2 =
                        botw::abi::call<u32>(0x030b0fbcu, v0, a1, a2, 0x10263950u, 0x00000020u);
#else
                    [[maybe_unused]] const u32 c2 = 0u;
#endif
                    m7 = c2;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    [[maybe_unused]] u32 m6 = c3;
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        [[maybe_unused]] u32 v4 = static_cast<u32>(v0 + 12u);
                        writeGuestU32(c3, v4);
                        writeGuestU32((c3 + 8u), 0x00000020u);
                        writeGuestU32((c3 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030b0fbcu, c3);
#else
                        [[maybe_unused]] const u32 c5 = 0u;
#endif
                        m6 = c5;
                    }
                    m7 = m6;
                }
                [[maybe_unused]] u32 v8 = readGuestU32(v0);
                writeGuestU32((v0 + 4u), 0x1034b828u);
                [[maybe_unused]] u32 v9 = readGuestU8(0x10263a00u);
                writeGuestU8(v8, static_cast<u8>(v9));
                m21 = m7;
                m22 = v0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                [[maybe_unused]] u32 m20 = c10;
                if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m17 = 0u;
                    if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v11 = static_cast<u32>(c10 + 12u);
                        writeGuestU32(c10, v11);
                        writeGuestU32((c10 + 8u), 0x00000020u);
                        writeGuestU32((c10 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030b0fbcu, c10);
#else
                        [[maybe_unused]] const u32 c12 = 0u;
#endif
                        m17 = c12;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c13 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c13 = 0u;
#endif
                        [[maybe_unused]] u32 m16 = c13;
                        if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v14 = static_cast<u32>(c10 + 12u);
                            writeGuestU32(c13, v14);
                            writeGuestU32((c13 + 8u), 0x00000020u);
                            writeGuestU32((c13 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x030b0fbcu, c13);
#else
                            [[maybe_unused]] const u32 c15 = 0u;
#endif
                            m16 = c15;
                        }
                        m17 = m16;
                    }
                    [[maybe_unused]] u32 v18 = readGuestU32(c10);
                    writeGuestU32((c10 + 4u), 0x1034b828u);
                    [[maybe_unused]] u32 v19 = readGuestU8(0x10263a00u);
                    writeGuestU8(v18, static_cast<u8>(v19));
                    m20 = m17;
                }
                m21 = m20;
                m22 = c10;
            }
            writeGuestU32((v0 + 4u), 0x1034b858u);
            m47 = m21;
            m48 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
            [[maybe_unused]] const u32 c23 = 0u;
#endif
            [[maybe_unused]] u32 m46 = c23;
            if (static_cast<s32>(c23) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m44 = 0u;
                [[maybe_unused]] u32 m45 = 0u;
                if (static_cast<s32>(c23) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m30 = 0u;
                    if (static_cast<s32>(c23) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v24 = static_cast<u32>(c23 + 12u);
                        writeGuestU32(c23, v24);
                        writeGuestU32((c23 + 8u), 0x00000020u);
                        writeGuestU32((c23 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x030b0fbcu, c23);
#else
                        [[maybe_unused]] const u32 c25 = 0u;
#endif
                        m30 = c25;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c26 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c26 = 0u;
#endif
                        [[maybe_unused]] u32 m29 = c26;
                        if (static_cast<s32>(c26) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v27 = static_cast<u32>(c23 + 12u);
                            writeGuestU32(c26, v27);
                            writeGuestU32((c26 + 8u), 0x00000020u);
                            writeGuestU32((c26 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x030b0fbcu, c26);
#else
                            [[maybe_unused]] const u32 c28 = 0u;
#endif
                            m29 = c28;
                        }
                        m30 = m29;
                    }
                    [[maybe_unused]] u32 v31 = readGuestU32(c23);
                    writeGuestU32((c23 + 4u), 0x1034b828u);
                    [[maybe_unused]] u32 v32 = readGuestU8(0x10263a00u);
                    writeGuestU8(v31, static_cast<u8>(v32));
                    m44 = m30;
                    m45 = c23;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c33 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                    [[maybe_unused]] const u32 c33 = 0u;
#endif
                    [[maybe_unused]] u32 m43 = c33;
                    if (static_cast<s32>(c33) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m40 = 0u;
                        if (static_cast<s32>(c33) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v34 = static_cast<u32>(c33 + 12u);
                            writeGuestU32(c33, v34);
                            writeGuestU32((c33 + 8u), 0x00000020u);
                            writeGuestU32((c33 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c35 = botw::abi::call<u32>(0x030b0fbcu, c33);
#else
                            [[maybe_unused]] const u32 c35 = 0u;
#endif
                            m40 = c35;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c36 =
                                botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                            [[maybe_unused]] const u32 c36 = 0u;
#endif
                            [[maybe_unused]] u32 m39 = c36;
                            if (static_cast<s32>(c36) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v37 = static_cast<u32>(c33 + 12u);
                                writeGuestU32(c36, v37);
                                writeGuestU32((c36 + 8u), 0x00000020u);
                                writeGuestU32((c36 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c38 =
                                    botw::abi::call<u32>(0x030b0fbcu, c36);
#else
                                [[maybe_unused]] const u32 c38 = 0u;
#endif
                                m39 = c38;
                            }
                            m40 = m39;
                        }
                        [[maybe_unused]] u32 v41 = readGuestU32(c33);
                        writeGuestU32((c33 + 4u), 0x1034b828u);
                        [[maybe_unused]] u32 v42 = readGuestU8(0x10263a00u);
                        writeGuestU8(v41, static_cast<u8>(v42));
                        m43 = m40;
                    }
                    m44 = m43;
                    m45 = c33;
                }
                writeGuestU32((c23 + 4u), 0x1034b858u);
                m46 = m44;
            }
            m47 = m46;
            m48 = c23;
        }
        m100 = m47;
        m101 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c49 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c49 = 0u;
#endif
        [[maybe_unused]] u32 m99 = c49;
        if (static_cast<s32>(c49) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v50 = static_cast<u32>(c49 + 0x00000004u);
            [[maybe_unused]] u32 m97 = 0u;
            [[maybe_unused]] u32 m98 = 0u;
            if (static_cast<s32>(v50) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m71 = 0u;
                [[maybe_unused]] u32 m72 = 0u;
                if (static_cast<s32>(v50) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m57 = 0u;
                    if (static_cast<s32>(v50) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v51 = static_cast<u32>(v50 + 12u);
                        writeGuestU32(v50, v51);
                        writeGuestU32((v50 + 8u), 0x00000020u);
                        writeGuestU32((v50 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c52 = botw::abi::call<u32>(0x030b0fbcu, v50);
#else
                        [[maybe_unused]] const u32 c52 = 0u;
#endif
                        m57 = c52;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c53 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c53 = 0u;
#endif
                        [[maybe_unused]] u32 m56 = c53;
                        if (static_cast<s32>(c53) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v54 = static_cast<u32>(v50 + 12u);
                            writeGuestU32(c53, v54);
                            writeGuestU32((c53 + 8u), 0x00000020u);
                            writeGuestU32((c53 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c55 = botw::abi::call<u32>(0x030b0fbcu, c53);
#else
                            [[maybe_unused]] const u32 c55 = 0u;
#endif
                            m56 = c55;
                        }
                        m57 = m56;
                    }
                    [[maybe_unused]] u32 v58 = readGuestU32(v50);
                    writeGuestU32((v50 + 4u), 0x1034b828u);
                    [[maybe_unused]] u32 v59 = readGuestU8(0x10263a00u);
                    writeGuestU8(v58, static_cast<u8>(v59));
                    m71 = m57;
                    m72 = v50;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c60 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                    [[maybe_unused]] const u32 c60 = 0u;
#endif
                    [[maybe_unused]] u32 m70 = c60;
                    if (static_cast<s32>(c60) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m67 = 0u;
                        if (static_cast<s32>(c60) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v61 = static_cast<u32>(c60 + 12u);
                            writeGuestU32(c60, v61);
                            writeGuestU32((c60 + 8u), 0x00000020u);
                            writeGuestU32((c60 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c62 = botw::abi::call<u32>(0x030b0fbcu, c60);
#else
                            [[maybe_unused]] const u32 c62 = 0u;
#endif
                            m67 = c62;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c63 =
                                botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                            [[maybe_unused]] const u32 c63 = 0u;
#endif
                            [[maybe_unused]] u32 m66 = c63;
                            if (static_cast<s32>(c63) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v64 = static_cast<u32>(c60 + 12u);
                                writeGuestU32(c63, v64);
                                writeGuestU32((c63 + 8u), 0x00000020u);
                                writeGuestU32((c63 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c65 =
                                    botw::abi::call<u32>(0x030b0fbcu, c63);
#else
                                [[maybe_unused]] const u32 c65 = 0u;
#endif
                                m66 = c65;
                            }
                            m67 = m66;
                        }
                        [[maybe_unused]] u32 v68 = readGuestU32(c60);
                        writeGuestU32((c60 + 4u), 0x1034b828u);
                        [[maybe_unused]] u32 v69 = readGuestU8(0x10263a00u);
                        writeGuestU8(v68, static_cast<u8>(v69));
                        m70 = m67;
                    }
                    m71 = m70;
                    m72 = c60;
                }
                writeGuestU32((v50 + 4u), 0x1034b858u);
                m97 = m71;
                m98 = v50;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c73 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                [[maybe_unused]] const u32 c73 = 0u;
#endif
                [[maybe_unused]] u32 m96 = c73;
                if (static_cast<s32>(c73) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m94 = 0u;
                    [[maybe_unused]] u32 m95 = 0u;
                    if (static_cast<s32>(c73) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m80 = 0u;
                        if (static_cast<s32>(c73) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v74 = static_cast<u32>(c73 + 12u);
                            writeGuestU32(c73, v74);
                            writeGuestU32((c73 + 8u), 0x00000020u);
                            writeGuestU32((c73 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c75 = botw::abi::call<u32>(0x030b0fbcu, c73);
#else
                            [[maybe_unused]] const u32 c75 = 0u;
#endif
                            m80 = c75;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c76 =
                                botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                            [[maybe_unused]] const u32 c76 = 0u;
#endif
                            [[maybe_unused]] u32 m79 = c76;
                            if (static_cast<s32>(c76) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v77 = static_cast<u32>(c73 + 12u);
                                writeGuestU32(c76, v77);
                                writeGuestU32((c76 + 8u), 0x00000020u);
                                writeGuestU32((c76 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c78 =
                                    botw::abi::call<u32>(0x030b0fbcu, c76);
#else
                                [[maybe_unused]] const u32 c78 = 0u;
#endif
                                m79 = c78;
                            }
                            m80 = m79;
                        }
                        [[maybe_unused]] u32 v81 = readGuestU32(c73);
                        writeGuestU32((c73 + 4u), 0x1034b828u);
                        [[maybe_unused]] u32 v82 = readGuestU8(0x10263a00u);
                        writeGuestU8(v81, static_cast<u8>(v82));
                        m94 = m80;
                        m95 = c73;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c83 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                        [[maybe_unused]] const u32 c83 = 0u;
#endif
                        [[maybe_unused]] u32 m93 = c83;
                        if (static_cast<s32>(c83) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 m90 = 0u;
                            if (static_cast<s32>(c83) != static_cast<s32>(0u)) {
                                [[maybe_unused]] u32 v84 = static_cast<u32>(c83 + 12u);
                                writeGuestU32(c83, v84);
                                writeGuestU32((c83 + 8u), 0x00000020u);
                                writeGuestU32((c83 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c85 =
                                    botw::abi::call<u32>(0x030b0fbcu, c83);
#else
                                [[maybe_unused]] const u32 c85 = 0u;
#endif
                                m90 = c85;
                            } else {
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c86 =
                                    botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                                [[maybe_unused]] const u32 c86 = 0u;
#endif
                                [[maybe_unused]] u32 m89 = c86;
                                if (static_cast<s32>(c86) != static_cast<s32>(0x00000000u)) {
                                    [[maybe_unused]] u32 v87 = static_cast<u32>(c83 + 12u);
                                    writeGuestU32(c86, v87);
                                    writeGuestU32((c86 + 8u), 0x00000020u);
                                    writeGuestU32((c86 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                                    [[maybe_unused]] const u32 c88 =
                                        botw::abi::call<u32>(0x030b0fbcu, c86);
#else
                                    [[maybe_unused]] const u32 c88 = 0u;
#endif
                                    m89 = c88;
                                }
                                m90 = m89;
                            }
                            [[maybe_unused]] u32 v91 = readGuestU32(c83);
                            writeGuestU32((c83 + 4u), 0x1034b828u);
                            [[maybe_unused]] u32 v92 = readGuestU8(0x10263a00u);
                            writeGuestU8(v91, static_cast<u8>(v92));
                            m93 = m90;
                        }
                        m94 = m93;
                        m95 = c83;
                    }
                    writeGuestU32((c73 + 4u), 0x1034b858u);
                    m96 = m94;
                }
                m97 = m96;
                m98 = c73;
            }
            m99 = m97;
        }
        m100 = m99;
        m101 = c49;
    }
    return m101;
}

[[maybe_unused]] u32 fwdHelper5_039a5f98(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 18184u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 160u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1392u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039a8740(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 152u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 156u));
    [[maybe_unused]] u32 m4 = a1;
    [[maybe_unused]] u32 m5 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 580);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v2;
        m5 = v3;
    }
    [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 11048u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x039b1548u, v6, m5, a2, a3, a4, a5, v0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    [[maybe_unused]] u32 m11 = 0x00000000u;
    if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 160u));
        [[maybe_unused]] u32 v9 = readGuestU8((v8 + 2772u));
        [[maybe_unused]] u32 m10 = 0x00000000u;
        if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
            m10 = 0x00000001u;
        }
        m11 = m10;
    }
    [[maybe_unused]] u32 v12 = (m11 & 0x000000ffu);
    return v12;
}

[[maybe_unused]] u32 fwdHelper5_039a99a0(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 =
        botw::abi::call<u32>(0x039a9638u, a0, a1, 0x00000005u, 0x00000007u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x039a5f78u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m6 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 18136u));
        [[maybe_unused]] u32 v3 = readGuestU32(v2);
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 100u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, v2, a0);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper5_039ad23c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0x00000001u);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 4u), 0x10263910u);
            [[maybe_unused]] u32 v1 = readGuestU32(0x10549fecu);
            writeGuestU32(v0, v1);
            m4 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0308e578u, 0x00000008u, a1, a2, a3, a4, a5, a6, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c2 + 4u), 0x10263910u);
                [[maybe_unused]] u32 v3 = readGuestU32(0x10549fecu);
                writeGuestU32(c2, v3);
            }
            m4 = c2;
        }
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 12u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a92870u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m16 = c6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000218u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v8 = static_cast<u32>(c7 + 0x00000004u);
            writeGuestU32(c7, 0x00000001u);
            [[maybe_unused]] u32 m12 = 0u;
            if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
                writeGuestU32((v8 + 4u), 0x10263910u);
                [[maybe_unused]] u32 v9 = readGuestU32(0x10549fecu);
                writeGuestU32(v8, v9);
                m12 = v8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c10 + 4u), 0x10263910u);
                    [[maybe_unused]] u32 v11 = readGuestU32(0x10549fecu);
                    writeGuestU32(c10, v11);
                }
                m12 = c10;
            }
            [[maybe_unused]] u32 v13 = static_cast<u32>(c7 + 16u);
            writeGuestU32((c7 + 12u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a92870u, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_039b0044(u32 a0) {
    [[maybe_unused]] u32 m22 = 0u;
    [[maybe_unused]] u32 m23 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32(v0, 0x00000000u);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c1, 0x00000000u);
            }
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x0000001cu);
        [[maybe_unused]] u32 m9 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(0x1027b338u);
            writeGuestU32(v3, v4);
            writeGuestU32((v3 + 4u), v4);
            writeGuestU32((v3 + 8u), v4);
            [[maybe_unused]] u32 v5 = readGuestU32(0x1027b334u);
            writeGuestU32((v3 + 12u), v5);
            m9 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v7 = readGuestU32(0x1027b338u);
                writeGuestU32(c6, v7);
                writeGuestU32((c6 + 4u), v7);
                writeGuestU32((c6 + 8u), v7);
                [[maybe_unused]] u32 v8 = readGuestU32(0x1027b334u);
                writeGuestU32((c6 + 12u), v8);
            }
            m9 = c6;
        }
        m22 = m9;
        m23 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m21 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v11 = static_cast<u32>(c10 + 0x00000018u);
            [[maybe_unused]] u32 m13 = 0u;
            if (static_cast<s32>(v11) != static_cast<s32>(0u)) {
                writeGuestU32(v11, 0x00000000u);
                m13 = v11;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
                if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c12, 0x00000000u);
                }
                m13 = c12;
            }
            [[maybe_unused]] u32 v14 = static_cast<u32>(c10 + 0x0000001cu);
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v15 = readGuestU32(0x1027b338u);
                writeGuestU32(v14, v15);
                writeGuestU32((v14 + 4u), v15);
                writeGuestU32((v14 + 8u), v15);
                [[maybe_unused]] u32 v16 = readGuestU32(0x1027b334u);
                writeGuestU32((v14 + 12u), v16);
                m20 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c17 = 0u;
#endif
                if (static_cast<s32>(c17) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v18 = readGuestU32(0x1027b338u);
                    writeGuestU32(c17, v18);
                    writeGuestU32((c17 + 4u), v18);
                    writeGuestU32((c17 + 8u), v18);
                    [[maybe_unused]] u32 v19 = readGuestU32(0x1027b334u);
                    writeGuestU32((c17 + 12u), v19);
                }
                m20 = c17;
            }
            m21 = m20;
        }
        m22 = m21;
        m23 = c10;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper5_039b27d4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4240u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1440u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039bba78(u32 a0) {
    [[maybe_unused]] u32 m78 = 0u;
    [[maybe_unused]] u32 m79 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32((a0 + 8u), 0x1034d8e0u);
        [[maybe_unused]] u32 m36 = 0u;
        [[maybe_unused]] u32 m37 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m14 = 0u;
            [[maybe_unused]] u32 m15 = 0u;
            if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m5 = 0u;
                if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 12u);
                    writeGuestU32(v1, v2);
                    writeGuestU32((v1 + 4u), 0x10263910u);
                    m5 = v1;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        [[maybe_unused]] u32 v4 = static_cast<u32>(v1 + 12u);
                        writeGuestU32(c3, v4);
                        writeGuestU32((c3 + 4u), 0x10263910u);
                    }
                    m5 = c3;
                }
                writeGuestU32((v1 + 8u), 0x00000020u);
                writeGuestU32((v1 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030b0fbcu, v1);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m14 = c6;
                m15 = v1;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                [[maybe_unused]] u32 m13 = c7;
                if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m11 = 0u;
                    if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v8 = static_cast<u32>(v1 + 12u);
                        writeGuestU32(c7, v8);
                        writeGuestU32((c7 + 4u), 0x10263910u);
                        m11 = c7;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c9 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c9 = 0u;
#endif
                        if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v10 = static_cast<u32>(v1 + 12u);
                            writeGuestU32(c9, v10);
                            writeGuestU32((c9 + 4u), 0x10263910u);
                        }
                        m11 = c9;
                    }
                    writeGuestU32((c7 + 8u), 0x00000020u);
                    writeGuestU32((c7 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030b0fbcu, c7);
#else
                    [[maybe_unused]] const u32 c12 = 0u;
#endif
                    m13 = c12;
                }
                m14 = m13;
                m15 = c7;
            }
            [[maybe_unused]] u32 v16 = readGuestU32(v1);
            writeGuestU32((v1 + 4u), 0x1034c928u);
            [[maybe_unused]] u32 v17 = readGuestU8(0x10263a00u);
            writeGuestU8(v16, static_cast<u8>(v17));
            m36 = m14;
            m37 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            [[maybe_unused]] u32 m35 = c18;
            if (static_cast<s32>(c18) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m31 = 0u;
                [[maybe_unused]] u32 m32 = 0u;
                if (static_cast<s32>(c18) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m22 = 0u;
                    if (static_cast<s32>(c18) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v19 = static_cast<u32>(c18 + 12u);
                        writeGuestU32(c18, v19);
                        writeGuestU32((c18 + 4u), 0x10263910u);
                        m22 = c18;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c20 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c20 = 0u;
#endif
                        if (static_cast<s32>(c20) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v21 = static_cast<u32>(c18 + 12u);
                            writeGuestU32(c20, v21);
                            writeGuestU32((c20 + 4u), 0x10263910u);
                        }
                        m22 = c20;
                    }
                    writeGuestU32((c18 + 8u), 0x00000020u);
                    writeGuestU32((c18 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x030b0fbcu, c18);
#else
                    [[maybe_unused]] const u32 c23 = 0u;
#endif
                    m31 = c23;
                    m32 = c18;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c24 = 0u;
#endif
                    [[maybe_unused]] u32 m30 = c24;
                    if (static_cast<s32>(c24) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m28 = 0u;
                        if (static_cast<s32>(c24) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v25 = static_cast<u32>(c18 + 12u);
                            writeGuestU32(c24, v25);
                            writeGuestU32((c24 + 4u), 0x10263910u);
                            m28 = c24;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c26 =
                                botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                            [[maybe_unused]] const u32 c26 = 0u;
#endif
                            if (static_cast<s32>(c26) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v27 = static_cast<u32>(c18 + 12u);
                                writeGuestU32(c26, v27);
                                writeGuestU32((c26 + 4u), 0x10263910u);
                            }
                            m28 = c26;
                        }
                        writeGuestU32((c24 + 8u), 0x00000020u);
                        writeGuestU32((c24 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x030b0fbcu, c24);
#else
                        [[maybe_unused]] const u32 c29 = 0u;
#endif
                        m30 = c29;
                    }
                    m31 = m30;
                    m32 = c24;
                }
                [[maybe_unused]] u32 v33 = readGuestU32(c18);
                writeGuestU32((c18 + 4u), 0x1034c928u);
                [[maybe_unused]] u32 v34 = readGuestU8(0x10263a00u);
                writeGuestU8(v33, static_cast<u8>(v34));
                m35 = m31;
            }
            m36 = m35;
            m37 = c18;
        }
        writeGuestU32((a0 + 16u), 0x1034c958u);
        m78 = m36;
        m79 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c38 = botw::abi::call<u32>(0x0308e578u, 0x00000038u);
#else
        [[maybe_unused]] const u32 c38 = 0u;
#endif
        [[maybe_unused]] u32 m77 = c38;
        if (static_cast<s32>(c38) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c39 = botw::abi::call<u32>(0x03acfe58u, c38);
#else
            [[maybe_unused]] const u32 c39 = 0u;
#endif
            [[maybe_unused]] u32 v40 = static_cast<u32>(c38 + 0x0000000cu);
            writeGuestU32((c38 + 8u), 0x1034d8e0u);
            [[maybe_unused]] u32 m75 = 0u;
            [[maybe_unused]] u32 m76 = 0u;
            if (static_cast<s32>(v40) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m53 = 0u;
                [[maybe_unused]] u32 m54 = 0u;
                if (static_cast<s32>(v40) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m44 = 0u;
                    if (static_cast<s32>(v40) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v41 = static_cast<u32>(v40 + 12u);
                        writeGuestU32(v40, v41);
                        writeGuestU32((v40 + 4u), 0x10263910u);
                        m44 = v40;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c42 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c42 = 0u;
#endif
                        if (static_cast<s32>(c42) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v43 = static_cast<u32>(v40 + 12u);
                            writeGuestU32(c42, v43);
                            writeGuestU32((c42 + 4u), 0x10263910u);
                        }
                        m44 = c42;
                    }
                    writeGuestU32((v40 + 8u), 0x00000020u);
                    writeGuestU32((v40 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c45 = botw::abi::call<u32>(0x030b0fbcu, v40);
#else
                    [[maybe_unused]] const u32 c45 = 0u;
#endif
                    m53 = c45;
                    m54 = v40;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c46 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c46 = 0u;
#endif
                    [[maybe_unused]] u32 m52 = c46;
                    if (static_cast<s32>(c46) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m50 = 0u;
                        if (static_cast<s32>(c46) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v47 = static_cast<u32>(v40 + 12u);
                            writeGuestU32(c46, v47);
                            writeGuestU32((c46 + 4u), 0x10263910u);
                            m50 = c46;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c48 =
                                botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                            [[maybe_unused]] const u32 c48 = 0u;
#endif
                            if (static_cast<s32>(c48) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v49 = static_cast<u32>(v40 + 12u);
                                writeGuestU32(c48, v49);
                                writeGuestU32((c48 + 4u), 0x10263910u);
                            }
                            m50 = c48;
                        }
                        writeGuestU32((c46 + 8u), 0x00000020u);
                        writeGuestU32((c46 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c51 = botw::abi::call<u32>(0x030b0fbcu, c46);
#else
                        [[maybe_unused]] const u32 c51 = 0u;
#endif
                        m52 = c51;
                    }
                    m53 = m52;
                    m54 = c46;
                }
                [[maybe_unused]] u32 v55 = readGuestU32(v40);
                writeGuestU32((v40 + 4u), 0x1034c928u);
                [[maybe_unused]] u32 v56 = readGuestU8(0x10263a00u);
                writeGuestU8(v55, static_cast<u8>(v56));
                m75 = m53;
                m76 = v40;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c57 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                [[maybe_unused]] const u32 c57 = 0u;
#endif
                [[maybe_unused]] u32 m74 = c57;
                if (static_cast<s32>(c57) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m70 = 0u;
                    [[maybe_unused]] u32 m71 = 0u;
                    if (static_cast<s32>(c57) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m61 = 0u;
                        if (static_cast<s32>(c57) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v58 = static_cast<u32>(c57 + 12u);
                            writeGuestU32(c57, v58);
                            writeGuestU32((c57 + 4u), 0x10263910u);
                            m61 = c57;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c59 =
                                botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                            [[maybe_unused]] const u32 c59 = 0u;
#endif
                            if (static_cast<s32>(c59) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v60 = static_cast<u32>(c57 + 12u);
                                writeGuestU32(c59, v60);
                                writeGuestU32((c59 + 4u), 0x10263910u);
                            }
                            m61 = c59;
                        }
                        writeGuestU32((c57 + 8u), 0x00000020u);
                        writeGuestU32((c57 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c62 = botw::abi::call<u32>(0x030b0fbcu, c57);
#else
                        [[maybe_unused]] const u32 c62 = 0u;
#endif
                        m70 = c62;
                        m71 = c57;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c63 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c63 = 0u;
#endif
                        [[maybe_unused]] u32 m69 = c63;
                        if (static_cast<s32>(c63) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 m67 = 0u;
                            if (static_cast<s32>(c63) != static_cast<s32>(0u)) {
                                [[maybe_unused]] u32 v64 = static_cast<u32>(c57 + 12u);
                                writeGuestU32(c63, v64);
                                writeGuestU32((c63 + 4u), 0x10263910u);
                                m67 = c63;
                            } else {
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c65 =
                                    botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                                [[maybe_unused]] const u32 c65 = 0u;
#endif
                                if (static_cast<s32>(c65) != static_cast<s32>(0x00000000u)) {
                                    [[maybe_unused]] u32 v66 = static_cast<u32>(c57 + 12u);
                                    writeGuestU32(c65, v66);
                                    writeGuestU32((c65 + 4u), 0x10263910u);
                                }
                                m67 = c65;
                            }
                            writeGuestU32((c63 + 8u), 0x00000020u);
                            writeGuestU32((c63 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c68 = botw::abi::call<u32>(0x030b0fbcu, c63);
#else
                            [[maybe_unused]] const u32 c68 = 0u;
#endif
                            m69 = c68;
                        }
                        m70 = m69;
                        m71 = c63;
                    }
                    [[maybe_unused]] u32 v72 = readGuestU32(c57);
                    writeGuestU32((c57 + 4u), 0x1034c928u);
                    [[maybe_unused]] u32 v73 = readGuestU8(0x10263a00u);
                    writeGuestU8(v72, static_cast<u8>(v73));
                    m74 = m70;
                }
                m75 = m74;
                m76 = c57;
            }
            writeGuestU32((c38 + 16u), 0x1034c958u);
            m77 = m75;
        }
        m78 = m77;
        m79 = c38;
    }
    return m79;
}

[[maybe_unused]] u32 fwdHelper5_039bc12c(u32 a0) {
    [[maybe_unused]] u32 m78 = 0u;
    [[maybe_unused]] u32 m79 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32((a0 + 8u), 0x1034d970u);
        [[maybe_unused]] u32 m36 = 0u;
        [[maybe_unused]] u32 m37 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m14 = 0u;
            [[maybe_unused]] u32 m15 = 0u;
            if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m5 = 0u;
                if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 12u);
                    writeGuestU32(v1, v2);
                    writeGuestU32((v1 + 4u), 0x10263910u);
                    m5 = v1;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        [[maybe_unused]] u32 v4 = static_cast<u32>(v1 + 12u);
                        writeGuestU32(c3, v4);
                        writeGuestU32((c3 + 4u), 0x10263910u);
                    }
                    m5 = c3;
                }
                writeGuestU32((v1 + 8u), 0x00000040u);
                writeGuestU32((v1 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030b0fbcu, v1);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m14 = c6;
                m15 = v1;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                [[maybe_unused]] u32 m13 = c7;
                if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m11 = 0u;
                    if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v8 = static_cast<u32>(v1 + 12u);
                        writeGuestU32(c7, v8);
                        writeGuestU32((c7 + 4u), 0x10263910u);
                        m11 = c7;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c9 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c9 = 0u;
#endif
                        if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v10 = static_cast<u32>(v1 + 12u);
                            writeGuestU32(c9, v10);
                            writeGuestU32((c9 + 4u), 0x10263910u);
                        }
                        m11 = c9;
                    }
                    writeGuestU32((c7 + 8u), 0x00000040u);
                    writeGuestU32((c7 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030b0fbcu, c7);
#else
                    [[maybe_unused]] const u32 c12 = 0u;
#endif
                    m13 = c12;
                }
                m14 = m13;
                m15 = c7;
            }
            [[maybe_unused]] u32 v16 = readGuestU32(v1);
            writeGuestU32((v1 + 4u), 0x1034c990u);
            [[maybe_unused]] u32 v17 = readGuestU8(0x10263a00u);
            writeGuestU8(v16, static_cast<u8>(v17));
            m36 = m14;
            m37 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x0000004cu);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            [[maybe_unused]] u32 m35 = c18;
            if (static_cast<s32>(c18) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m31 = 0u;
                [[maybe_unused]] u32 m32 = 0u;
                if (static_cast<s32>(c18) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m22 = 0u;
                    if (static_cast<s32>(c18) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v19 = static_cast<u32>(c18 + 12u);
                        writeGuestU32(c18, v19);
                        writeGuestU32((c18 + 4u), 0x10263910u);
                        m22 = c18;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c20 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c20 = 0u;
#endif
                        if (static_cast<s32>(c20) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v21 = static_cast<u32>(c18 + 12u);
                            writeGuestU32(c20, v21);
                            writeGuestU32((c20 + 4u), 0x10263910u);
                        }
                        m22 = c20;
                    }
                    writeGuestU32((c18 + 8u), 0x00000040u);
                    writeGuestU32((c18 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x030b0fbcu, c18);
#else
                    [[maybe_unused]] const u32 c23 = 0u;
#endif
                    m31 = c23;
                    m32 = c18;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c24 = 0u;
#endif
                    [[maybe_unused]] u32 m30 = c24;
                    if (static_cast<s32>(c24) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m28 = 0u;
                        if (static_cast<s32>(c24) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v25 = static_cast<u32>(c18 + 12u);
                            writeGuestU32(c24, v25);
                            writeGuestU32((c24 + 4u), 0x10263910u);
                            m28 = c24;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c26 =
                                botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                            [[maybe_unused]] const u32 c26 = 0u;
#endif
                            if (static_cast<s32>(c26) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v27 = static_cast<u32>(c18 + 12u);
                                writeGuestU32(c26, v27);
                                writeGuestU32((c26 + 4u), 0x10263910u);
                            }
                            m28 = c26;
                        }
                        writeGuestU32((c24 + 8u), 0x00000040u);
                        writeGuestU32((c24 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x030b0fbcu, c24);
#else
                        [[maybe_unused]] const u32 c29 = 0u;
#endif
                        m30 = c29;
                    }
                    m31 = m30;
                    m32 = c24;
                }
                [[maybe_unused]] u32 v33 = readGuestU32(c18);
                writeGuestU32((c18 + 4u), 0x1034c990u);
                [[maybe_unused]] u32 v34 = readGuestU8(0x10263a00u);
                writeGuestU8(v33, static_cast<u8>(v34));
                m35 = m31;
            }
            m36 = m35;
            m37 = c18;
        }
        writeGuestU32((a0 + 16u), 0x1034c9c0u);
        m78 = m36;
        m79 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c38 = botw::abi::call<u32>(0x0308e578u, 0x00000058u);
#else
        [[maybe_unused]] const u32 c38 = 0u;
#endif
        [[maybe_unused]] u32 m77 = c38;
        if (static_cast<s32>(c38) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c39 = botw::abi::call<u32>(0x03acfe58u, c38);
#else
            [[maybe_unused]] const u32 c39 = 0u;
#endif
            [[maybe_unused]] u32 v40 = static_cast<u32>(c38 + 0x0000000cu);
            writeGuestU32((c38 + 8u), 0x1034d970u);
            [[maybe_unused]] u32 m75 = 0u;
            [[maybe_unused]] u32 m76 = 0u;
            if (static_cast<s32>(v40) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m53 = 0u;
                [[maybe_unused]] u32 m54 = 0u;
                if (static_cast<s32>(v40) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m44 = 0u;
                    if (static_cast<s32>(v40) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v41 = static_cast<u32>(v40 + 12u);
                        writeGuestU32(v40, v41);
                        writeGuestU32((v40 + 4u), 0x10263910u);
                        m44 = v40;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c42 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c42 = 0u;
#endif
                        if (static_cast<s32>(c42) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v43 = static_cast<u32>(v40 + 12u);
                            writeGuestU32(c42, v43);
                            writeGuestU32((c42 + 4u), 0x10263910u);
                        }
                        m44 = c42;
                    }
                    writeGuestU32((v40 + 8u), 0x00000040u);
                    writeGuestU32((v40 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c45 = botw::abi::call<u32>(0x030b0fbcu, v40);
#else
                    [[maybe_unused]] const u32 c45 = 0u;
#endif
                    m53 = c45;
                    m54 = v40;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c46 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c46 = 0u;
#endif
                    [[maybe_unused]] u32 m52 = c46;
                    if (static_cast<s32>(c46) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m50 = 0u;
                        if (static_cast<s32>(c46) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v47 = static_cast<u32>(v40 + 12u);
                            writeGuestU32(c46, v47);
                            writeGuestU32((c46 + 4u), 0x10263910u);
                            m50 = c46;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c48 =
                                botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                            [[maybe_unused]] const u32 c48 = 0u;
#endif
                            if (static_cast<s32>(c48) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v49 = static_cast<u32>(v40 + 12u);
                                writeGuestU32(c48, v49);
                                writeGuestU32((c48 + 4u), 0x10263910u);
                            }
                            m50 = c48;
                        }
                        writeGuestU32((c46 + 8u), 0x00000040u);
                        writeGuestU32((c46 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c51 = botw::abi::call<u32>(0x030b0fbcu, c46);
#else
                        [[maybe_unused]] const u32 c51 = 0u;
#endif
                        m52 = c51;
                    }
                    m53 = m52;
                    m54 = c46;
                }
                [[maybe_unused]] u32 v55 = readGuestU32(v40);
                writeGuestU32((v40 + 4u), 0x1034c990u);
                [[maybe_unused]] u32 v56 = readGuestU8(0x10263a00u);
                writeGuestU8(v55, static_cast<u8>(v56));
                m75 = m53;
                m76 = v40;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c57 = botw::abi::call<u32>(0x0308e578u, 0x0000004cu);
#else
                [[maybe_unused]] const u32 c57 = 0u;
#endif
                [[maybe_unused]] u32 m74 = c57;
                if (static_cast<s32>(c57) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m70 = 0u;
                    [[maybe_unused]] u32 m71 = 0u;
                    if (static_cast<s32>(c57) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m61 = 0u;
                        if (static_cast<s32>(c57) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 v58 = static_cast<u32>(c57 + 12u);
                            writeGuestU32(c57, v58);
                            writeGuestU32((c57 + 4u), 0x10263910u);
                            m61 = c57;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c59 =
                                botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                            [[maybe_unused]] const u32 c59 = 0u;
#endif
                            if (static_cast<s32>(c59) != static_cast<s32>(0x00000000u)) {
                                [[maybe_unused]] u32 v60 = static_cast<u32>(c57 + 12u);
                                writeGuestU32(c59, v60);
                                writeGuestU32((c59 + 4u), 0x10263910u);
                            }
                            m61 = c59;
                        }
                        writeGuestU32((c57 + 8u), 0x00000040u);
                        writeGuestU32((c57 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c62 = botw::abi::call<u32>(0x030b0fbcu, c57);
#else
                        [[maybe_unused]] const u32 c62 = 0u;
#endif
                        m70 = c62;
                        m71 = c57;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c63 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c63 = 0u;
#endif
                        [[maybe_unused]] u32 m69 = c63;
                        if (static_cast<s32>(c63) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 m67 = 0u;
                            if (static_cast<s32>(c63) != static_cast<s32>(0u)) {
                                [[maybe_unused]] u32 v64 = static_cast<u32>(c57 + 12u);
                                writeGuestU32(c63, v64);
                                writeGuestU32((c63 + 4u), 0x10263910u);
                                m67 = c63;
                            } else {
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c65 =
                                    botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                                [[maybe_unused]] const u32 c65 = 0u;
#endif
                                if (static_cast<s32>(c65) != static_cast<s32>(0x00000000u)) {
                                    [[maybe_unused]] u32 v66 = static_cast<u32>(c57 + 12u);
                                    writeGuestU32(c65, v66);
                                    writeGuestU32((c65 + 4u), 0x10263910u);
                                }
                                m67 = c65;
                            }
                            writeGuestU32((c63 + 8u), 0x00000040u);
                            writeGuestU32((c63 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c68 = botw::abi::call<u32>(0x030b0fbcu, c63);
#else
                            [[maybe_unused]] const u32 c68 = 0u;
#endif
                            m69 = c68;
                        }
                        m70 = m69;
                        m71 = c63;
                    }
                    [[maybe_unused]] u32 v72 = readGuestU32(c57);
                    writeGuestU32((c57 + 4u), 0x1034c990u);
                    [[maybe_unused]] u32 v73 = readGuestU8(0x10263a00u);
                    writeGuestU8(v72, static_cast<u8>(v73));
                    m74 = m70;
                }
                m75 = m74;
                m76 = c57;
            }
            writeGuestU32((c38 + 16u), 0x1034c9c0u);
            m77 = m75;
        }
        m78 = m77;
        m79 = c38;
    }
    return m79;
}

[[maybe_unused]] u32 fwdHelper5_039bca9c(u32 a0) {
    [[maybe_unused]] u32 m32 = 0u;
    [[maybe_unused]] u32 m33 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0399b9ecu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 508u), 0x103502e0u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000204u);
        writeGuestU32((a0 + 512u), 0x103502f0u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU8(v1, static_cast<u8>(0x00000030u));
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c2, static_cast<u8>(0x00000030u));
            }
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x00000205u);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU8(v4, static_cast<u8>(0x00000001u));
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c5, static_cast<u8>(0x00000001u));
            }
            m6 = c5;
        }
        [[maybe_unused]] u32 v7 = readGuestU32(0x103502c8u);
        writeGuestU32((a0 + 520u), 0x00000000u);
        [[maybe_unused]] u32 v8 = readGuestU32(0x103502c4u);
        writeGuestU8((a0 + 519u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 540u), v8);
        writeGuestU32((a0 + 544u), v8);
        writeGuestU32((a0 + 528u), 0x00000000u);
        writeGuestU32((a0 + 548u), v7);
        [[maybe_unused]] u32 v9 = readGuestU32(0x103502c0u);
        writeGuestU32((a0 + 524u), 0x00000000u);
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 0x00000228u);
        writeGuestU32((a0 + 536u), v9);
        [[maybe_unused]] u32 m12 = 0u;
        if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
            writeGuestU32(v10, 0x00000000u);
            m12 = v10;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c11, 0x00000000u);
            }
            m12 = c11;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 556u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030c3ef8u, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        m32 = c14;
        m33 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000244u);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m31 = c15;
        if (static_cast<s32>(c15) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0399b9ecu, c15);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            writeGuestU32((c15 + 508u), 0x103502e0u);
            [[maybe_unused]] u32 v17 = static_cast<u32>(c15 + 0x00000204u);
            writeGuestU32((c15 + 512u), 0x103502f0u);
            [[maybe_unused]] u32 m19 = 0u;
            if (static_cast<s32>(v17) != static_cast<s32>(0u)) {
                writeGuestU8(v17, static_cast<u8>(0x00000030u));
                m19 = v17;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c18 = 0u;
#endif
                if (static_cast<s32>(c18) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c18, static_cast<u8>(0x00000030u));
                }
                m19 = c18;
            }
            [[maybe_unused]] u32 v20 = static_cast<u32>(c15 + 0x00000205u);
            [[maybe_unused]] u32 m22 = 0u;
            if (static_cast<s32>(v20) != static_cast<s32>(0u)) {
                writeGuestU8(v20, static_cast<u8>(0x00000001u));
                m22 = v20;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                if (static_cast<s32>(c21) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c21, static_cast<u8>(0x00000001u));
                }
                m22 = c21;
            }
            [[maybe_unused]] u32 v23 = readGuestU32(0x103502c8u);
            writeGuestU32((c15 + 520u), 0x00000000u);
            [[maybe_unused]] u32 v24 = readGuestU32(0x103502c4u);
            writeGuestU8((c15 + 519u), static_cast<u8>(0x00000000u));
            writeGuestU32((c15 + 540u), v24);
            writeGuestU32((c15 + 544u), v24);
            writeGuestU32((c15 + 528u), 0x00000000u);
            writeGuestU32((c15 + 548u), v23);
            [[maybe_unused]] u32 v25 = readGuestU32(0x103502c0u);
            writeGuestU32((c15 + 524u), 0x00000000u);
            [[maybe_unused]] u32 v26 = static_cast<u32>(c15 + 0x00000228u);
            writeGuestU32((c15 + 536u), v25);
            [[maybe_unused]] u32 m28 = 0u;
            if (static_cast<s32>(v26) != static_cast<s32>(0u)) {
                writeGuestU32(v26, 0x00000000u);
                m28 = v26;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c27 = 0u;
#endif
                if (static_cast<s32>(c27) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c27, 0x00000000u);
                }
                m28 = c27;
            }
            [[maybe_unused]] u32 v29 = static_cast<u32>(c15 + 556u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c30 = botw::abi::call<u32>(0x030c3ef8u, v29);
#else
            [[maybe_unused]] const u32 c30 = 0u;
#endif
            m31 = c30;
        }
        m32 = m31;
        m33 = c15;
    }
    return m33;
}

[[maybe_unused]] u32 fwdHelper5_039bcba4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m12 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 520u));
        writeGuestU32((a0 + 508u), 0x103502e0u);
        writeGuestU32((a0 + 512u), 0x103502f0u);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x0397a504u, v0, 0x00000000u, a2, a3, a4, a5, 0x103502e0u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 524u));
        [[maybe_unused]] u32 m7 = v3;
        if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32((v3 + 4256u));
            [[maybe_unused]] u32 v5 = readGuestU32((v4 + 12u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, v3, 0x00000003u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((a0 + 524u), 0x00000000u);
            m7 = c6;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0399bb10u, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_039c9830(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m71 = 0u;
    [[maybe_unused]] u32 m72 = 0u;
    [[maybe_unused]] u32 m73 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m21 = 0u;
        [[maybe_unused]] u32 m22 = 0u;
        [[maybe_unused]] u32 m23 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), a2);
            writeGuestU32(a0, a1);
            writeGuestU32((a0 + 8u), a3);
            [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
            writeGuestU32((a0 + 32u), 0x10351078u);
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
                    [[maybe_unused]] const u32 c1 =
                        botw::abi::call<u32>(0x0308e578u, 0x0000000cu, a1, a2, a3, 0x10351078u);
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
                [[maybe_unused]] const u32 c3 =
                    botw::abi::call<u32>(0x0308e578u, 0x00000010u, a1, a2, a3, 0x10351078u);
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
                        [[maybe_unused]] const u32 c4 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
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
            writeGuestU32((a0 + 24u), 0x00000000u);
            writeGuestU32((a0 + 28u), 0x00000000u);
            m21 = m7;
            m22 = a0;
            m23 = m8;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 m19 = c9;
            [[maybe_unused]] u32 m20 = a3;
            if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
                writeGuestU32((c9 + 4u), a2);
                writeGuestU32(c9, a1);
                writeGuestU32((c9 + 8u), a3);
                [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 0x0000000cu);
                writeGuestU32((c9 + 32u), 0x10351078u);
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
                        [[maybe_unused]] const u32 c11 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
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
                writeGuestU32((c9 + 24u), 0x00000000u);
                writeGuestU32((c9 + 28u), 0x00000000u);
                m19 = m17;
                m20 = m18;
            }
            m21 = m19;
            m22 = c9;
            m23 = m20;
        }
        writeGuestU32((a0 + 32u), 0x10351288u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x039becd4u, a2);
#else
        [[maybe_unused]] const u32 c24 = 0u;
#endif
        [[maybe_unused]] u32 v25 = (c24 << 5);
        [[maybe_unused]] u32 v26 = (0x1047de18u + v25);
        writeGuestU32((a0 + 36u), c24);
        [[maybe_unused]] u32 v27 = readGuestU32((v26 + 8u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x030c5d30u, v27);
#else
        [[maybe_unused]] const u32 c28 = 0u;
#endif
        [[maybe_unused]] u32 v29 = readGuestU32((a0 + 36u));
        [[maybe_unused]] u32 v30 = (v29 << 5);
        [[maybe_unused]] u32 v31 = (0x1047de18u + v30);
        writeGuestU32((a0 + 40u), c28);
        [[maybe_unused]] u32 v32 = readGuestU32((v31 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c33 = botw::abi::call<u32>(0x030c5d30u, v32);
#else
        [[maybe_unused]] const u32 c33 = 0u;
#endif
        writeGuestU32((a0 + 44u), c33);
        m71 = c33;
        m72 = 0x1047de18u;
        m73 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c34 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c34 = 0u;
#endif
        [[maybe_unused]] u32 m69 = c34;
        [[maybe_unused]] u32 m70 = a3;
        if (static_cast<s32>(c34) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m56 = 0u;
            [[maybe_unused]] u32 m57 = 0u;
            [[maybe_unused]] u32 m58 = 0u;
            if (static_cast<s32>(c34) != static_cast<s32>(0u)) {
                writeGuestU32((c34 + 4u), a2);
                writeGuestU32(c34, a1);
                writeGuestU32((c34 + 8u), a3);
                [[maybe_unused]] u32 v35 = static_cast<u32>(c34 + 0x0000000cu);
                writeGuestU32((c34 + 32u), 0x10351078u);
                [[maybe_unused]] u32 m42 = 0u;
                [[maybe_unused]] u32 m43 = 0u;
                if (static_cast<s32>(v35) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m37 = 0u;
                    if (static_cast<s32>(v35) != static_cast<s32>(0u)) {
                        writeGuestU32((v35 + 4u), v35);
                        writeGuestU32((v35 + 8u), 0x00000000u);
                        writeGuestU32(v35, v35);
                        m37 = v35;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c36 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c36 = 0u;
#endif
                        if (static_cast<s32>(c36) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c36 + 4u), c36);
                            writeGuestU32((c36 + 8u), 0x00000000u);
                            writeGuestU32(c36, c36);
                        }
                        m37 = c36;
                    }
                    writeGuestU32((v35 + 12u), 0xffffffffu);
                    m42 = m37;
                    m43 = v35;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c38 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                    [[maybe_unused]] const u32 c38 = 0u;
#endif
                    [[maybe_unused]] u32 m41 = c38;
                    if (static_cast<s32>(c38) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m40 = 0u;
                        if (static_cast<s32>(c38) != static_cast<s32>(0u)) {
                            writeGuestU32((c38 + 4u), c38);
                            writeGuestU32((c38 + 8u), 0x00000000u);
                            writeGuestU32(c38, c38);
                            m40 = c38;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c39 =
                                botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                            [[maybe_unused]] const u32 c39 = 0u;
#endif
                            if (static_cast<s32>(c39) != static_cast<s32>(0x00000000u)) {
                                writeGuestU32((c39 + 4u), c39);
                                writeGuestU32((c39 + 8u), 0x00000000u);
                                writeGuestU32(c39, c39);
                            }
                            m40 = c39;
                        }
                        writeGuestU32((c38 + 12u), 0xffffffffu);
                        m41 = m40;
                    }
                    m42 = m41;
                    m43 = c38;
                }
                writeGuestU32((c34 + 24u), 0x00000000u);
                writeGuestU32((c34 + 28u), 0x00000000u);
                m56 = m42;
                m57 = c34;
                m58 = m43;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c44 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
                [[maybe_unused]] const u32 c44 = 0u;
#endif
                [[maybe_unused]] u32 m54 = c44;
                [[maybe_unused]] u32 m55 = a3;
                if (static_cast<s32>(c44) != static_cast<s32>(0u)) {
                    writeGuestU32((c44 + 4u), a2);
                    writeGuestU32(c44, a1);
                    writeGuestU32((c44 + 8u), a3);
                    [[maybe_unused]] u32 v45 = static_cast<u32>(c44 + 0x0000000cu);
                    writeGuestU32((c44 + 32u), 0x10351078u);
                    [[maybe_unused]] u32 m52 = 0u;
                    [[maybe_unused]] u32 m53 = 0u;
                    if (static_cast<s32>(v45) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 m47 = 0u;
                        if (static_cast<s32>(v45) != static_cast<s32>(0u)) {
                            writeGuestU32((v45 + 4u), v45);
                            writeGuestU32((v45 + 8u), 0x00000000u);
                            writeGuestU32(v45, v45);
                            m47 = v45;
                        } else {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c46 =
                                botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                            [[maybe_unused]] const u32 c46 = 0u;
#endif
                            if (static_cast<s32>(c46) != static_cast<s32>(0x00000000u)) {
                                writeGuestU32((c46 + 4u), c46);
                                writeGuestU32((c46 + 8u), 0x00000000u);
                                writeGuestU32(c46, c46);
                            }
                            m47 = c46;
                        }
                        writeGuestU32((v45 + 12u), 0xffffffffu);
                        m52 = m47;
                        m53 = v45;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c48 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                        [[maybe_unused]] const u32 c48 = 0u;
#endif
                        [[maybe_unused]] u32 m51 = c48;
                        if (static_cast<s32>(c48) != static_cast<s32>(0u)) {
                            [[maybe_unused]] u32 m50 = 0u;
                            if (static_cast<s32>(c48) != static_cast<s32>(0u)) {
                                writeGuestU32((c48 + 4u), c48);
                                writeGuestU32((c48 + 8u), 0x00000000u);
                                writeGuestU32(c48, c48);
                                m50 = c48;
                            } else {
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c49 =
                                    botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                                [[maybe_unused]] const u32 c49 = 0u;
#endif
                                if (static_cast<s32>(c49) != static_cast<s32>(0x00000000u)) {
                                    writeGuestU32((c49 + 4u), c49);
                                    writeGuestU32((c49 + 8u), 0x00000000u);
                                    writeGuestU32(c49, c49);
                                }
                                m50 = c49;
                            }
                            writeGuestU32((c48 + 12u), 0xffffffffu);
                            m51 = m50;
                        }
                        m52 = m51;
                        m53 = c48;
                    }
                    writeGuestU32((c44 + 24u), 0x00000000u);
                    writeGuestU32((c44 + 28u), 0x00000000u);
                    m54 = m52;
                    m55 = m53;
                }
                m56 = m54;
                m57 = c44;
                m58 = m55;
            }
            writeGuestU32((c34 + 32u), 0x10351288u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c59 = botw::abi::call<u32>(0x039becd4u, a2);
#else
            [[maybe_unused]] const u32 c59 = 0u;
#endif
            [[maybe_unused]] u32 v60 = (c59 << 5);
            [[maybe_unused]] u32 v61 = (0x1047de18u + v60);
            writeGuestU32((c34 + 36u), c59);
            [[maybe_unused]] u32 v62 = readGuestU32((v61 + 8u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c63 = botw::abi::call<u32>(0x030c5d30u, v62);
#else
            [[maybe_unused]] const u32 c63 = 0u;
#endif
            [[maybe_unused]] u32 v64 = readGuestU32((c34 + 36u));
            [[maybe_unused]] u32 v65 = (v64 << 5);
            [[maybe_unused]] u32 v66 = (0x1047de18u + v65);
            writeGuestU32((c34 + 40u), c63);
            [[maybe_unused]] u32 v67 = readGuestU32((v66 + 12u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c68 = botw::abi::call<u32>(0x030c5d30u, v67);
#else
            [[maybe_unused]] const u32 c68 = 0u;
#endif
            writeGuestU32((c34 + 44u), c68);
            m69 = c68;
            m70 = 0x1047de18u;
        }
        m71 = m69;
        m72 = m70;
        m73 = c34;
    }
    return m73;
}

[[maybe_unused]] u32 fwdHelper5_039cb7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m8 = a2;
    if (static_cast<s32>(a1) > static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m2 = a2;
        if (static_cast<s32>(a2) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030aa1acu, v0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = readGuestU32((m2 + 12u));
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 52u));
        [[maybe_unused]] u32 v5 = (a1 << 2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v4, m2, v5, a3);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m7 = a1;
            if (static_cast<s32>(a1) <= static_cast<s32>(0x00000000u)) {
                m7 = 0x00000001u;
            }
            if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((a0 + 4u), c6);
                writeGuestU32(a0, a1);
            }
        }
        m8 = c6;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_039ccaf4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x00003bd0u);
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = readGuestU32((v0 + 16208u));
    if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((v0 + 16208u));
    return v3;
}

[[maybe_unused]] u32 fwdHelper5_039cf7ec(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 536u));
    [[maybe_unused]] u32 m7 = 0x00000000u;
    [[maybe_unused]] u32 m8 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1312u));
        [[maybe_unused]] u32 m5 = 0x00000000u;
        [[maybe_unused]] u32 m6 = v0;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = readGuestU8((v0 + 940u));
            [[maybe_unused]] u32 m4 = 0x00000000u;
            if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
                m4 = 0x00000001u;
            }
            m5 = m4;
            m6 = v3;
        }
        m7 = m5;
        m8 = m6;
    }
    [[maybe_unused]] u32 v9 = (m7 & 0x000000ffu);
    return v9;
}

[[maybe_unused]] u32 fwdHelper5_039cf850(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 544u));
    [[maybe_unused]] u32 m7 = v0;
    [[maybe_unused]] u32 m8 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 3412u));
        [[maybe_unused]] u32 m5 = v2;
        [[maybe_unused]] u32 m6 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = readGuestU8((v1 + 1312u));
            [[maybe_unused]] u32 m4 = 0x00000000u;
            if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
                m4 = 0x00000001u;
            }
            m5 = v3;
            m6 = m4;
        }
        m7 = v1;
        m8 = m6;
    }
    [[maybe_unused]] u32 v9 = (m8 & 0x000000ffu);
    return v9;
}

[[maybe_unused]] u32 fwdHelper5_039cf8f8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 560u));
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((v0 + 944u));
        [[maybe_unused]] u32 m2 = 0x00000000u;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            m2 = 0x00000001u;
        }
        m3 = m2;
    }
    [[maybe_unused]] u32 v4 = (m3 & 0x000000ffu);
    return v4;
}

[[maybe_unused]] u32 fwdHelper5_039cf9d8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 564u));
    [[maybe_unused]] u32 m7 = 0x00000000u;
    [[maybe_unused]] u32 m8 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1504u));
        [[maybe_unused]] u32 m5 = 0x00000000u;
        [[maybe_unused]] u32 m6 = v0;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = readGuestU8((v0 + 1004u));
            [[maybe_unused]] u32 m4 = 0x00000000u;
            if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
                m4 = 0x00000001u;
            }
            m5 = m4;
            m6 = v3;
        }
        m7 = m5;
        m8 = m6;
    }
    [[maybe_unused]] u32 v9 = (m7 & 0x000000ffu);
    return v9;
}

[[maybe_unused]] u32 fwdHelper5_039d3be8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 920u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    [[maybe_unused]] u32 m5 = a7;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1120u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
        m5 = v2;
    }
    [[maybe_unused]] u32 v6 = (m4 & 0x000000ffu);
    return v6;
}

[[maybe_unused]] u32 fwdHelper5_039d3ca0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 892u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 2672u));
    [[maybe_unused]] u32 m2 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
        m2 = 0x00000001u;
    }
    [[maybe_unused]] u32 v3 = (m2 & 0x000000ffu);
    return v3;
}

[[maybe_unused]] u32 fwdHelper5_039d3cd0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 896u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1232u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039d3cfc(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 900u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1360u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039d5d50(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 924u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1376u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039d8cf8(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 84u), 0x10352e28u);
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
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
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x0000000cu);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU32((v2 + 4u), 0x00000000u);
            writeGuestU32(v2, 0x00000000u);
            writeGuestU32((v2 + 8u), 0x00000000u);
            m4 = v2;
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
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 24u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bb49cu, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m16 = c6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000058u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            writeGuestU32((c7 + 84u), 0x10352e28u);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                writeGuestU32((c7 + 4u), 0x00000000u);
                writeGuestU32(c7, 0x00000000u);
                writeGuestU32((c7 + 8u), 0x00000000u);
                m9 = c7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32(c8, 0x00000000u);
                    writeGuestU32((c8 + 8u), 0x00000000u);
                }
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c7 + 0x0000000cu);
            [[maybe_unused]] u32 m12 = 0u;
            if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
                writeGuestU32((v10 + 4u), 0x00000000u);
                writeGuestU32(v10, 0x00000000u);
                writeGuestU32((v10 + 8u), 0x00000000u);
                m12 = v10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c11 + 4u), 0x00000000u);
                    writeGuestU32(c11, 0x00000000u);
                    writeGuestU32((c11 + 8u), 0x00000000u);
                }
                m12 = c11;
            }
            [[maybe_unused]] u32 v13 = static_cast<u32>(c7 + 24u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030bb49cu, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_039d8f20(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 84u), 0x10352e38u);
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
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
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x0000000cu);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU32((v2 + 4u), 0x00000000u);
            writeGuestU32(v2, 0x00000000u);
            writeGuestU32((v2 + 8u), 0x00000000u);
            m4 = v2;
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
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 24u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bb49cu, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m16 = c6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000058u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            writeGuestU32((c7 + 84u), 0x10352e38u);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                writeGuestU32((c7 + 4u), 0x00000000u);
                writeGuestU32(c7, 0x00000000u);
                writeGuestU32((c7 + 8u), 0x00000000u);
                m9 = c7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32(c8, 0x00000000u);
                    writeGuestU32((c8 + 8u), 0x00000000u);
                }
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c7 + 0x0000000cu);
            [[maybe_unused]] u32 m12 = 0u;
            if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
                writeGuestU32((v10 + 4u), 0x00000000u);
                writeGuestU32(v10, 0x00000000u);
                writeGuestU32((v10 + 8u), 0x00000000u);
                m12 = v10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c11 + 4u), 0x00000000u);
                    writeGuestU32(c11, 0x00000000u);
                    writeGuestU32((c11 + 8u), 0x00000000u);
                }
                m12 = c11;
            }
            [[maybe_unused]] u32 v13 = static_cast<u32>(c7 + 24u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030bb49cu, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_039d9148(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 84u), 0x10352e48u);
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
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
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x0000000cu);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU32((v2 + 4u), 0x00000000u);
            writeGuestU32(v2, 0x00000000u);
            writeGuestU32((v2 + 8u), 0x00000000u);
            m4 = v2;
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
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 24u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bb49cu, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m16 = c6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000058u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            writeGuestU32((c7 + 84u), 0x10352e48u);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                writeGuestU32((c7 + 4u), 0x00000000u);
                writeGuestU32(c7, 0x00000000u);
                writeGuestU32((c7 + 8u), 0x00000000u);
                m9 = c7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32(c8, 0x00000000u);
                    writeGuestU32((c8 + 8u), 0x00000000u);
                }
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c7 + 0x0000000cu);
            [[maybe_unused]] u32 m12 = 0u;
            if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
                writeGuestU32((v10 + 4u), 0x00000000u);
                writeGuestU32(v10, 0x00000000u);
                writeGuestU32((v10 + 8u), 0x00000000u);
                m12 = v10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c11 + 4u), 0x00000000u);
                    writeGuestU32(c11, 0x00000000u);
                    writeGuestU32((c11 + 8u), 0x00000000u);
                }
                m12 = c11;
            }
            [[maybe_unused]] u32 v13 = static_cast<u32>(c7 + 24u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030bb49cu, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_039d9954(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 556u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1696u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039d9980(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 544u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1728u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039d99ac(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 548u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1760u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039d9a44(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU8((v0 + 1744u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 560u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039da410(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039d9980u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 544u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a9d4f0u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x039d9944u, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c4;
    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 552u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ab85d8u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x039d9954u, a0);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 m11 = c8;
    if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v9 = readGuestU32((a0 + 556u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03ab52f0u, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_039ddfc4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU8((v0 + 1840u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU8((v0 + 1168u));
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper5_039e3524(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a594cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 12u), 0x10353c14u);
        writeGuestU32((a0 + 16u), 0x10353c24u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000001cu);
        writeGuestU32((a0 + 24u), 0x00000000u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32(v1, 0x00000000u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c2, 0x00000000u);
            }
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x00000020u);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU32((v4 + 4u), 0x10263910u);
            writeGuestU32(v4, 0x10263a00u);
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c5 + 4u), 0x10263910u);
                writeGuestU32(c5, 0x10263a00u);
            }
            m6 = c5;
        }
        writeGuestU32((a0 + 44u), 0x00000000u);
        writeGuestU32((a0 + 40u), 0x00000000u);
        m16 = m6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030a594cu, c7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            writeGuestU32((c7 + 12u), 0x10353c14u);
            writeGuestU32((c7 + 16u), 0x10353c24u);
            writeGuestU32((c7 + 20u), 0x00000000u);
            [[maybe_unused]] u32 v9 = static_cast<u32>(c7 + 0x0000001cu);
            writeGuestU32((c7 + 24u), 0x00000000u);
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
            [[maybe_unused]] u32 v12 = static_cast<u32>(c7 + 0x00000020u);
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                writeGuestU32((v12 + 4u), 0x10263910u);
                writeGuestU32(v12, 0x10263a00u);
                m14 = v12;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c13 = 0u;
#endif
                if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c13 + 4u), 0x10263910u);
                    writeGuestU32(c13, 0x10263a00u);
                }
                m14 = c13;
            }
            writeGuestU32((c7 + 44u), 0x00000000u);
            writeGuestU32((c7 + 40u), 0x00000000u);
            m15 = m14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_039e7974(u32 a0) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32(v0, 0x00000000u);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c1, 0x00000000u);
            }
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            writeGuestU32(v3, 0x00000000u);
            m5 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c4, 0x00000000u);
            }
            m5 = c4;
        }
        m14 = m5;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v7 = static_cast<u32>(c6 + 0x0000000cu);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32(v7, 0x00000000u);
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c8, 0x00000000u);
                }
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c6 + 0x00000018u);
            [[maybe_unused]] u32 m12 = 0u;
            if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
                writeGuestU32(v10, 0x00000000u);
                m12 = v10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c11, 0x00000000u);
                }
                m12 = c11;
            }
            m13 = m12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper5_039f3988(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0399e7f8u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = readGuestU32(c0);
    [[maybe_unused]] u32 v2 = readGuestU32((v1 + 36u));
    [[maybe_unused]] u32 v3 = static_cast<u32>(v1 + 36u);
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = (v3 + v2);
        m5 = v4;
    }
    [[maybe_unused]] u32 v6 = static_cast<u32>(static_cast<s32>(a1) * 28);
    [[maybe_unused]] u32 v7 = (m5 + v6);
    [[maybe_unused]] u32 v8 = readGuestU16((v7 + 12u));
    return v8;
}

[[maybe_unused]] u32 fwdHelper5_039f5a68(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m32 = 0u;
    [[maybe_unused]] u32 m33 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000100u, 0x00000008u, 0x039f5b44u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        writeGuestU32((a0 + 2048u), 0x00000001u);
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 20u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 2048u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(v4 + 1u);
        writeGuestU32((a0 + 2048u), v5);
        [[maybe_unused]] u32 m14 = 0u;
        if (v4 >= 0x0100u) {
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v7 = readGuestU32((v6 + 20u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(v7, a0, a2);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m14 = c8;
        } else {
            [[maybe_unused]] u32 v9 = (v4 << 3);
            [[maybe_unused]] u32 v10 = (a0 + v9);
            [[maybe_unused]] u32 v11 = readGuestU32((v10 + 4u));
            [[maybe_unused]] u32 v12 = readGuestU32((v11 + 20u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(v12, v10, a2);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            m14 = c13;
        }
        m32 = m14;
        m33 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000804u);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m31 = c15;
        if (static_cast<s32>(c15) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 =
                botw::abi::call<u32>(0x0420cbd8u, c15, 0x00000100u, 0x00000008u, 0x039f5b44u);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            [[maybe_unused]] u32 v17 = readGuestU32((c15 + 4u));
            writeGuestU32((c15 + 2048u), 0x00000001u);
            [[maybe_unused]] u32 v18 = readGuestU32((v17 + 20u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(v18, c15);
#else
            [[maybe_unused]] const u32 c19 = 0u;
#endif
            [[maybe_unused]] u32 v20 = readGuestU32((c15 + 2048u));
            [[maybe_unused]] u32 v21 = static_cast<u32>(v20 + 1u);
            writeGuestU32((c15 + 2048u), v21);
            [[maybe_unused]] u32 m30 = 0u;
            if (v20 >= 0x0100u) {
                [[maybe_unused]] u32 v22 = readGuestU32((c15 + 4u));
                [[maybe_unused]] u32 v23 = readGuestU32((v22 + 20u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(v23, c15, a2);
#else
                [[maybe_unused]] const u32 c24 = 0u;
#endif
                m30 = c24;
            } else {
                [[maybe_unused]] u32 v25 = (v20 << 3);
                [[maybe_unused]] u32 v26 = (c15 + v25);
                [[maybe_unused]] u32 v27 = readGuestU32((v26 + 4u));
                [[maybe_unused]] u32 v28 = readGuestU32((v27 + 20u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(v28, v26, a2);
#else
                [[maybe_unused]] const u32 c29 = 0u;
#endif
                m30 = c29;
            }
            m31 = m30;
        }
        m32 = m31;
        m33 = c15;
    }
    return m33;
}

[[maybe_unused]] u32 fwdHelper5_039f5d74(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0xffffffffu);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0xffffffffu);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000009u);
        writeGuestU8((a0 + 8u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            writeGuestU8(v3, static_cast<u8>(0x00000000u));
            m5 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c4, static_cast<u8>(0x00000000u));
            }
            m5 = c4;
        }
        writeGuestU32((a0 + 4u), v2);
        [[maybe_unused]] u32 v6 = readGuestU32(0x103543b8u);
        [[maybe_unused]] u32 v7 = readGuestU32(0x103543bcu);
        writeGuestU32((a0 + 12u), v6);
        writeGuestU32((a0 + 16u), v7);
        m18 = m5;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m10 = 0u;
            if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                writeGuestU32(c8, 0xffffffffu);
                m10 = c8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c9, 0xffffffffu);
                }
                m10 = c9;
            }
            [[maybe_unused]] u32 v11 = static_cast<u32>(c8 + 8u);
            writeGuestU32((c8 + 4u), 0x00000000u);
            [[maybe_unused]] u32 v12 = static_cast<u32>(c8 + 0x00000009u);
            writeGuestU8((c8 + 8u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                writeGuestU8(v12, static_cast<u8>(0x00000000u));
                m14 = v12;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c13 = 0u;
#endif
                if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c13, static_cast<u8>(0x00000000u));
                }
                m14 = c13;
            }
            writeGuestU32((c8 + 4u), v11);
            [[maybe_unused]] u32 v15 = readGuestU32(0x103543b8u);
            [[maybe_unused]] u32 v16 = readGuestU32(0x103543bcu);
            writeGuestU32((c8 + 12u), v15);
            writeGuestU32((c8 + 16u), v16);
            m17 = m14;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_039f76c8(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0x10354f08u);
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
            writeGuestU32(c8, 0x10354f08u);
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
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_039fbea4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e3f0u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00006e88u, a0, 0x00000008u);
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
            writeGuestU32((v2 + 12u), 0x1035582cu);
            m4 = c3;
        }
        writeGuestU32(0x1047e3f4u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x039fbb74u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e3f0u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a00b10(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU16((a0 + 8u), static_cast<u16>(0x00000000u));
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 4u), 0x00000000u);
            writeGuestU32(v0, 0x00000000u);
            m2 = v0;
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
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 24u);
        writeGuestU32((a0 + 20u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030bb49cu, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bb49cu, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m16 = c6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000090u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            writeGuestU16((c7 + 8u), static_cast<u16>(0x00000000u));
            writeGuestU32(c7, 0x00000000u);
            [[maybe_unused]] u32 v8 = static_cast<u32>(c7 + 0x0000000cu);
            writeGuestU32((c7 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m10 = 0u;
            if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
                writeGuestU32((v8 + 4u), 0x00000000u);
                writeGuestU32(v8, 0x00000000u);
                m10 = v8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c9 + 4u), 0x00000000u);
                    writeGuestU32(c9, 0x00000000u);
                }
                m10 = c9;
            }
            [[maybe_unused]] u32 v11 = static_cast<u32>(c7 + 24u);
            writeGuestU32((c7 + 20u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030bb49cu, v11);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            [[maybe_unused]] u32 v13 = static_cast<u32>(c7 + 84u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030bb49cu, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_03a014b4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m22 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 748u));
        [[maybe_unused]] u32 m4 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((v0 + 28u));
            [[maybe_unused]] u32 v2 = readGuestU32((v1 + 12u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, v0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 752u));
        [[maybe_unused]] u32 m9 = v5;
        if (static_cast<s32>(v5) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v6 = readGuestU32((v5 + 28u));
            [[maybe_unused]] u32 v7 = readGuestU32((v6 + 12u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(v7, v5, 0x00000003u);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        [[maybe_unused]] u32 v10 = readGuestU32((a0 + 756u));
        [[maybe_unused]] u32 m14 = v10;
        if (static_cast<s32>(v10) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v11 = readGuestU32((v10 + 28u));
            [[maybe_unused]] u32 v12 = readGuestU32((v11 + 12u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(v12, v10, 0x00000003u);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            m14 = c13;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03abdcd4u, a0);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m18 = c15;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 12u), 0x10355918u);
            writeGuestU32((a0 + 16u), 0x10355928u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03abdcd4u, a0);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x030a5ab4u, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c17 = 0u;
#endif
            m18 = c17;
        }
        [[maybe_unused]] u32 v19 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m21 = m18;
        if (static_cast<s32>(v19) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c20 = 0u;
#endif
            m21 = c20;
        }
        m22 = m21;
    }
    return m22;
}

[[maybe_unused]] u32 fwdHelper5_03a01bb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m15 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m11 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
            writeGuestU32((a0 + 28u), 0x10355948u);
            [[maybe_unused]] u32 m10 = a0;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v1 = readGuestU32(a0);
                [[maybe_unused]] u32 v2 = readGuestU32((a0 + 4u));
                [[maybe_unused]] u32 v3 = (v1 * v2);
                [[maybe_unused]] u32 v4 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 =
                    botw::abi::call<u32>(0x030a9eb8u, v4, v0, a2, a3, a4, a5, a6, v2);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                [[maybe_unused]] u32 v6 = readGuestU32((c5 + 12u));
                [[maybe_unused]] u32 v7 = readGuestU32((v6 + 60u));
                [[maybe_unused]] u32 v8 = readGuestU32((a0 + 8u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(v7, c5, v8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                writeGuestU32((a0 + 8u), 0x00000000u);
                writeGuestU32((a0 + 4u), 0x00000000u);
                writeGuestU32(a0, 0x00000000u);
                m10 = c9;
            }
            m11 = m10;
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

[[maybe_unused]] u32 fwdHelper5_03a03fa4(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a02264u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000001bcu);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32((v1 + 4u), 0x00000000u);
            writeGuestU32(v1, 0x00000000u);
            writeGuestU32((v1 + 8u), 0x10355a48u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c2 + 4u), 0x00000000u);
                writeGuestU32(c2, 0x00000000u);
                writeGuestU32((c2 + 8u), 0x10355a48u);
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 456u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x1035648cu);
        writeGuestU32((a0 + 460u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x103563c4u);
        writeGuestU32((a0 + 452u), 0x103564c4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x039d8794u, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m12 = c4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x000001e4u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a02264u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c5 + 0x000001bcu);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32((v7 + 4u), 0x00000000u);
                writeGuestU32(v7, 0x00000000u);
                writeGuestU32((v7 + 8u), 0x10355a48u);
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32(c8, 0x00000000u);
                    writeGuestU32((c8 + 8u), 0x10355a48u);
                }
                m9 = c8;
            }
            writeGuestU32((c5 + 456u), 0x00000000u);
            writeGuestU32((c5 + 28u), 0x1035648cu);
            writeGuestU32((c5 + 460u), 0x00000000u);
            writeGuestU32((c5 + 24u), 0x103563c4u);
            writeGuestU32((c5 + 452u), 0x103564c4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x039d8794u, c5);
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

[[maybe_unused]] u32 fwdHelper5_03a041d0(u32 a0) {
    [[maybe_unused]] u32 m26 = 0u;
    [[maybe_unused]] u32 m27 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 40u);
        writeGuestU32(a0, 0x10356834u);
        writeGuestU32((a0 + 4u), 0x10356864u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000002u, 0x00000008u, 0x03a04fdcu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000038u);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU32(v2, 0x00000000u);
            m4 = v2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c3, 0x00000000u);
            }
            m4 = c3;
        }
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000048u);
        writeGuestU32((a0 + 64u), 0x00000000u);
        [[maybe_unused]] u32 m11 = 0u;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v6 = readGuestU32(0x1027b338u);
            writeGuestU32(v5, v6);
            writeGuestU32((v5 + 4u), v6);
            writeGuestU32((v5 + 8u), v6);
            [[maybe_unused]] u32 v7 = readGuestU32(0x1027b334u);
            writeGuestU32((v5 + 12u), v7);
            m11 = v5;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v9 = readGuestU32(0x1027b338u);
                writeGuestU32(c8, v9);
                writeGuestU32((c8 + 4u), v9);
                writeGuestU32((c8 + 8u), v9);
                [[maybe_unused]] u32 v10 = readGuestU32(0x1027b334u);
                writeGuestU32((c8 + 12u), v10);
            }
            m11 = c8;
        }
        writeGuestU8((a0 + 90u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 89u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 92u), a0);
        writeGuestU8((a0 + 88u), static_cast<u8>(0x00000000u));
        m26 = m11;
        m27 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000060u);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 m25 = c12;
        if (static_cast<s32>(c12) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v13 = static_cast<u32>(c12 + 40u);
            writeGuestU32(c12, 0x10356834u);
            writeGuestU32((c12 + 4u), 0x10356864u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 =
                botw::abi::call<u32>(0x0420cbd8u, v13, 0x00000002u, 0x00000008u, 0x03a04fdcu);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            [[maybe_unused]] u32 v15 = static_cast<u32>(c12 + 0x00000038u);
            [[maybe_unused]] u32 m17 = 0u;
            if (static_cast<s32>(v15) != static_cast<s32>(0u)) {
                writeGuestU32(v15, 0x00000000u);
                m17 = v15;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c16 = 0u;
#endif
                if (static_cast<s32>(c16) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c16, 0x00000000u);
                }
                m17 = c16;
            }
            [[maybe_unused]] u32 v18 = static_cast<u32>(c12 + 0x00000048u);
            writeGuestU32((c12 + 64u), 0x00000000u);
            [[maybe_unused]] u32 m24 = 0u;
            if (static_cast<s32>(v18) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v19 = readGuestU32(0x1027b338u);
                writeGuestU32(v18, v19);
                writeGuestU32((v18 + 4u), v19);
                writeGuestU32((v18 + 8u), v19);
                [[maybe_unused]] u32 v20 = readGuestU32(0x1027b334u);
                writeGuestU32((v18 + 12u), v20);
                m24 = v18;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                if (static_cast<s32>(c21) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v22 = readGuestU32(0x1027b338u);
                    writeGuestU32(c21, v22);
                    writeGuestU32((c21 + 4u), v22);
                    writeGuestU32((c21 + 8u), v22);
                    [[maybe_unused]] u32 v23 = readGuestU32(0x1027b334u);
                    writeGuestU32((c21 + 12u), v23);
                }
                m24 = c21;
            }
            writeGuestU8((c12 + 90u), static_cast<u8>(0x00000000u));
            writeGuestU8((c12 + 89u), static_cast<u8>(0x00000001u));
            writeGuestU32((c12 + 92u), c12);
            writeGuestU8((c12 + 88u), static_cast<u8>(0x00000000u));
            m25 = m24;
        }
        m26 = m25;
        m27 = c12;
    }
    return m27;
}

[[maybe_unused]] u32 fwdHelper5_03a042b8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e3f8u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000060u, a0, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(c1 + 0x00000008u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a59d4u, v2, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((v2 + 12u), 0x10356824u);
            m4 = c3;
        }
        writeGuestU32(0x1047e3fcu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a041d0u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e3f8u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a07c60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 m5 = v0;
    [[maybe_unused]] u32 m6 = v1;
    if (a2 < v0) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(a2) * 13380);
        [[maybe_unused]] u32 v4 = (v1 + v3);
        m5 = v3;
        m6 = v4;
    }
    [[maybe_unused]] u32 v7 = (((v2 << 29) | (v2 >> 3)) & 0x00000001u);
    [[maybe_unused]] u32 v8 = static_cast<u32>(m6 + 992u);
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v9 = static_cast<u32>(v8 + 64u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 =
            botw::abi::call<u32>(0x03a775ecu, v9, a1, a2, a3, v2, a5, v7);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    [[maybe_unused]] u32 v12 = static_cast<u32>(v8 + 64u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x02f4c3bcu, v12);
#else
    [[maybe_unused]] const u32 c13 = 0u;
#endif
    [[maybe_unused]] u32 v14 = readGuestU32(0x1047eb9cu);
    [[maybe_unused]] u32 v15 = static_cast<u32>(m6 + 100u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x02f4c3bcu, v15);
#else
    [[maybe_unused]] const u32 c16 = 0u;
#endif
    [[maybe_unused]] u32 v17 = readGuestU32((c13 + 28u));
    [[maybe_unused]] u32 m18 = v17;
    if (static_cast<s32>(v17) < static_cast<s32>(0x00000001u)) {
        m18 = 0x00000001u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x03a7e470u, c13);
#else
    [[maybe_unused]] const u32 c19 = 0u;
#endif
    [[maybe_unused]] u32 v20 = readGuestU32((c13 + 32u));
    [[maybe_unused]] u32 v21 = readGuestU16((c16 + 152u));
    [[maybe_unused]] u32 m22 = v20;
    if (static_cast<s32>(c19) > static_cast<s32>(v20)) {
        m22 = c19;
    }
    [[maybe_unused]] u8* v23 = stackBuf.ptr()->data() + 20u;
    writeU32(stackBuf.ptr()->data() + 12u, 0x00000001u);
    writeU32(stackBuf.ptr()->data() + 16u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c24 =
        botw::abi::call<u32>(0x03ac47c0u, v14, a1, v23, v21, m18, m22, 0x00000001u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c24 = 0u;
#endif
    writeGuestU32((m6 + 11696u), c24);
    [[maybe_unused]] u32 v25 = readGuestU8((v8 + 230u));
    [[maybe_unused]] u32 v26 = static_cast<u32>(v8 + 64u);
    [[maybe_unused]] u32 v27 = readGuestU16((v8 + 228u));
    [[maybe_unused]] u32 v28 = readGuestU32((m6 + 11696u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x02f4c3c0u, v26, v28, v25, v27);
#else
    [[maybe_unused]] const u32 c29 = 0u;
#endif
    return c29;
}

[[maybe_unused]] u32 fwdHelper5_03a092c4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e400u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00001484u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10356cd0u);
            m4 = c3;
        }
        writeGuestU32(0x1047e404u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a09168u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e400u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a099d4(u32 a0) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000010u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 4u), 0x10263910u);
            writeGuestU32(v0, 0x10356c6cu);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c1 + 4u), 0x10263910u);
                writeGuestU32(c1, 0x10356c6cu);
            }
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000018u);
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            writeGuestU32((v3 + 4u), 0x10263910u);
            writeGuestU32(v3, 0x10356c84u);
            m5 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c4 + 4u), 0x10263910u);
                writeGuestU32(c4, 0x10356c84u);
            }
            m5 = c4;
        }
        m14 = m5;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            writeGuestU32(c6, 0x00000000u);
            [[maybe_unused]] u32 v7 = static_cast<u32>(c6 + 0x00000010u);
            writeGuestU32((c6 + 12u), 0x00000000u);
            writeGuestU32((c6 + 8u), 0x00000000u);
            writeGuestU32((c6 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32((v7 + 4u), 0x10263910u);
                writeGuestU32(v7, 0x10356c6cu);
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x10263910u);
                    writeGuestU32(c8, 0x10356c6cu);
                }
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c6 + 0x00000018u);
            [[maybe_unused]] u32 m12 = 0u;
            if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
                writeGuestU32((v10 + 4u), 0x10263910u);
                writeGuestU32(v10, 0x10356c84u);
                m12 = v10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c11 + 4u), 0x10263910u);
                    writeGuestU32(c11, 0x10356c84u);
                }
                m12 = c11;
            }
            m13 = m12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper5_03a108e0(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a0ec24u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000001d4u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32((v1 + 4u), 0x00000000u);
            writeGuestU32(v1, 0x00000000u);
            writeGuestU32((v1 + 8u), 0x10356ef0u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c2 + 4u), 0x00000000u);
                writeGuestU32(c2, 0x00000000u);
                writeGuestU32((c2 + 8u), 0x10356ef0u);
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 480u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x103579b0u);
        writeGuestU32((a0 + 484u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x103578e8u);
        writeGuestU32((a0 + 476u), 0x103579e8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x039d89bcu, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m12 = c4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x000001fcu);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a0ec24u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c5 + 0x000001d4u);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32((v7 + 4u), 0x00000000u);
                writeGuestU32(v7, 0x00000000u);
                writeGuestU32((v7 + 8u), 0x10356ef0u);
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32(c8, 0x00000000u);
                    writeGuestU32((c8 + 8u), 0x10356ef0u);
                }
                m9 = c8;
            }
            writeGuestU32((c5 + 480u), 0x00000000u);
            writeGuestU32((c5 + 28u), 0x103579b0u);
            writeGuestU32((c5 + 484u), 0x00000000u);
            writeGuestU32((c5 + 24u), 0x103578e8u);
            writeGuestU32((c5 + 476u), 0x103579e8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x039d89bcu, c5);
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

[[maybe_unused]] u32 fwdHelper5_03a12504(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 124u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0309f8acu, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 196u));
    [[maybe_unused]] u32 m6 = v2;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32(v2);
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, v2, v0, a1);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    writeGuestU32((v0 + 68u), a1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0309f8bcu, v0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 208u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0309f8acu, v8);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    [[maybe_unused]] u32 v10 = readGuestU32((v8 + 72u));
    [[maybe_unused]] u32 m14 = v10;
    if (static_cast<s32>(v10) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v11 = readGuestU32(v10);
        [[maybe_unused]] u32 v12 = readGuestU32((v11 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(v12, v10, v8, a1);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        m14 = c13;
    }
    writeGuestU32((v8 + 68u), a1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0309f8bcu, v8);
#else
    [[maybe_unused]] const u32 c15 = 0u;
#endif
    return c15;
}

[[maybe_unused]] u32 fwdHelper5_03a15f38(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e40cu);
    [[maybe_unused]] u32 m5 = a0;
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000014u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x103587acu);
            m4 = c3;
        }
        writeGuestU32(0x1047e410u, v2);
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c1, 0x10358784u);
        }
        writeGuestU32(0x1047e40cu, c1);
        m5 = m4;
        m6 = c1;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper5_03a16120(u32 a0) {
    [[maybe_unused]] u32 m26 = 0u;
    [[maybe_unused]] u32 m27 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 100u), 0x10358838u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000002u, 0x00000028u, 0x0399cb8cu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000050u);
        [[maybe_unused]] u32 m8 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m3 = 0u;
            if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((v1 + 4u), 0x00000000u);
                writeGuestU32(v1, 0x00000000u);
                writeGuestU32((v1 + 8u), 0x00000000u);
                m3 = v1;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c2 + 4u), 0x00000000u);
                    writeGuestU32(c2, 0x00000000u);
                    writeGuestU32((c2 + 8u), 0x00000000u);
                }
                m3 = c2;
            }
            m8 = m3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 m7 = c4;
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m6 = 0u;
                if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c4 + 4u), 0x00000000u);
                    writeGuestU32(c4, 0x00000000u);
                    writeGuestU32((c4 + 8u), 0x00000000u);
                    m6 = c4;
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
                m7 = m6;
            }
            m8 = m7;
        }
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 0x0000005cu);
        [[maybe_unused]] u32 m11 = 0u;
        if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
            writeGuestU32((v9 + 4u), 0x00000000u);
            writeGuestU32(v9, 0x00000000u);
            m11 = v9;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c10 + 4u), 0x00000000u);
                writeGuestU32(c10, 0x00000000u);
            }
            m11 = c10;
        }
        m26 = m11;
        m27 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000068u);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 m25 = c12;
        if (static_cast<s32>(c12) != static_cast<s32>(0u)) {
            writeGuestU32((c12 + 100u), 0x10358838u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 =
                botw::abi::call<u32>(0x0420cbd8u, c12, 0x00000002u, 0x00000028u, 0x0399cb8cu);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            [[maybe_unused]] u32 v14 = static_cast<u32>(c12 + 0x00000050u);
            [[maybe_unused]] u32 m21 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m16 = 0u;
                if (static_cast<s32>(v14) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((v14 + 4u), 0x00000000u);
                    writeGuestU32(v14, 0x00000000u);
                    writeGuestU32((v14 + 8u), 0x00000000u);
                    m16 = v14;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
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
                m21 = m16;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c17 = 0u;
#endif
                [[maybe_unused]] u32 m20 = c17;
                if (static_cast<s32>(c17) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m19 = 0u;
                    if (static_cast<s32>(c17) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c17 + 4u), 0x00000000u);
                        writeGuestU32(c17, 0x00000000u);
                        writeGuestU32((c17 + 8u), 0x00000000u);
                        m19 = c17;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c18 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c18 = 0u;
#endif
                        if (static_cast<s32>(c18) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c18 + 4u), 0x00000000u);
                            writeGuestU32(c18, 0x00000000u);
                            writeGuestU32((c18 + 8u), 0x00000000u);
                        }
                        m19 = c18;
                    }
                    m20 = m19;
                }
                m21 = m20;
            }
            [[maybe_unused]] u32 v22 = static_cast<u32>(c12 + 0x0000005cu);
            [[maybe_unused]] u32 m24 = 0u;
            if (static_cast<s32>(v22) != static_cast<s32>(0u)) {
                writeGuestU32((v22 + 4u), 0x00000000u);
                writeGuestU32(v22, 0x00000000u);
                m24 = v22;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c23 = 0u;
#endif
                if (static_cast<s32>(c23) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c23 + 4u), 0x00000000u);
                    writeGuestU32(c23, 0x00000000u);
                }
                m24 = c23;
            }
            m25 = m24;
        }
        m26 = m25;
        m27 = c12;
    }
    return m27;
}

[[maybe_unused]] u32 fwdHelper5_03a16a88(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e414u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x0000001cu, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1035899cu);
            m4 = c3;
        }
        writeGuestU32(0x1047e418u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a16a3cu, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e414u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a16e48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 20u));
        writeGuestU32(a0, 0x103589acu);
        [[maybe_unused]] u32 m4 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32(v0);
            [[maybe_unused]] u32 v2 = readGuestU32((v1 + 20u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 =
                botw::abi::call<u32>(v2, v0, 0x00000003u, a2, a3, a4, a5, a6, 0x103589acu);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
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

[[maybe_unused]] u32 fwdHelper5_03a16ecc(u32 a0) {
    [[maybe_unused]] u32 m24 = 0u;
    [[maybe_unused]] u32 m25 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32(a0, 0x10358858u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a17b18u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32(a0, 0x103589c4u);
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 988u);
        writeGuestU32((a0 + 984u), 0x103589dcu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x039b95b4u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = (a0 + 0x00033adcu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a1aee8u, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = (a0 + 0x00033af0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x039f95e4u, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = (a0 + 0x00034018u);
        [[maybe_unused]] u32 m10 = 0u;
        if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
            writeGuestU32((v8 + 4u), 0x00000000u);
            writeGuestU32(v8, 0x00000000u);
            m10 = v8;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c9 + 4u), 0x00000000u);
                writeGuestU32(c9, 0x00000000u);
            }
            m10 = c9;
        }
        m24 = m10;
        m25 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00034020u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m23 = c11;
        if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v12 = static_cast<u32>(c11 + 4u);
            writeGuestU32(c11, 0x10358858u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03a17b18u, v12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            writeGuestU32(c11, 0x103589c4u);
            [[maybe_unused]] u32 v14 = static_cast<u32>(c11 + 988u);
            writeGuestU32((c11 + 984u), 0x103589dcu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x039b95b4u, v14);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            [[maybe_unused]] u32 v16 = (c11 + 0x00033adcu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03a1aee8u, v16);
#else
            [[maybe_unused]] const u32 c17 = 0u;
#endif
            [[maybe_unused]] u32 v18 = (c11 + 0x00033af0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x039f95e4u, v18);
#else
            [[maybe_unused]] const u32 c19 = 0u;
#endif
            [[maybe_unused]] u32 v20 = (c11 + 0x00034018u);
            [[maybe_unused]] u32 m22 = 0u;
            if (static_cast<s32>(v20) != static_cast<s32>(0u)) {
                writeGuestU32((v20 + 4u), 0x00000000u);
                writeGuestU32(v20, 0x00000000u);
                m22 = v20;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                if (static_cast<s32>(c21) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c21 + 4u), 0x00000000u);
                    writeGuestU32(c21, 0x00000000u);
                }
                m22 = c21;
            }
            m23 = m22;
        }
        m24 = m23;
        m25 = c11;
    }
    return m25;
}

[[maybe_unused]] u32 fwdHelper5_03a1a5b8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e41cu);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000014u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1035919cu);
            m4 = c3;
        }
        writeGuestU32(0x1047e420u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a1a578u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e41cu, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a1aee8(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0x10359358u);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m2 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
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
                    writeGuestU32((c3 + 4u), 0x00000000u);
                    writeGuestU32(c3, 0x00000000u);
                    writeGuestU32((c3 + 8u), 0x00000000u);
                    m5 = c3;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c4 = 0u;
#endif
                    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c4 + 4u), 0x00000000u);
                        writeGuestU32(c4, 0x00000000u);
                        writeGuestU32((c4 + 8u), 0x00000000u);
                    }
                    m5 = c4;
                }
                m6 = m5;
            }
            m7 = m6;
        }
        writeGuestU32((a0 + 16u), 0x00000000u);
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
            writeGuestU32(c8, 0x10359358u);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m11 = 0u;
                if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((v9 + 4u), 0x00000000u);
                    writeGuestU32(v9, 0x00000000u);
                    writeGuestU32((v9 + 8u), 0x00000000u);
                    m11 = v9;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c10 = 0u;
#endif
                    if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c10 + 4u), 0x00000000u);
                        writeGuestU32(c10, 0x00000000u);
                        writeGuestU32((c10 + 8u), 0x00000000u);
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
                        writeGuestU32((c12 + 4u), 0x00000000u);
                        writeGuestU32(c12, 0x00000000u);
                        writeGuestU32((c12 + 8u), 0x00000000u);
                        m14 = c12;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c13 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c13 = 0u;
#endif
                        if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c13 + 4u), 0x00000000u);
                            writeGuestU32(c13, 0x00000000u);
                            writeGuestU32((c13 + 8u), 0x00000000u);
                        }
                        m14 = c13;
                    }
                    m15 = m14;
                }
                m16 = m15;
            }
            writeGuestU32((c8 + 16u), 0x00000000u);
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03a1b240(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e42cu);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x000000f8u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10359440u);
            m4 = c3;
        }
        writeGuestU32(0x1047e430u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a1b1c8u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e42cu, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a1baec(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000010u);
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
        m18 = m7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000034u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v9 = static_cast<u32>(c8 + 0x00000010u);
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
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03a1c2c4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e550u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000074u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10359ce4u);
            m4 = c3;
        }
        writeGuestU32(0x1047e554u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a1c260u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e550u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a223c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m52 = 0u;
    [[maybe_unused]] u32 m53 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0x1035ad00u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU16(v0, static_cast<u16>(0x00000000u));
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x0308e578u, 0x00000002u, a1, a2, a3, a4, a5, a6, 0x1035ad00u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU16(c1, static_cast<u16>(0x00000000u));
            }
            m2 = c1;
        }
        writeGuestU8((a0 + 6u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v3 = readGuestU32(0x1035acb4u);
        [[maybe_unused]] u32 v4 = readGuestU32(0x1035acb8u);
        writeGuestU32((a0 + 12u), v3);
        writeGuestU32((a0 + 20u), v4);
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x0000001cu);
        writeGuestU8((a0 + 7u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 9u), static_cast<u8>(0x00000007u));
        writeGuestU32((a0 + 16u), v3);
        [[maybe_unused]] u32 v6 = readGuestU32(0x1035acbcu);
        writeGuestU8((a0 + 8u), static_cast<u8>(0x00000007u));
        writeGuestU32((a0 + 24u), v6);
        [[maybe_unused]] u32 m8 = 0u;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            writeGuestU32(v5, 0x00000000u);
            m8 = v5;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c7, 0x00000000u);
            }
            m8 = c7;
        }
        [[maybe_unused]] u32 v9 = readGuestU32(0x1054a4fcu);
        writeGuestU32((a0 + 32u), v9);
        [[maybe_unused]] u32 v10 = readGuestU32(0x1054a500u);
        writeGuestU32((a0 + 36u), v10);
        [[maybe_unused]] u32 v11 = readGuestU32(0x1054a504u);
        writeGuestU32((a0 + 40u), v11);
        [[maybe_unused]] u32 v12 = readGuestU32(0x1054a508u);
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 48u);
        writeGuestU32((a0 + 44u), v12);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0399b9ecu, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 560u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0399e428u, v15);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 572u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x04211384u, v17, 0x00000050u);
#else
        [[maybe_unused]] const u32 c18 = 0u;
#endif
        [[maybe_unused]] u32 v19 = static_cast<u32>(a0 + 572u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c20 =
            botw::abi::call<u32>(0x0420cbd8u, v19, 0x00000002u, 0x00000028u, 0x0399cb8cu);
#else
        [[maybe_unused]] const u32 c20 = 0u;
#endif
        [[maybe_unused]] u32 v21 = static_cast<u32>(a0 + 652u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a88ad4u, v21);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = static_cast<u32>(a0 + 2352u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x03a8ca70u, v23);
#else
        [[maybe_unused]] const u32 c24 = 0u;
#endif
        writeGuestU32((a0 + 2724u), 0x00000000u);
        m52 = c24;
        m53 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x0308e578u, 0x00000b54u);
#else
        [[maybe_unused]] const u32 c25 = 0u;
#endif
        [[maybe_unused]] u32 m51 = c25;
        if (static_cast<s32>(c25) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v26 = static_cast<u32>(c25 + 0x00000004u);
            writeGuestU32(c25, 0x1035ad00u);
            [[maybe_unused]] u32 m28 = 0u;
            if (static_cast<s32>(v26) != static_cast<s32>(0u)) {
                writeGuestU16(v26, static_cast<u16>(0x00000000u));
                m28 = v26;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
                [[maybe_unused]] const u32 c27 = 0u;
#endif
                if (static_cast<s32>(c27) != static_cast<s32>(0x00000000u)) {
                    writeGuestU16(c27, static_cast<u16>(0x00000000u));
                }
                m28 = c27;
            }
            writeGuestU8((c25 + 6u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v29 = readGuestU32(0x1035acb4u);
            [[maybe_unused]] u32 v30 = readGuestU32(0x1035acb8u);
            writeGuestU32((c25 + 12u), v29);
            writeGuestU32((c25 + 20u), v30);
            [[maybe_unused]] u32 v31 = static_cast<u32>(c25 + 0x0000001cu);
            writeGuestU8((c25 + 7u), static_cast<u8>(0x00000000u));
            writeGuestU8((c25 + 9u), static_cast<u8>(0x00000007u));
            writeGuestU32((c25 + 16u), v29);
            [[maybe_unused]] u32 v32 = readGuestU32(0x1035acbcu);
            writeGuestU8((c25 + 8u), static_cast<u8>(0x00000007u));
            writeGuestU32((c25 + 24u), v32);
            [[maybe_unused]] u32 m34 = 0u;
            if (static_cast<s32>(v31) != static_cast<s32>(0u)) {
                writeGuestU32(v31, 0x00000000u);
                m34 = v31;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c33 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c33 = 0u;
#endif
                if (static_cast<s32>(c33) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c33, 0x00000000u);
                }
                m34 = c33;
            }
            [[maybe_unused]] u32 v35 = readGuestU32(0x1054a4fcu);
            writeGuestU32((c25 + 32u), v35);
            [[maybe_unused]] u32 v36 = readGuestU32(0x1054a500u);
            writeGuestU32((c25 + 36u), v36);
            [[maybe_unused]] u32 v37 = readGuestU32(0x1054a504u);
            writeGuestU32((c25 + 40u), v37);
            [[maybe_unused]] u32 v38 = readGuestU32(0x1054a508u);
            [[maybe_unused]] u32 v39 = static_cast<u32>(c25 + 48u);
            writeGuestU32((c25 + 44u), v38);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c40 = botw::abi::call<u32>(0x0399b9ecu, v39);
#else
            [[maybe_unused]] const u32 c40 = 0u;
#endif
            [[maybe_unused]] u32 v41 = static_cast<u32>(c25 + 560u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c42 = botw::abi::call<u32>(0x0399e428u, v41);
#else
            [[maybe_unused]] const u32 c42 = 0u;
#endif
            [[maybe_unused]] u32 v43 = static_cast<u32>(c25 + 572u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c44 = botw::abi::call<u32>(0x04211384u, v43, 0x00000050u);
#else
            [[maybe_unused]] const u32 c44 = 0u;
#endif
            [[maybe_unused]] u32 v45 = static_cast<u32>(c25 + 572u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c46 =
                botw::abi::call<u32>(0x0420cbd8u, v45, 0x00000002u, 0x00000028u, 0x0399cb8cu);
#else
            [[maybe_unused]] const u32 c46 = 0u;
#endif
            [[maybe_unused]] u32 v47 = static_cast<u32>(c25 + 652u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c48 = botw::abi::call<u32>(0x03a88ad4u, v47);
#else
            [[maybe_unused]] const u32 c48 = 0u;
#endif
            [[maybe_unused]] u32 v49 = static_cast<u32>(c25 + 2352u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c50 = botw::abi::call<u32>(0x03a8ca70u, v49);
#else
            [[maybe_unused]] const u32 c50 = 0u;
#endif
            writeGuestU32((c25 + 2724u), 0x00000000u);
            m51 = c50;
        }
        m52 = m51;
        m53 = c25;
    }
    return m53;
}

[[maybe_unused]] u32 fwdHelper5_03a232ec(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32((a0 + 8u), 0x00000000u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU16(v0, static_cast<u16>(0x00000000u));
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU16(c1, static_cast<u16>(0x00000000u));
            }
            m2 = c1;
        }
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            writeGuestU32(c3, 0x00000000u);
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x0000000cu);
            writeGuestU32((c3 + 8u), 0x00000000u);
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
                writeGuestU16(v4, static_cast<u16>(0x00000000u));
                m6 = v4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU16(c5, static_cast<u16>(0x00000000u));
                }
                m6 = c5;
            }
            m7 = m6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03a27300(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a28f2cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU8((a0 + 28u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 16u), 0x1035b2e4u);
        writeGuestU8((a0 + 29u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 20u), 0x00000000u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000001eu);
        writeGuestU32((a0 + 24u), 0x00000000u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU16(v1, static_cast<u16>(0x0000001fu));
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU16(c2, static_cast<u16>(0x0000001fu));
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 40u), 0x00000000u);
        writeGuestU32((a0 + 36u), 0x00000000u);
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a28f2cu, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU8((c4 + 28u), static_cast<u8>(0x00000000u));
            writeGuestU32((c4 + 16u), 0x1035b2e4u);
            writeGuestU8((c4 + 29u), static_cast<u8>(0x00000000u));
            writeGuestU32((c4 + 20u), 0x00000000u);
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 0x0000001eu);
            writeGuestU32((c4 + 24u), 0x00000000u);
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
                writeGuestU16(v6, static_cast<u16>(0x0000001fu));
                m8 = v6;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                    writeGuestU16(c7, static_cast<u16>(0x0000001fu));
                }
                m8 = c7;
            }
            writeGuestU32((c4 + 40u), 0x00000000u);
            writeGuestU32((c4 + 36u), 0x00000000u);
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_03a2b574(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 28u));
    if (v0 == 0x0000u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 172u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 236u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, a0, 0x00000001u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        return 0x00000001u;
    }
    if (v0 == 0x0002u) {
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v8 = readGuestU32((v7 + 172u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(v8, a0);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 v10 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v11 = readGuestU32((v10 + 236u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(v11, a0, 0x00000001u);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        return 0x00000001u;
    }
    [[maybe_unused]] u32 m14 = 0u;
    if (v0 == 0x0004u) {
        m14 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 m13 = 0u;
        if (v0 == 0x0006u) {
            m13 = 0x00000000u;
        } else {
            m13 = 0x00000001u;
        }
        m14 = m13;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper5_03a2d130(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 84u));
    [[maybe_unused]] u32 m22 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 85u));
        [[maybe_unused]] u32 m10 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x03a268f0u, a0, a1, a2, a3, a4, a5, a6, v1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m9 = c2;
            if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v3 = readGuestU32((a0 + 60u));
                [[maybe_unused]] u32 m8 = v3;
                if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v4 = readGuestU32((v3 + 20u));
                    [[maybe_unused]] u32 v5 = readGuestU32((v4 + 164u));
                    [[maybe_unused]] u32 v6 = readGuestU32(0x1035c104u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, v3, 0x00000000u);
#else
                    [[maybe_unused]] const u32 c7 = 0u;
#endif
                    m8 = c7;
                }
                writeGuestU8((a0 + 85u), static_cast<u8>(0x00000000u));
                m9 = m8;
            }
            m10 = m9;
        }
        m22 = m10;
    } else {
        [[maybe_unused]] u32 m21 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0x00000001u)) {
            [[maybe_unused]] u32 v11 = readGuestU8((a0 + 85u));
            [[maybe_unused]] u32 m20 = a0;
            if (static_cast<s32>(v11) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 =
                    botw::abi::call<u32>(0x03a268f0u, a0, a1, a2, a3, a4, a5, a6, v11);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
                [[maybe_unused]] u32 m19 = c12;
                if (static_cast<s32>(c12) == static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v13 = readGuestU32((a0 + 60u));
                    [[maybe_unused]] u32 m18 = v13;
                    if (static_cast<s32>(v13) != static_cast<s32>(0x00000000u)) {
                        [[maybe_unused]] u32 v14 = readGuestU32((v13 + 20u));
                        [[maybe_unused]] u32 v15 = readGuestU32((v14 + 164u));
                        [[maybe_unused]] u32 v16 = readGuestU32(0x1035c104u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c17 =
                            botw::abi::call<u32>(v15, v13, 0x00000000u);
#else
                        [[maybe_unused]] const u32 c17 = 0u;
#endif
                        m18 = c17;
                    }
                    writeGuestU8((a0 + 85u), static_cast<u8>(0x00000000u));
                    m19 = m18;
                }
                m20 = m19;
            }
            m21 = m20;
        }
        m22 = m21;
    }
    return m22;
}

[[maybe_unused]] u32 fwdHelper5_03a2ec94(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 12u));
    return v1;
}

[[maybe_unused]] u32 fwdHelper5_03a2f540(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m11 = 0u;
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c54110u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 76u), a1);
        writeGuestU32((a0 + 56u), 0x1035c514u);
        writeGuestU32((a0 + 68u), 0x00000000u);
        writeGuestU32((a0 + 80u), 0x00000000u);
        writeGuestU32((a0 + 60u), 0x00000000u);
        writeGuestU32((a0 + 64u), 0x00000000u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000054u);
        writeGuestU32((a0 + 72u), 0x00000000u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU8(v1, static_cast<u8>(0x00000000u));
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c2, static_cast<u8>(0x00000000u));
            }
            m3 = c2;
        }
        writeGuestU8((a0 + 85u), static_cast<u8>(0x00000002u));
        m11 = m3;
        m12 = 0x00000000u;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000058u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        [[maybe_unused]] u32 m10 = a1;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03c54110u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 76u), a1);
            writeGuestU32((c4 + 56u), 0x1035c514u);
            writeGuestU32((c4 + 68u), 0x00000000u);
            writeGuestU32((c4 + 80u), 0x00000000u);
            writeGuestU32((c4 + 60u), 0x00000000u);
            writeGuestU32((c4 + 64u), 0x00000000u);
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 0x00000054u);
            writeGuestU32((c4 + 72u), 0x00000000u);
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
            writeGuestU8((c4 + 85u), static_cast<u8>(0x00000002u));
            m9 = m8;
            m10 = 0x00000000u;
        }
        m11 = m9;
        m12 = m10;
        m13 = c4;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_03a30f3c(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a30eccu, v1, a1, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 12u));
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 8u));
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 132u));
        [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, v3, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03a30fa4(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c54988u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 56u));
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 172u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return c0;
}

[[maybe_unused]] u32 fwdHelper5_03a32558(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m27 = 0u;
    [[maybe_unused]] u32 m28 = 0u;
    [[maybe_unused]] u32 m29 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a3420cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 192u);
        writeGuestU32((a0 + 8u), 0x1035c5fcu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a7e38cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000160u);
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
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x00000168u);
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
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 0x00000170u);
        [[maybe_unused]] u32 m11 = 0u;
        if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
            writeGuestU32((v9 + 4u), 0x00000000u);
            writeGuestU32(v9, 0x00000000u);
            m11 = v9;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c10 + 4u), 0x00000000u);
                writeGuestU32(c10, 0x00000000u);
            }
            m11 = c10;
        }
        writeGuestU8((a0 + 376u), static_cast<u8>(0x00000000u));
        m27 = m11;
        m28 = 0x00000000u;
        m29 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x0000017cu);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 m25 = c12;
        [[maybe_unused]] u32 m26 = a3;
        if (static_cast<s32>(c12) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03a3420cu, c12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            [[maybe_unused]] u32 v14 = static_cast<u32>(c12 + 192u);
            writeGuestU32((c12 + 8u), 0x1035c5fcu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03a7e38cu, v14);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            [[maybe_unused]] u32 v16 = static_cast<u32>(c12 + 0x00000160u);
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
            [[maybe_unused]] u32 v19 = static_cast<u32>(c12 + 0x00000168u);
            [[maybe_unused]] u32 m21 = 0u;
            if (static_cast<s32>(v19) != static_cast<s32>(0u)) {
                writeGuestU32((v19 + 4u), 0x00000000u);
                writeGuestU32(v19, 0x00000000u);
                m21 = v19;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c20 = 0u;
#endif
                if (static_cast<s32>(c20) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c20 + 4u), 0x00000000u);
                    writeGuestU32(c20, 0x00000000u);
                }
                m21 = c20;
            }
            [[maybe_unused]] u32 v22 = static_cast<u32>(c12 + 0x00000170u);
            [[maybe_unused]] u32 m24 = 0u;
            if (static_cast<s32>(v22) != static_cast<s32>(0u)) {
                writeGuestU32((v22 + 4u), 0x00000000u);
                writeGuestU32(v22, 0x00000000u);
                m24 = v22;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c23 = 0u;
#endif
                if (static_cast<s32>(c23) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c23 + 4u), 0x00000000u);
                    writeGuestU32(c23, 0x00000000u);
                }
                m24 = c23;
            }
            writeGuestU8((c12 + 376u), static_cast<u8>(0x00000000u));
            m25 = m24;
            m26 = 0x00000000u;
        }
        m27 = m25;
        m28 = m26;
        m29 = c12;
    }
    return m29;
}

[[maybe_unused]] u32 fwdHelper5_03a338ec(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c48ea0u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m8 = c1;
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c48df4u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(a0);
            [[maybe_unused]] u32 v5 = readGuestU32((v4 + 76u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, a0, c3, a1);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        m8 = c3;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03a34558(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a34ee4u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 260u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x1035caacu);
        writeGuestU32((a0 + 264u), 0x00000000u);
        [[maybe_unused]] u32 v1 = readGuestU32((a3 + 20u));
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 8u));
        [[maybe_unused]] u32 v3 = readGuestU32((v2 + 48u));
        writeGuestU32((a0 + 256u), v3);
        m10 = c0;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000010cu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a34ee4u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 260u), 0x00000000u);
            writeGuestU32((c4 + 8u), 0x1035caacu);
            writeGuestU32((c4 + 264u), 0x00000000u);
            [[maybe_unused]] u32 v6 = readGuestU32((a3 + 20u));
            [[maybe_unused]] u32 v7 = readGuestU32((v6 + 8u));
            [[maybe_unused]] u32 v8 = readGuestU32((v7 + 48u));
            writeGuestU32((c4 + 256u), v8);
            m9 = c5;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_03a362fc(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 44u), 0x1035d024u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a42f1cu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000014u);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU32((v2 + 4u), 0x00000000u);
            writeGuestU32(v2, 0x00000000u);
            m4 = v2;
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
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x0000001cu);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            writeGuestU32((v5 + 4u), 0x00000000u);
            writeGuestU32(v5, 0x00000000u);
            m7 = v5;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c6 + 4u), 0x00000000u);
                writeGuestU32(c6, 0x00000000u);
            }
            m7 = c6;
        }
        writeGuestU32((a0 + 40u), 0x00000000u);
        writeGuestU32((a0 + 36u), 0x00000000u);
        m18 = m7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v9 = static_cast<u32>(c8 + 16u);
            writeGuestU32((c8 + 44u), 0x1035d024u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a42f1cu, v9);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 v11 = static_cast<u32>(c8 + 0x00000014u);
            [[maybe_unused]] u32 m13 = 0u;
            if (static_cast<s32>(v11) != static_cast<s32>(0u)) {
                writeGuestU32((v11 + 4u), 0x00000000u);
                writeGuestU32(v11, 0x00000000u);
                m13 = v11;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
                if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c12 + 4u), 0x00000000u);
                    writeGuestU32(c12, 0x00000000u);
                }
                m13 = c12;
            }
            [[maybe_unused]] u32 v14 = static_cast<u32>(c8 + 0x0000001cu);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                writeGuestU32((v14 + 4u), 0x00000000u);
                writeGuestU32(v14, 0x00000000u);
                m16 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c15 + 4u), 0x00000000u);
                    writeGuestU32(c15, 0x00000000u);
                }
                m16 = c15;
            }
            writeGuestU32((c8 + 40u), 0x00000000u);
            writeGuestU32((c8 + 36u), 0x00000000u);
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03a3799c(u32 a0) {
    [[maybe_unused]] u32 m26 = 0u;
    [[maybe_unused]] u32 m27 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000010u);
        writeGuestU32((a0 + 44u), 0x1035d1ccu);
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
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 0x00000020u);
        [[maybe_unused]] u32 m11 = 0u;
        if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
            writeGuestU32((v9 + 4u), 0x00000000u);
            writeGuestU32(v9, 0x00000000u);
            m11 = v9;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c10 + 4u), 0x00000000u);
                writeGuestU32(c10, 0x00000000u);
            }
            m11 = c10;
        }
        writeGuestU8((a0 + 40u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 28u), 0x00000010u);
        m26 = m11;
        m27 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 m25 = c12;
        if (static_cast<s32>(c12) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v13 = static_cast<u32>(c12 + 0x00000010u);
            writeGuestU32((c12 + 44u), 0x1035d1ccu);
            [[maybe_unused]] u32 m20 = 0u;
            [[maybe_unused]] u32 m21 = 0u;
            if (static_cast<s32>(v13) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m15 = 0u;
                if (static_cast<s32>(v13) != static_cast<s32>(0u)) {
                    writeGuestU32((v13 + 4u), v13);
                    writeGuestU32((v13 + 8u), 0x00000000u);
                    writeGuestU32(v13, v13);
                    m15 = v13;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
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
                writeGuestU32((v13 + 12u), 0xffffffffu);
                m20 = m15;
                m21 = v13;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c16 = 0u;
#endif
                [[maybe_unused]] u32 m19 = c16;
                if (static_cast<s32>(c16) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m18 = 0u;
                    if (static_cast<s32>(c16) != static_cast<s32>(0u)) {
                        writeGuestU32((c16 + 4u), c16);
                        writeGuestU32((c16 + 8u), 0x00000000u);
                        writeGuestU32(c16, c16);
                        m18 = c16;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c17 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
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
                    writeGuestU32((c16 + 12u), 0xffffffffu);
                    m19 = m18;
                }
                m20 = m19;
                m21 = c16;
            }
            [[maybe_unused]] u32 v22 = static_cast<u32>(c12 + 0x00000020u);
            [[maybe_unused]] u32 m24 = 0u;
            if (static_cast<s32>(v22) != static_cast<s32>(0u)) {
                writeGuestU32((v22 + 4u), 0x00000000u);
                writeGuestU32(v22, 0x00000000u);
                m24 = v22;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c23 = 0u;
#endif
                if (static_cast<s32>(c23) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c23 + 4u), 0x00000000u);
                    writeGuestU32(c23, 0x00000000u);
                }
                m24 = c23;
            }
            writeGuestU8((c12 + 40u), static_cast<u8>(0x00000001u));
            writeGuestU32((c12 + 28u), 0x00000010u);
            m25 = m24;
        }
        m26 = m25;
        m27 = c12;
    }
    return m27;
}

[[maybe_unused]] u32 fwdHelper5_03a395c0(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c10100u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0x1035d2d4u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU8(v1, static_cast<u8>(0x00000000u));
            writeGuestU8((v1 + 2u), static_cast<u8>(0x00000000u));
            writeGuestU8((v1 + 3u), static_cast<u8>(0x000000ffu));
            writeGuestU8((v1 + 1u), static_cast<u8>(0x00000000u));
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c2, static_cast<u8>(0x00000000u));
                writeGuestU8((c2 + 2u), static_cast<u8>(0x00000000u));
                writeGuestU8((c2 + 3u), static_cast<u8>(0x000000ffu));
                writeGuestU8((c2 + 1u), static_cast<u8>(0x00000000u));
            }
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x00000008u);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU8(v4, static_cast<u8>(0x00000000u));
            writeGuestU8((v4 + 2u), static_cast<u8>(0x00000000u));
            writeGuestU8((v4 + 3u), static_cast<u8>(0x000000ffu));
            writeGuestU8((v4 + 1u), static_cast<u8>(0x00000000u));
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c5, static_cast<u8>(0x00000000u));
                writeGuestU8((c5 + 2u), static_cast<u8>(0x00000000u));
                writeGuestU8((c5 + 3u), static_cast<u8>(0x000000ffu));
                writeGuestU8((c5 + 1u), static_cast<u8>(0x00000000u));
            }
            m6 = c5;
        }
        writeGuestU32((a0 + 44u), a1);
        writeGuestU32((a0 + 40u), 0x00000000u);
        writeGuestU8((a0 + 52u), static_cast<u8>(0x00000001u));
        [[maybe_unused]] u32 v7 = readGuestU32(0x1035d2acu);
        [[maybe_unused]] u32 v8 = readGuestU32(0x1035d2a8u);
        writeGuestU8((a0 + 55u), static_cast<u8>(0x000000ffu));
        writeGuestU32((a0 + 20u), v8);
        writeGuestU32((a0 + 28u), v8);
        writeGuestU32((a0 + 24u), v8);
        writeGuestU8((a0 + 54u), static_cast<u8>(0x000000ffu));
        writeGuestU8((a0 + 53u), static_cast<u8>(0x000000ffu));
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 36u), v7);
        writeGuestU32((a0 + 48u), a2);
        writeGuestU32((a0 + 32u), v7);
        writeGuestU32((a0 + 16u), 0x00000000u);
        m20 = m6;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000038u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03c10100u, c9);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 v11 = static_cast<u32>(c9 + 0x00000004u);
            writeGuestU32(c9, 0x1035d2d4u);
            [[maybe_unused]] u32 m13 = 0u;
            if (static_cast<s32>(v11) != static_cast<s32>(0u)) {
                writeGuestU8(v11, static_cast<u8>(0x00000000u));
                writeGuestU8((v11 + 2u), static_cast<u8>(0x00000000u));
                writeGuestU8((v11 + 3u), static_cast<u8>(0x000000ffu));
                writeGuestU8((v11 + 1u), static_cast<u8>(0x00000000u));
                m13 = v11;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
                if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c12, static_cast<u8>(0x00000000u));
                    writeGuestU8((c12 + 2u), static_cast<u8>(0x00000000u));
                    writeGuestU8((c12 + 3u), static_cast<u8>(0x000000ffu));
                    writeGuestU8((c12 + 1u), static_cast<u8>(0x00000000u));
                }
                m13 = c12;
            }
            [[maybe_unused]] u32 v14 = static_cast<u32>(c9 + 0x00000008u);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                writeGuestU8(v14, static_cast<u8>(0x00000000u));
                writeGuestU8((v14 + 2u), static_cast<u8>(0x00000000u));
                writeGuestU8((v14 + 3u), static_cast<u8>(0x000000ffu));
                writeGuestU8((v14 + 1u), static_cast<u8>(0x00000000u));
                m16 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c15, static_cast<u8>(0x00000000u));
                    writeGuestU8((c15 + 2u), static_cast<u8>(0x00000000u));
                    writeGuestU8((c15 + 3u), static_cast<u8>(0x000000ffu));
                    writeGuestU8((c15 + 1u), static_cast<u8>(0x00000000u));
                }
                m16 = c15;
            }
            writeGuestU32((c9 + 44u), a1);
            writeGuestU32((c9 + 40u), 0x00000000u);
            writeGuestU8((c9 + 52u), static_cast<u8>(0x00000001u));
            [[maybe_unused]] u32 v17 = readGuestU32(0x1035d2acu);
            [[maybe_unused]] u32 v18 = readGuestU32(0x1035d2a8u);
            writeGuestU8((c9 + 55u), static_cast<u8>(0x000000ffu));
            writeGuestU32((c9 + 20u), v18);
            writeGuestU32((c9 + 28u), v18);
            writeGuestU32((c9 + 24u), v18);
            writeGuestU8((c9 + 54u), static_cast<u8>(0x000000ffu));
            writeGuestU8((c9 + 53u), static_cast<u8>(0x000000ffu));
            writeGuestU32((c9 + 12u), 0x00000000u);
            writeGuestU32((c9 + 36u), v17);
            writeGuestU32((c9 + 48u), a2);
            writeGuestU32((c9 + 32u), v17);
            writeGuestU32((c9 + 16u), 0x00000000u);
            m19 = m16;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_03a3b494(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c45818u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32(0x1035d3f8u);
        writeGuestU32((a0 + 20u), 0x1035d418u);
        writeGuestU32((a0 + 44u), v1);
        writeGuestU32((a0 + 36u), 0x00000000u);
        writeGuestU16((a0 + 48u), static_cast<u16>(0x00000000u));
        writeGuestU8((a0 + 50u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000033u);
        writeGuestU32((a0 + 40u), 0x00000000u);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU8(v2, static_cast<u8>(0x00000020u));
            m4 = v2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c3, static_cast<u8>(0x00000020u));
            }
            m4 = c3;
        }
        writeGuestU32((a0 + 56u), 0x00000000u);
        writeGuestU32((a0 + 52u), 0x00000000u);
        m12 = m4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03c45818u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = readGuestU32(0x1035d3f8u);
            writeGuestU32((c5 + 20u), 0x1035d418u);
            writeGuestU32((c5 + 44u), v7);
            writeGuestU32((c5 + 36u), 0x00000000u);
            writeGuestU16((c5 + 48u), static_cast<u16>(0x00000000u));
            writeGuestU8((c5 + 50u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v8 = static_cast<u32>(c5 + 0x00000033u);
            writeGuestU32((c5 + 40u), 0x00000000u);
            [[maybe_unused]] u32 m10 = 0u;
            if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
                writeGuestU8(v8, static_cast<u8>(0x00000020u));
                m10 = v8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c9, static_cast<u8>(0x00000020u));
                }
                m10 = c9;
            }
            writeGuestU32((c5 + 56u), 0x00000000u);
            writeGuestU32((c5 + 52u), 0x00000000u);
            m11 = m10;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_03a4066c(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x000000dcu, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c4770cu, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU8((c0 + 204u), static_cast<u8>(0x00000000u));
    writeGuestU32((c0 + 200u), 0x00000000u);
    [[maybe_unused]] u32 v2 = static_cast<u32>(c0 + 0x000000d0u);
    writeGuestU32((c0 + 196u), 0x1035d9c0u);
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(v2 + 4u);
            writeGuestU32(v2, 0x00000000u);
            writeGuestU32((v3 + 4u), v3);
            writeGuestU32(v3, v3);
            m6 = v2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v5 = static_cast<u32>(c4 + 4u);
                writeGuestU32(c4, 0x00000000u);
                writeGuestU32((v5 + 4u), v5);
                writeGuestU32(v5, v5);
            }
            m6 = c4;
        }
        m13 = m6;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m12 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m11 = 0u;
            if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v8 = static_cast<u32>(c7 + 4u);
                writeGuestU32(c7, 0x00000000u);
                writeGuestU32((v8 + 4u), v8);
                writeGuestU32(v8, v8);
                m11 = c7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 4u);
                    writeGuestU32(c9, 0x00000000u);
                    writeGuestU32((v10 + 4u), v10);
                    writeGuestU32(v10, v10);
                }
                m11 = c9;
            }
            m12 = m11;
        }
        m13 = m12;
    }
    return c0;
}

[[maybe_unused]] u32 fwdHelper5_03a408b8(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000038u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 v2 = readGuestU32((v1 + 816u));
    [[maybe_unused]] u32 v3 = readGuestU32((v1 + 812u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a395c0u, c0, v3, v2);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper5_03a424e8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e650u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000458u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1035ddccu);
            m4 = c3;
        }
        writeGuestU32(0x1047e654u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a423e0u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e650u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a429c0(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a42878u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 800u));
    [[maybe_unused]] u32 m5 = v1;
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 20u));
        [[maybe_unused]] u32 v3 = readGuestU32((v2 + 60u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(v3, v1);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a428acu, a0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    return c6;
}

[[maybe_unused]] void fwdHelper5_03a42d8c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 m4 = v2;
    if (a1 < v0) {
        [[maybe_unused]] u32 v3 = (v2 + a1);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 24u));
    [[maybe_unused]] u32 m8 = a6;
    [[maybe_unused]] u32 m9 = v5;
    if (a1 < v1) {
        [[maybe_unused]] u32 v6 = (a1 << 2);
        [[maybe_unused]] u32 v7 = (v5 + v6);
        m8 = v6;
        m9 = v7;
    }
    [[maybe_unused]] u32 v10 = readGuestU32(m9);
    [[maybe_unused]] u32 v11 = readGuestU8((v10 + 148u));
    writeGuestU8(m4, static_cast<u8>(v11));
    return;
}

[[maybe_unused]] u32 fwdHelper5_03a431d8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m13 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 84u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 92u);
        [[maybe_unused]] u32 m3 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03096bb4u, a0, v1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
        }
        [[maybe_unused]] u32 m7 = m3;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32((v1 + 4u));
            writeGuestU32((v1 + 40u), 0x1035de8cu);
            [[maybe_unused]] u32 m6 = v4;
            if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03096bb4u, v4, v1);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                m6 = c5;
            }
            m7 = m6;
        }
        [[maybe_unused]] u32 m9 = m7;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 28u), 0x1025f814u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03096a5cu, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        [[maybe_unused]] u32 v10 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m12 = m9;
        if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            m12 = c11;
        }
        m13 = m12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_03a48058(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 28u));
    if (v0 == 0x0000u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 188u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 236u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, a0, 0x00000004u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        return 0x00000000u;
    }
    [[maybe_unused]] u32 m8 = 0u;
    if (v0 <= 0x0003u) {
        m8 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 m7 = 0u;
        if (v0 == 0x0006u) {
            m7 = 0x00000000u;
        } else {
            m7 = 0x00000001u;
        }
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03a49f80(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m29 = 0u;
    [[maybe_unused]] u32 m30 = 0u;
    [[maybe_unused]] u32 m31 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c4952cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000000a4u);
        writeGuestU32((a0 + 8u), 0x1035e75cu);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU8(v1, static_cast<u8>(0x00000000u));
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c2, static_cast<u8>(0x00000000u));
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 168u), 0x00000000u);
        writeGuestU8((a0 + 166u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 165u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 172u), 0x00000000u);
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x000000b0u);
        writeGuestU8((a0 + 167u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU16((v4 + 4u), static_cast<u16>(0x00000000u));
            writeGuestU32(v4, 0x00000000u);
            writeGuestU16((v4 + 6u), static_cast<u16>(0x00000000u));
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU16((c5 + 4u), static_cast<u16>(0x00000000u));
                writeGuestU32(c5, 0x00000000u);
                writeGuestU16((c5 + 6u), static_cast<u16>(0x00000000u));
            }
            m6 = c5;
        }
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 348u);
        writeGuestU32((a0 + 344u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a75964u, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 412u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a7732cu, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = readGuestU32((a2 + 24u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a49e54u, a0, v11);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        m29 = c12;
        m30 = 0x00000000u;
        m31 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x000002f4u);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 m27 = c13;
        [[maybe_unused]] u32 m28 = a1;
        if (static_cast<s32>(c13) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03c4952cu, c13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            [[maybe_unused]] u32 v15 = static_cast<u32>(c13 + 0x000000a4u);
            writeGuestU32((c13 + 8u), 0x1035e75cu);
            [[maybe_unused]] u32 m17 = 0u;
            if (static_cast<s32>(v15) != static_cast<s32>(0u)) {
                writeGuestU8(v15, static_cast<u8>(0x00000000u));
                m17 = v15;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c16 = 0u;
#endif
                if (static_cast<s32>(c16) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c16, static_cast<u8>(0x00000000u));
                }
                m17 = c16;
            }
            writeGuestU32((c13 + 168u), 0x00000000u);
            writeGuestU8((c13 + 166u), static_cast<u8>(0x00000000u));
            writeGuestU8((c13 + 165u), static_cast<u8>(0x00000001u));
            writeGuestU32((c13 + 172u), 0x00000000u);
            [[maybe_unused]] u32 v18 = static_cast<u32>(c13 + 0x000000b0u);
            writeGuestU8((c13 + 167u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(v18) != static_cast<s32>(0u)) {
                writeGuestU16((v18 + 4u), static_cast<u16>(0x00000000u));
                writeGuestU32(v18, 0x00000000u);
                writeGuestU16((v18 + 6u), static_cast<u16>(0x00000000u));
                m20 = v18;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
                [[maybe_unused]] const u32 c19 = 0u;
#endif
                if (static_cast<s32>(c19) != static_cast<s32>(0x00000000u)) {
                    writeGuestU16((c19 + 4u), static_cast<u16>(0x00000000u));
                    writeGuestU32(c19, 0x00000000u);
                    writeGuestU16((c19 + 6u), static_cast<u16>(0x00000000u));
                }
                m20 = c19;
            }
            [[maybe_unused]] u32 v21 = static_cast<u32>(c13 + 348u);
            writeGuestU32((c13 + 344u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a75964u, v21);
#else
            [[maybe_unused]] const u32 c22 = 0u;
#endif
            [[maybe_unused]] u32 v23 = static_cast<u32>(c13 + 412u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x03a7732cu, v23);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            [[maybe_unused]] u32 v25 = readGuestU32((a2 + 24u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c26 = botw::abi::call<u32>(0x03a49e54u, c13, v25);
#else
            [[maybe_unused]] const u32 c26 = 0u;
#endif
            m27 = c26;
            m28 = 0x00000000u;
        }
        m29 = m27;
        m30 = m28;
        m31 = c13;
    }
    return m31;
}

[[maybe_unused]] u32 fwdHelper5_03a4bc80(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m29 = 0u;
    [[maybe_unused]] u32 m30 = 0u;
    [[maybe_unused]] u32 m31 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c4952cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 164u), 0x00000000u);
        writeGuestU32((a0 + 168u), 0x00000000u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000000acu);
        writeGuestU32((a0 + 8u), 0x1035e84cu);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU8(v1, static_cast<u8>(0x00000000u));
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c2, static_cast<u8>(0x00000000u));
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 176u), 0x00000000u);
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x000000b8u);
        writeGuestU32((a0 + 180u), 0x00000000u);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU16((v4 + 4u), static_cast<u16>(0x00000000u));
            writeGuestU32(v4, 0x00000000u);
            writeGuestU16((v4 + 6u), static_cast<u16>(0x00000000u));
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU16((c5 + 4u), static_cast<u16>(0x00000000u));
                writeGuestU32(c5, 0x00000000u);
                writeGuestU16((c5 + 6u), static_cast<u16>(0x00000000u));
            }
            m6 = c5;
        }
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 356u);
        writeGuestU32((a0 + 352u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a75964u, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 420u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a7732cu, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = readGuestU32((a2 + 24u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a4ba7cu, a0, v11);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        m29 = c12;
        m30 = 0x00000000u;
        m31 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x000002fcu);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 m27 = c13;
        [[maybe_unused]] u32 m28 = a1;
        if (static_cast<s32>(c13) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03c4952cu, c13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            writeGuestU32((c13 + 164u), 0x00000000u);
            writeGuestU32((c13 + 168u), 0x00000000u);
            [[maybe_unused]] u32 v15 = static_cast<u32>(c13 + 0x000000acu);
            writeGuestU32((c13 + 8u), 0x1035e84cu);
            [[maybe_unused]] u32 m17 = 0u;
            if (static_cast<s32>(v15) != static_cast<s32>(0u)) {
                writeGuestU8(v15, static_cast<u8>(0x00000000u));
                m17 = v15;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c16 = 0u;
#endif
                if (static_cast<s32>(c16) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c16, static_cast<u8>(0x00000000u));
                }
                m17 = c16;
            }
            writeGuestU32((c13 + 176u), 0x00000000u);
            [[maybe_unused]] u32 v18 = static_cast<u32>(c13 + 0x000000b8u);
            writeGuestU32((c13 + 180u), 0x00000000u);
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(v18) != static_cast<s32>(0u)) {
                writeGuestU16((v18 + 4u), static_cast<u16>(0x00000000u));
                writeGuestU32(v18, 0x00000000u);
                writeGuestU16((v18 + 6u), static_cast<u16>(0x00000000u));
                m20 = v18;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
                [[maybe_unused]] const u32 c19 = 0u;
#endif
                if (static_cast<s32>(c19) != static_cast<s32>(0x00000000u)) {
                    writeGuestU16((c19 + 4u), static_cast<u16>(0x00000000u));
                    writeGuestU32(c19, 0x00000000u);
                    writeGuestU16((c19 + 6u), static_cast<u16>(0x00000000u));
                }
                m20 = c19;
            }
            [[maybe_unused]] u32 v21 = static_cast<u32>(c13 + 356u);
            writeGuestU32((c13 + 352u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a75964u, v21);
#else
            [[maybe_unused]] const u32 c22 = 0u;
#endif
            [[maybe_unused]] u32 v23 = static_cast<u32>(c13 + 420u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x03a7732cu, v23);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            [[maybe_unused]] u32 v25 = readGuestU32((a2 + 24u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c26 = botw::abi::call<u32>(0x03a4ba7cu, c13, v25);
#else
            [[maybe_unused]] const u32 c26 = 0u;
#endif
            m27 = c26;
            m28 = 0x00000000u;
        }
        m29 = m27;
        m30 = m28;
        m31 = c13;
    }
    return m31;
}

[[maybe_unused]] u32 fwdHelper5_03a4bd68(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m27 = 0u;
    [[maybe_unused]] u32 m28 = 0u;
    [[maybe_unused]] u32 m29 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c49888u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 164u), 0x00000000u);
        writeGuestU32((a0 + 168u), 0x00000000u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000000acu);
        writeGuestU32((a0 + 8u), 0x1035e84cu);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU8(v1, static_cast<u8>(0x00000000u));
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c2, static_cast<u8>(0x00000000u));
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 176u), 0x00000000u);
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x000000b8u);
        writeGuestU32((a0 + 180u), 0x00000000u);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU16((v4 + 4u), static_cast<u16>(0x00000000u));
            writeGuestU32(v4, 0x00000000u);
            writeGuestU16((v4 + 6u), static_cast<u16>(0x00000000u));
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU16((c5 + 4u), static_cast<u16>(0x00000000u));
                writeGuestU32(c5, 0x00000000u);
                writeGuestU16((c5 + 6u), static_cast<u16>(0x00000000u));
            }
            m6 = c5;
        }
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 356u);
        writeGuestU32((a0 + 352u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a75964u, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 420u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a7732cu, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a4ba7cu, a0, a2);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        m27 = c11;
        m28 = 0x00000000u;
        m29 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x000002fcu);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 m25 = c12;
        [[maybe_unused]] u32 m26 = a1;
        if (static_cast<s32>(c12) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03c49888u, c12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            writeGuestU32((c12 + 164u), 0x00000000u);
            writeGuestU32((c12 + 168u), 0x00000000u);
            [[maybe_unused]] u32 v14 = static_cast<u32>(c12 + 0x000000acu);
            writeGuestU32((c12 + 8u), 0x1035e84cu);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                writeGuestU8(v14, static_cast<u8>(0x00000000u));
                m16 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c15, static_cast<u8>(0x00000000u));
                }
                m16 = c15;
            }
            writeGuestU32((c12 + 176u), 0x00000000u);
            [[maybe_unused]] u32 v17 = static_cast<u32>(c12 + 0x000000b8u);
            writeGuestU32((c12 + 180u), 0x00000000u);
            [[maybe_unused]] u32 m19 = 0u;
            if (static_cast<s32>(v17) != static_cast<s32>(0u)) {
                writeGuestU16((v17 + 4u), static_cast<u16>(0x00000000u));
                writeGuestU32(v17, 0x00000000u);
                writeGuestU16((v17 + 6u), static_cast<u16>(0x00000000u));
                m19 = v17;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
                [[maybe_unused]] const u32 c18 = 0u;
#endif
                if (static_cast<s32>(c18) != static_cast<s32>(0x00000000u)) {
                    writeGuestU16((c18 + 4u), static_cast<u16>(0x00000000u));
                    writeGuestU32(c18, 0x00000000u);
                    writeGuestU16((c18 + 6u), static_cast<u16>(0x00000000u));
                }
                m19 = c18;
            }
            [[maybe_unused]] u32 v20 = static_cast<u32>(c12 + 356u);
            writeGuestU32((c12 + 352u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x03a75964u, v20);
#else
            [[maybe_unused]] const u32 c21 = 0u;
#endif
            [[maybe_unused]] u32 v22 = static_cast<u32>(c12 + 420u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x03a7732cu, v22);
#else
            [[maybe_unused]] const u32 c23 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x03a4ba7cu, c12, a2);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            m25 = c24;
            m26 = 0x00000000u;
        }
        m27 = m25;
        m28 = m26;
        m29 = c12;
    }
    return m29;
}

[[maybe_unused]] u32 fwdHelper5_03a4bf3c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 180u));
    [[maybe_unused]] u32 m10 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 352u));
        [[maybe_unused]] u32 v2 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ac4e2cu, v2, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 352u), 0x00000000u);
        m10 = c3;
    } else {
        [[maybe_unused]] u32 v4 = readGuestU32((v0 + 864u));
        [[maybe_unused]] u32 m9 = 0u;
        if (static_cast<s32>(v4) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v5 = readGuestU32((a0 + 352u));
            [[maybe_unused]] u32 v6 = readGuestU32(0x1047eb9cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03ac4e2cu, v6, v5);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((a0 + 352u), 0x00000000u);
            m9 = c7;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03ac8b44u, v0);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            writeGuestU32((a0 + 352u), 0x00000000u);
            m9 = c8;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_03a4c4bc(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 192u));
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((v0 + 352u));
        [[maybe_unused]] u32 m6 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 196u));
            [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 184u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a4439cu, a0, v3, v2);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03c486a0u, a0);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a4c734(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 216u));
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((v0 + 352u));
        [[maybe_unused]] u32 m6 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 220u));
            [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 184u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a4439cu, a0, v3, v2);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03c51848u, a0);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a4d518(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a5024u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x00000000u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32(a0, 0x1035eb10u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU8(v1, static_cast<u8>(0x00000000u));
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c2, static_cast<u8>(0x00000000u));
            }
            m3 = c2;
        }
        writeGuestU8((a0 + 14u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 13u), static_cast<u8>(0x00000004u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a4d510u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m12 = c4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a5024u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c5 + 8u), 0x00000000u);
            [[maybe_unused]] u32 v7 = static_cast<u32>(c5 + 0x0000000cu);
            writeGuestU32(c5, 0x1035eb10u);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU8(v7, static_cast<u8>(0x00000000u));
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c8, static_cast<u8>(0x00000000u));
                }
                m9 = c8;
            }
            writeGuestU8((c5 + 14u), static_cast<u8>(0x00000000u));
            writeGuestU8((c5 + 13u), static_cast<u8>(0x00000004u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a4d510u, c5, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_03a4d8f8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(a0);
        [[maybe_unused]] u32 v2 = readGuestU32((v0 + 8u));
        [[maybe_unused]] u32 v3 = (v1 - v2);
        return v3;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_03a4d9f4(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000010u);
        writeGuestU32((a0 + 24u), 0x1035eb30u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU8(v0, static_cast<u8>(0x00000000u));
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c1, static_cast<u8>(0x00000000u));
            }
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000012u);
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            writeGuestU16(v3, static_cast<u16>(0x00000000u));
            m5 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                writeGuestU16(c4, static_cast<u16>(0x00000000u));
            }
            m5 = c4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a4d91cu, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m16 = c6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v8 = static_cast<u32>(c7 + 0x00000010u);
            writeGuestU32((c7 + 24u), 0x1035eb30u);
            [[maybe_unused]] u32 m10 = 0u;
            if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
                writeGuestU8(v8, static_cast<u8>(0x00000000u));
                m10 = v8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c9, static_cast<u8>(0x00000000u));
                }
                m10 = c9;
            }
            [[maybe_unused]] u32 v11 = static_cast<u32>(c7 + 0x00000012u);
            [[maybe_unused]] u32 m13 = 0u;
            if (static_cast<s32>(v11) != static_cast<s32>(0u)) {
                writeGuestU16(v11, static_cast<u16>(0x00000000u));
                m13 = v11;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000002u);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
                if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                    writeGuestU16(c12, static_cast<u16>(0x00000000u));
                }
                m13 = c12;
            }
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a4d91cu, c7);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

} // namespace

BOTW_EXPORT(0x039a1f64, &fwdHelper5_039a1f64);
BOTW_EXPORT(0x039a2b48, &fwdHelper5_039a2b48);
BOTW_EXPORT(0x039a40ec, &fwdHelper5_039a40ec);
BOTW_EXPORT(0x039a5f98, &fwdHelper5_039a5f98);
BOTW_EXPORT(0x039a8740, &fwdHelper5_039a8740);
BOTW_EXPORT(0x039a99a0, &fwdHelper5_039a99a0);
BOTW_EXPORT(0x039ad23c, &fwdHelper5_039ad23c);
BOTW_EXPORT(0x039b0044, &fwdHelper5_039b0044);
BOTW_EXPORT(0x039b27d4, &fwdHelper5_039b27d4);
BOTW_EXPORT(0x039bba78, &fwdHelper5_039bba78);
BOTW_EXPORT(0x039bc12c, &fwdHelper5_039bc12c);
BOTW_EXPORT(0x039bca9c, &fwdHelper5_039bca9c);
BOTW_EXPORT(0x039bcba4, &fwdHelper5_039bcba4);
BOTW_EXPORT(0x039c9830, &fwdHelper5_039c9830);
BOTW_EXPORT(0x039cb7e8, &fwdHelper5_039cb7e8);
BOTW_EXPORT(0x039ccaf4, &fwdHelper5_039ccaf4);
BOTW_EXPORT(0x039cf7ec, &fwdHelper5_039cf7ec);
BOTW_EXPORT(0x039cf850, &fwdHelper5_039cf850);
BOTW_EXPORT(0x039cf8f8, &fwdHelper5_039cf8f8);
BOTW_EXPORT(0x039cf9d8, &fwdHelper5_039cf9d8);
BOTW_EXPORT(0x039d3be8, &fwdHelper5_039d3be8);
BOTW_EXPORT(0x039d3ca0, &fwdHelper5_039d3ca0);
BOTW_EXPORT(0x039d3cd0, &fwdHelper5_039d3cd0);
BOTW_EXPORT(0x039d3cfc, &fwdHelper5_039d3cfc);
BOTW_EXPORT(0x039d5d50, &fwdHelper5_039d5d50);
BOTW_EXPORT(0x039d8cf8, &fwdHelper5_039d8cf8);
BOTW_EXPORT(0x039d8f20, &fwdHelper5_039d8f20);
BOTW_EXPORT(0x039d9148, &fwdHelper5_039d9148);
BOTW_EXPORT(0x039d9954, &fwdHelper5_039d9954);
BOTW_EXPORT(0x039d9980, &fwdHelper5_039d9980);
BOTW_EXPORT(0x039d99ac, &fwdHelper5_039d99ac);
BOTW_EXPORT(0x039d9a44, &fwdHelper5_039d9a44);
BOTW_EXPORT(0x039da410, &fwdHelper5_039da410);
BOTW_EXPORT(0x039ddfc4, &fwdHelper5_039ddfc4);
BOTW_EXPORT(0x039e3524, &fwdHelper5_039e3524);
BOTW_EXPORT(0x039e7974, &fwdHelper5_039e7974);
BOTW_EXPORT(0x039f3988, &fwdHelper5_039f3988);
BOTW_EXPORT(0x039f5a68, &fwdHelper5_039f5a68);
BOTW_EXPORT(0x039f5d74, &fwdHelper5_039f5d74);
BOTW_EXPORT(0x039f76c8, &fwdHelper5_039f76c8);
BOTW_EXPORT(0x039fbea4, &fwdHelper5_039fbea4);
BOTW_EXPORT(0x03a00b10, &fwdHelper5_03a00b10);
BOTW_EXPORT(0x03a014b4, &fwdHelper5_03a014b4);
BOTW_EXPORT(0x03a01bb0, &fwdHelper5_03a01bb0);
BOTW_EXPORT(0x03a03fa4, &fwdHelper5_03a03fa4);
BOTW_EXPORT(0x03a041d0, &fwdHelper5_03a041d0);
BOTW_EXPORT(0x03a042b8, &fwdHelper5_03a042b8);
BOTW_EXPORT(0x03a07c60, &fwdHelper5_03a07c60);
BOTW_EXPORT(0x03a092c4, &fwdHelper5_03a092c4);
BOTW_EXPORT(0x03a099d4, &fwdHelper5_03a099d4);
BOTW_EXPORT(0x03a108e0, &fwdHelper5_03a108e0);
BOTW_EXPORT(0x03a12504, &fwdHelper5_03a12504);
BOTW_EXPORT(0x03a15f38, &fwdHelper5_03a15f38);
BOTW_EXPORT(0x03a16120, &fwdHelper5_03a16120);
BOTW_EXPORT(0x03a16a88, &fwdHelper5_03a16a88);
BOTW_EXPORT(0x03a16e48, &fwdHelper5_03a16e48);
BOTW_EXPORT(0x03a16ecc, &fwdHelper5_03a16ecc);
BOTW_EXPORT(0x03a1a5b8, &fwdHelper5_03a1a5b8);
BOTW_EXPORT(0x03a1aee8, &fwdHelper5_03a1aee8);
BOTW_EXPORT(0x03a1b240, &fwdHelper5_03a1b240);
BOTW_EXPORT(0x03a1baec, &fwdHelper5_03a1baec);
BOTW_EXPORT(0x03a1c2c4, &fwdHelper5_03a1c2c4);
BOTW_EXPORT(0x03a223c0, &fwdHelper5_03a223c0);
BOTW_EXPORT(0x03a232ec, &fwdHelper5_03a232ec);
BOTW_EXPORT(0x03a27300, &fwdHelper5_03a27300);
BOTW_EXPORT(0x03a2b574, &fwdHelper5_03a2b574);
BOTW_EXPORT(0x03a2d130, &fwdHelper5_03a2d130);
BOTW_EXPORT(0x03a2ec94, &fwdHelper5_03a2ec94);
BOTW_EXPORT(0x03a2f540, &fwdHelper5_03a2f540);
BOTW_EXPORT(0x03a30f3c, &fwdHelper5_03a30f3c);
BOTW_EXPORT(0x03a30fa4, &fwdHelper5_03a30fa4);
BOTW_EXPORT(0x03a32558, &fwdHelper5_03a32558);
BOTW_EXPORT(0x03a338ec, &fwdHelper5_03a338ec);
BOTW_EXPORT(0x03a34558, &fwdHelper5_03a34558);
BOTW_EXPORT(0x03a362fc, &fwdHelper5_03a362fc);
BOTW_EXPORT(0x03a3799c, &fwdHelper5_03a3799c);
BOTW_EXPORT(0x03a395c0, &fwdHelper5_03a395c0);
BOTW_EXPORT(0x03a3b494, &fwdHelper5_03a3b494);
BOTW_EXPORT(0x03a4066c, &fwdHelper5_03a4066c);
BOTW_EXPORT(0x03a408b8, &fwdHelper5_03a408b8);
BOTW_EXPORT(0x03a424e8, &fwdHelper5_03a424e8);
BOTW_EXPORT(0x03a429c0, &fwdHelper5_03a429c0);
BOTW_EXPORT(0x03a42d8c, &fwdHelper5_03a42d8c);
BOTW_EXPORT(0x03a431d8, &fwdHelper5_03a431d8);
BOTW_EXPORT(0x03a48058, &fwdHelper5_03a48058);
BOTW_EXPORT(0x03a49f80, &fwdHelper5_03a49f80);
BOTW_EXPORT(0x03a4bc80, &fwdHelper5_03a4bc80);
BOTW_EXPORT(0x03a4bd68, &fwdHelper5_03a4bd68);
BOTW_EXPORT(0x03a4bf3c, &fwdHelper5_03a4bf3c);
BOTW_EXPORT(0x03a4c4bc, &fwdHelper5_03a4c4bc);
BOTW_EXPORT(0x03a4c734, &fwdHelper5_03a4c734);
BOTW_EXPORT(0x03a4d518, &fwdHelper5_03a4d518);
BOTW_EXPORT(0x03a4d8f8, &fwdHelper5_03a4d8f8);
BOTW_EXPORT(0x03a4d9f4, &fwdHelper5_03a4d9f4);
