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

[[maybe_unused]] u32 fwdHelper5_03079b80(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    if (a0 <= 0x0003u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x10260000u);
        [[maybe_unused]] u32 v1 = readGuestU8((v0 - 12208u));
        m6 = v1;
    } else {
        [[maybe_unused]] u32 m5 = 0xffffffffu;
        if (a0 >= 0x000au) {
            [[maybe_unused]] u32 m4 = 0xffffffffu;
            if (a0 <= 0x000du) {
                [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x10260000u);
                [[maybe_unused]] u32 v3 = readGuestU8((v2 - 12214u));
                m4 = v3;
            }
            m5 = m4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper5_0307a22c(u32 a0) {
    [[maybe_unused]] u32 m2 = 0xffffffffu;
    if (a0 <= 0x0007u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x10260000u);
        [[maybe_unused]] u32 v1 = readGuestU8((v0 - 12188u));
        m2 = v1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper5_03082d88(u32 a0, u32 a1, u32 a2) {
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a1 + 4u));
        [[maybe_unused]] u32 v1 = readGuestU32((v0 + 28u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32(a1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 =
            botw::abi::call<u32>(0x03a306a8u, a0, v3, a2, 0x00000001u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        return c4;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_030852c8(u32 a0) {
    if (a0 > 0x0007u) {
        return 0xffffffffu;
    }
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x10260000u);
    [[maybe_unused]] u32 v1 = readGuestU8((v0 - 8388u));
    return v1;
}

[[maybe_unused]] u32 fwdHelper5_03088a48(u32 a0) {
    if (a0 < 0x0001u) {
        return 0x00000000u;
    }
    if (a0 == 0x0001u) {
        return 0x00000002u;
    }
    if (a0 < 0x0003u) {
        return 0x00000006u;
    }
    if (a0 <= 0x0006u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x10260000u);
        [[maybe_unused]] u32 v1 = readGuestU8((v0 - 8127u));
        return v1;
    }
    return 0x00000006u;
}

[[maybe_unused]] u32 fwdHelper5_03088a90(u32 a0) {
    if (a0 > 0x0005u) {
        return 0xffffffffu;
    }
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x10260000u);
    [[maybe_unused]] u32 v1 = readGuestU8((v0 - 8120u));
    return v1;
}

[[maybe_unused]] u32 fwdHelper5_0308f3f0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 36u));
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 32u));
        [[maybe_unused]] u32 m7 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308f090u, 0x10549628u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 v3 = readGuestU32((a0 + 32u));
            [[maybe_unused]] u32 v4 = readGuestU32((v3 + 12u));
            [[maybe_unused]] u32 v5 = readGuestU32((v4 + 44u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, v3);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
        m8 = m7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_030913ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m64 = 0u;
    [[maybe_unused]] u32 m65 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0xffffffffu);
        writeGuestU8((a0 + 9u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 8u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 24u), 0x1025e9ccu);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32(a0, 0xffffffffu);
        [[maybe_unused]] u32 m27 = 0u;
        [[maybe_unused]] u32 m28 = 0u;
        [[maybe_unused]] u32 m29 = 0u;
        [[maybe_unused]] u32 m30 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m2 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
                writeGuestU32(v0, a1);
                writeGuestU32((v0 + 4u), 0x10263910u);
                m2 = v0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(
                    0x0308e578u, 0x00000008u, a1, a2, a3, 0x1025e9ccu, 0xffffffffu);
#else
                [[maybe_unused]] const u32 c1 = 0u;
#endif
                if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c1, a1);
                    writeGuestU32((c1 + 4u), 0x10263910u);
                }
                m2 = c1;
            }
            writeGuestU32((v0 + 8u), a2);
            writeGuestU32((v0 + 4u), 0x10263950u);
            [[maybe_unused]] u32 m8 = 0u;
            [[maybe_unused]] u32 m9 = 0u;
            [[maybe_unused]] u32 m10 = 0u;
            if (static_cast<s32>(a2) > static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030b0fbcu, v0);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                [[maybe_unused]] u32 v4 = readGuestU32((a0 + 12u));
                [[maybe_unused]] u32 v5 = readGuestU8(0x10263a00u);
                writeGuestU8(v4, static_cast<u8>(v5));
                m8 = v5;
                m9 = c3;
                m10 = v4;
            } else {
                writeGuestU32(v0, 0x00000000u);
                writeGuestU32((v0 + 8u), 0x00000000u);
                [[maybe_unused]] u32 v6 = readGuestU8(0x10263a00u);
                [[maybe_unused]] u32 v7 = readGuestU32((a0 + 12u));
                writeGuestU8(v7, static_cast<u8>(v6));
                m8 = v6;
                m9 = m2;
                m10 = v7;
            }
            m27 = m8;
            m28 = m9;
            m29 = m10;
            m30 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu, a1, a2,
                                                                  a3, 0x1025e9ccu, 0xffffffffu);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 m24 = 0u;
            [[maybe_unused]] u32 m25 = 0u;
            [[maybe_unused]] u32 m26 = 0u;
            if (static_cast<s32>(c11) == static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v12 = readGuestU32((a0 + 12u));
                [[maybe_unused]] u32 v13 = readGuestU8(0x10263a00u);
                writeGuestU8(v12, static_cast<u8>(v13));
                m24 = v13;
                m25 = c11;
                m26 = v12;
            } else {
                [[maybe_unused]] u32 m15 = 0u;
                if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
                    writeGuestU32(c11, a1);
                    writeGuestU32((c11 + 4u), 0x10263910u);
                    m15 = c11;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                    [[maybe_unused]] const u32 c14 = 0u;
#endif
                    if (static_cast<s32>(c14) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c14, a1);
                        writeGuestU32((c14 + 4u), 0x10263910u);
                    }
                    m15 = c14;
                }
                writeGuestU32((c11 + 8u), a2);
                writeGuestU32((c11 + 4u), 0x10263950u);
                [[maybe_unused]] u32 m21 = 0u;
                [[maybe_unused]] u32 m22 = 0u;
                [[maybe_unused]] u32 m23 = 0u;
                if (static_cast<s32>(a2) > static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x030b0fbcu, c11);
#else
                    [[maybe_unused]] const u32 c16 = 0u;
#endif
                    [[maybe_unused]] u32 v17 = readGuestU32((a0 + 12u));
                    [[maybe_unused]] u32 v18 = readGuestU8(0x10263a00u);
                    writeGuestU8(v17, static_cast<u8>(v18));
                    m21 = v18;
                    m22 = c16;
                    m23 = v17;
                } else {
                    writeGuestU32(c11, 0x00000000u);
                    writeGuestU32((c11 + 8u), 0x00000000u);
                    [[maybe_unused]] u32 v19 = readGuestU8(0x10263a00u);
                    [[maybe_unused]] u32 v20 = readGuestU32((a0 + 12u));
                    writeGuestU8(v20, static_cast<u8>(v19));
                    m21 = v19;
                    m22 = m15;
                    m23 = v20;
                }
                m24 = m21;
                m25 = m22;
                m26 = m23;
            }
            m27 = m24;
            m28 = m25;
            m29 = m26;
            m30 = c11;
        }
        m64 = m28;
        m65 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c31 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
        [[maybe_unused]] const u32 c31 = 0u;
