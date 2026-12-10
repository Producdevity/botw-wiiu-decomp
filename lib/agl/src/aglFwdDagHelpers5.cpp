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

[[maybe_unused]] u32 fwdHelper5_03a53784(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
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
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x00000004u);
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
                writeGuestU32(v4, 0x00000000u);
                m6 = v4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c5, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_03a53d28(u32 a0) {
    [[maybe_unused]] u32 m32 = 0u;
    [[maybe_unused]] u32 m33 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 20u);
        writeGuestU32(a0, 0x1035eef4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb49cu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000050u);
        [[maybe_unused]] u32 m9 = 0u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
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
            m9 = m4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 m8 = c5;
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m7 = 0u;
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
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
                m8 = m7;
            }
            m9 = m8;
        }
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 0x00000060u);
        writeGuestU32((a0 + 92u), 0x00000004u);
        [[maybe_unused]] u32 m12 = 0u;
        if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
            writeGuestU8(v10, static_cast<u8>(0x00000000u));
            m12 = v10;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c11, static_cast<u8>(0x00000000u));
            }
            m12 = c11;
        }
        [[maybe_unused]] u32 v13 = readGuestU8((a0 + 96u));
        [[maybe_unused]] u32 v14 = (v13 | 0x0003u);
        writeGuestU8((a0 + 96u), static_cast<u8>(v14));
        m32 = m12;
        m33 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000064u);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m31 = c15;
        if (static_cast<s32>(c15) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v16 = static_cast<u32>(c15 + 20u);
            writeGuestU32(c15, 0x1035eef4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x030bb49cu, v16);
#else
            [[maybe_unused]] const u32 c17 = 0u;
#endif
            [[maybe_unused]] u32 v18 = static_cast<u32>(c15 + 0x00000050u);
            [[maybe_unused]] u32 m25 = 0u;
            if (static_cast<s32>(v18) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m20 = 0u;
                if (static_cast<s32>(v18) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((v18 + 4u), 0x00000000u);
                    writeGuestU32(v18, 0x00000000u);
                    writeGuestU32((v18 + 8u), 0x00000000u);
                    m20 = v18;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c19 = 0u;
#endif
                    if (static_cast<s32>(c19) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c19 + 4u), 0x00000000u);
                        writeGuestU32(c19, 0x00000000u);
                        writeGuestU32((c19 + 8u), 0x00000000u);
                    }
                    m20 = c19;
                }
                m25 = m20;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                [[maybe_unused]] u32 m24 = c21;
                if (static_cast<s32>(c21) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m23 = 0u;
                    if (static_cast<s32>(c21) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c21 + 4u), 0x00000000u);
                        writeGuestU32(c21, 0x00000000u);
                        writeGuestU32((c21 + 8u), 0x00000000u);
                        m23 = c21;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c22 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c22 = 0u;
#endif
                        if (static_cast<s32>(c22) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c22 + 4u), 0x00000000u);
                            writeGuestU32(c22, 0x00000000u);
                            writeGuestU32((c22 + 8u), 0x00000000u);
                        }
                        m23 = c22;
                    }
                    m24 = m23;
                }
                m25 = m24;
            }
            [[maybe_unused]] u32 v26 = static_cast<u32>(c15 + 0x00000060u);
            writeGuestU32((c15 + 92u), 0x00000004u);
            [[maybe_unused]] u32 m28 = 0u;
            if (static_cast<s32>(v26) != static_cast<s32>(0u)) {
                writeGuestU8(v26, static_cast<u8>(0x00000000u));
                m28 = v26;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c27 = 0u;
#endif
                if (static_cast<s32>(c27) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c27, static_cast<u8>(0x00000000u));
                }
                m28 = c27;
            }
            [[maybe_unused]] u32 v29 = readGuestU8((c15 + 96u));
            [[maybe_unused]] u32 v30 = (v29 | 0x0003u);
            writeGuestU8((c15 + 96u), static_cast<u8>(v30));
            m31 = m28;
        }
        m32 = m31;
        m33 = c15;
    }
    return m33;
}

[[maybe_unused]] u32 fwdHelper5_03a53df4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e658u);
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
            writeGuestU32((v2 + 12u), 0x1035eee4u);
            m4 = c3;
        }
        writeGuestU32(0x1047e65cu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a53d28u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e658u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a54ab8(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a54874u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 28u);
        writeGuestU32(a0, 0x1035f02cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0420cbd8u, v1, 0x00000004u, 0x00000010u, 0x03a79094u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 108u), 0x00000000u);
        writeGuestU32((a0 + 112u), 0x00000000u);
        writeGuestU32((a0 + 100u), 0x00000000u);
        writeGuestU32((a0 + 92u), 0x00000000u);
        writeGuestU32((a0 + 96u), 0x00000000u);
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 116u);
        writeGuestU32((a0 + 104u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030bb49cu, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        writeGuestU32((a0 + 184u), 0x00000000u);
        writeGuestU8((a0 + 176u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 196u), 0xffffffffu);
        writeGuestU32((a0 + 188u), 0x00000000u);
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x000000c8u);
        writeGuestU32((a0 + 180u), 0x00000000u);
        writeGuestU8((a0 + 177u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 192u), 0x00000000u);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            writeGuestU32(v5, 0x00000033u);
            m7 = v5;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c6, 0x00000033u);
            }
            m7 = c6;
        }
        m18 = m7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x000000ccu);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a54874u, c8);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 v10 = static_cast<u32>(c8 + 28u);
            writeGuestU32(c8, 0x1035f02cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 =
                botw::abi::call<u32>(0x0420cbd8u, v10, 0x00000004u, 0x00000010u, 0x03a79094u);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            writeGuestU32((c8 + 108u), 0x00000000u);
            writeGuestU32((c8 + 112u), 0x00000000u);
            writeGuestU32((c8 + 100u), 0x00000000u);
            writeGuestU32((c8 + 92u), 0x00000000u);
            writeGuestU32((c8 + 96u), 0x00000000u);
            [[maybe_unused]] u32 v12 = static_cast<u32>(c8 + 116u);
            writeGuestU32((c8 + 104u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x030bb49cu, v12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            writeGuestU32((c8 + 184u), 0x00000000u);
            writeGuestU8((c8 + 176u), static_cast<u8>(0x00000000u));
            writeGuestU32((c8 + 196u), 0xffffffffu);
            writeGuestU32((c8 + 188u), 0x00000000u);
            [[maybe_unused]] u32 v14 = static_cast<u32>(c8 + 0x000000c8u);
            writeGuestU32((c8 + 180u), 0x00000000u);
            writeGuestU8((c8 + 177u), static_cast<u8>(0x00000001u));
            writeGuestU32((c8 + 192u), 0x00000000u);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                writeGuestU32(v14, 0x00000033u);
                m16 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c15, 0x00000033u);
                }
                m16 = c15;
            }
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03a54b94(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047e660u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x000000ccu, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1035ef54u);
            m4 = c3;
        }
        writeGuestU32(0x1047e664u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a54ab8u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047e660u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03a5c0a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m30 = 0u;
    [[maybe_unused]] u32 m31 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000000cu);
        writeGuestU32((a0 + 8u), 0x1035f3c4u);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = readGuestU32(0x1027b338u);
            writeGuestU32(v1, v2);
            writeGuestU32((v1 + 4u), v2);
            writeGuestU32((v1 + 8u), v2);
            [[maybe_unused]] u32 v3 = readGuestU32(0x1027b334u);
            writeGuestU32((v1 + 12u), v3);
            m7 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v5 = readGuestU32(0x1027b338u);
                writeGuestU32(c4, v5);
                writeGuestU32((c4 + 4u), v5);
                writeGuestU32((c4 + 8u), v5);
                [[maybe_unused]] u32 v6 = readGuestU32(0x1027b334u);
                writeGuestU32((c4 + 12u), v6);
            }
            m7 = c4;
        }
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, 0x1035f063u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03acfdfcu, a0, a2, a3, v8);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 v10 = readGuestU32(a1);
        writeGuestU32((a0 + 12u), v10);
        [[maybe_unused]] u32 v11 = readGuestU32((a1 + 4u));
        writeGuestU32((a0 + 16u), v11);
        [[maybe_unused]] u32 v12 = readGuestU32((a1 + 8u));
        writeGuestU32((a0 + 20u), v12);
        [[maybe_unused]] u32 v13 = readGuestU32((a1 + 12u));
        writeGuestU32((a0 + 24u), v13);
        m30 = c9;
        m31 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 m29 = c14;
        if (static_cast<s32>(c14) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03acfe58u, c14);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            [[maybe_unused]] u32 v16 = static_cast<u32>(c14 + 0x0000000cu);
            writeGuestU32((c14 + 8u), 0x1035f3c4u);
            [[maybe_unused]] u32 m22 = 0u;
            if (static_cast<s32>(v16) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v17 = readGuestU32(0x1027b338u);
                writeGuestU32(v16, v17);
                writeGuestU32((v16 + 4u), v17);
                writeGuestU32((v16 + 8u), v17);
                [[maybe_unused]] u32 v18 = readGuestU32(0x1027b334u);
                writeGuestU32((v16 + 12u), v18);
                m22 = v16;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c19 = 0u;
#endif
                if (static_cast<s32>(c19) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v20 = readGuestU32(0x1027b338u);
                    writeGuestU32(c19, v20);
                    writeGuestU32((c19 + 4u), v20);
                    writeGuestU32((c19 + 8u), v20);
                    [[maybe_unused]] u32 v21 = readGuestU32(0x1027b334u);
                    writeGuestU32((c19 + 12u), v21);
                }
                m22 = c19;
            }
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            [[maybe_unused]] u8* v23 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x1035f063u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x03acfdfcu, c14, a2, a3, v23);
#else
            [[maybe_unused]] const u32 c24 = 0u;
#endif
            [[maybe_unused]] u32 v25 = readGuestU32(a1);
            writeGuestU32((c14 + 12u), v25);
            [[maybe_unused]] u32 v26 = readGuestU32((a1 + 4u));
            writeGuestU32((c14 + 16u), v26);
            [[maybe_unused]] u32 v27 = readGuestU32((a1 + 8u));
            writeGuestU32((c14 + 20u), v27);
            [[maybe_unused]] u32 v28 = readGuestU32((a1 + 12u));
            writeGuestU32((c14 + 24u), v28);
            m29 = c24;
        }
        m30 = m29;
        m31 = c14;
    }
    return m31;
}

[[maybe_unused]] u32 fwdHelper5_03a5c448(u32 a0) {
    [[maybe_unused]] u32 m46 = 0u;
    [[maybe_unused]] u32 m47 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000018u, 0x0000002cu, 0x03a83618u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 1056u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0420cbd8u, v1, 0x00000003u, 0x0000002cu, 0x03a83618u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 1188u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a82f34u, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000624u);
        [[maybe_unused]] u32 m12 = 0u;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m7 = 0u;
            if (static_cast<s32>(v5) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(v5, 0x00000000u);
                writeGuestU32((v5 + 8u), 0x00000000u);
                writeGuestU32((v5 + 4u), 0x00000000u);
                m7 = v5;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c6, 0x00000000u);
                    writeGuestU32((c6 + 8u), 0x00000000u);
                    writeGuestU32((c6 + 4u), 0x00000000u);
                }
                m7 = c6;
            }
            m12 = m7;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 m11 = c8;
            if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 m10 = 0u;
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c8, 0x00000000u);
                    writeGuestU32((c8 + 8u), 0x00000000u);
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    m10 = c8;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c9, 0x00000000u);
                        writeGuestU32((c9 + 8u), 0x00000000u);
                        writeGuestU32((c9 + 4u), 0x00000000u);
                    }
                    m10 = c9;
                }
                m11 = m10;
            }
            m12 = m11;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 1584u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a7e38cu, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 1744u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03a75964u, v15);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 1808u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x03a7732cu, v17);
#else
        [[maybe_unused]] const u32 c18 = 0u;