#endif
        [[maybe_unused]] u32 m63 = c31;
        if (static_cast<s32>(c31) != static_cast<s32>(0u)) {
            writeGuestU32((c31 + 4u), 0xffffffffu);
            writeGuestU8((c31 + 9u), static_cast<u8>(0x00000000u));
            writeGuestU8((c31 + 8u), static_cast<u8>(0x00000000u));
            writeGuestU32((c31 + 24u), 0x1025e9ccu);
            [[maybe_unused]] u32 v32 = static_cast<u32>(c31 + 0x0000000cu);
            writeGuestU32(c31, 0xffffffffu);
            [[maybe_unused]] u32 m59 = 0u;
            [[maybe_unused]] u32 m60 = 0u;
            [[maybe_unused]] u32 m61 = 0u;
            [[maybe_unused]] u32 m62 = 0u;
            if (static_cast<s32>(v32) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m34 = 0u;
                if (static_cast<s32>(v32) != static_cast<s32>(0u)) {
                    writeGuestU32(v32, a1);
                    writeGuestU32((v32 + 4u), 0x10263910u);
                    m34 = v32;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c33 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                    [[maybe_unused]] const u32 c33 = 0u;
#endif
                    if (static_cast<s32>(c33) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c33, a1);
                        writeGuestU32((c33 + 4u), 0x10263910u);
                    }
                    m34 = c33;
                }
                writeGuestU32((v32 + 8u), a2);
                writeGuestU32((v32 + 4u), 0x10263950u);
                [[maybe_unused]] u32 m40 = 0u;
                [[maybe_unused]] u32 m41 = 0u;
                [[maybe_unused]] u32 m42 = 0u;
                if (static_cast<s32>(a2) > static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c35 = botw::abi::call<u32>(0x030b0fbcu, v32);
#else
                    [[maybe_unused]] const u32 c35 = 0u;
#endif
                    [[maybe_unused]] u32 v36 = readGuestU32((c31 + 12u));
                    [[maybe_unused]] u32 v37 = readGuestU8(0x10263a00u);
                    writeGuestU8(v36, static_cast<u8>(v37));
                    m40 = v37;
                    m41 = c35;
                    m42 = v36;
                } else {
                    writeGuestU32(v32, 0x00000000u);
                    writeGuestU32((v32 + 8u), 0x00000000u);
                    [[maybe_unused]] u32 v38 = readGuestU8(0x10263a00u);
                    [[maybe_unused]] u32 v39 = readGuestU32((c31 + 12u));
                    writeGuestU8(v39, static_cast<u8>(v38));
                    m40 = v38;
                    m41 = m34;
                    m42 = v39;
                }
                m59 = m40;
                m60 = m41;
                m61 = m42;
                m62 = v32;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c43 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c43 = 0u;
#endif
                [[maybe_unused]] u32 m56 = 0u;
                [[maybe_unused]] u32 m57 = 0u;
                [[maybe_unused]] u32 m58 = 0u;
                if (static_cast<s32>(c43) == static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v44 = readGuestU32((c31 + 12u));
                    [[maybe_unused]] u32 v45 = readGuestU8(0x10263a00u);
                    writeGuestU8(v44, static_cast<u8>(v45));
                    m56 = v45;
                    m57 = c43;
                    m58 = v44;
                } else {
                    [[maybe_unused]] u32 m47 = 0u;
                    if (static_cast<s32>(c43) != static_cast<s32>(0u)) {
                        writeGuestU32(c43, a1);
                        writeGuestU32((c43 + 4u), 0x10263910u);
                        m47 = c43;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c46 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c46 = 0u;
#endif
                        if (static_cast<s32>(c46) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32(c46, a1);
                            writeGuestU32((c46 + 4u), 0x10263910u);
                        }
                        m47 = c46;
                    }
                    writeGuestU32((c43 + 8u), a2);
                    writeGuestU32((c43 + 4u), 0x10263950u);
                    [[maybe_unused]] u32 m53 = 0u;
                    [[maybe_unused]] u32 m54 = 0u;
                    [[maybe_unused]] u32 m55 = 0u;
                    if (static_cast<s32>(a2) > static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c48 = botw::abi::call<u32>(0x030b0fbcu, c43);
#else
                        [[maybe_unused]] const u32 c48 = 0u;
#endif
                        [[maybe_unused]] u32 v49 = readGuestU32((c31 + 12u));
                        [[maybe_unused]] u32 v50 = readGuestU8(0x10263a00u);
                        writeGuestU8(v49, static_cast<u8>(v50));
                        m53 = v50;
                        m54 = c48;
                        m55 = v49;
                    } else {
                        writeGuestU32(c43, 0x00000000u);
                        writeGuestU32((c43 + 8u), 0x00000000u);
                        [[maybe_unused]] u32 v51 = readGuestU8(0x10263a00u);
                        [[maybe_unused]] u32 v52 = readGuestU32((c31 + 12u));
                        writeGuestU8(v52, static_cast<u8>(v51));
                        m53 = v51;
                        m54 = m47;
                        m55 = v52;
                    }
                    m56 = m53;
                    m57 = m54;
                    m58 = m55;
                }
                m59 = m56;
                m60 = m57;
                m61 = m58;
                m62 = c43;
            }
            m63 = m60;
        }
        m64 = m63;
        m65 = c31;
    }
    return m65;
}

[[maybe_unused]] u32 fwdHelper5_03099488(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 84u));
        writeGuestU32((a0 + 80u), 0x1025fba0u);
        writeGuestU32((a0 + 28u), 0x1025fc98u);
        [[maybe_unused]] u32 m4 = 0x1025fc98u;
        [[maybe_unused]] u32 m5 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((v0 + 80u));
            [[maybe_unused]] u32 v2 = readGuestU32((v1 + 28u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 =
                botw::abi::call<u32>(v2, v0, 0x00000003u, a2, a3, a4, 0x1025fba0u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((a0 + 84u), 0x00000000u);
            m4 = 0x00000000u;
            m5 = c3;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03096a5cu, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m9 = c6;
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

[[maybe_unused]] u32 fwdHelper5_0309cf88(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030a25f4u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32(0x10486388u);
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 m4 = v2;
    if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(0x10486388u, 0x00000001u);
        writeGuestU32(0x1049232cu, 0x1025fd10u);
        m4 = 0x1025fd10u;
    }
    [[maybe_unused]] u32 m9 = 0u;
    [[maybe_unused]] u32 m10 = 0u;
    if (static_cast<s32>(v3) == static_cast<s32>(0x00000000u)) {
        m9 = c1;
        m10 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 v5 = readGuestU32((v3 + 60u));
        [[maybe_unused]] u32 v6 = readGuestU32((v5 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v6, v3, 0x1049232cu);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m8 = v3;
        if (static_cast<s32>(c7) == static_cast<s32>(0x00000000u)) {
            m8 = 0x00000000u;
        }
        m9 = c7;
        m10 = m8;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0309eaa0u, m10);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
    return c11;
}

[[maybe_unused]] u32 fwdHelper5_0309ec00(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU8((a0 + 4u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 8u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32(a0, 0x10260278u);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 12u), 0x10260244u);
            [[maybe_unused]] u32 m2 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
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
            m7 = m2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 m6 = c3;
            if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c3 + 12u), 0x10260244u);
                [[maybe_unused]] u32 m5 = 0u;
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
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
                m6 = m5;
            }
            m7 = m6;
        }
        writeGuestU32((a0 + 32u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 36u), 0x00000000u);
        m18 = m7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000028u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            writeGuestU8((c8 + 4u), static_cast<u8>(0x00000000u));
            writeGuestU32((c8 + 8u), 0x00000000u);
            [[maybe_unused]] u32 v9 = static_cast<u32>(c8 + 0x0000000cu);
            writeGuestU32(c8, 0x10260278u);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
                writeGuestU32((v9 + 12u), 0x10260244u);
                [[maybe_unused]] u32 m11 = 0u;
                if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((v9 + 4u), v9);
                    writeGuestU32((v9 + 8u), 0x00000000u);
                    writeGuestU32(v9, v9);
                    m11 = v9;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c10 = 0u;
#endif
                    if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c10 + 4u), c10);
                        writeGuestU32((c10 + 8u), 0x00000000u);
                        writeGuestU32(c10, c10);
                    }
                    m11 = c10;
                }
                m16 = m11;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
                [[maybe_unused]] u32 m15 = c12;
                if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c12 + 12u), 0x10260244u);
                    [[maybe_unused]] u32 m14 = 0u;
                    if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c12 + 4u), c12);
                        writeGuestU32((c12 + 8u), 0x00000000u);
                        writeGuestU32(c12, c12);
                        m14 = c12;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c13 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c13 = 0u;
#endif
                        if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c13 + 4u), c13);
                            writeGuestU32((c13 + 8u), 0x00000000u);
                            writeGuestU32(c13, c13);
                        }
                        m14 = c13;
                    }
                    m15 = m14;
                }
                m16 = m15;
            }
            writeGuestU32((c8 + 32u), 0x00000000u);
            writeGuestU32((c8 + 28u), 0x00000000u);
            writeGuestU32((c8 + 36u), 0x00000000u);
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_0309f7e8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 20u));
    [[maybe_unused]] u32 v2 = (v1 << 2);
    [[maybe_unused]] u32 v3 = readGuestU32(v2 + v0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e5a0u, 0x000000e8u, v3, 0x00000004u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m6 = c4;
    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030bda38u, c4, a0);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper5_030a1d68(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 64u));
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 32u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bb670u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c2;
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a1c6cu, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 64u));
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 32u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bb69cu, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_030a2ce8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c888u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x0000051cu, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10260918u);
            m4 = c3;
        }
        writeGuestU32(0x1046c88cu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030a2ca8u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1046c888u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_030a3850(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c890u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000520u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x102609f8u);
            m4 = c3;
        }
        writeGuestU32(0x1046c894u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030a3810u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1046c890u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_030a5dcc(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a5c78u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c0;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 12u));
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 212u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, a1, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper5_030ac850(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000014u);
        writeGuestU32((a0 + 16u), 0x00000000u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 4u), 0x10263910u);
            writeGuestU32(v0, 0x10263a00u);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c1 + 4u), 0x10263910u);
                writeGuestU32(c1, 0x10263a00u);
            }
            m2 = c1;
        }
        writeGuestU8((a0 + 32u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 28u), 0x00000000u);
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x00000014u);
            writeGuestU32((c3 + 16u), 0x00000000u);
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
            writeGuestU8((c3 + 32u), static_cast<u8>(0x00000000u));
            writeGuestU32((c3 + 28u), 0x00000000u);
            m7 = m6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_030afcb0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030af530u, a0, 0x00000000u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000014u);
        [[maybe_unused]] u32 m8 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU32((v2 + 4u), a1);
            writeGuestU32(v2, 0x1026381cu);
            writeGuestU32((v2 + 8u), 0x00000000u);
            [[maybe_unused]] u32 v3 = readGuestU32(a1);
            [[maybe_unused]] u32 v4 = readGuestU8(0x10263a00u);
            writeGuestU8(v3, static_cast<u8>(v4));
            m8 = v2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c5 + 4u), a1);
                writeGuestU32(c5, 0x1026381cu);
                writeGuestU32((c5 + 8u), 0x00000000u);
                [[maybe_unused]] u32 v6 = readGuestU32(a1);
                [[maybe_unused]] u32 v7 = readGuestU8(0x10263a00u);
                writeGuestU8(v6, static_cast<u8>(v7));
            }
            m8 = c5;
        }
        m20 = m8;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 20u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 =
                botw::abi::call<u32>(0x030af530u, c9, 0x00000000u, v10);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = static_cast<u32>(c9 + 0x00000014u);
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                writeGuestU32((v12 + 4u), a1);
                writeGuestU32(v12, 0x1026381cu);
                writeGuestU32((v12 + 8u), 0x00000000u);
                [[maybe_unused]] u32 v13 = readGuestU32(a1);
                [[maybe_unused]] u32 v14 = readGuestU8(0x10263a00u);
                writeGuestU8(v13, static_cast<u8>(v14));
                m18 = v12;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c15 + 4u), a1);
                    writeGuestU32(c15, 0x1026381cu);
                    writeGuestU32((c15 + 8u), 0x00000000u);
                    [[maybe_unused]] u32 v16 = readGuestU32(a1);
                    [[maybe_unused]] u32 v17 = readGuestU8(0x10263a00u);
                    writeGuestU8(v16, static_cast<u8>(v17));
                }
                m18 = c15;
            }
            m19 = m18;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_030afd4c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030af530u, a0, 0x00000000u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000014u);
        [[maybe_unused]] u32 m8 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU32((v2 + 4u), a1);
            writeGuestU32(v2, 0x10263834u);
            writeGuestU32((v2 + 8u), 0x00000000u);
            [[maybe_unused]] u32 v3 = readGuestU32(a1);
            [[maybe_unused]] u32 v4 = readGuestU8(0x10263a00u);
            writeGuestU8(v3, static_cast<u8>(v4));
            m8 = v2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c5 + 4u), a1);
                writeGuestU32(c5, 0x10263834u);
                writeGuestU32((c5 + 8u), 0x00000000u);
                [[maybe_unused]] u32 v6 = readGuestU32(a1);
                [[maybe_unused]] u32 v7 = readGuestU8(0x10263a00u);
                writeGuestU8(v6, static_cast<u8>(v7));
            }
            m8 = c5;
        }
        m20 = m8;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 20u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 =
                botw::abi::call<u32>(0x030af530u, c9, 0x00000000u, v10);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = static_cast<u32>(c9 + 0x00000014u);
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                writeGuestU32((v12 + 4u), a1);
                writeGuestU32(v12, 0x10263834u);
                writeGuestU32((v12 + 8u), 0x00000000u);
                [[maybe_unused]] u32 v13 = readGuestU32(a1);
                [[maybe_unused]] u32 v14 = readGuestU8(0x10263a00u);
                writeGuestU8(v13, static_cast<u8>(v14));
                m18 = v12;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c15 + 4u), a1);
                    writeGuestU32(c15, 0x10263834u);
                    writeGuestU32((c15 + 8u), 0x00000000u);
                    [[maybe_unused]] u32 v16 = readGuestU32(a1);
                    [[maybe_unused]] u32 v17 = readGuestU8(0x10263a00u);
                    writeGuestU8(v16, static_cast<u8>(v17));
                }
                m18 = c15;
            }
            m19 = m18;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_030b0fd4(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b3e34u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) < static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = (a1 << 1);
        [[maybe_unused]] u32 v2 = (a0 + v1);
        writeGuestU16((v2 - 2u), static_cast<u16>(0x00000000u));
        [[maybe_unused]] u32 v3 = static_cast<u32>(a1 - 1u);
        return v3;
    }
    if (static_cast<s32>(c0) < static_cast<s32>(a1)) {
        return c0;
    }
    [[maybe_unused]] u32 v4 = (a1 << 1);
    [[maybe_unused]] u32 v5 = (a0 + v4);
    writeGuestU16((v5 - 2u), static_cast<u16>(0x00000000u));
    [[maybe_unused]] u32 v6 = static_cast<u32>(a1 - 1u);
    return v6;
}

[[maybe_unused]] u32 fwdHelper5_030b3f74(u32 a0, u32 a1) {
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0420e2c8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) < static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = (a0 + a1);
            [[maybe_unused]] u32 v2 = readGuestU8(0x10263a00u);
            writeGuestU8((v1 - 1u), static_cast<u8>(v2));
            if (c0 < a1) {
                return c0;
            }
            [[maybe_unused]] u32 v3 = static_cast<u32>(a1 - 1u);
            return v3;
        }
        if (c0 < a1) {
            return c0;
        }
        [[maybe_unused]] u32 v4 = (a0 + a1);
        [[maybe_unused]] u32 v5 = readGuestU8(0x10263a00u);
        writeGuestU8((v4 - 1u), static_cast<u8>(v5));
        if (c0 < a1) {
            return c0;
        }
        [[maybe_unused]] u32 v6 = static_cast<u32>(a1 - 1u);
        return v6;
    }
    return 0xffffffffu;
}