#endif
        [[maybe_unused]] u32 v19 = static_cast<u32>(a0 + 0x00000868u);
        [[maybe_unused]] u32 m21 = c18;
        if (static_cast<s32>(v19) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c20 = 0u;
#endif
            m21 = c20;
        }
        m46 = m21;
        m47 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x0308e578u, 0x00000878u);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 m45 = c22;
        if (static_cast<s32>(c22) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c23 =
                botw::abi::call<u32>(0x0420cbd8u, c22, 0x00000018u, 0x0000002cu, 0x03a83618u);
#else
            [[maybe_unused]] const u32 c23 = 0u;
#endif
            [[maybe_unused]] u32 v24 = static_cast<u32>(c22 + 1056u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c25 =
                botw::abi::call<u32>(0x0420cbd8u, v24, 0x00000003u, 0x0000002cu, 0x03a83618u);
#else
            [[maybe_unused]] const u32 c25 = 0u;
#endif
            [[maybe_unused]] u32 v26 = static_cast<u32>(c22 + 1188u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x03a82f34u, v26);
#else
            [[maybe_unused]] const u32 c27 = 0u;
#endif
            [[maybe_unused]] u32 v28 = static_cast<u32>(c22 + 0x00000624u);
            [[maybe_unused]] u32 m35 = 0u;
            if (static_cast<s32>(v28) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m30 = 0u;
                if (static_cast<s32>(v28) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(v28, 0x00000000u);
                    writeGuestU32((v28 + 8u), 0x00000000u);
                    writeGuestU32((v28 + 4u), 0x00000000u);
                    m30 = v28;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c29 = 0u;
#endif
                    if (static_cast<s32>(c29) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c29, 0x00000000u);
                        writeGuestU32((c29 + 8u), 0x00000000u);
                        writeGuestU32((c29 + 4u), 0x00000000u);
                    }
                    m30 = c29;
                }
                m35 = m30;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c31 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c31 = 0u;
#endif
                [[maybe_unused]] u32 m34 = c31;
                if (static_cast<s32>(c31) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m33 = 0u;
                    if (static_cast<s32>(c31) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c31, 0x00000000u);
                        writeGuestU32((c31 + 8u), 0x00000000u);
                        writeGuestU32((c31 + 4u), 0x00000000u);
                        m33 = c31;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c32 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c32 = 0u;
#endif
                        if (static_cast<s32>(c32) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32(c32, 0x00000000u);
                            writeGuestU32((c32 + 8u), 0x00000000u);
                            writeGuestU32((c32 + 4u), 0x00000000u);
                        }
                        m33 = c32;
                    }
                    m34 = m33;
                }
                m35 = m34;
            }
            [[maybe_unused]] u32 v36 = static_cast<u32>(c22 + 1584u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c37 = botw::abi::call<u32>(0x03a7e38cu, v36);
#else
            [[maybe_unused]] const u32 c37 = 0u;
#endif
            [[maybe_unused]] u32 v38 = static_cast<u32>(c22 + 1744u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c39 = botw::abi::call<u32>(0x03a75964u, v38);
#else
            [[maybe_unused]] const u32 c39 = 0u;
#endif
            [[maybe_unused]] u32 v40 = static_cast<u32>(c22 + 1808u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c41 = botw::abi::call<u32>(0x03a7732cu, v40);
#else
            [[maybe_unused]] const u32 c41 = 0u;
#endif
            [[maybe_unused]] u32 v42 = static_cast<u32>(c22 + 0x00000868u);
            [[maybe_unused]] u32 m44 = c41;
            if (static_cast<s32>(v42) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c43 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c43 = 0u;
#endif
                m44 = c43;
            }
            m45 = m44;
        }
        m46 = m45;
        m47 = c22;
    }
    return m47;
}

[[maybe_unused]] u32 fwdHelper5_03a5c59c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m22 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 408u);
        writeGuestU32(a0, 0x10360038u);
        writeGuestU32((a0 + 36u), 0x10360058u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x03abdcd4u, v0, a1, a2, a3, a4, a5, 0x10360058u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 3868u));
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 3868u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a4d6dcu, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 3880u));
        [[maybe_unused]] u32 m9 = m5;
        if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 3880u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a4d6dcu, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 3960u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a77990u, v10, 0x00000002u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 v12 = static_cast<u32>(a0 + 3896u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03a75b14u, v12, 0x00000002u);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 v14 = static_cast<u32>(a0 + 896u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03b4ae04u, v14, 0x00000002u);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m18 = c15;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((v0 + 12u), 0x1035ffd8u);
            writeGuestU32((v0 + 16u), 0x1035ffe8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03abdcd4u, v0);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x030a5ab4u, v0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_03a68a6c(u32 a0) {
    [[maybe_unused]] u32 m118 = 0u;
    [[maybe_unused]] u32 m119 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU8((a0 + 6u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 5u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 4u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000008u);
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v1 = readGuestU32(0x103615a0u);
            writeGuestU32((v0 + 4u), v1);
            writeGuestU32(v0, v1);
            m4 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v3 = readGuestU32(0x103615a0u);
                writeGuestU32((c2 + 4u), v3);
                writeGuestU32(c2, v3);
            }
            m4 = c2;
        }
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a82f34u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 396u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a82f34u, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 776u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a82f34u, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 1156u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a82f34u, v11);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 1536u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a82f34u, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 1920u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03a75964u, v15);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 1984u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x03a7732cu, v17);
#else
        [[maybe_unused]] const u32 c18 = 0u;
#endif
        [[maybe_unused]] u32 v19 = static_cast<u32>(a0 + 2328u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x03a777d8u, v19);
#else
        [[maybe_unused]] const u32 c20 = 0u;
#endif
        [[maybe_unused]] u32 v21 = static_cast<u32>(a0 + 2688u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a68958u, v21);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 v23 = static_cast<u32>(a0 + 2736u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x03a68958u, v23);
#else
        [[maybe_unused]] const u32 c24 = 0u;