[[maybe_unused]] u32 fwdHelper5_030b6ff0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 76u), 0x1027a5dcu);
        writeGuestU32((a0 + 28u), 0x1027a614u);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8f4u);
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x030b810cu, v0, a0, a2, a3, a4, a5, a6, 0x1027a5dcu);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            [[maybe_unused]] u32 v2 = readGuestU32((v0 + 44u));
            [[maybe_unused]] u32 m4 = c1;
            if (v2 == a0) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030b815cu, v0, 0x00000000u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                m4 = c3;
            }
            m5 = m4;
        }
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030a5ab4u, v6, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_030b70fc(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b70a8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32(a0, 0x1027a5acu);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000010u);
        writeGuestU32((a0 + 4u), 0x00000000u);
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
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030b70a8u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c4 + 12u), 0x00000000u);
            writeGuestU32((c4 + 8u), 0x00000000u);
            writeGuestU32(c4, 0x1027a5acu);
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 0x00000010u);
            writeGuestU32((c4 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
                writeGuestU32(v6, 0x00000000u);
                m8 = v6;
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
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_030b89ac(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m40 = 0u;
    [[maybe_unused]] u32 m41 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32(a0, 0x1027a800u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m17 = 0u;
        [[maybe_unused]] u32 m18 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m7 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
                writeGuestU32(v0, 0x00000000u);
                [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 8u);
                writeGuestU32((v0 + 40u), 0x1027a7e0u);
                writeGuestU32((v0 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(
                    0x04211384u, v1, 0x00000020u, a2, a3, a4, a5, a6, 0x1027a800u);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                m7 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(
                    0x0308e578u, 0x0000002cu, a1, a2, a3, a4, a5, a6, 0x1027a800u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                [[maybe_unused]] u32 m6 = c3;
                if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
                    writeGuestU32(c3, 0x00000000u);
                    [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 8u);
                    writeGuestU32((c3 + 40u), 0x1027a7e0u);
                    writeGuestU32((c3 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c5 =
                        botw::abi::call<u32>(0x04211384u, v4, 0x00000020u);
#else
                    [[maybe_unused]] const u32 c5 = 0u;
#endif
                    m6 = c5;
                }
                m7 = m6;
            }
            writeGuestU32((v0 + 44u), 0x00000000u);
            writeGuestU32((v0 + 40u), 0x1027a7f0u);
            m17 = m7;
            m18 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 =
                botw::abi::call<u32>(0x0308e578u, 0x00000030u, a1, a2, a3, a4, a5, a6, 0x1027a800u);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 m16 = c8;
            if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m15 = 0u;
                if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                    writeGuestU32(c8, 0x00000000u);
                    [[maybe_unused]] u32 v9 = static_cast<u32>(c8 + 8u);
                    writeGuestU32((c8 + 40u), 0x1027a7e0u);
                    writeGuestU32((c8 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c10 =
                        botw::abi::call<u32>(0x04211384u, v9, 0x00000020u);
#else
                    [[maybe_unused]] const u32 c10 = 0u;
#endif
                    m15 = c10;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                    [[maybe_unused]] const u32 c11 = 0u;
#endif
                    [[maybe_unused]] u32 m14 = c11;
                    if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
                        writeGuestU32(c11, 0x00000000u);
                        [[maybe_unused]] u32 v12 = static_cast<u32>(c11 + 8u);
                        writeGuestU32((c11 + 40u), 0x1027a7e0u);
                        writeGuestU32((c11 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c13 =
                            botw::abi::call<u32>(0x04211384u, v12, 0x00000020u);
#else
                        [[maybe_unused]] const u32 c13 = 0u;
#endif
                        m14 = c13;
                    }
                    m15 = m14;
                }
                writeGuestU32((c8 + 44u), 0x00000000u);
                writeGuestU32((c8 + 40u), 0x1027a7f0u);
                m16 = m15;
            }
            m17 = m16;
            m18 = c8;
        }
        writeGuestU32((a0 + 64u), 0x00000000u);
        writeGuestU8((a0 + 60u), static_cast<u8>(0x00000000u));
        m40 = m17;
        m41 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x00000044u);
#else
        [[maybe_unused]] const u32 c19 = 0u;
#endif
        [[maybe_unused]] u32 m39 = c19;
        if (static_cast<s32>(c19) != static_cast<s32>(0u)) {
            writeGuestU32((c19 + 8u), 0x00000000u);
            writeGuestU32(c19, 0x1027a800u);
            [[maybe_unused]] u32 v20 = static_cast<u32>(c19 + 0x0000000cu);
            writeGuestU32((c19 + 4u), 0x00000000u);
            [[maybe_unused]] u32 m37 = 0u;
            [[maybe_unused]] u32 m38 = 0u;
            if (static_cast<s32>(v20) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m27 = 0u;
                if (static_cast<s32>(v20) != static_cast<s32>(0u)) {
                    writeGuestU32(v20, 0x00000000u);
                    [[maybe_unused]] u32 v21 = static_cast<u32>(v20 + 8u);
                    writeGuestU32((v20 + 40u), 0x1027a7e0u);
                    writeGuestU32((v20 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c22 =
                        botw::abi::call<u32>(0x04211384u, v21, 0x00000020u);
#else
                    [[maybe_unused]] const u32 c22 = 0u;
#endif
                    m27 = c22;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                    [[maybe_unused]] const u32 c23 = 0u;
#endif
                    [[maybe_unused]] u32 m26 = c23;
                    if (static_cast<s32>(c23) != static_cast<s32>(0u)) {
                        writeGuestU32(c23, 0x00000000u);
                        [[maybe_unused]] u32 v24 = static_cast<u32>(c23 + 8u);
                        writeGuestU32((c23 + 40u), 0x1027a7e0u);
                        writeGuestU32((c23 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c25 =
                            botw::abi::call<u32>(0x04211384u, v24, 0x00000020u);
#else
                        [[maybe_unused]] const u32 c25 = 0u;
#endif
                        m26 = c25;
                    }
                    m27 = m26;
                }
                writeGuestU32((v20 + 44u), 0x00000000u);
                writeGuestU32((v20 + 40u), 0x1027a7f0u);
                m37 = m27;
                m38 = v20;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
                [[maybe_unused]] const u32 c28 = 0u;
#endif
                [[maybe_unused]] u32 m36 = c28;
                if (static_cast<s32>(c28) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m35 = 0u;
                    if (static_cast<s32>(c28) != static_cast<s32>(0u)) {
                        writeGuestU32(c28, 0x00000000u);
                        [[maybe_unused]] u32 v29 = static_cast<u32>(c28 + 8u);
                        writeGuestU32((c28 + 40u), 0x1027a7e0u);
                        writeGuestU32((c28 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c30 =
                            botw::abi::call<u32>(0x04211384u, v29, 0x00000020u);
#else
                        [[maybe_unused]] const u32 c30 = 0u;
#endif
                        m35 = c30;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c31 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                        [[maybe_unused]] const u32 c31 = 0u;
#endif
                        [[maybe_unused]] u32 m34 = c31;
                        if (static_cast<s32>(c31) != static_cast<s32>(0u)) {
                            writeGuestU32(c31, 0x00000000u);
                            [[maybe_unused]] u32 v32 = static_cast<u32>(c31 + 8u);
                            writeGuestU32((c31 + 40u), 0x1027a7e0u);
                            writeGuestU32((c31 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c33 =
                                botw::abi::call<u32>(0x04211384u, v32, 0x00000020u);
#else
                            [[maybe_unused]] const u32 c33 = 0u;
#endif
                            m34 = c33;
                        }
                        m35 = m34;
                    }
                    writeGuestU32((c28 + 44u), 0x00000000u);
                    writeGuestU32((c28 + 40u), 0x1027a7f0u);
                    m36 = m35;
                }
                m37 = m36;
                m38 = c28;
            }
            writeGuestU32((c19 + 64u), 0x00000000u);
            writeGuestU8((c19 + 60u), static_cast<u8>(0x00000000u));
            m39 = m37;
        }
        m40 = m39;
        m41 = c19;
    }
    return m41;
}

[[maybe_unused]] u32 fwdHelper5_030b8a7c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m44 = 0u;
    [[maybe_unused]] u32 m45 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), a1);
        writeGuestU32(a0, 0x1027a800u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03098234u, a1);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32((a0 + 8u), c0);
        [[maybe_unused]] u32 m18 = 0u;
        [[maybe_unused]] u32 m19 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
                writeGuestU32(v1, 0x00000000u);
                [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 8u);
                writeGuestU32((v1 + 40u), 0x1027a7e0u);
                writeGuestU32((v1 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04211384u, v2, 0x00000020u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                m8 = c3;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                [[maybe_unused]] const u32 c4 = 0u;
#endif
                [[maybe_unused]] u32 m7 = c4;
                if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
                    writeGuestU32(c4, 0x00000000u);
                    [[maybe_unused]] u32 v5 = static_cast<u32>(c4 + 8u);
                    writeGuestU32((c4 + 40u), 0x1027a7e0u);
                    writeGuestU32((c4 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 =
                        botw::abi::call<u32>(0x04211384u, v5, 0x00000020u);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    m7 = c6;
                }
                m8 = m7;
            }
            writeGuestU32((v1 + 44u), 0x00000000u);
            writeGuestU32((v1 + 40u), 0x1027a7f0u);
            m18 = m8;
            m19 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 m17 = c9;
            if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m16 = 0u;
                if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
                    writeGuestU32(c9, 0x00000000u);
                    [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 8u);
                    writeGuestU32((c9 + 40u), 0x1027a7e0u);
                    writeGuestU32((c9 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c11 =
                        botw::abi::call<u32>(0x04211384u, v10, 0x00000020u);
#else
                    [[maybe_unused]] const u32 c11 = 0u;
#endif
                    m16 = c11;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                    [[maybe_unused]] const u32 c12 = 0u;
#endif
                    [[maybe_unused]] u32 m15 = c12;
                    if (static_cast<s32>(c12) != static_cast<s32>(0u)) {
                        writeGuestU32(c12, 0x00000000u);
                        [[maybe_unused]] u32 v13 = static_cast<u32>(c12 + 8u);
                        writeGuestU32((c12 + 40u), 0x1027a7e0u);
                        writeGuestU32((c12 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c14 =
                            botw::abi::call<u32>(0x04211384u, v13, 0x00000020u);
#else
                        [[maybe_unused]] const u32 c14 = 0u;
#endif
                        m15 = c14;
                    }
                    m16 = m15;
                }
                writeGuestU32((c9 + 44u), 0x00000000u);
                writeGuestU32((c9 + 40u), 0x1027a7f0u);
                m17 = m16;
            }
            m18 = m17;
            m19 = c9;
        }
        writeGuestU8((a0 + 60u), static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x03098288u, a1);
#else
        [[maybe_unused]] const u32 c20 = 0u;
#endif
        writeGuestU32((a0 + 64u), c20);
        m44 = c20;
        m45 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x00000044u);
#else
        [[maybe_unused]] const u32 c21 = 0u;
#endif
        [[maybe_unused]] u32 m43 = c21;
        if (static_cast<s32>(c21) != static_cast<s32>(0u)) {
            writeGuestU32((c21 + 4u), a1);
            writeGuestU32(c21, 0x1027a800u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03098234u, a1);
#else
            [[maybe_unused]] const u32 c22 = 0u;
#endif
            [[maybe_unused]] u32 v23 = static_cast<u32>(c21 + 0x0000000cu);
            writeGuestU32((c21 + 8u), c22);
            [[maybe_unused]] u32 m40 = 0u;
            [[maybe_unused]] u32 m41 = 0u;
            if (static_cast<s32>(v23) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m30 = 0u;
                if (static_cast<s32>(v23) != static_cast<s32>(0u)) {
                    writeGuestU32(v23, 0x00000000u);
                    [[maybe_unused]] u32 v24 = static_cast<u32>(v23 + 8u);
                    writeGuestU32((v23 + 40u), 0x1027a7e0u);
                    writeGuestU32((v23 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c25 =
                        botw::abi::call<u32>(0x04211384u, v24, 0x00000020u);
#else
                    [[maybe_unused]] const u32 c25 = 0u;
#endif
                    m30 = c25;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c26 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                    [[maybe_unused]] const u32 c26 = 0u;
#endif
                    [[maybe_unused]] u32 m29 = c26;
                    if (static_cast<s32>(c26) != static_cast<s32>(0u)) {
                        writeGuestU32(c26, 0x00000000u);
                        [[maybe_unused]] u32 v27 = static_cast<u32>(c26 + 8u);
                        writeGuestU32((c26 + 40u), 0x1027a7e0u);
                        writeGuestU32((c26 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c28 =
                            botw::abi::call<u32>(0x04211384u, v27, 0x00000020u);
#else
                        [[maybe_unused]] const u32 c28 = 0u;
#endif
                        m29 = c28;
                    }
                    m30 = m29;
                }
                writeGuestU32((v23 + 44u), 0x00000000u);
                writeGuestU32((v23 + 40u), 0x1027a7f0u);
                m40 = m30;
                m41 = v23;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c31 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
                [[maybe_unused]] const u32 c31 = 0u;
#endif
                [[maybe_unused]] u32 m39 = c31;
                if (static_cast<s32>(c31) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m38 = 0u;
                    if (static_cast<s32>(c31) != static_cast<s32>(0u)) {
                        writeGuestU32(c31, 0x00000000u);
                        [[maybe_unused]] u32 v32 = static_cast<u32>(c31 + 8u);
                        writeGuestU32((c31 + 40u), 0x1027a7e0u);
                        writeGuestU32((c31 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c33 =
                            botw::abi::call<u32>(0x04211384u, v32, 0x00000020u);
#else
                        [[maybe_unused]] const u32 c33 = 0u;
#endif
                        m38 = c33;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c34 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
                        [[maybe_unused]] const u32 c34 = 0u;
#endif
                        [[maybe_unused]] u32 m37 = c34;
                        if (static_cast<s32>(c34) != static_cast<s32>(0u)) {
                            writeGuestU32(c34, 0x00000000u);
                            [[maybe_unused]] u32 v35 = static_cast<u32>(c34 + 8u);
                            writeGuestU32((c34 + 40u), 0x1027a7e0u);
                            writeGuestU32((c34 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c36 =
                                botw::abi::call<u32>(0x04211384u, v35, 0x00000020u);
#else
                            [[maybe_unused]] const u32 c36 = 0u;
#endif
                            m37 = c36;
                        }
                        m38 = m37;
                    }
                    writeGuestU32((c31 + 44u), 0x00000000u);
                    writeGuestU32((c31 + 40u), 0x1027a7f0u);
                    m39 = m38;
                }
                m40 = m39;
                m41 = c31;
            }
            writeGuestU8((c21 + 60u), static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c42 = botw::abi::call<u32>(0x03098288u, a1);
#else
            [[maybe_unused]] const u32 c42 = 0u;
#endif
            writeGuestU32((c21 + 64u), c42);
            m43 = c42;
        }
        m44 = m43;
        m45 = c21;
    }
    return m45;
}

[[maybe_unused]] u32 fwdHelper5_030bb800(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c920u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000064u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1027ac84u);
            m4 = c3;
        }
        writeGuestU32(0x1046c924u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030bc7c4u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1046c920u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_030bc2a8(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x030dee08u, a0, 0x00000000u, 0x00007fffu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000030u);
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
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000034u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 =
                botw::abi::call<u32>(0x030dee08u, c4, 0x00000000u, 0x00007fffu);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 0x00000030u);
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
                writeGuestU32(v6, 0x00000000u);
                m8 = v6;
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
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_030bc318(u32 a0) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x00000000u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x00000000u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000004u);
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
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bc2a8u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 60u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030bc2a8u, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        writeGuestU32((a0 + 116u), 0x00000000u);
        writeGuestU32((a0 + 112u), 0x00000000u);
        m20 = c8;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000078u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m11 = 0u;
            if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
                writeGuestU32(c9, 0x00000000u);
                m11 = c9;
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
            [[maybe_unused]] u32 v12 = static_cast<u32>(c9 + 0x00000004u);
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                writeGuestU32(v12, 0x00000000u);
                m14 = v12;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c13 = 0u;
#endif
                if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c13, 0x00000000u);
                }
                m14 = c13;
            }
            [[maybe_unused]] u32 v15 = static_cast<u32>(c9 + 8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x030bc2a8u, v15);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            [[maybe_unused]] u32 v17 = static_cast<u32>(c9 + 60u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x030bc2a8u, v17);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            writeGuestU32((c9 + 116u), 0x00000000u);
            writeGuestU32((c9 + 112u), 0x00000000u);
            m19 = c18;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_030c47b4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c948u);
    [[maybe_unused]] u32 m7 = a0;
    [[maybe_unused]] u32 m8 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000020u, a0, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(c1 + 0x00000010u);
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a59d4u, v2, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((v2 + 12u), 0x1027b7a4u);
            m4 = c3;
        }
        writeGuestU32(0x1046c94cu, v2);
        [[maybe_unused]] u32 m6 = m4;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030c4938u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1046c948u, c1);
        m7 = m6;
        m8 = c1;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_030c5d60(u32 a0) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32(a0, 0x1027b8bcu);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000024u);
        writeGuestU32((a0 + 24u), 0x00000000u);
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
        writeGuestU32((a0 + 52u), 0x00000000u);
        writeGuestU8((a0 + 59u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 48u), 0x00000004u);
        writeGuestU8((a0 + 56u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 58u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 57u), static_cast<u8>(0x00000000u));
        m20 = m7;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            writeGuestU32((c9 + 20u), 0x00000000u);
            writeGuestU32(c9, 0x1027b8bcu);
            writeGuestU32((c9 + 28u), 0x00000000u);
            writeGuestU32((c9 + 32u), 0x00000000u);
            [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 0x00000024u);
            writeGuestU32((c9 + 24u), 0x00000000u);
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
            writeGuestU32((c9 + 52u), 0x00000000u);
            writeGuestU8((c9 + 59u), static_cast<u8>(0x00000000u));
            writeGuestU32((c9 + 48u), 0x00000004u);
            writeGuestU8((c9 + 56u), static_cast<u8>(0x00000000u));
            writeGuestU8((c9 + 58u), static_cast<u8>(0x00000000u));
            writeGuestU8((c9 + 57u), static_cast<u8>(0x00000000u));
            m19 = m17;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_030c5e30(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c954u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x0000003cu, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1027b8acu);
            m4 = c3;
        }
        writeGuestU32(0x1046c958u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030c5d60u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1046c954u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_030c8b30(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m2 = a0;
    [[maybe_unused]] u32 m3 = a2;
    if (static_cast<s32>(a2) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030aa1acu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
        m3 = c1;
    }
    [[maybe_unused]] u32 m8 = m2;
    [[maybe_unused]] u32 m9 = a1;
    if (static_cast<s32>(a1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = readGuestU32((m3 + 12u));
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 132u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v5, m3, 0x00000040u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = static_cast<u32>(c6 - 64u);
        m8 = c6;
        m9 = v7;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e5b4u, m9, m3, 0x00000040u);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
    writeGuestU32((a0 + 72u), c10);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03c2932cu, a0, c10, m9);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030c8a98u, a0);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
    return c12;
}

[[maybe_unused]] u32 fwdHelper5_030c9184(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 464u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1048a8dcu);
        [[maybe_unused]] u32 m4 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
            writeGuestU32(0x1048a8dcu, 0x00000001u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x03c1d184u, 0x10485740u, a1, a2, a3, a4, a5, v1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0420ce6cu, 0x1046c974u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
        }
        [[maybe_unused]] u32 v5 = readGuestU32(0x10485748u);
        [[maybe_unused]] u32 m8 = 0u;
        if (v5 > 0x0002u) {
            m8 = 0x00000004u;
        } else {
            [[maybe_unused]] u32 v6 = static_cast<u32>(v5 + 0x10280000u);
            [[maybe_unused]] u32 v7 = readGuestU8((v6 - 16772u));
            m8 = v7;
        }
        return m8;
    }
    return 0x00000004u;
}

[[maybe_unused]] u32 fwdHelper5_030cbe8c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m12 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU8((a0 + 56u));
        writeGuestU32((a0 + 12u), 0x1027c140u);
        [[maybe_unused]] u32 m7 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 28u));
            [[maybe_unused]] u32 m6 = a0;
            if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 16u);
                writeGuestU32((a0 + 28u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 =
                    botw::abi::call<u32>(0x0308e808u, v2, a1, a2, a3, a4, a5, a6, 0x1027c140u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                [[maybe_unused]] u32 v4 = readGuestU32((v1 + 8u));
                [[maybe_unused]] u32 v5 = static_cast<u32>(v4 - 1u);
                writeGuestU32((v1 + 8u), v5);
                m6 = c3;
            }
            writeGuestU8((a0 + 56u), static_cast<u8>(0x00000000u));
            m7 = m6;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030a5ab4u, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_030cc104(u32 a0) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU32((a0 + 48u), 0x1027c4f4u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000014u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00004000u);
        writeGuestU32(a0, 0x00000000u);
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
            writeGuestU32((v0 + 16u), 0x00000000u);
            writeGuestU32((v0 + 12u), 0x00000000u);
            writeGuestU32((v0 + 20u), 0x00000000u);
            m7 = m2;
            m8 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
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
                writeGuestU32((c3 + 16u), 0x00000000u);
                writeGuestU32((c3 + 12u), 0x00000000u);
                writeGuestU32((c3 + 20u), 0x00000000u);
                m6 = m5;
            }
            m7 = m6;
            m8 = c3;
        }
        writeGuestU32((a0 + 44u), 0x00000000u);
        m20 = m7;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000034u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            writeGuestU32((c9 + 4u), 0x00000000u);
            writeGuestU32((c9 + 48u), 0x1027c4f4u);
            [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 0x00000014u);
            writeGuestU32((c9 + 12u), 0x00000000u);
            writeGuestU32((c9 + 16u), 0x00004000u);
            writeGuestU32(c9, 0x00000000u);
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
                writeGuestU32((v10 + 16u), 0x00000000u);
                writeGuestU32((v10 + 12u), 0x00000000u);
                writeGuestU32((v10 + 20u), 0x00000000u);
                m17 = m12;
                m18 = v10;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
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
                    writeGuestU32((c13 + 16u), 0x00000000u);
                    writeGuestU32((c13 + 12u), 0x00000000u);
                    writeGuestU32((c13 + 20u), 0x00000000u);
                    m16 = m15;
                }
                m17 = m16;
                m18 = c13;
            }
            writeGuestU32((c9 + 44u), 0x00000000u);
            m19 = m17;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_030cc1c8(u32 a0) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030cc1c8u, v0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 m5 = v3;
        if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030cc1c8u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308ececu, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 136u));
        [[maybe_unused]] u32 v8 = readGuestU32((v7 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(v8, a0, 0x00000003u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        m10 = c9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper5_030d103c(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m2 = a0;
    [[maybe_unused]] u32 m3 = a1;
    if (static_cast<s32>(a1) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030aa1acu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
        m3 = c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e5a0u, 0x00000034u, m3, 0x00000004u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m6 = c4;
    if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030cc104u, c4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    writeGuestU32((m6 + 16u), a3);
    if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 =
            botw::abi::call<u32>(0x0308e5a0u, 0x0000008cu, m3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c7;
        [[maybe_unused]] u32 m10 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030d3cc4u, c7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
            m10 = c8;
        }
        writeGuestU32(m6, m9);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x030cdd90u, m6, m3);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        writeGuestU32((m6 + 44u), m3);
        return m6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030d0cb4u, m6, a0, m3, a2);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
    [[maybe_unused]] u32 v13 = readGuestU32(m6);
    if (static_cast<s32>(v13) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((m6 + 44u), m3);
        return m6;
    }
    [[maybe_unused]] u32 v14 = readGuestU32((m6 + 48u));
    [[maybe_unused]] u32 v15 = readGuestU32((v14 + 12u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(v15, m6, 0x00000003u);
#else
    [[maybe_unused]] const u32 c16 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_030d8244(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c9ecu);
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(v0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = readGuestU32(0x1046c9e8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030d81d0u, v3, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper5_030d8f08(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x1054a4ecu);
        writeGuestU32(a0, v0);
        [[maybe_unused]] u32 v1 = readGuestU32(0x1054a4f0u);
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000008u);
        writeGuestU32((a0 + 4u), v1);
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
        m12 = m4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v6 = readGuestU32(0x1054a4ecu);
            writeGuestU32(c5, v6);
            [[maybe_unused]] u32 v7 = readGuestU32(0x1054a4f0u);
            [[maybe_unused]] u32 v8 = static_cast<u32>(c5 + 0x00000008u);
            writeGuestU32((c5 + 4u), v7);
            [[maybe_unused]] u32 m10 = 0u;
            if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
                writeGuestU32(v8, 0x00000000u);
                m10 = v8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c9, 0x00000000u);
                }
                m10 = c9;
            }
            m11 = m10;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_030db658(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m30 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000190u);
        writeGuestU32((a0 + 32u), 0x1027cd64u);
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 480u), 0x1027cb9cu);
            [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 400u);
            writeGuestU32((a0 + 440u), 0x1027cbbcu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0309f8ccu, v1, a1, a2, a3, v0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 428u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a5ab4u, v3, 0x00000000u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x0000013cu);
        [[maybe_unused]] u32 m11 = m5;
        if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 396u), 0x1027cb9cu);
            [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 316u);
            writeGuestU32((a0 + 356u), 0x1027cbbcu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0309f8ccu, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 344u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030a5ab4u, v9, 0x00000000u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
        }
        [[maybe_unused]] u32 v12 = static_cast<u32>(a0 + 0x00000100u);
        [[maybe_unused]] u32 m24 = m11;
        [[maybe_unused]] u32 m25 = 0x1027cbbcu;
        if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v13 = readGuestU8((a0 + 312u));
            writeGuestU32((a0 + 268u), 0x1027cbfcu);
            [[maybe_unused]] u32 m20 = m11;
            [[maybe_unused]] u32 m21 = 0x1027cbbcu;
            if (static_cast<s32>(v13) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v14 = readGuestU32((a0 + 284u));
                [[maybe_unused]] u32 m19 = m11;
                if (static_cast<s32>(v14) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 272u);
                    writeGuestU32((a0 + 284u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e808u, v15);
#else
                    [[maybe_unused]] const u32 c16 = 0u;
#endif
                    [[maybe_unused]] u32 v17 = readGuestU32((v14 + 8u));
                    [[maybe_unused]] u32 v18 = static_cast<u32>(v17 - 1u);
                    writeGuestU32((v14 + 8u), v18);
                    m19 = c16;
                }
                writeGuestU8((a0 + 312u), static_cast<u8>(0x00000000u));
                m20 = m19;
                m21 = v14;
            }
            [[maybe_unused]] u32 v22 = static_cast<u32>(a0 + 256u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x030a5ab4u, v22, 0x00000000u);