#endif
        [[maybe_unused]] u32 v25 = static_cast<u32>(a0 + 2784u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c26 = botw::abi::call<u32>(0x03a68958u, v25);
#else
        [[maybe_unused]] const u32 c26 = 0u;
#endif
        [[maybe_unused]] u32 v27 = static_cast<u32>(a0 + 2832u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x03a68958u, v27);
#else
        [[maybe_unused]] const u32 c28 = 0u;
#endif
        [[maybe_unused]] u32 v29 = static_cast<u32>(a0 + 2880u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c30 = botw::abi::call<u32>(0x03a68958u, v29);
#else
        [[maybe_unused]] const u32 c30 = 0u;
#endif
        [[maybe_unused]] u32 v31 = static_cast<u32>(a0 + 2928u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c32 = botw::abi::call<u32>(0x03a68958u, v31);
#else
        [[maybe_unused]] const u32 c32 = 0u;
#endif
        [[maybe_unused]] u32 v33 = static_cast<u32>(a0 + 2976u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c34 = botw::abi::call<u32>(0x03a68958u, v33);
#else
        [[maybe_unused]] const u32 c34 = 0u;
#endif
        [[maybe_unused]] u32 v35 = static_cast<u32>(a0 + 3024u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c36 = botw::abi::call<u32>(0x03a68958u, v35);
#else
        [[maybe_unused]] const u32 c36 = 0u;
#endif
        [[maybe_unused]] u32 v37 = static_cast<u32>(a0 + 3072u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c38 = botw::abi::call<u32>(0x03a68958u, v37);
#else
        [[maybe_unused]] const u32 c38 = 0u;
#endif
        [[maybe_unused]] u32 v39 = static_cast<u32>(a0 + 3120u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c40 = botw::abi::call<u32>(0x03b26d6cu, v39);
#else
        [[maybe_unused]] const u32 c40 = 0u;
#endif
        [[maybe_unused]] u32 v41 = static_cast<u32>(a0 + 0x00000e68u);
        [[maybe_unused]] u32 m43 = c40;
        if (static_cast<s32>(v41) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c42 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
            [[maybe_unused]] const u32 c42 = 0u;
#endif
            m43 = c42;
        }
        [[maybe_unused]] u32 v44 = static_cast<u32>(a0 + 3752u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c45 = botw::abi::call<u32>(0x03a83618u, v44);
#else
        [[maybe_unused]] const u32 c45 = 0u;
#endif
        [[maybe_unused]] u32 v46 = static_cast<u32>(a0 + 3796u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c47 = botw::abi::call<u32>(0x03a83618u, v46);
#else
        [[maybe_unused]] const u32 c47 = 0u;
#endif
        [[maybe_unused]] u32 v48 = static_cast<u32>(a0 + 3840u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c49 = botw::abi::call<u32>(0x03a83618u, v48);
#else
        [[maybe_unused]] const u32 c49 = 0u;
#endif
        [[maybe_unused]] u32 v50 = static_cast<u32>(a0 + 3884u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c51 = botw::abi::call<u32>(0x03a83618u, v50);
#else
        [[maybe_unused]] const u32 c51 = 0u;
#endif
        [[maybe_unused]] u32 v52 = static_cast<u32>(a0 + 3928u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c53 = botw::abi::call<u32>(0x03a83618u, v52);
#else
        [[maybe_unused]] const u32 c53 = 0u;
#endif
        [[maybe_unused]] u32 v54 = static_cast<u32>(a0 + 3972u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c55 =
            botw::abi::call<u32>(0x0420cbd8u, v54, 0x00000007u, 0x0000002cu, 0x03a83618u);
#else
        [[maybe_unused]] const u32 c55 = 0u;
#endif
        [[maybe_unused]] u32 v56 = static_cast<u32>(a0 + 4280u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c57 =
            botw::abi::call<u32>(0x0420cbd8u, v56, 0x00000005u, 0x0000002cu, 0x03a83618u);
#else
        [[maybe_unused]] const u32 c57 = 0u;
#endif
        m118 = c57;
        m119 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c58 = botw::abi::call<u32>(0x0308e578u, 0x00001194u);
#else
        [[maybe_unused]] const u32 c58 = 0u;
#endif
        [[maybe_unused]] u32 m117 = c58;
        if (static_cast<s32>(c58) != static_cast<s32>(0u)) {
            writeGuestU8((c58 + 6u), static_cast<u8>(0x00000000u));
            writeGuestU8((c58 + 5u), static_cast<u8>(0x00000000u));
            writeGuestU8((c58 + 4u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v59 = static_cast<u32>(c58 + 0x00000008u);
            writeGuestU32(c58, 0x00000000u);
            [[maybe_unused]] u32 m63 = 0u;
            if (static_cast<s32>(v59) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v60 = readGuestU32(0x103615a0u);
                writeGuestU32((v59 + 4u), v60);
                writeGuestU32(v59, v60);
                m63 = v59;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c61 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c61 = 0u;
#endif
                if (static_cast<s32>(c61) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v62 = readGuestU32(0x103615a0u);
                    writeGuestU32((c61 + 4u), v62);
                    writeGuestU32(c61, v62);
                }
                m63 = c61;
            }
            [[maybe_unused]] u32 v64 = static_cast<u32>(c58 + 16u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c65 = botw::abi::call<u32>(0x03a82f34u, v64);
#else
            [[maybe_unused]] const u32 c65 = 0u;
#endif
            [[maybe_unused]] u32 v66 = static_cast<u32>(c58 + 396u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c67 = botw::abi::call<u32>(0x03a82f34u, v66);
#else
            [[maybe_unused]] const u32 c67 = 0u;
#endif
            [[maybe_unused]] u32 v68 = static_cast<u32>(c58 + 776u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c69 = botw::abi::call<u32>(0x03a82f34u, v68);
#else
            [[maybe_unused]] const u32 c69 = 0u;
#endif
            [[maybe_unused]] u32 v70 = static_cast<u32>(c58 + 1156u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c71 = botw::abi::call<u32>(0x03a82f34u, v70);
#else
            [[maybe_unused]] const u32 c71 = 0u;
#endif
            [[maybe_unused]] u32 v72 = static_cast<u32>(c58 + 1536u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c73 = botw::abi::call<u32>(0x03a82f34u, v72);
#else
            [[maybe_unused]] const u32 c73 = 0u;
#endif
            [[maybe_unused]] u32 v74 = static_cast<u32>(c58 + 1920u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c75 = botw::abi::call<u32>(0x03a75964u, v74);
#else
            [[maybe_unused]] const u32 c75 = 0u;
#endif
            [[maybe_unused]] u32 v76 = static_cast<u32>(c58 + 1984u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c77 = botw::abi::call<u32>(0x03a7732cu, v76);
#else
            [[maybe_unused]] const u32 c77 = 0u;
#endif
            [[maybe_unused]] u32 v78 = static_cast<u32>(c58 + 2328u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c79 = botw::abi::call<u32>(0x03a777d8u, v78);
#else
            [[maybe_unused]] const u32 c79 = 0u;
#endif
            [[maybe_unused]] u32 v80 = static_cast<u32>(c58 + 2688u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c81 = botw::abi::call<u32>(0x03a68958u, v80);
#else
            [[maybe_unused]] const u32 c81 = 0u;
#endif
            [[maybe_unused]] u32 v82 = static_cast<u32>(c58 + 2736u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c83 = botw::abi::call<u32>(0x03a68958u, v82);
#else
            [[maybe_unused]] const u32 c83 = 0u;
#endif
            [[maybe_unused]] u32 v84 = static_cast<u32>(c58 + 2784u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c85 = botw::abi::call<u32>(0x03a68958u, v84);
#else
            [[maybe_unused]] const u32 c85 = 0u;
#endif
            [[maybe_unused]] u32 v86 = static_cast<u32>(c58 + 2832u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c87 = botw::abi::call<u32>(0x03a68958u, v86);
#else
            [[maybe_unused]] const u32 c87 = 0u;
#endif
            [[maybe_unused]] u32 v88 = static_cast<u32>(c58 + 2880u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c89 = botw::abi::call<u32>(0x03a68958u, v88);
#else
            [[maybe_unused]] const u32 c89 = 0u;
#endif
            [[maybe_unused]] u32 v90 = static_cast<u32>(c58 + 2928u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c91 = botw::abi::call<u32>(0x03a68958u, v90);
#else
            [[maybe_unused]] const u32 c91 = 0u;
#endif
            [[maybe_unused]] u32 v92 = static_cast<u32>(c58 + 2976u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c93 = botw::abi::call<u32>(0x03a68958u, v92);
#else
            [[maybe_unused]] const u32 c93 = 0u;
#endif
            [[maybe_unused]] u32 v94 = static_cast<u32>(c58 + 3024u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c95 = botw::abi::call<u32>(0x03a68958u, v94);
#else
            [[maybe_unused]] const u32 c95 = 0u;
#endif
            [[maybe_unused]] u32 v96 = static_cast<u32>(c58 + 3072u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c97 = botw::abi::call<u32>(0x03a68958u, v96);
#else
            [[maybe_unused]] const u32 c97 = 0u;
#endif
            [[maybe_unused]] u32 v98 = static_cast<u32>(c58 + 3120u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c99 = botw::abi::call<u32>(0x03b26d6cu, v98);
#else
            [[maybe_unused]] const u32 c99 = 0u;
#endif
            [[maybe_unused]] u32 v100 = static_cast<u32>(c58 + 0x00000e68u);
            [[maybe_unused]] u32 m102 = c99;
            if (static_cast<s32>(v100) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c101 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
                [[maybe_unused]] const u32 c101 = 0u;
#endif
                m102 = c101;
            }
            [[maybe_unused]] u32 v103 = static_cast<u32>(c58 + 3752u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c104 = botw::abi::call<u32>(0x03a83618u, v103);
#else
            [[maybe_unused]] const u32 c104 = 0u;
#endif
            [[maybe_unused]] u32 v105 = static_cast<u32>(c58 + 3796u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c106 = botw::abi::call<u32>(0x03a83618u, v105);
#else
            [[maybe_unused]] const u32 c106 = 0u;
#endif
            [[maybe_unused]] u32 v107 = static_cast<u32>(c58 + 3840u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c108 = botw::abi::call<u32>(0x03a83618u, v107);
#else
            [[maybe_unused]] const u32 c108 = 0u;
#endif
            [[maybe_unused]] u32 v109 = static_cast<u32>(c58 + 3884u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c110 = botw::abi::call<u32>(0x03a83618u, v109);
#else
            [[maybe_unused]] const u32 c110 = 0u;
#endif
            [[maybe_unused]] u32 v111 = static_cast<u32>(c58 + 3928u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c112 = botw::abi::call<u32>(0x03a83618u, v111);
#else
            [[maybe_unused]] const u32 c112 = 0u;
#endif
            [[maybe_unused]] u32 v113 = static_cast<u32>(c58 + 3972u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c114 =
                botw::abi::call<u32>(0x0420cbd8u, v113, 0x00000007u, 0x0000002cu, 0x03a83618u);
#else
            [[maybe_unused]] const u32 c114 = 0u;
#endif
            [[maybe_unused]] u32 v115 = static_cast<u32>(c58 + 4280u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c116 =
                botw::abi::call<u32>(0x0420cbd8u, v115, 0x00000005u, 0x0000002cu, 0x03a83618u);
#else
            [[maybe_unused]] const u32 c116 = 0u;
#endif
            m117 = c116;
        }
        m118 = m117;
        m119 = c58;
    }
    return m119;
}

[[maybe_unused]] u32 fwdHelper5_03a74684(u32 a0) {
    [[maybe_unused]] u32 m24 = 0u;
    [[maybe_unused]] u32 m25 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 28u), 0x1036245cu);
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
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 0x00000010u);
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
        writeGuestU32((a0 + 24u), 0x10362450u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a74650u, a0);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m24 = c10;
        m25 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m23 = c11;
        if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
            writeGuestU32((c11 + 28u), 0x1036245cu);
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
            [[maybe_unused]] u32 v19 = static_cast<u32>(c11 + 0x00000010u);
            [[maybe_unused]] u32 m21 = 0u;
            if (static_cast<s32>(v19) != static_cast<s32>(0u)) {
                writeGuestU8(v19, static_cast<u8>(0x00000000u));
                m21 = v19;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c20 = 0u;
#endif
                if (static_cast<s32>(c20) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c20, static_cast<u8>(0x00000000u));
                }
                m21 = c20;
            }
            writeGuestU32((c11 + 24u), 0x10362450u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a74650u, c11);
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

[[maybe_unused]] u32 fwdHelper5_03a756f4(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0x00000004u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000008u);
        writeGuestU32(a0, 0x00000004u);
        writeGuestU32((a0 + 28u), 0x103624d4u);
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
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        m18 = m7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            writeGuestU32((c8 + 4u), 0x00000004u);
            [[maybe_unused]] u32 v9 = static_cast<u32>(c8 + 0x00000008u);
            writeGuestU32(c8, 0x00000004u);
            writeGuestU32((c8 + 28u), 0x103624d4u);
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
            writeGuestU32((c8 + 24u), 0x00000000u);
            writeGuestU32((c8 + 20u), 0x00000000u);
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03a770f4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10485e14u);
    [[maybe_unused]] u32 m1 = v0;
    [[maybe_unused]] u32 m2 = a6;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(0x10485e14u, 0x00000001u);
        writeGuestU32(0x10495f20u, 0x10362538u);
        m1 = 0x10362538u;
        m2 = 0x00000001u;
    }
    [[maybe_unused]] u32 m7 = 0u;
    [[maybe_unused]] u32 m8 = 0u;
    if (static_cast<s32>(a1) == static_cast<s32>(0x00000000u)) {
        m7 = a0;
        m8 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 v3 = readGuestU32(a1);
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 =
            botw::abi::call<u32>(v4, a1, 0x10495f20u, a2, a3, a4, 0x10485e14u, m2, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m6 = a1;
        if (static_cast<s32>(c5) == static_cast<s32>(0x00000000u)) {
            m6 = 0x00000000u;
        }
        m7 = c5;
        m8 = m6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a76e18u, a0, m8, 0x00000000u);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    return c9;
}

[[maybe_unused]] u32 fwdHelper5_03a77fc8(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a7e38cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU8((a0 + 166u), static_cast<u8>(a1));
        writeGuestU16((a0 + 164u), static_cast<u16>(a2));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000000a7u);
        writeGuestU32((a0 + 160u), 0x000000ffu);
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
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a7e38cu, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU8((c4 + 166u), static_cast<u8>(a1));
            writeGuestU16((c4 + 164u), static_cast<u16>(a2));
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 0x000000a7u);
            writeGuestU32((c4 + 160u), 0x000000ffu);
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
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_03a78058(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a7e38cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU8((a0 + 166u), static_cast<u8>(a1));
        writeGuestU16((a0 + 164u), static_cast<u16>(a2));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000000a7u);
        writeGuestU32((a0 + 160u), 0x000000ffu);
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
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a7e38cu, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU8((c4 + 166u), static_cast<u8>(a1));
            writeGuestU16((c4 + 164u), static_cast<u16>(a2));
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 0x000000a7u);
            writeGuestU32((c4 + 160u), 0x000000ffu);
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
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_03a78ea8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0xffffffffu);
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 4u), 0x10263910u);
            [[maybe_unused]] u32 v1 = readGuestU32(a1);
            writeGuestU32(v0, v1);
            m4 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c2 + 4u), 0x10263910u);
                [[maybe_unused]] u32 v3 = readGuestU32(a1);
                writeGuestU32(c2, v3);
            }
            m4 = c2;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a786d0u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m14 = c5;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v7 = static_cast<u32>(c6 + 0x00000004u);
            writeGuestU32(c6, 0xffffffffu);
            [[maybe_unused]] u32 m11 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32((v7 + 4u), 0x10263910u);
                [[maybe_unused]] u32 v8 = readGuestU32(a1);
                writeGuestU32(v7, v8);
                m11 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c9 + 4u), 0x10263910u);
                    [[maybe_unused]] u32 v10 = readGuestU32(a1);
                    writeGuestU32(c9, v10);
                }
                m11 = c9;
            }
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03a786d0u, c6, 0x00000000u);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper5_03a79c10(u32 a0) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32((a0 + 20u), 0x103627a0u);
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
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x0000000cu);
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
        m14 = m5;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            writeGuestU32(c6, 0x00000000u);
            [[maybe_unused]] u32 v7 = static_cast<u32>(c6 + 0x00000004u);
            writeGuestU32((c6 + 20u), 0x103627a0u);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32((v7 + 4u), 0x00000000u);
                writeGuestU32(v7, 0x00000000u);
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32(c8, 0x00000000u);
                }
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c6 + 0x0000000cu);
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
            m13 = m12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper5_03a7c6bc(u32 a0) {
    [[maybe_unused]] u32 m22 = 0u;
    [[maybe_unused]] u32 m23 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a594cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 12u), 0x10362958u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000018u);
        writeGuestU32((a0 + 16u), 0x10362968u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32(v1, 0x00000001u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c2, 0x00000001u);
            }
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x00000020u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU32(v4, 0x00000000u);
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c5, 0x00000000u);
            }
            m6 = c5;
        }
        writeGuestU32((a0 + 36u), 0x00000000u);
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 0x0000002cu);
        writeGuestU32((a0 + 40u), 0x00000000u);
        [[maybe_unused]] u32 m9 = 0u;
        if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
            writeGuestU32((v7 + 4u), 0x00000000u);
            writeGuestU32(v7, 0x00000000u);
            m9 = v7;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c8 + 4u), 0x00000000u);
                writeGuestU32(c8, 0x00000000u);
            }
            m9 = c8;
        }
        m22 = m9;
        m23 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000034u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m21 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x030a594cu, c10);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            writeGuestU32((c10 + 12u), 0x10362958u);
            [[maybe_unused]] u32 v12 = static_cast<u32>(c10 + 0x00000018u);
            writeGuestU32((c10 + 16u), 0x10362968u);
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                writeGuestU32(v12, 0x00000001u);
                m14 = v12;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c13 = 0u;
#endif
                if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c13, 0x00000001u);
                }
                m14 = c13;
            }
            [[maybe_unused]] u32 v15 = static_cast<u32>(c10 + 0x00000020u);
            writeGuestU32((c10 + 28u), 0x00000000u);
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
            writeGuestU32((c10 + 36u), 0x00000000u);
            [[maybe_unused]] u32 v18 = static_cast<u32>(c10 + 0x0000002cu);
            writeGuestU32((c10 + 40u), 0x00000000u);
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(v18) != static_cast<s32>(0u)) {
                writeGuestU32((v18 + 4u), 0x00000000u);
                writeGuestU32(v18, 0x00000000u);
                m20 = v18;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c19 = 0u;
#endif
                if (static_cast<s32>(c19) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c19 + 4u), 0x00000000u);
                    writeGuestU32(c19, 0x00000000u);
                }
                m20 = c19;
            }
            m21 = m20;
        }
        m22 = m21;
        m23 = c10;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper5_03a7c790(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU16((a0 + 4u), static_cast<u16>(0x00000000u));
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 12u);
        writeGuestU32(a0, 0x10362978u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU16((a0 + 6u), static_cast<u16>(0x00000000u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000004u, 0x00000048u, 0x03a7e0ccu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x0000012cu);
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
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x00000134u);
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            writeGuestU8(v5, static_cast<u8>(0x00000000u));
            m7 = v5;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                writeGuestU8(c6, static_cast<u8>(0x00000000u));
            }
            m7 = c6;
        }
        m18 = m7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000138u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            writeGuestU16((c8 + 4u), static_cast<u16>(0x00000000u));
            [[maybe_unused]] u32 v9 = static_cast<u32>(c8 + 12u);
            writeGuestU32(c8, 0x10362978u);
            writeGuestU32((c8 + 8u), 0x00000000u);
            writeGuestU16((c8 + 6u), static_cast<u16>(0x00000000u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 =
                botw::abi::call<u32>(0x0420cbd8u, v9, 0x00000004u, 0x00000048u, 0x03a7e0ccu);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 v11 = static_cast<u32>(c8 + 0x0000012cu);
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
            [[maybe_unused]] u32 v14 = static_cast<u32>(c8 + 0x00000134u);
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
            m17 = m16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper5_03a7dd38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 304u));
        writeGuestU32(a0, 0x10362978u);
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 300u));
            [[maybe_unused]] u32 v2 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 =
                botw::abi::call<u32>(0x030a9eb8u, v2, v0, a2, a3, a4, 0x10362978u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = readGuestU32((c3 + 12u));
            [[maybe_unused]] u32 v5 = readGuestU32((v4 + 60u));
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 304u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, c3, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((a0 + 300u), 0x00000000u);
            writeGuestU32((a0 + 304u), 0x00000000u);
            m8 = c7;
        }
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(
            0x0420cd64u, v9, 0x00000004u, 0x00000048u, 0x03a7e2e4u, 0x00000000u, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_03a81cdc(u32 a0) {
    if (a0 == 0x0000u) {
        return 0x00000000u;
    }
    if (a0 < 0x0002u) {
        return 0x00000001u;
    }
    if (a0 <= 0x0007u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x10360000u);
        [[maybe_unused]] u32 v1 = readGuestU8((v0 + 10786u));
        return v1;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper5_03a83618(u32 a0) {
    [[maybe_unused]] u32 m24 = 0u;
    [[maybe_unused]] u32 m25 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 40u), 0x10362ab8u);
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000014u);
        writeGuestU32((a0 + 8u), 0x00000000u);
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
        writeGuestU8((a0 + 33u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 0x00000022u);
        writeGuestU8((a0 + 32u), static_cast<u8>(0x00000001u));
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
        writeGuestU16((a0 + 36u), static_cast<u16>(0x00000001u));
        m24 = m10;
        m25 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x0000002cu);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m23 = c11;
        if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
            writeGuestU32((c11 + 12u), 0x00000000u);
            writeGuestU32((c11 + 40u), 0x10362ab8u);
            writeGuestU32(c11, 0x00000000u);
            writeGuestU32((c11 + 16u), 0x00000000u);
            writeGuestU32((c11 + 4u), 0x00000000u);
            [[maybe_unused]] u32 v12 = static_cast<u32>(c11 + 0x00000014u);
            writeGuestU32((c11 + 8u), 0x00000000u);
            [[maybe_unused]] u32 m19 = 0u;
            if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m14 = 0u;
                if (static_cast<s32>(v12) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((v12 + 4u), 0x00000000u);
                    writeGuestU32(v12, 0x00000000u);
                    writeGuestU32((v12 + 8u), 0x00000000u);
                    m14 = v12;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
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
                m19 = m14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                [[maybe_unused]] u32 m18 = c15;
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 m17 = 0u;
                    if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c15 + 4u), 0x00000000u);
                        writeGuestU32(c15, 0x00000000u);
                        writeGuestU32((c15 + 8u), 0x00000000u);
                        m17 = c15;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c16 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c16 = 0u;
#endif
                        if (static_cast<s32>(c16) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c16 + 4u), 0x00000000u);
                            writeGuestU32(c16, 0x00000000u);
                            writeGuestU32((c16 + 8u), 0x00000000u);
                        }
                        m17 = c16;
                    }
                    m18 = m17;
                }
                m19 = m18;
            }
            writeGuestU8((c11 + 33u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v20 = static_cast<u32>(c11 + 0x00000022u);
            writeGuestU8((c11 + 32u), static_cast<u8>(0x00000001u));
            [[maybe_unused]] u32 m22 = 0u;
            if (static_cast<s32>(v20) != static_cast<s32>(0u)) {
                writeGuestU8(v20, static_cast<u8>(0x00000000u));
                m22 = v20;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x00000001u);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                if (static_cast<s32>(c21) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8(c21, static_cast<u8>(0x00000000u));
                }
                m22 = c21;
            }
            writeGuestU16((c11 + 36u), static_cast<u16>(0x00000001u));
            m23 = m22;
        }
        m24 = m23;
        m25 = c11;
    }
    return m25;
}

[[maybe_unused]] u32 fwdHelper5_03a847d8(u32 a0, u32 a1, u32 a2) {
    if (static_cast<s32>(a1) != static_cast<s32>(static_cast<u32>(-1))) {
        [[maybe_unused]] u32 v0 = (a1 << 3);
        if (static_cast<s32>(a2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = (a0 + v0);
            [[maybe_unused]] u32 v2 = readGuestU8((v1 + 4u));
            [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(v2)));
            writeGuestU32(a2, v3);
        }
        [[maybe_unused]] u32 v4 = readGuestU32(a0 + v0);
        return v4;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper5_03a84854(u32 a0) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 344u), 0x10362b50u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000010u, 0x00000014u, 0x03a84c38u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000140u);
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
        writeGuestU32((a0 + 336u), 0x00000000u);
        writeGuestU32((a0 + 332u), 0x00000000u);
        writeGuestU32((a0 + 340u), 0x00000000u);
        m20 = m8;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000015cu);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            writeGuestU32((c9 + 344u), 0x10362b50u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 =
                botw::abi::call<u32>(0x0420cbd8u, c9, 0x00000010u, 0x00000014u, 0x03a84c38u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 v11 = static_cast<u32>(c9 + 0x00000140u);
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(v11) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m13 = 0u;
                if (static_cast<s32>(v11) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((v11 + 4u), 0x00000000u);
                    writeGuestU32(v11, 0x00000000u);
                    writeGuestU32((v11 + 8u), 0x00000000u);
                    m13 = v11;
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
            writeGuestU32((c9 + 336u), 0x00000000u);
            writeGuestU32((c9 + 332u), 0x00000000u);
            writeGuestU32((c9 + 340u), 0x00000000u);
            m19 = m18;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper5_03a900d8(u32 a0) {
    [[maybe_unused]] u32 m28 = 0u;
    [[maybe_unused]] u32 m29 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32(v0, 0x10263a00u);
            writeGuestU32((v0 + 4u), 0x10263910u);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c1, 0x10263a00u);
                writeGuestU32((c1 + 4u), 0x10263910u);
            }
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000010u);
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            writeGuestU32(v3, 0x10263a00u);
            writeGuestU32((v3 + 4u), 0x10263910u);
            m5 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c4, 0x10263a00u);
                writeGuestU32((c4 + 4u), 0x10263910u);
            }
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x00000024u);
        [[maybe_unused]] u32 m12 = 0u;
        if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v7 = readGuestU32(0x1027b338u);
            writeGuestU32(v6, v7);
            writeGuestU32((v6 + 4u), v7);
            writeGuestU32((v6 + 8u), v7);
            [[maybe_unused]] u32 v8 = readGuestU32(0x1027b334u);
            writeGuestU32((v6 + 12u), v8);
            m12 = v6;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v10 = readGuestU32(0x1027b338u);
                writeGuestU32(c9, v10);
                writeGuestU32((c9 + 4u), v10);
                writeGuestU32((c9 + 8u), v10);
                [[maybe_unused]] u32 v11 = readGuestU32(0x1027b334u);
                writeGuestU32((c9 + 12u), v11);
            }
            m12 = c9;
        }
        m28 = m12;
        m29 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 m27 = c13;
        if (static_cast<s32>(c13) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v14 = static_cast<u32>(c13 + 0x00000004u);
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
                writeGuestU32(v14, 0x10263a00u);
                writeGuestU32((v14 + 4u), 0x10263910u);
                m16 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c15, 0x10263a00u);
                    writeGuestU32((c15 + 4u), 0x10263910u);
                }
                m16 = c15;
            }
            [[maybe_unused]] u32 v17 = static_cast<u32>(c13 + 0x00000010u);
            [[maybe_unused]] u32 m19 = 0u;
            if (static_cast<s32>(v17) != static_cast<s32>(0u)) {
                writeGuestU32(v17, 0x10263a00u);
                writeGuestU32((v17 + 4u), 0x10263910u);
                m19 = v17;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c18 = 0u;
#endif
                if (static_cast<s32>(c18) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c18, 0x10263a00u);
                    writeGuestU32((c18 + 4u), 0x10263910u);
                }
                m19 = c18;
            }
            [[maybe_unused]] u32 v20 = static_cast<u32>(c13 + 0x00000024u);
            [[maybe_unused]] u32 m26 = 0u;
            if (static_cast<s32>(v20) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v21 = readGuestU32(0x1027b338u);
                writeGuestU32(v20, v21);
                writeGuestU32((v20 + 4u), v21);
                writeGuestU32((v20 + 8u), v21);
                [[maybe_unused]] u32 v22 = readGuestU32(0x1027b334u);
                writeGuestU32((v20 + 12u), v22);
                m26 = v20;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c23 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c23 = 0u;
#endif
                if (static_cast<s32>(c23) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v24 = readGuestU32(0x1027b338u);
                    writeGuestU32(c23, v24);
                    writeGuestU32((c23 + 4u), v24);
                    writeGuestU32((c23 + 8u), v24);
                    [[maybe_unused]] u32 v25 = readGuestU32(0x1027b334u);
                    writeGuestU32((c23 + 12u), v25);
                }
                m26 = c23;
            }
            m27 = m26;
        }
        m28 = m27;
        m29 = c13;
    }
    return m29;
}

[[maybe_unused]] u32 fwdHelper5_03a92040(u32 a0) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000008u);
        writeGuestU32((a0 + 24u), 0x1036401cu);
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
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000010u);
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
        m14 = m5;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            writeGuestU32(c6, 0x00000000u);
            writeGuestU32((c6 + 4u), 0x00000000u);
            [[maybe_unused]] u32 v7 = static_cast<u32>(c6 + 0x00000008u);
            writeGuestU32((c6 + 24u), 0x1036401cu);
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
                writeGuestU32((v7 + 4u), 0x00000000u);
                writeGuestU32(v7, 0x00000000u);
                m9 = v7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32(c8, 0x00000000u);
                }
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c6 + 0x00000010u);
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
            m13 = m12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper5_03a920e0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v2 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a9eb8u, v2, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((c3 + 12u));
        [[maybe_unused]] u32 v5 = readGuestU32((v4 + 60u));
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 20u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, c3, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        m8 = c7;
    }
    [[maybe_unused]] u32 v9 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m17 = m8;
    if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v10 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v11 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030a9eb8u, v11, v9);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 v13 = readGuestU32((c12 + 12u));
        [[maybe_unused]] u32 v14 = readGuestU32((v13 + 60u));
        [[maybe_unused]] u32 v15 = readGuestU32((a0 + 12u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(v14, c12, v15);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        m17 = c16;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_03a98728(u32 a0, u32 a1, u32 a2) {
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
        [[maybe_unused]] u32 v5 = static_cast<u32>(static_cast<s32>(a1) * 12);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v4, m2, v5, 0x00000004u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m7 = a1;
            if (static_cast<s32>(a1) <= static_cast<s32>(0x00000000u)) {
                m7 = 0x00000001u;
            }
            if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((a0 + 272u), c6);
                writeGuestU32((a0 + 268u), a1);
            }
        }
        m8 = c6;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03a99630(u32 a0, u32 a1, u32 a2) {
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
        [[maybe_unused]] u32 v5 = static_cast<u32>(static_cast<s32>(a1) * 12);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(v4, m2, v5, 0x00000004u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m7 = a1;
            if (static_cast<s32>(a1) <= static_cast<s32>(0x00000000u)) {
                m7 = 0x00000001u;
            }
            if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((a0 + 304u), c6);
                writeGuestU32((a0 + 300u), a1);
            }
        }
        m8 = c6;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03a9d468(u32 a0) {
    [[maybe_unused]] u32 m24 = 0u;
    [[maybe_unused]] u32 m25 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a82f34u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 388u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a7732cu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 732u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a75964u, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 796u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a7e38cu, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 0x000003bcu);
        [[maybe_unused]] u32 m10 = 0u;
        if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
            writeGuestU32(v8, 0x00000000u);
            writeGuestU32((v8 + 8u), 0x00000000u);
            writeGuestU32((v8 + 4u), 0x00000000u);
            m10 = v8;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c9, 0x00000000u);
                writeGuestU32((c9 + 8u), 0x00000000u);
                writeGuestU32((c9 + 4u), 0x00000000u);
            }
            m10 = c9;
        }
        m24 = m10;
        m25 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x000003c8u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m23 = c11;
        if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v12 = static_cast<u32>(c11 + 8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03a82f34u, v12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            [[maybe_unused]] u32 v14 = static_cast<u32>(c11 + 388u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03a7732cu, v14);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            [[maybe_unused]] u32 v16 = static_cast<u32>(c11 + 732u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03a75964u, v16);
#else
            [[maybe_unused]] const u32 c17 = 0u;
#endif
            [[maybe_unused]] u32 v18 = static_cast<u32>(c11 + 796u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x03a7e38cu, v18);
#else
            [[maybe_unused]] const u32 c19 = 0u;
#endif
            [[maybe_unused]] u32 v20 = static_cast<u32>(c11 + 0x000003bcu);
            [[maybe_unused]] u32 m22 = 0u;
            if (static_cast<s32>(v20) != static_cast<s32>(0u)) {
                writeGuestU32(v20, 0x00000000u);
                writeGuestU32((v20 + 8u), 0x00000000u);
                writeGuestU32((v20 + 4u), 0x00000000u);
                m22 = v20;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                if (static_cast<s32>(c21) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c21, 0x00000000u);
                    writeGuestU32((c21 + 8u), 0x00000000u);
                    writeGuestU32((c21 + 4u), 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_03aa2708(u32 a0) {
    [[maybe_unused]] u32 m42 = 0u;
    [[maybe_unused]] u32 m43 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m18 = 0u;
        [[maybe_unused]] u32 m19 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03acfe58u, a0);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000000cu);
            writeGuestU32((a0 + 8u), 0x1036657cu);
            [[maybe_unused]] u32 m7 = 0u;
            if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x1027b338u);
                writeGuestU32(v1, v2);
                writeGuestU32((v1 + 4u), v2);
                writeGuestU32((v1 + 8u), v2);
                [[maybe_unused]] u32 v3 = readGuestU32(0x1027b334u);
                writeGuestU32((v1 + 12u), v3);
                m7 = v1;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c4 = 0u;
#endif
                if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v5 = readGuestU32(0x1027b338u);
                    writeGuestU32(c4, v5);
                    writeGuestU32((c4 + 4u), v5);
                    writeGuestU32((c4 + 8u), v5);
                    [[maybe_unused]] u32 v6 = readGuestU32(0x1027b334u);
                    writeGuestU32((c4 + 12u), v6);
                }
                m7 = c4;
            }
            m18 = m7;
            m19 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 m17 = c8;
            if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03acfe58u, c8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                [[maybe_unused]] u32 v10 = static_cast<u32>(c8 + 0x0000000cu);
                writeGuestU32((c8 + 8u), 0x1036657cu);
                [[maybe_unused]] u32 m16 = 0u;
                if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v11 = readGuestU32(0x1027b338u);
                    writeGuestU32(v10, v11);
                    writeGuestU32((v10 + 4u), v11);
                    writeGuestU32((v10 + 8u), v11);
                    [[maybe_unused]] u32 v12 = readGuestU32(0x1027b334u);
                    writeGuestU32((v10 + 12u), v12);
                    m16 = v10;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                    [[maybe_unused]] const u32 c13 = 0u;
#endif
                    if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                        [[maybe_unused]] u32 v14 = readGuestU32(0x1027b338u);
                        writeGuestU32(c13, v14);
                        writeGuestU32((c13 + 4u), v14);
                        writeGuestU32((c13 + 8u), v14);
                        [[maybe_unused]] u32 v15 = readGuestU32(0x1027b334u);
                        writeGuestU32((c13 + 12u), v15);
                    }
                    m16 = c13;
                }
                m17 = m16;
            }
            m18 = m17;
            m19 = c8;
        }
        m42 = m18;
        m43 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
        [[maybe_unused]] const u32 c20 = 0u;