#else
            [[maybe_unused]] const u32 c23 = 0u;
#endif
            m24 = c23;
            m25 = m21;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c26 = botw::abi::call<u32>(0x030a05e8u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c26 = 0u;
#endif
        [[maybe_unused]] u32 v27 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m29 = c26;
        if (static_cast<s32>(v27) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c28 = 0u;
#endif
            m29 = c28;
        }
        m30 = m29;
    }
    return m30;
}

[[maybe_unused]] u32 fwdHelper5_030dd140(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0x1027cffcu);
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
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 =
            botw::abi::call<u32>(0x0420cbd8u, v3, 0x00000003u, 0x0000003cu, 0x030dd268u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m12 = c4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x000000bcu);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v6 = static_cast<u32>(c5 + 0x00000004u);
            writeGuestU32(c5, 0x1027cffcu);
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
                writeGuestU32(v6, 0x00000000u);
                m8 = v6;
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
            [[maybe_unused]] u32 v9 = static_cast<u32>(c5 + 8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 =
                botw::abi::call<u32>(0x0420cbd8u, v9, 0x00000003u, 0x0000003cu, 0x030dd268u);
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

[[maybe_unused]] u32 fwdHelper5_030df404(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030defd8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000070u);
        writeGuestU32(a0, 0x1027d230u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32((v1 + 4u), 0x00000000u);
            writeGuestU32(v1, 0x00000000u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c2 + 4u), 0x00000000u);
                writeGuestU32(c2, 0x00000000u);
            }
            m3 = c2;
        }
        writeGuestU32((a0 + 120u), 0x00000000u);
        writeGuestU32((a0 + 124u), 0x00000000u);
        writeGuestU32((a0 + 104u), 0x00000000u);
        writeGuestU8((a0 + 128u), static_cast<u8>(0x00000000u));
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000084u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030defd8u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 0x00000070u);
            writeGuestU32(c4, 0x1027d230u);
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
            writeGuestU32((c4 + 120u), 0x00000000u);
            writeGuestU32((c4 + 124u), 0x00000000u);
            writeGuestU32((c4 + 104u), 0x00000000u);
            writeGuestU8((c4 + 128u), static_cast<u8>(0x00000000u));
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_030df590(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 116u));
    [[maybe_unused]] u32 m8 = a6;
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 112u));
        [[maybe_unused]] u32 v2 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a9eb8u, v2, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((c3 + 12u));
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 60u));
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 116u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, c3, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        writeGuestU32((a0 + 112u), 0x00000000u);
        writeGuestU32((a0 + 116u), 0x00000000u);
        m8 = 0x00000000u;
        m9 = c7;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_030dfbcc(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 176u));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 208u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030deb2cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 12u));
        writeGuestU32((a0 + 156u), 0x00000001u);
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 28u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, a0, a1, 0x00000001u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper5_030dffc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a1 + 4u));
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        m8 = a0;
        m9 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 v1 = readGuestU32(0x10485cd8u);
        [[maybe_unused]] u32 m2 = a6;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
            writeGuestU32(0x10485cd8u, 0x00000001u);
            writeGuestU32(0x10485cdcu, 0x1027d3b0u);
            m2 = 0x1027d3b0u;
        }
        [[maybe_unused]] u32 v3 = readGuestU32((v0 + 232u));
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(v4, v0, 0x10485cdcu, a2, a3, a4, a5, m2, v3);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(c5) == static_cast<s32>(0x00000000u)) {
            m7 = 0x00000000u;
        } else {
            [[maybe_unused]] u32 m6 = v0;
            if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
                m6 = 0x00000000u;
            }
            m7 = m6;
        }
        m8 = c5;
        m9 = m7;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x031f9dc0u, a0, m9);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
    return c10;
}