#endif
        [[maybe_unused]] u32 m41 = c20;
        if (static_cast<s32>(c20) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m39 = 0u;
            [[maybe_unused]] u32 m40 = 0u;
            if (static_cast<s32>(c20) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x03acfe58u, c20);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                [[maybe_unused]] u32 v22 = static_cast<u32>(c20 + 0x0000000cu);
                writeGuestU32((c20 + 8u), 0x1036657cu);
                [[maybe_unused]] u32 m28 = 0u;
                if (static_cast<s32>(v22) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v23 = readGuestU32(0x1027b338u);
                    writeGuestU32(v22, v23);
                    writeGuestU32((v22 + 4u), v23);
                    writeGuestU32((v22 + 8u), v23);
                    [[maybe_unused]] u32 v24 = readGuestU32(0x1027b334u);
                    writeGuestU32((v22 + 12u), v24);
                    m28 = v22;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                    [[maybe_unused]] const u32 c25 = 0u;
#endif
                    if (static_cast<s32>(c25) != static_cast<s32>(0x00000000u)) {
                        [[maybe_unused]] u32 v26 = readGuestU32(0x1027b338u);
                        writeGuestU32(c25, v26);
                        writeGuestU32((c25 + 4u), v26);
                        writeGuestU32((c25 + 8u), v26);
                        [[maybe_unused]] u32 v27 = readGuestU32(0x1027b334u);
                        writeGuestU32((c25 + 12u), v27);
                    }
                    m28 = c25;
                }
                m39 = m28;
                m40 = c20;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
                [[maybe_unused]] const u32 c29 = 0u;
#endif
                [[maybe_unused]] u32 m38 = c29;
                if (static_cast<s32>(c29) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c30 = botw::abi::call<u32>(0x03acfe58u, c29);
#else
                    [[maybe_unused]] const u32 c30 = 0u;
#endif
                    [[maybe_unused]] u32 v31 = static_cast<u32>(c29 + 0x0000000cu);
                    writeGuestU32((c29 + 8u), 0x1036657cu);
                    [[maybe_unused]] u32 m37 = 0u;
                    if (static_cast<s32>(v31) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v32 = readGuestU32(0x1027b338u);
                        writeGuestU32(v31, v32);
                        writeGuestU32((v31 + 4u), v32);
                        writeGuestU32((v31 + 8u), v32);
                        [[maybe_unused]] u32 v33 = readGuestU32(0x1027b334u);
                        writeGuestU32((v31 + 12u), v33);
                        m37 = v31;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c34 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                        [[maybe_unused]] const u32 c34 = 0u;
#endif
                        if (static_cast<s32>(c34) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v35 = readGuestU32(0x1027b338u);
                            writeGuestU32(c34, v35);
                            writeGuestU32((c34 + 4u), v35);
                            writeGuestU32((c34 + 8u), v35);
                            [[maybe_unused]] u32 v36 = readGuestU32(0x1027b334u);
                            writeGuestU32((c34 + 12u), v36);
                        }
                        m37 = c34;
                    }
                    m38 = m37;
                }
                m39 = m38;
                m40 = c29;
            }
            m41 = m39;
        }
        m42 = m41;
        m43 = c20;
    }
    return m43;
}

[[maybe_unused]] u32 fwdHelper5_03aabe28(u32 a0) {
    [[maybe_unused]] u32 m40 = 0u;
    [[maybe_unused]] u32 m41 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m4 = 0u;
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a4d9f4u, a0);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            writeGuestU32((a0 + 24u), 0x10367370u);
            m4 = c0;
            m5 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            [[maybe_unused]] u32 m3 = c1;
            if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a4d9f4u, c1);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                writeGuestU32((c1 + 24u), 0x10367370u);
                m3 = c2;
            }
            m4 = m3;
            m5 = c1;
        }
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x0000001cu);
        [[maybe_unused]] u32 m11 = 0u;
        [[maybe_unused]] u32 m12 = 0u;
        if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a4d9f4u, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((v6 + 24u), 0x10367380u);
            m11 = c7;
            m12 = v6;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 m10 = c8;
            if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a4d9f4u, c8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                writeGuestU32((c8 + 24u), 0x10367380u);
                m10 = c9;
            }
            m11 = m10;
            m12 = c8;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 56u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a84854u, v13);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 404u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03a840fcu, v15);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = static_cast<u32>(a0 + 584u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x03a756f4u, v17);
#else
        [[maybe_unused]] const u32 c18 = 0u;
#endif
        m40 = c18;
        m41 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x00000268u);
#else
        [[maybe_unused]] const u32 c19 = 0u;
#endif
        [[maybe_unused]] u32 m39 = c19;
        if (static_cast<s32>(c19) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m24 = 0u;
            [[maybe_unused]] u32 m25 = 0u;
            if (static_cast<s32>(c19) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x03a4d9f4u, c19);
#else
                [[maybe_unused]] const u32 c20 = 0u;
#endif
                writeGuestU32((c19 + 24u), 0x10367370u);
                m24 = c20;
                m25 = c19;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                [[maybe_unused]] u32 m23 = c21;
                if (static_cast<s32>(c21) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a4d9f4u, c21);
#else
                    [[maybe_unused]] const u32 c22 = 0u;
#endif
                    writeGuestU32((c21 + 24u), 0x10367370u);
                    m23 = c22;
                }
                m24 = m23;
                m25 = c21;
            }
            [[maybe_unused]] u32 v26 = static_cast<u32>(c19 + 0x0000001cu);
            [[maybe_unused]] u32 m31 = 0u;
            [[maybe_unused]] u32 m32 = 0u;
            if (static_cast<s32>(v26) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x03a4d9f4u, v26);
#else
                [[maybe_unused]] const u32 c27 = 0u;
#endif
                writeGuestU32((v26 + 24u), 0x10367380u);
                m31 = c27;
                m32 = v26;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
                [[maybe_unused]] const u32 c28 = 0u;
#endif
                [[maybe_unused]] u32 m30 = c28;
                if (static_cast<s32>(c28) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x03a4d9f4u, c28);
#else
                    [[maybe_unused]] const u32 c29 = 0u;
#endif
                    writeGuestU32((c28 + 24u), 0x10367380u);
                    m30 = c29;
                }
                m31 = m30;
                m32 = c28;
            }
            [[maybe_unused]] u32 v33 = static_cast<u32>(c19 + 56u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c34 = botw::abi::call<u32>(0x03a84854u, v33);
#else
            [[maybe_unused]] const u32 c34 = 0u;
#endif
            [[maybe_unused]] u32 v35 = static_cast<u32>(c19 + 404u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c36 = botw::abi::call<u32>(0x03a840fcu, v35);
#else
            [[maybe_unused]] const u32 c36 = 0u;
#endif
            [[maybe_unused]] u32 v37 = static_cast<u32>(c19 + 584u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c38 = botw::abi::call<u32>(0x03a756f4u, v37);
#else
            [[maybe_unused]] const u32 c38 = 0u;
#endif
            m39 = c38;
        }
        m40 = m39;
        m41 = c19;
    }
    return m41;
}

[[maybe_unused]] u32 fwdHelper5_03ab438c(u32 a0) {
    [[maybe_unused]] u32 m22 = 0u;
    [[maybe_unused]] u32 m23 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a82f34u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 380u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a7e38cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x0000021cu);
        [[maybe_unused]] u32 m8 = 0u;
        [[maybe_unused]] u32 m9 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a4d9f4u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((v3 + 24u), 0x1036816cu);
            m8 = c4;
            m9 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 m7 = c5;
            if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a4d9f4u, c5);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                writeGuestU32((c5 + 24u), 0x1036816cu);
                m7 = c6;
            }
            m8 = m7;
            m9 = c5;
        }
        m22 = m8;
        m23 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x0000023cu);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m21 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a82f34u, c10);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = static_cast<u32>(c10 + 380u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03a7e38cu, v12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            [[maybe_unused]] u32 v14 = static_cast<u32>(c10 + 0x0000021cu);
            [[maybe_unused]] u32 m19 = 0u;
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03a4d9f4u, v14);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                writeGuestU32((v14 + 24u), 0x1036816cu);
                m19 = c15;
                m20 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
                [[maybe_unused]] const u32 c16 = 0u;
#endif
                [[maybe_unused]] u32 m18 = c16;
                if (static_cast<s32>(c16) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03a4d9f4u, c16);
#else
                    [[maybe_unused]] const u32 c17 = 0u;
#endif
                    writeGuestU32((c16 + 24u), 0x1036816cu);
                    m18 = c17;
                }
                m19 = m18;
                m20 = c16;
            }
            m21 = m19;
        }
        m22 = m21;
        m23 = c10;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper5_03abb57c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 m18 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
        writeGuestU32(a0, 0x10369b74u);
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 v2 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 =
                botw::abi::call<u32>(0x030a9eb8u, v2, v0, a2, a3, a4, 0x10369b74u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = readGuestU32((c3 + 12u));
            [[maybe_unused]] u32 v5 = readGuestU32((v4 + 60u));
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 8u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, c3, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((a0 + 4u), 0x00000000u);
            writeGuestU32((a0 + 8u), 0x00000000u);
            m8 = c7;
        }
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 0x00000020u);
        [[maybe_unused]] u32 m14 = m8;
        if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 44u), 0x10369a88u);
            [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 32u);
            writeGuestU32((a0 + 48u), 0x10369a98u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03abdcd4u, v10);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x030a5ab4u, v12, 0x00000000u);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            m14 = c13;
        }
        [[maybe_unused]] u32 v15 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m17 = m14;
        if (static_cast<s32>(v15) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            m17 = c16;
        }
        m18 = m17;
    }
    return m18;
}

[[maybe_unused]] u32 fwdHelper5_03abc3bc(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 28u), 0x10369b90u);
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
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU8((a0 + 12u), static_cast<u8>(0x00000001u));
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000014u);
        writeGuestU32((a0 + 8u), 0x00000000u);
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
        m12 = m4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
            writeGuestU32((c5 + 28u), 0x10369b90u);
            [[maybe_unused]] u32 m7 = 0u;
            if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
                writeGuestU32(c5, 0x00000000u);
                m7 = c5;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c6, 0x00000000u);
                }
                m7 = c6;
            }
            writeGuestU32((c5 + 16u), 0x00000000u);
            writeGuestU32((c5 + 4u), 0x00000000u);
            writeGuestU8((c5 + 12u), static_cast<u8>(0x00000001u));
            [[maybe_unused]] u32 v8 = static_cast<u32>(c5 + 0x00000014u);
            writeGuestU32((c5 + 8u), 0x00000000u);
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
            m11 = m10;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_03abc63c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047eb7cu);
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
            writeGuestU32((v2 + 12u), 0x10369be0u);
            m4 = c3;
        }
        writeGuestU32(0x1047eb80u, v2);
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c1, 0x10369bc8u);
        }
        writeGuestU32(0x1047eb7cu, c1);
        m5 = m4;
        m6 = c1;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper5_03abc9a4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047eb84u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00004738u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10369c88u);
            m4 = c3;
        }
        writeGuestU32(0x1047eb88u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03abc824u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047eb84u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03abce00(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m46 = 0u;
    [[maybe_unused]] u32 m47 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m20 = 0u;
        [[maybe_unused]] u32 m21 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 12u);
                writeGuestU32(a0, v0);
                writeGuestU32((a0 + 8u), 0x00000080u);
                writeGuestU32((a0 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 =
                    botw::abi::call<u32>(0x030b0fbcu, a0, a1, a2, 0x10263950u, 0x00000080u);
#else
                [[maybe_unused]] const u32 c1 = 0u;
#endif
                m6 = c1;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                [[maybe_unused]] u32 m5 = c2;
                if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 12u);
                    writeGuestU32(c2, v3);
                    writeGuestU32((c2 + 8u), 0x00000080u);
                    writeGuestU32((c2 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030b0fbcu, c2);
#else
                    [[maybe_unused]] const u32 c4 = 0u;
#endif
                    m5 = c4;
                }
                m6 = m5;
            }
            [[maybe_unused]] u32 v7 = readGuestU32(a0);
            writeGuestU32((a0 + 4u), 0x10369c10u);
            [[maybe_unused]] u32 v8 = readGuestU8(0x10263a00u);
            writeGuestU8(v7, static_cast<u8>(v8));
            m20 = m6;
            m21 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x0000008cu);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 m19 = c9;
            if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m16 = 0u;
                if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 12u);
                    writeGuestU32(c9, v10);
                    writeGuestU32((c9 + 8u), 0x00000080u);
                    writeGuestU32((c9 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x030b0fbcu, c9);
#else
                    [[maybe_unused]] const u32 c11 = 0u;
#endif
                    m16 = c11;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c12 = 0u;
#endif
                    [[maybe_unused]] u32 m15 = c12;
                    if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                        [[maybe_unused]] u32 v13 = static_cast<u32>(c9 + 12u);
                        writeGuestU32(c12, v13);
                        writeGuestU32((c12 + 8u), 0x00000080u);
                        writeGuestU32((c12 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030b0fbcu, c12);
#else
                        [[maybe_unused]] const u32 c14 = 0u;
#endif
                        m15 = c14;
                    }
                    m16 = m15;
                }
                [[maybe_unused]] u32 v17 = readGuestU32(c9);
                writeGuestU32((c9 + 4u), 0x10369c10u);
                [[maybe_unused]] u32 v18 = readGuestU8(0x10263a00u);
                writeGuestU8(v17, static_cast<u8>(v18));
                m19 = m16;
            }
            m20 = m19;
            m21 = c9;
        }
        writeGuestU32((a0 + 4u), 0x10369c40u);
        m46 = m20;
        m47 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x0308e578u, 0x0000008cu);
#else
        [[maybe_unused]] const u32 c22 = 0u;
#endif
        [[maybe_unused]] u32 m45 = c22;
        if (static_cast<s32>(c22) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m43 = 0u;
            [[maybe_unused]] u32 m44 = 0u;
            if (static_cast<s32>(c22) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m29 = 0u;
                if (static_cast<s32>(c22) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 v23 = static_cast<u32>(c22 + 12u);
                    writeGuestU32(c22, v23);
                    writeGuestU32((c22 + 8u), 0x00000080u);
                    writeGuestU32((c22 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x030b0fbcu, c22);
#else
                    [[maybe_unused]] const u32 c24 = 0u;
#endif
                    m29 = c24;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c25 = 0u;
#endif
                    [[maybe_unused]] u32 m28 = c25;
                    if (static_cast<s32>(c25) != static_cast<s32>(0x00000000u)) {
                        [[maybe_unused]] u32 v26 = static_cast<u32>(c22 + 12u);
                        writeGuestU32(c25, v26);
                        writeGuestU32((c25 + 8u), 0x00000080u);
                        writeGuestU32((c25 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x030b0fbcu, c25);
#else
                        [[maybe_unused]] const u32 c27 = 0u;
#endif
                        m28 = c27;
                    }
                    m29 = m28;
                }
                [[maybe_unused]] u32 v30 = readGuestU32(c22);
                writeGuestU32((c22 + 4u), 0x10369c10u);
                [[maybe_unused]] u32 v31 = readGuestU8(0x10263a00u);
                writeGuestU8(v30, static_cast<u8>(v31));
                m43 = m29;
                m44 = c22;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c32 = botw::abi::call<u32>(0x0308e578u, 0x0000008cu);
#else
                [[maybe_unused]] const u32 c32 = 0u;
#endif
                [[maybe_unused]] u32 m42 = c32;
                if (static_cast<s32>(c32) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m39 = 0u;
                    if (static_cast<s32>(c32) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v33 = static_cast<u32>(c32 + 12u);
                        writeGuestU32(c32, v33);
                        writeGuestU32((c32 + 8u), 0x00000080u);
                        writeGuestU32((c32 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c34 = botw::abi::call<u32>(0x030b0fbcu, c32);
#else
                        [[maybe_unused]] const u32 c34 = 0u;
#endif
                        m39 = c34;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c35 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c35 = 0u;
#endif
                        [[maybe_unused]] u32 m38 = c35;
                        if (static_cast<s32>(c35) != static_cast<s32>(0x00000000u)) {
                            [[maybe_unused]] u32 v36 = static_cast<u32>(c32 + 12u);
                            writeGuestU32(c35, v36);
                            writeGuestU32((c35 + 8u), 0x00000080u);
                            writeGuestU32((c35 + 4u), 0x10263950u);
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c37 = botw::abi::call<u32>(0x030b0fbcu, c35);
#else
                            [[maybe_unused]] const u32 c37 = 0u;
#endif
                            m38 = c37;
                        }
                        m39 = m38;
                    }
                    [[maybe_unused]] u32 v40 = readGuestU32(c32);
                    writeGuestU32((c32 + 4u), 0x10369c10u);
                    [[maybe_unused]] u32 v41 = readGuestU8(0x10263a00u);
                    writeGuestU8(v40, static_cast<u8>(v41));
                    m42 = m39;
                }
                m43 = m42;
                m44 = c32;
            }
            writeGuestU32((c22 + 4u), 0x10369c40u);
            m45 = m43;
        }
        m46 = m45;
        m47 = c22;
    }
    return m47;
}

[[maybe_unused]] u32 fwdHelper5_03ac2adc(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047eb9cu);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x000001a0u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1036a248u);
            m4 = c3;
        }
        writeGuestU32(0x1047eba0u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03ac2994u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047eb9cu, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03ac51f4(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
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
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a74684u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 0x00000030u);
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
            writeGuestU32(v4, 0x00000000u);
            m6 = v4;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c5, 0x00000000u);
            }
            m6 = c5;
        }
        m16 = m6;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000038u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m9 = 0u;
            if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
                writeGuestU32((c7 + 4u), 0x00000000u);
                writeGuestU32(c7, 0x00000000u);
                m9 = c7;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c8 + 4u), 0x00000000u);
                    writeGuestU32(c8, 0x00000000u);
                }
                m9 = c8;
            }
            [[maybe_unused]] u32 v10 = static_cast<u32>(c7 + 8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a74684u, v10);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            [[maybe_unused]] u32 v12 = static_cast<u32>(c7 + 0x00000030u);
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
            m15 = m14;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_03ad1d40(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 140u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 12u), a1);
        [[maybe_unused]] u32 v3 = (a2 >> 2);
        writeGuestU32((a0 + 16u), v3);
    }
    return c2;
}

[[maybe_unused]] u32 fwdHelper5_03ad1fd0(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 140u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 12u), a1);
        [[maybe_unused]] u32 v3 = (a2 >> 2);
        writeGuestU32((a0 + 16u), v3);
    }
    return c2;
}

[[maybe_unused]] u32 fwdHelper5_03add81c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ebc8u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000264u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1036cf6cu);
            m4 = c3;
        }
        writeGuestU32(0x1047ebccu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03add7b0u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ebc8u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03adf8dc(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 140u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(v1, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 12u), a1);
        [[maybe_unused]] u32 v3 = (a2 >> 2);
        writeGuestU32((a0 + 16u), v3);
    }
    return c2;
}

[[maybe_unused]] u32 fwdHelper5_03ae07f0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ec48u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x000006d0u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1036d7ecu);
            m4 = c3;
        }
        writeGuestU32(0x1047ec4cu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03ae0364u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ec48u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03ae2f70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 m12 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
        writeGuestU32((a0 + 88u), 0x1036d88cu);
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 20u));
            [[maybe_unused]] u32 v2 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 =
                botw::abi::call<u32>(0x030a9eb8u, v2, v0, a2, a3, a4, 0x1036d88cu);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = readGuestU32((c3 + 12u));
            [[maybe_unused]] u32 v5 = readGuestU32((v4 + 60u));
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 24u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, c3, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((a0 + 20u), 0x00000000u);
            writeGuestU32((a0 + 24u), 0x00000000u);
            m8 = c7;
        }
        [[maybe_unused]] u32 v9 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m11 = m8;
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

[[maybe_unused]] void fwdHelper5_03ae4b3c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 412u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((v0 + 180u));
        return;
    }
    [[maybe_unused]] u32 v2 = readGuestU32(0x1036d974u);
    return;
}

[[maybe_unused]] u32 fwdHelper5_03ae8654(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ec78u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000398u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1036df90u);
            m4 = c3;
        }
        writeGuestU32(0x1047ec7cu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03ae8458u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ec78u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03ae8a88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = (a1 << 2);
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x10480000u);
    [[maybe_unused]] u32 v2 = readGuestU32((v1 - 5008u));
    [[maybe_unused]] u32 m4 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, v2);
        writeGuestU32((a0 + 4u), 0x10263910u);
        m4 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 =
            botw::abi::call<u32>(0x0308e578u, 0x00000008u, a1, a2, a3, a4, a5, a6, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c3, v2);
            writeGuestU32((c3 + 4u), 0x10263910u);
        }
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper5_03aee038(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x00000004u);
        writeGuestU32((a0 + 4u), 0xffffffffu);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32((v1 + 4u), 0x10263910u);
            writeGuestU32(v1, 0x1036e098u);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0308e578u, 0x00000008u, a1, a2, a3, a4, a5, 0xffffffffu, v0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c2 + 4u), 0x10263910u);
                writeGuestU32(c2, 0x1036e098u);
            }
            m3 = c2;
        }
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = static_cast<u32>(c4 + 4u);
            writeGuestU32(c4, 0x00000000u);
            [[maybe_unused]] u32 v6 = static_cast<u32>(v5 + 0x00000004u);
            writeGuestU32((c4 + 4u), 0xffffffffu);
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
                writeGuestU32((v6 + 4u), 0x10263910u);
                writeGuestU32(v6, 0x1036e098u);
                m8 = v6;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c7 + 4u), 0x10263910u);
                    writeGuestU32(c7, 0x1036e098u);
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

[[maybe_unused]] u32 fwdHelper5_03aee0d0(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU32(a0, 0xffffffffu);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 4u), 0x10263910u);
            writeGuestU32(v0, 0x1036e0a4u);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c1 + 4u), 0x10263910u);
                writeGuestU32(c1, 0x1036e0a4u);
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
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x00000004u);
            writeGuestU32(c3, 0xffffffffu);
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
                writeGuestU32((v4 + 4u), 0x10263910u);
                writeGuestU32(v4, 0x1036e0a4u);
                m6 = v4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c5 + 4u), 0x10263910u);
                    writeGuestU32(c5, 0x1036e0a4u);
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

[[maybe_unused]] void fwdHelper5_03af7c3c(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 100);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(m4 + 4u);
    if (static_cast<s32>(a2) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(v5, 0x00000000u);
        return;
    }
    [[maybe_unused]] u32 v6 = readGuestU32(v5);
    [[maybe_unused]] u32 v7 = (v6 | 0xffffffffu);
    writeGuestU32(v5, v7);
    return;
}

[[maybe_unused]] void fwdHelper5_03af8ab4(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 1152);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(m4 + 4u);
    if (static_cast<s32>(a2) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(v5, 0x00000000u);
        return;
    }
    [[maybe_unused]] u32 v6 = readGuestU32(v5);
    [[maybe_unused]] u32 v7 = (v6 | 0xffffffffu);
    writeGuestU32(v5, v7);
    return;
}

[[maybe_unused]] void fwdHelper5_03afe3e8(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 100);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(m4 + 4u);
    if (static_cast<s32>(a2) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(v5, 0x00000000u);
        return;
    }
    [[maybe_unused]] u32 v6 = readGuestU32(v5);
    [[maybe_unused]] u32 v7 = (v6 | 0xffffffffu);
    writeGuestU32(v5, v7);
    return;
}

[[maybe_unused]] void fwdHelper5_03aff284(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m4 = v1;
    if (a1 < v0) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(a1) * 1152);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(m4 + 4u);
    if (static_cast<s32>(a2) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(v5, 0x00000000u);
        return;
    }
    [[maybe_unused]] u32 v6 = readGuestU32(v5);
    [[maybe_unused]] u32 v7 = (v6 | 0xffffffffu);
    writeGuestU32(v5, v7);
    return;
}

[[maybe_unused]] u32 fwdHelper5_03b24510(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU8(a0, static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000002u);
        writeGuestU32((a0 + 8u), 0x10372740u);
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
        writeGuestU32((a0 + 4u), 0x00000000u);
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            writeGuestU8(c3, static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x00000002u);
            writeGuestU32((c3 + 8u), 0x10372740u);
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
            writeGuestU32((c3 + 4u), 0x00000000u);
            m7 = m6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper5_03b2b364(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 48u));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 236u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b39bb4u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 24u));
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 252u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v4, a0);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        m6 = c5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper5_03b2b458(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 48u));
    [[maybe_unused]] u32 m23 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 172u));
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 176u));
        [[maybe_unused]] u32 m5 = a7;
        [[maybe_unused]] u32 m6 = v2;
        if (a2 < v1) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(a2) * 752);
            [[maybe_unused]] u32 v4 = (v2 + v3);
            m5 = v3;
            m6 = v4;
        }
        [[maybe_unused]] u32 v7 = readGuestU8((m6 + 180u));
        [[maybe_unused]] u32 m22 = a0;
        if (static_cast<s32>(v7) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 236u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 =
                botw::abi::call<u32>(0x03b39ee4u, v8, a1, a2, a5, a4, a5, a6, m5);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 v10 = readGuestU32((a0 + 172u));
            [[maybe_unused]] u32 v11 = readGuestU32((a0 + 176u));
            [[maybe_unused]] u32 v12 = readGuestU32((a0 + 24u));
            [[maybe_unused]] u32 m15 = v10;
            [[maybe_unused]] u32 m16 = v11;
            if (a2 < v10) {
                [[maybe_unused]] u32 v13 = static_cast<u32>(static_cast<s32>(a2) * 752);
                [[maybe_unused]] u32 v14 = (v11 + v13);
                m15 = v13;
                m16 = v14;
            }
            [[maybe_unused]] u32 v17 = readGuestU32((v12 + 268u));
            [[maybe_unused]] u32 v18 = static_cast<u32>(a0 + 236u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c19 =
                botw::abi::call<u32>(v17, a0, a1, a2, a3, a4, m16, v18, v12);
#else
            [[maybe_unused]] const u32 c19 = 0u;
#endif
            [[maybe_unused]] u32 v20 = static_cast<u32>(a0 + 236u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x03b3a2a4u, v20);
#else
            [[maybe_unused]] const u32 c21 = 0u;
#endif
            m22 = c21;
        }
        m23 = m22;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper5_03b2c490(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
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
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000008u);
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
        writeGuestU32((a0 + 16u), a1);
        m12 = m4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m7 = 0u;
            if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
                writeGuestU32((c5 + 4u), 0x00000000u);
                writeGuestU32(c5, 0x00000000u);
                m7 = c5;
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
            [[maybe_unused]] u32 v8 = static_cast<u32>(c5 + 0x00000008u);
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
            writeGuestU32((c5 + 16u), a1);
            m11 = m10;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper5_03b31414(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m12 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 536u));
        [[maybe_unused]] u32 m8 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 532u));
            [[maybe_unused]] u32 v2 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a9eb8u, v2, v0);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = readGuestU32((c3 + 12u));
            [[maybe_unused]] u32 v5 = readGuestU32((v4 + 60u));
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 536u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(v5, c3, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((a0 + 532u), 0x00000000u);
            writeGuestU32((a0 + 536u), 0x00000000u);
            m8 = c7;
        }
        [[maybe_unused]] u32 v9 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m11 = m8;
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