[[maybe_unused]] u32 fwdHelper5_030e0270(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        m8 = a0;
        m9 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 v1 = readGuestU32(0x10485cd8u);
        [[maybe_unused]] u32 m2 = v1;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
            writeGuestU32(0x10485cd8u, 0x00000001u);
            writeGuestU32(0x10485cdcu, 0x1027d3b0u);
            m2 = 0x1027d3b0u;
        }
        [[maybe_unused]] u32 v3 = readGuestU32((v0 + 232u));
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(v4, v0, 0x10485cdcu, a2, a3, a4, a5, 0x10485cd8u, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(c5) == static_cast<s32>(0x00000000u)) {
            m7 = 0x00000000u;
        } else {
            [[maybe_unused]] u32 m6 = v0;
            if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
                m6 = 0x00000000u;
            }
            m7 = m6;
        }
        m8 = c5;
        m9 = m7;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03397658u, m9);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
    return c10;
}

[[maybe_unused]] u32 fwdHelper5_03c91c18(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c91bf8u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x105b8894u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m7 = c2;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c91c08u, c0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m6 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(0x105b8894u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, a0);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03c9405c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 104u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((v0 + 371u));
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v1)));
        return v2;
    }
    return 0xffffffffu;
}

[[maybe_unused]] u32 fwdHelper5_03c9407c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 104u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((v0 + 375u));
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v1)));
        return v2;
    }
    return 0xffffffffu;
}