[[maybe_unused]] u32 fwdHelper5_03b3d840(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ed28u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x0000016cu, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10374f70u);
            m4 = c3;
        }
        writeGuestU32(0x1047ed2cu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b3d64cu, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ed28u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03b3e770(u32 a0) {
    [[maybe_unused]] u32 m22 = 0u;
    [[maybe_unused]] u32 m23 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x0000002cu);
        writeGuestU32(a0, 0x10375074u);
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
        writeGuestU32((a0 + 68u), 0x00000000u);
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000048u);
        writeGuestU32((a0 + 56u), 0x00000000u);
        writeGuestU32((a0 + 52u), 0x00000000u);
        writeGuestU32((a0 + 60u), 0x00000000u);
        writeGuestU32((a0 + 64u), 0x00000000u);
        [[maybe_unused]] u32 m8 = 0u;
        [[maybe_unused]] u32 m9 = 0u;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a4d9f4u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((v3 + 24u), 0x10375024u);
            m8 = c4;
            m9 = v3;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 m7 = c5;
            if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a4d9f4u, c5);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                writeGuestU32((c5 + 24u), 0x10375024u);
                m7 = c6;
            }
            m8 = m7;
            m9 = c5;
        }
        writeGuestU32((a0 + 100u), 0x03b3eeecu);
        m22 = m8;
        m23 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000080u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m21 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
            writeGuestU32((c10 + 20u), 0x00000000u);
            writeGuestU32((c10 + 24u), 0x00000000u);
            [[maybe_unused]] u32 v11 = static_cast<u32>(c10 + 0x0000002cu);
            writeGuestU32(c10, 0x10375074u);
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
            writeGuestU32((c10 + 68u), 0x00000000u);
            [[maybe_unused]] u32 v14 = static_cast<u32>(c10 + 0x00000048u);
            writeGuestU32((c10 + 56u), 0x00000000u);
            writeGuestU32((c10 + 52u), 0x00000000u);
            writeGuestU32((c10 + 60u), 0x00000000u);
            writeGuestU32((c10 + 64u), 0x00000000u);
            [[maybe_unused]] u32 m19 = 0u;
            [[maybe_unused]] u32 m20 = 0u;
            if (static_cast<s32>(v14) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03a4d9f4u, v14);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                writeGuestU32((v14 + 24u), 0x10375024u);
                m19 = c15;
                m20 = v14;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
                [[maybe_unused]] const u32 c16 = 0u;
#endif
                [[maybe_unused]] u32 m18 = c16;
                if (static_cast<s32>(c16) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03a4d9f4u, c16);
#else
                    [[maybe_unused]] const u32 c17 = 0u;
#endif
                    writeGuestU32((c16 + 24u), 0x10375024u);
                    m18 = c17;
                }
                m19 = m18;
                m20 = c16;
            }
            writeGuestU32((c10 + 100u), 0x03b3eeecu);
            m21 = m19;
        }
        m22 = m21;
        m23 = c10;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper5_03b3e844(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ed30u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000080u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10375064u);
            m4 = c3;
        }
        writeGuestU32(0x1047ed34u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b3e770u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ed30u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03b3f294(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ed38u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x0000015cu, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x103751d8u);
            m4 = c3;
        }
        writeGuestU32(0x1047ed3cu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b3f114u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ed38u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03b40250(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m32 = 0u;
    [[maybe_unused]] u32 m33 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000014u);
        writeGuestU32(a0, 0x10377e08u);
        [[maybe_unused]] u32 m11 = 0u;
        [[maybe_unused]] u32 m12 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m2 = 0u;
            if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
                writeGuestU32(v0, 0x00000000u);
                writeGuestU32((v0 + 8u), 0x00000000u);
                writeGuestU32((v0 + 4u), 0x00000000u);
                m2 = v0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 =
                    botw::abi::call<u32>(0x0308e578u, 0x0000000cu, a1, a2, a3, a4, a5, 0x10377e08u);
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
            [[maybe_unused]] u32 v3 = static_cast<u32>(v0 + 12u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308ea24u, v0, 0x000000c8u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m11 = c4;
            m12 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 =
                botw::abi::call<u32>(0x0308e578u, 0x0000032cu, a1, a2, a3, a4, a5, 0x10377e08u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 m10 = c5;
            if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m7 = 0u;
                if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
                    writeGuestU32(c5, 0x00000000u);
                    writeGuestU32((c5 + 8u), 0x00000000u);
                    writeGuestU32((c5 + 4u), 0x00000000u);
                    m7 = c5;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c6, 0x00000000u);
                        writeGuestU32((c6 + 8u), 0x00000000u);
                        writeGuestU32((c6 + 4u), 0x00000000u);
                    }
                    m7 = c6;
                }
                [[maybe_unused]] u32 v8 = static_cast<u32>(c5 + 12u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 =
                    botw::abi::call<u32>(0x0308ea24u, c5, 0x000000c8u, v8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                m10 = c9;
            }
            m11 = m10;
            m12 = c5;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 832u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 =
            botw::abi::call<u32>(0x0420cbd8u, v13, 0x00000006u, 0x00000060u, 0x03a7c1dcu);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        writeGuestU8((a0 + 1408u), static_cast<u8>(0x00000001u));
        m32 = c14;
        m33 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x0308e578u, 0x00000584u);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m31 = c15;
        if (static_cast<s32>(c15) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v16 = static_cast<u32>(c15 + 0x00000014u);
            writeGuestU32(c15, 0x10377e08u);
            [[maybe_unused]] u32 m27 = 0u;
            [[maybe_unused]] u32 m28 = 0u;
            if (static_cast<s32>(v16) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m18 = 0u;
                if (static_cast<s32>(v16) != static_cast<s32>(0u)) {
                    writeGuestU32(v16, 0x00000000u);
                    writeGuestU32((v16 + 8u), 0x00000000u);
                    writeGuestU32((v16 + 4u), 0x00000000u);
                    m18 = v16;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c17 = 0u;
#endif
                    if (static_cast<s32>(c17) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32(c17, 0x00000000u);
                        writeGuestU32((c17 + 8u), 0x00000000u);
                        writeGuestU32((c17 + 4u), 0x00000000u);
                    }
                    m18 = c17;
                }
                [[maybe_unused]] u32 v19 = static_cast<u32>(v16 + 12u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c20 =
                    botw::abi::call<u32>(0x0308ea24u, v16, 0x000000c8u, v19);
#else
                [[maybe_unused]] const u32 c20 = 0u;
#endif
                m27 = c20;
                m28 = v16;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x0308e578u, 0x0000032cu);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                [[maybe_unused]] u32 m26 = c21;
                if (static_cast<s32>(c21) != static_cast<s32>(0u)) {
                    [[maybe_unused]] u32 m23 = 0u;
                    if (static_cast<s32>(c21) != static_cast<s32>(0u)) {
                        writeGuestU32(c21, 0x00000000u);
                        writeGuestU32((c21 + 8u), 0x00000000u);
                        writeGuestU32((c21 + 4u), 0x00000000u);
                        m23 = c21;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c22 =
                            botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                        [[maybe_unused]] const u32 c22 = 0u;
#endif
                        if (static_cast<s32>(c22) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32(c22, 0x00000000u);
                            writeGuestU32((c22 + 8u), 0x00000000u);
                            writeGuestU32((c22 + 4u), 0x00000000u);
                        }
                        m23 = c22;
                    }
                    [[maybe_unused]] u32 v24 = static_cast<u32>(c21 + 12u);
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c25 =
                        botw::abi::call<u32>(0x0308ea24u, c21, 0x000000c8u, v24);
#else
                    [[maybe_unused]] const u32 c25 = 0u;
#endif
                    m26 = c25;
                }
                m27 = m26;
                m28 = c21;
            }
            [[maybe_unused]] u32 v29 = static_cast<u32>(c15 + 832u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c30 =
                botw::abi::call<u32>(0x0420cbd8u, v29, 0x00000006u, 0x00000060u, 0x03a7c1dcu);
#else
            [[maybe_unused]] const u32 c30 = 0u;
#endif
            writeGuestU8((c15 + 1408u), static_cast<u8>(0x00000001u));
            m31 = c30;
        }
        m32 = m31;
        m33 = c15;
    }
    return m33;
}

[[maybe_unused]] u32 fwdHelper5_03b40314(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ed58u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000584u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10377df8u);
            m4 = c3;
        }
        writeGuestU32(0x1047ed5cu, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b40250u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ed58u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03b485cc(u32 a0) {
    if (a0 <= 0x0003u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x10370000u);
        [[maybe_unused]] u32 v1 = readGuestU8((v0 + 32624u));
        return v1;
    }
    if (a0 == 0x0005u) {
        return 0x00000005u;
    }
    return 0x00000004u;
}

[[maybe_unused]] u32 fwdHelper5_03b4917c(u32 a0) {
    [[maybe_unused]] u32 m30 = 0u;
    [[maybe_unused]] u32 m31 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 20u);
        writeGuestU32(a0, 0x103780b4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000002u, 0x00000018u, 0x03b49dc0u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000044u);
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
        [[maybe_unused]] u32 v5 = readGuestU32(0x1037816cu);
        writeGuestU32((a0 + 76u), 0x00000000u);
        [[maybe_unused]] u32 v6 = readGuestU32(0x10378170u);
        writeGuestU32((a0 + 72u), 0x00000001u);
        writeGuestU32((a0 + 92u), v5);
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 0x00000064u);
        writeGuestU32((a0 + 96u), v6);
        [[maybe_unused]] u32 m13 = 0u;
        if (static_cast<s32>(v7) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v8 = readGuestU32(0x10378174u);
            [[maybe_unused]] u32 v9 = readGuestU32(0x10378178u);
            writeGuestU32(v7, v8);
            writeGuestU32((v7 + 4u), v9);
            m13 = v7;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v11 = readGuestU32(0x10378174u);
                [[maybe_unused]] u32 v12 = readGuestU32(0x10378178u);
                writeGuestU32(c10, v11);
                writeGuestU32((c10 + 4u), v12);
            }
            m13 = c10;
        }
        m30 = m13;
        m31 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x0000006cu);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 m29 = c14;
        if (static_cast<s32>(c14) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v15 = static_cast<u32>(c14 + 20u);
            writeGuestU32(c14, 0x103780b4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 =
                botw::abi::call<u32>(0x0420cbd8u, v15, 0x00000002u, 0x00000018u, 0x03b49dc0u);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            [[maybe_unused]] u32 v17 = static_cast<u32>(c14 + 0x00000044u);
            [[maybe_unused]] u32 m19 = 0u;
            if (static_cast<s32>(v17) != static_cast<s32>(0u)) {
                writeGuestU32(v17, 0x00000000u);
                m19 = v17;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c18 = 0u;
#endif
                if (static_cast<s32>(c18) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c18, 0x00000000u);
                }
                m19 = c18;
            }
            [[maybe_unused]] u32 v20 = readGuestU32(0x1037816cu);
            writeGuestU32((c14 + 76u), 0x00000000u);
            [[maybe_unused]] u32 v21 = readGuestU32(0x10378170u);
            writeGuestU32((c14 + 72u), 0x00000001u);
            writeGuestU32((c14 + 92u), v20);
            [[maybe_unused]] u32 v22 = static_cast<u32>(c14 + 0x00000064u);
            writeGuestU32((c14 + 96u), v21);
            [[maybe_unused]] u32 m28 = 0u;
            if (static_cast<s32>(v22) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v23 = readGuestU32(0x10378174u);
                [[maybe_unused]] u32 v24 = readGuestU32(0x10378178u);
                writeGuestU32(v22, v23);
                writeGuestU32((v22 + 4u), v24);
                m28 = v22;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c25 = 0u;
#endif
                if (static_cast<s32>(c25) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v26 = readGuestU32(0x10378174u);
                    [[maybe_unused]] u32 v27 = readGuestU32(0x10378178u);
                    writeGuestU32(c25, v26);
                    writeGuestU32((c25 + 4u), v27);
                }
                m28 = c25;
            }
            m29 = m28;
        }
        m30 = m29;
        m31 = c14;
    }
    return m31;
}

[[maybe_unused]] u32 fwdHelper5_03b4925c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ee5cu);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x0000006cu, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x1037819cu);
            m4 = c3;
        }
        writeGuestU32(0x1047ee60u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b4917cu, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ee5cu, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03b49ae4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 68u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 v2 = (v1 ^ 0x0001u);
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 84u));
        [[maybe_unused]] u32 v4 = readGuestU32((v3 + 28u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b5006cu, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = readGuestU32((v3 + 40u));
        [[maybe_unused]] u32 v7 = (v6 | 0x0002u);
        writeGuestU32((v3 + 40u), v7);
        m8 = c5;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper5_03b49dc0(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000008u);
        [[maybe_unused]] u32 m2 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((v0 + 12u), 0x00000000u);
            writeGuestU32(v0, 0x00000000u);
            writeGuestU32((v0 + 8u), 0x00000000u);
            writeGuestU32((v0 + 4u), 0x00000000u);
            m2 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c1 + 12u), 0x00000000u);
                writeGuestU32(c1, 0x00000000u);
                writeGuestU32((c1 + 8u), 0x00000000u);
                writeGuestU32((c1 + 4u), 0x00000000u);
            }
            m2 = c1;
        }
        m8 = m2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 0x00000008u);
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(v4) != static_cast<s32>(0u)) {
                writeGuestU32((v4 + 12u), 0x00000000u);
                writeGuestU32(v4, 0x00000000u);
                writeGuestU32((v4 + 8u), 0x00000000u);
                writeGuestU32((v4 + 4u), 0x00000000u);
                m6 = v4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c5 + 12u), 0x00000000u);
                    writeGuestU32(c5, 0x00000000u);
                    writeGuestU32((c5 + 8u), 0x00000000u);
                    writeGuestU32((c5 + 4u), 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper5_03b4a100(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a7e38cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000000a0u);
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32(v1, 0x000000ffu);
            m3 = v1;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c2, 0x000000ffu);
            }
            m3 = c2;
        }
        writeGuestU8((a0 + 166u), static_cast<u8>(a1));
        writeGuestU16((a0 + 164u), static_cast<u16>(a2));
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x000000a8u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a7e38cu, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 0x000000a0u);
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
                writeGuestU32(v6, 0x000000ffu);
                m8 = v6;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32(c7, 0x000000ffu);
                }
                m8 = c7;
            }
            writeGuestU8((c4 + 166u), static_cast<u8>(a1));
            writeGuestU16((c4 + 164u), static_cast<u16>(a2));
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper5_03b4a340(u32 a0) {
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000014u);
        writeGuestU32(a0, 0x103782a0u);
        [[maybe_unused]] u32 m5 = 0u;
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a4d9f4u, v0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            writeGuestU32((v0 + 24u), 0x10378280u);
            m5 = c1;
            m6 = v0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m4 = c2;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a4d9f4u, c2);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                writeGuestU32((c2 + 24u), 0x10378280u);
                m4 = c3;
            }
            m5 = m4;
            m6 = c2;
        }
        m16 = m5;
        m17 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c7;
        if (static_cast<s32>(c7) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v8 = static_cast<u32>(c7 + 0x00000014u);
            writeGuestU32(c7, 0x103782a0u);
            [[maybe_unused]] u32 m13 = 0u;
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(v8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03a4d9f4u, v8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                writeGuestU32((v8 + 24u), 0x10378280u);
                m13 = c9;
                m14 = v8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
                [[maybe_unused]] const u32 c10 = 0u;
#endif
                [[maybe_unused]] u32 m12 = c10;
                if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a4d9f4u, c10);
#else
                    [[maybe_unused]] const u32 c11 = 0u;
#endif
                    writeGuestU32((c10 + 24u), 0x10378280u);
                    m12 = c11;
                }
                m13 = m12;
                m14 = c10;
            }
            m15 = m13;
        }
        m16 = m15;
        m17 = c7;
    }
    return m17;
}