[[maybe_unused]] u32 fwdHelper5_03c96578(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 96u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c936dcu, 0x00000001u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = (c1 << 2);
    [[maybe_unused]] u32 v3 = readGuestU32(v2 + v0);
    if (static_cast<s32>(v3) == static_cast<s32>(0x00000000u)) {
        return 0xffffffffu;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c936dcu, 0x00000001u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 v5 = (c4 << 2);
    [[maybe_unused]] u32 v6 = readGuestU32(v5 + v0);
    [[maybe_unused]] u32 v7 = readGuestU32((v6 + 96u));
    return v7;
}

[[maybe_unused]] u32 fwdHelper5_03c98cf4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 64u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c9367cu, a1, 0x00000000u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m7 = 0x00000000u;
    [[maybe_unused]] u32 m8 = 0x00000000u;
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 68u));
        [[maybe_unused]] u32 v3 = (a1 << 3);
        [[maybe_unused]] u32 v4 = (v2 + v3);
        [[maybe_unused]] u32 v5 = readGuestU32(v2 + v3);
        [[maybe_unused]] u32 v6 = readGuestU32((v4 + 4u));
        m7 = v5;
        m8 = v6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03c98d74(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 64u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c9367cu, a1, 0x00000000u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m7 = 0x00000000u;
    [[maybe_unused]] u32 m8 = 0x00000000u;
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 72u));
        [[maybe_unused]] u32 v3 = (a1 << 3);
        [[maybe_unused]] u32 v4 = (v2 + v3);
        [[maybe_unused]] u32 v5 = readGuestU32(v2 + v3);
        [[maybe_unused]] u32 v6 = readGuestU32((v4 + 4u));
        m7 = v5;
        m8 = v6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03c9a0f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a3) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c98020u, v0, a1, a3, a4);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32(a0);
        [[maybe_unused]] u32 v3 = readGuestU8((v2 + 1080u));
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
            writeGuestU8((v2 + 1080u), static_cast<u8>(0x00000000u));
            m4 = 0x001e8489u;
        }
        m13 = m4;
    } else {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 4u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03c98460u, v5, a2, a3, a4);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m12 = c6;
        if (static_cast<s32>(c6) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v7 = readGuestU32((a0 + 4u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03c98020u, v7, a1, a3, a4);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = readGuestU32(a0);
            [[maybe_unused]] u32 v10 = readGuestU8((v9 + 1080u));
            [[maybe_unused]] u32 m11 = c8;
            if (static_cast<s32>(v10) != static_cast<s32>(0x00000000u)) {
                writeGuestU8((v9 + 1080u), static_cast<u8>(0x00000000u));
                m11 = 0x001e8489u;
            }
            m12 = m11;
        }
        m13 = m12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_03c9b10c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 88u));
    [[maybe_unused]] u32 m7 = 0u;
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (v0 == 0x6d703461u) {
        m7 = 0x00000010u;
        m8 = a7;
        m9 = v0;
    } else {
        [[maybe_unused]] u32 m5 = 0u;
        [[maybe_unused]] u32 m6 = 0u;
        if (v0 != 0x73616d72u) {
            [[maybe_unused]] u32 m3 = 0x00000000u;
            [[maybe_unused]] u32 m4 = v0;
            if (v0 == 0x756c6177u) {
                [[maybe_unused]] u32 v1 = readGuestU32((a0 + 116u));
                [[maybe_unused]] u32 v2 = readGuestU16((v1 + 78u));
                m3 = v2;
                m4 = v1;
            }
            m5 = m3;
            m6 = m4;
        } else {
            m5 = 0x00000010u;
            m6 = v0;
        }
        m7 = m5;
        m8 = 0x73616d72u;
        m9 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03c9b5bc(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 88u));
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (v0 == 0x6d703461u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 104u));
        [[maybe_unused]] u32 v2 = readGuestU8((v1 + 352u));
        m3 = v2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper5_03c9fbe4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 76u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x0000ffffu;
    }
    [[maybe_unused]] u32 v1 = readGuestU16((v0 + 64u));
    return v1;
}

[[maybe_unused]] u32 fwdHelper5_03c9fc04(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 84u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x0000ffffu;
    }
    [[maybe_unused]] u32 v1 = readGuestU16((v0 + 64u));
    return v1;
}

[[maybe_unused]] u32 fwdHelper5_03ca2ea8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a1 + 40u));
        [[maybe_unused]] u32 v1 = readGuestU32((v0 + 100u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a1, a2, a3, a4);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c2;
        if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 1040u), a1);
            m3 = 0xffffffdeu;
        }
        return m3;
    }
    return 0xff676984u;
}

[[maybe_unused]] u32 fwdHelper5_03ca5210(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 48u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((v0 + 20u));
        writeGuestU32((a0 + 2456u), v1);
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_03ca8710(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 64u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c9367cu, a1, 0x00000000u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m7 = 0x00000000u;
    [[maybe_unused]] u32 m8 = 0x00000000u;
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 68u));
        [[maybe_unused]] u32 v3 = (a1 << 3);
        [[maybe_unused]] u32 v4 = (v2 + v3);
        [[maybe_unused]] u32 v5 = readGuestU32(v2 + v3);
        [[maybe_unused]] u32 v6 = readGuestU32((v4 + 4u));
        m7 = v5;
        m8 = v6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03ca8790(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 64u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c9367cu, a1, 0x00000000u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m7 = 0x00000000u;
    [[maybe_unused]] u32 m8 = 0x00000000u;
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 72u));
        [[maybe_unused]] u32 v3 = (a1 << 3);
        [[maybe_unused]] u32 v4 = (v2 + v3);
        [[maybe_unused]] u32 v5 = readGuestU32(v2 + v3);
        [[maybe_unused]] u32 v6 = readGuestU32((v4 + 4u));
        m7 = v5;
        m8 = v6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03ca9b64(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 72u));
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 24u));
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ca9a98u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = a2;
        if (static_cast<s32>(c2) != static_cast<s32>(static_cast<u32>(-1))) {
            [[maybe_unused]] u32 m4 = a2;
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m3 = a2;
                if (c2 < a2) {
                    m3 = c2;
                }
                m4 = m3;
            }
            m5 = m4;
        }
        m10 = c2;
        m11 = m5;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ca9a34u, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m9 = a2;
        if (static_cast<s32>(c6) != static_cast<s32>(static_cast<u32>(-1))) {
            [[maybe_unused]] u32 m8 = a2;
            if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m7 = a2;
                if (c6 < a2) {
                    m7 = c6;
                }
                m8 = m7;
            }
            m9 = m8;
        }
        m10 = c6;
        m11 = m9;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_03caf978(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 48u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((v0 + 8u));
        writeGuestU32((a0 + 72u), v1);
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_03cafd00(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c936dcu, a1);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = (c1 << 3);
    [[maybe_unused]] u32 v3 = readGuestU32(v2 + v0);
    [[maybe_unused]] u32 m8 = c1;
    [[maybe_unused]] u32 m9 = 0xffffffffu;
    if (v3 == a2) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c936dcu, a1);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = (c4 << 3);
        [[maybe_unused]] u32 v6 = (v0 + v5);
        [[maybe_unused]] u32 v7 = readGuestU32((v6 + 4u));
        m8 = c4;
        m9 = v7;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03cbe7f8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 56u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c9369cu, a1, 0x00000000u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 72u));
        return v2;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 52u));
    [[maybe_unused]] u32 v4 = (v3 & 0x00000200u);
    if (static_cast<s32>(v4) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 72u));
        return v5;
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 84u));
    [[maybe_unused]] u32 v7 = (a1 << 4);
    [[maybe_unused]] u32 v8 = (v6 + v7);
    [[maybe_unused]] u32 v9 = readGuestU32((v8 + 4u));
    return v9;
}

} // namespace

BOTW_EXPORT(0x03079b80, &fwdHelper5_03079b80);
BOTW_EXPORT(0x0307a22c, &fwdHelper5_0307a22c);
BOTW_EXPORT(0x03082d88, &fwdHelper5_03082d88);
BOTW_EXPORT(0x030852c8, &fwdHelper5_030852c8);
BOTW_EXPORT(0x03088a48, &fwdHelper5_03088a48);
BOTW_EXPORT(0x03088a90, &fwdHelper5_03088a90);
BOTW_EXPORT(0x0308f3f0, &fwdHelper5_0308f3f0);
BOTW_EXPORT(0x030913ec, &fwdHelper5_030913ec);
BOTW_EXPORT(0x03099488, &fwdHelper5_03099488);
BOTW_EXPORT(0x0309cf88, &fwdHelper5_0309cf88);
BOTW_EXPORT(0x0309ec00, &fwdHelper5_0309ec00);
BOTW_EXPORT(0x0309f7e8, &fwdHelper5_0309f7e8);
BOTW_EXPORT(0x030a1d68, &fwdHelper5_030a1d68);
BOTW_EXPORT(0x030a2ce8, &fwdHelper5_030a2ce8);
BOTW_EXPORT(0x030a3850, &fwdHelper5_030a3850);
BOTW_EXPORT(0x030a5dcc, &fwdHelper5_030a5dcc);
BOTW_EXPORT(0x030ac850, &fwdHelper5_030ac850);
BOTW_EXPORT(0x030afcb0, &fwdHelper5_030afcb0);
BOTW_EXPORT(0x030afd4c, &fwdHelper5_030afd4c);
BOTW_EXPORT(0x030b0fd4, &fwdHelper5_030b0fd4);
BOTW_EXPORT(0x030b3f74, &fwdHelper5_030b3f74);
BOTW_EXPORT(0x030b6ff0, &fwdHelper5_030b6ff0);
BOTW_EXPORT(0x030b70fc, &fwdHelper5_030b70fc);
BOTW_EXPORT(0x030b89ac, &fwdHelper5_030b89ac);
BOTW_EXPORT(0x030b8a7c, &fwdHelper5_030b8a7c);
BOTW_EXPORT(0x030bb800, &fwdHelper5_030bb800);
BOTW_EXPORT(0x030bc2a8, &fwdHelper5_030bc2a8);
BOTW_EXPORT(0x030bc318, &fwdHelper5_030bc318);
BOTW_EXPORT(0x030c47b4, &fwdHelper5_030c47b4);
BOTW_EXPORT(0x030c5d60, &fwdHelper5_030c5d60);
BOTW_EXPORT(0x030c5e30, &fwdHelper5_030c5e30);
BOTW_EXPORT(0x030c8b30, &fwdHelper5_030c8b30);
BOTW_EXPORT(0x030c9184, &fwdHelper5_030c9184);
BOTW_EXPORT(0x030cbe8c, &fwdHelper5_030cbe8c);
BOTW_EXPORT(0x030cc104, &fwdHelper5_030cc104);
BOTW_EXPORT(0x030cc1c8, &fwdHelper5_030cc1c8);
BOTW_EXPORT(0x030d103c, &fwdHelper5_030d103c);
BOTW_EXPORT(0x030d8244, &fwdHelper5_030d8244);
BOTW_EXPORT(0x030d8f08, &fwdHelper5_030d8f08);
BOTW_EXPORT(0x030db658, &fwdHelper5_030db658);
BOTW_EXPORT(0x030dd140, &fwdHelper5_030dd140);
BOTW_EXPORT(0x030df404, &fwdHelper5_030df404);
BOTW_EXPORT(0x030df590, &fwdHelper5_030df590);
BOTW_EXPORT(0x030dfbcc, &fwdHelper5_030dfbcc);
BOTW_EXPORT(0x030dffc0, &fwdHelper5_030dffc0);
BOTW_EXPORT(0x030e0270, &fwdHelper5_030e0270);
BOTW_EXPORT(0x03c91c18, &fwdHelper5_03c91c18);
BOTW_EXPORT(0x03c9405c, &fwdHelper5_03c9405c);
BOTW_EXPORT(0x03c9407c, &fwdHelper5_03c9407c);
BOTW_EXPORT(0x03c96578, &fwdHelper5_03c96578);
BOTW_EXPORT(0x03c98cf4, &fwdHelper5_03c98cf4);
BOTW_EXPORT(0x03c98d74, &fwdHelper5_03c98d74);
BOTW_EXPORT(0x03c9a0f8, &fwdHelper5_03c9a0f8);
BOTW_EXPORT(0x03c9b10c, &fwdHelper5_03c9b10c);
BOTW_EXPORT(0x03c9b5bc, &fwdHelper5_03c9b5bc);
BOTW_EXPORT(0x03c9fbe4, &fwdHelper5_03c9fbe4);
BOTW_EXPORT(0x03c9fc04, &fwdHelper5_03c9fc04);
BOTW_EXPORT(0x03ca2ea8, &fwdHelper5_03ca2ea8);
BOTW_EXPORT(0x03ca5210, &fwdHelper5_03ca5210);
BOTW_EXPORT(0x03ca8710, &fwdHelper5_03ca8710);
BOTW_EXPORT(0x03ca8790, &fwdHelper5_03ca8790);
BOTW_EXPORT(0x03ca9b64, &fwdHelper5_03ca9b64);
BOTW_EXPORT(0x03caf978, &fwdHelper5_03caf978);
BOTW_EXPORT(0x03cafd00, &fwdHelper5_03cafd00);
BOTW_EXPORT(0x03cbe7f8, &fwdHelper5_03cbe7f8);