[[maybe_unused]] u32 fwdHelper5_03b4a3c0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ee64u);
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000030u, a0, 0x00000004u);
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
            writeGuestU32((v2 + 12u), 0x10378290u);
            m4 = c3;
        }
        writeGuestU32(0x1047ee68u, v2);
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b4a340u, c1);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        writeGuestU32(0x1047ee64u, m6);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper5_03b4eecc(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 2188u));
    [[maybe_unused]] u32 m16 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 4u));
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 8u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03aea998u, v2, a1, v1, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = readGuestU8((a0 + 4u));
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 2188u));
        [[maybe_unused]] u32 v7 = static_cast<u32>(v5 + 2u);
        writeU32(stackBuf.ptr()->data() + 8u, v7);
        [[maybe_unused]] u32 v8 = readGuestU32((v6 + 32u));
        [[maybe_unused]] u32 v9 = (v8 & 0x00000001u);
        [[maybe_unused]] u32 m15 = c4;
        if (static_cast<s32>(v9) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v10 = readGuestU32((v6 + 36u));
            [[maybe_unused]] u32 v11 = readGuestU32((v10 + 12u));
            [[maybe_unused]] u32 v12 = static_cast<u32>(v6 + 36u);
            [[maybe_unused]] u8* v13 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(v11, v12, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
    }
    return m16;
}

[[maybe_unused]] u32 fwdHelper5_03b502a0(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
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
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000008u);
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
            [[maybe_unused]] u32 m7 = 0u;
            if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
                writeGuestU32((c5 + 4u), 0x00000000u);
                writeGuestU32(c5, 0x00000000u);
                m7 = c5;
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
            [[maybe_unused]] u32 v8 = static_cast<u32>(c5 + 0x00000008u);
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

[[maybe_unused]] u32 fwdHelper5_03b560f4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1047ee74u);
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
            writeGuestU32((v2 + 12u), 0x103a54f8u);
            m4 = c3;
        }
        writeGuestU32(0x1047ee78u, v2);
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c1, 0x103a54c8u);
        }
        writeGuestU32(0x1047ee74u, c1);
        m5 = m4;
        m6 = c1;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper5_03b5b460(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 256u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b5b374u, a0, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 404u));
    [[maybe_unused]] u32 m6 = c1;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 12u));
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(v2, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        writeGuestU32((a0 + 404u), 0x00000000u);
        m6 = c5;
    }
    writeGuestU8((a0 + 4u), static_cast<u8>(0x00000000u));
    writeGuestU32((a0 + 20u), 0xffffffffu);
    return c1;
}

[[maybe_unused]] u32 fwdHelper5_03b686fc(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m4 = a1;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(a1);
        [[maybe_unused]] u32 v2 = readGuestU32((v1 + 28u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(v2, a1, v0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x00000000u);
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper5_03b75db0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v1 = readGuestU32((v0 + 268u));
    [[maybe_unused]] u32 v2 = readGuestU8((v1 + 1874u));
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m34 = a0;
    if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 20u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(v0 + 1068u);
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v7 = static_cast<u32>(static_cast<s32>(v4) * 176);
        [[maybe_unused]] u32 v8 = readGuestU32((v0 + 348u));
        [[maybe_unused]] u32 v9 = static_cast<u32>(v3 + 10268u);
        [[maybe_unused]] u32 v10 = readGuestU32((v0 + 392u));
        [[maybe_unused]] u32 v11 = static_cast<u32>(v0 + 1156u);
        [[maybe_unused]] u32 v12 = readGuestU32((a0 + 12u));
        [[maybe_unused]] u32 v13 = (v8 + v7);
        [[maybe_unused]] u32 v14 = readGuestU32((v0 + 1204u));
        [[maybe_unused]] u32 v15 = static_cast<u32>(v13 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 =
            botw::abi::call<u32>(0x03b5e234u, v9, v10, v15, v5, v11, a5, v0, v8);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = readGuestU32((a0 + 20u));
        [[maybe_unused]] u32 v18 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v19 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v20 = static_cast<u32>(static_cast<s32>(v17) * 176);
        [[maybe_unused]] u32 v21 = readGuestU32((a0 + 12u));
        [[maybe_unused]] u32 v22 = static_cast<u32>(v19 + 1168u);
        [[maybe_unused]] u32 v23 = readGuestU32((v19 + 348u));
        [[maybe_unused]] u32 v24 = static_cast<u32>(v19 + 1068u);
        [[maybe_unused]] u32 v25 = readGuestU32((v19 + 392u));
        [[maybe_unused]] u32 v26 = (v23 + v20);
        [[maybe_unused]] u32 v27 = readGuestU32((v19 + 1216u));
        [[maybe_unused]] u32 v28 = static_cast<u32>(v3 + 10284u);
        [[maybe_unused]] u32 v29 = static_cast<u32>(v26 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c30 = botw::abi::call<u32>(0x03b5e754u, v28, v25, v29, v24, v22);
#else
        [[maybe_unused]] const u32 c30 = 0u;
#endif
        [[maybe_unused]] u32 v31 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v32 = readGuestU32(0x1047f004u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c33 = botw::abi::call<u32>(0x03b75d58u, v32, v31, v3);
#else
        [[maybe_unused]] const u32 c33 = 0u;
#endif
        m34 = c33;
    }
    return 0x00000001u;
}

} // namespace

BOTW_EXPORT(0x03a53784, &fwdHelper5_03a53784);
BOTW_EXPORT(0x03a53d28, &fwdHelper5_03a53d28);
BOTW_EXPORT(0x03a53df4, &fwdHelper5_03a53df4);
BOTW_EXPORT(0x03a54ab8, &fwdHelper5_03a54ab8);
BOTW_EXPORT(0x03a54b94, &fwdHelper5_03a54b94);
BOTW_EXPORT(0x03a5c0a0, &fwdHelper5_03a5c0a0);
BOTW_EXPORT(0x03a5c448, &fwdHelper5_03a5c448);
BOTW_EXPORT(0x03a5c59c, &fwdHelper5_03a5c59c);
BOTW_EXPORT(0x03a68a6c, &fwdHelper5_03a68a6c);
BOTW_EXPORT(0x03a74684, &fwdHelper5_03a74684);
BOTW_EXPORT(0x03a756f4, &fwdHelper5_03a756f4);
BOTW_EXPORT(0x03a770f4, &fwdHelper5_03a770f4);
BOTW_EXPORT(0x03a77fc8, &fwdHelper5_03a77fc8);
BOTW_EXPORT(0x03a78058, &fwdHelper5_03a78058);
BOTW_EXPORT(0x03a78ea8, &fwdHelper5_03a78ea8);
BOTW_EXPORT(0x03a79c10, &fwdHelper5_03a79c10);
BOTW_EXPORT(0x03a7c6bc, &fwdHelper5_03a7c6bc);
BOTW_EXPORT(0x03a7c790, &fwdHelper5_03a7c790);
BOTW_EXPORT(0x03a7dd38, &fwdHelper5_03a7dd38);
BOTW_EXPORT(0x03a81cdc, &fwdHelper5_03a81cdc);
BOTW_EXPORT(0x03a83618, &fwdHelper5_03a83618);
BOTW_EXPORT(0x03a847d8, &fwdHelper5_03a847d8);
BOTW_EXPORT(0x03a84854, &fwdHelper5_03a84854);
BOTW_EXPORT(0x03a900d8, &fwdHelper5_03a900d8);
BOTW_EXPORT(0x03a92040, &fwdHelper5_03a92040);
BOTW_EXPORT(0x03a920e0, &fwdHelper5_03a920e0);
BOTW_EXPORT(0x03a98728, &fwdHelper5_03a98728);
BOTW_EXPORT(0x03a99630, &fwdHelper5_03a99630);
BOTW_EXPORT(0x03a9d468, &fwdHelper5_03a9d468);
BOTW_EXPORT(0x03aa2708, &fwdHelper5_03aa2708);
BOTW_EXPORT(0x03aabe28, &fwdHelper5_03aabe28);
BOTW_EXPORT(0x03ab438c, &fwdHelper5_03ab438c);
BOTW_EXPORT(0x03abb57c, &fwdHelper5_03abb57c);
BOTW_EXPORT(0x03abc3bc, &fwdHelper5_03abc3bc);
BOTW_EXPORT(0x03abc63c, &fwdHelper5_03abc63c);
BOTW_EXPORT(0x03abc9a4, &fwdHelper5_03abc9a4);
BOTW_EXPORT(0x03abce00, &fwdHelper5_03abce00);
BOTW_EXPORT(0x03ac2adc, &fwdHelper5_03ac2adc);
BOTW_EXPORT(0x03ac51f4, &fwdHelper5_03ac51f4);
BOTW_EXPORT(0x03ad1d40, &fwdHelper5_03ad1d40);
BOTW_EXPORT(0x03ad1fd0, &fwdHelper5_03ad1fd0);
BOTW_EXPORT(0x03add81c, &fwdHelper5_03add81c);
BOTW_EXPORT(0x03adf8dc, &fwdHelper5_03adf8dc);
BOTW_EXPORT(0x03ae07f0, &fwdHelper5_03ae07f0);
BOTW_EXPORT(0x03ae2f70, &fwdHelper5_03ae2f70);
BOTW_EXPORT(0x03ae4b3c, &fwdHelper5_03ae4b3c);
BOTW_EXPORT(0x03ae8654, &fwdHelper5_03ae8654);
BOTW_EXPORT(0x03ae8a88, &fwdHelper5_03ae8a88);
BOTW_EXPORT(0x03aee038, &fwdHelper5_03aee038);
BOTW_EXPORT(0x03aee0d0, &fwdHelper5_03aee0d0);
BOTW_EXPORT(0x03af7c3c, &fwdHelper5_03af7c3c);
BOTW_EXPORT(0x03af8ab4, &fwdHelper5_03af8ab4);
BOTW_EXPORT(0x03afe3e8, &fwdHelper5_03afe3e8);
BOTW_EXPORT(0x03aff284, &fwdHelper5_03aff284);
BOTW_EXPORT(0x03b24510, &fwdHelper5_03b24510);
BOTW_EXPORT(0x03b2b364, &fwdHelper5_03b2b364);
BOTW_EXPORT(0x03b2b458, &fwdHelper5_03b2b458);
BOTW_EXPORT(0x03b2c490, &fwdHelper5_03b2c490);
BOTW_EXPORT(0x03b31414, &fwdHelper5_03b31414);
BOTW_EXPORT(0x03b3d840, &fwdHelper5_03b3d840);
BOTW_EXPORT(0x03b3e770, &fwdHelper5_03b3e770);
BOTW_EXPORT(0x03b3e844, &fwdHelper5_03b3e844);
BOTW_EXPORT(0x03b3f294, &fwdHelper5_03b3f294);
BOTW_EXPORT(0x03b40250, &fwdHelper5_03b40250);
BOTW_EXPORT(0x03b40314, &fwdHelper5_03b40314);
BOTW_EXPORT(0x03b485cc, &fwdHelper5_03b485cc);
BOTW_EXPORT(0x03b4917c, &fwdHelper5_03b4917c);
BOTW_EXPORT(0x03b4925c, &fwdHelper5_03b4925c);
BOTW_EXPORT(0x03b49ae4, &fwdHelper5_03b49ae4);
BOTW_EXPORT(0x03b49dc0, &fwdHelper5_03b49dc0);
BOTW_EXPORT(0x03b4a100, &fwdHelper5_03b4a100);
BOTW_EXPORT(0x03b4a340, &fwdHelper5_03b4a340);
BOTW_EXPORT(0x03b4a3c0, &fwdHelper5_03b4a3c0);
BOTW_EXPORT(0x03b4eecc, &fwdHelper5_03b4eecc);
BOTW_EXPORT(0x03b502a0, &fwdHelper5_03b502a0);
BOTW_EXPORT(0x03b560f4, &fwdHelper5_03b560f4);
BOTW_EXPORT(0x03b5b460, &fwdHelper5_03b5b460);
BOTW_EXPORT(0x03b686fc, &fwdHelper5_03b686fc);
BOTW_EXPORT(0x03b75db0, &fwdHelper5_03b75db0);
