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
[[maybe_unused]] u32 fwdHelper2_03070f8c(u32 a0) {
    [[maybe_unused]] u32 m4 = 0x00000001u;
    if (a0 != 0x0001u) {
        [[maybe_unused]] u32 m3 = 0x00000001u;
        if (a0 != 0x0006u) {
            [[maybe_unused]] u32 m2 = 0x00000001u;
            if (a0 != 0x0008u) {
                [[maybe_unused]] u32 m1 = 0u;
                if (a0 < 0x000au) {
                    m1 = 0x00000000u;
                } else {
                    [[maybe_unused]] u32 m0 = 0x00000001u;
                    if (a0 > 0x000bu) {
                        m0 = 0x00000000u;
                    }
                    m1 = m0;
                }
                m2 = m1;
            }
            m3 = m2;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_03078278(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 252u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 - 1u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03069c5cu, a0, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03070ed0u, c2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c3;
    [[maybe_unused]] u32 m8 = 0x00000000u;
    if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03077dc4u, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03078234u, a0);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x02fc5174u, c3, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
        m8 = c6;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_030783d4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 252u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 - 1u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03069c5cu, a0, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03070ed0u, c2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    if (static_cast<s32>(c3) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03078234u, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x02fc522cu, c3, a0);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] void fwdHelper2_03079900(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046bdd8u);
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 136u);
    [[maybe_unused]] u32 m4 = v1;
    if (a0 < 0x0005u) {
        [[maybe_unused]] u32 v2 = (a0 << 2);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    writeGuestU32(m4, a1);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03079924(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046bdd8u);
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 136u);
    [[maybe_unused]] u32 m4 = v1;
    if (a0 < 0x0005u) {
        [[maybe_unused]] u32 v2 = (a0 << 2);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32(m4);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_0307a3ec(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03089a30u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m14 = c0;
    [[maybe_unused]] u32 m15 = 0x00000000u;
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03079c08u, 0x00000003u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m12 = c1;
        [[maybe_unused]] u32 m13 = 0x00000000u;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x03079ed4u, 0x00000003u, 0x00000000u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m10 = 0u;
            [[maybe_unused]] u32 m11 = 0u;
            if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0307a198u, 0x00000000u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                [[maybe_unused]] u32 m4 = 0x00000000u;
                if (static_cast<s32>(c3) == static_cast<s32>(0x00000000u)) {
                    m4 = 0x00000001u;
                }
                m10 = c3;
                m11 = m4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0307a00cu, 0x00000003u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                [[maybe_unused]] u32 m8 = 0u;
                [[maybe_unused]] u32 m9 = 0u;
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    m8 = c5;
                    m9 = 0x00000001u;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0307a198u, 0x00000000u);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    [[maybe_unused]] u32 m7 = 0x00000000u;
                    if (static_cast<s32>(c6) == static_cast<s32>(0x00000000u)) {
                        m7 = 0x00000001u;
                    }
                    m8 = c6;
                    m9 = m7;
                }
                m10 = m8;
                m11 = m9;
            }
            m12 = m10;
            m13 = m11;
        }
        m14 = m12;
        m15 = m13;
    }
    [[maybe_unused]] u32 v16 = (m15 & 0x000000ffu);
    return v16;
}

[[maybe_unused]] u32 fwdHelper2_0307b5b0() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x02e19354u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m1 = 0x00000000u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        m1 = 0x00000001u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x02e193c4u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m4 = m1;
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(m1 + 1u);
        m4 = v3;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x02e19344u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] u32 m7 = m4;
    if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v6 = static_cast<u32>(m4 + 1u);
        m7 = v6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x02e192f4u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 m10 = m7;
    if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v9 = static_cast<u32>(m7 + 1u);
        m10 = v9;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x02e19384u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
    [[maybe_unused]] u32 m13 = m10;
    if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v12 = static_cast<u32>(m10 + 2u);
        m13 = v12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_03084840(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
    if (static_cast<s32>(v0) > static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x1046378cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x02a29f18u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
            m3 = 0x00000002u;
        }
        return m3;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper2_0308ead0(u32 a0) {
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

[[maybe_unused]] u32 fwdHelper2_0308ec2c(u32 a0, u32 a1, u32 a2) {
    if (static_cast<s32>(a1) < static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 v2 = (v0 + a2);
    if (static_cast<s32>(v2) > static_cast<s32>(v1)) {
        return 0x00000000u;
    }
    if (static_cast<s32>(a1) > static_cast<s32>(v0)) {
        return 0x00000000u;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper2_0308f754(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x1025e798u);
        writeGuestU32(a0, 0x1025e8a4u);
        writeGuestU32((a0 + 4u), v0);
        writeGuestU32((a0 + 8u), v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308f090u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = readGuestU32(0x1025e798u);
            writeGuestU32(c2, 0x1025e8a4u);
            writeGuestU32((c2 + 4u), v3);
            writeGuestU32((c2 + 8u), v3);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308f090u, c2);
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

[[maybe_unused]] u32 fwdHelper2_0308fe90(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 32u));
        writeGuestU32((a0 + 12u), 0x1025e944u);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308f514u, v0, a0);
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

[[maybe_unused]] u32 fwdHelper2_030916b0(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030913ecu, a0, v0, 0x00000060u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 24u), 0x1025e814u);
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000007cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 28u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030913ecu, c2, v3, 0x00000060u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c2 + 24u), 0x1025e814u);
            m5 = c4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_0309451c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 28u), 0x1025f3ecu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03096a5cu, a0, 0x00000000u);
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
            writeGuestU32((a0 + 28u), 0x1025f0dcu);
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

[[maybe_unused]] u32 fwdHelper2_0309459c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 28u), 0x1025f3ecu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03096a5cu, a0, 0x00000000u);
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
            writeGuestU32((a0 + 28u), 0x1025f4fcu);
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

[[maybe_unused]] u32 fwdHelper2_0309660c(u32 a0, u32 a1, u32 a2) {
    if (static_cast<s32>(a2) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 84u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03096278u, a0, a2);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32((c1 + 8u));
        writeGuestU32(a1, v2);
        return 0x00000001u;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03096a5c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 80u), 0x1025f928u);
        writeGuestU32((a0 + 28u), 0x1025fa20u);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c86cu);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03098f98u, v0, a0);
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

[[maybe_unused]] u32 fwdHelper2_03098a64(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c86cu);
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00001828u, a0, 0x00000004u);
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
            writeGuestU32((c1 + 12u), 0x1025fb00u);
            m3 = c2;
        }
        writeGuestU32(0x1046c870u, c1);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03098928u, c1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(0x1046c86cu, m5);
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_0309faf0(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 60u), 0x102604a4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bb49cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
            writeGuestU32((c1 + 60u), 0x102604a4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bb49cu, c1);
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

[[maybe_unused]] u32 fwdHelper2_0309fc0c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x102604e4u);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c87cu);
        [[maybe_unused]] u32 m1 = v0;
        if (a0 == v0) {
            writeGuestU32(0x1046c87cu, 0x00000000u);
            writeGuestU32(0x1046c878u, 0x00000000u);
            m1 = 0x10470000u;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x030a5ab4u, a0, 0x00000000u, a2, a3, a4, a5, a6, 0x102604e4u);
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

[[maybe_unused]] u32 fwdHelper2_030a0ae4(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
        writeGuestU32((a0 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cbd8u, v0, 0x00000004u, 0x00000014u, 0x030a0d44u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 112u), 0x00000000u);
        writeGuestU32((a0 + 92u), 0x00000000u);
        writeGuestU32((a0 + 120u), 0x00000001u);
        writeGuestU32((a0 + 124u), 0x00000000u);
        writeGuestU32((a0 + 116u), 0xffffffffu);
        writeGuestU32((a0 + 100u), 0x00000000u);
        writeGuestU32((a0 + 96u), 0x00000000u);
        writeGuestU32((a0 + 88u), 0x00000000u);
        writeGuestU32((a0 + 104u), 0x00000000u);
        writeGuestU32((a0 + 108u), 0x00000000u);
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000080u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            writeGuestU32(c2, 0x00000000u);
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 8u);
            writeGuestU32((c2 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 =
                botw::abi::call<u32>(0x0420cbd8u, v3, 0x00000004u, 0x00000014u, 0x030a0d44u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c2 + 112u), 0x00000000u);
            writeGuestU32((c2 + 92u), 0x00000000u);
            writeGuestU32((c2 + 120u), 0x00000001u);
            writeGuestU32((c2 + 124u), 0x00000000u);
            writeGuestU32((c2 + 116u), 0xffffffffu);
            writeGuestU32((c2 + 100u), 0x00000000u);
            writeGuestU32((c2 + 96u), 0x00000000u);
            writeGuestU32((c2 + 88u), 0x00000000u);
            writeGuestU32((c2 + 104u), 0x00000000u);
            writeGuestU32((c2 + 108u), 0x00000000u);
            m5 = c4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_030a0ce4(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a0c28u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 120u), 0x00000000u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000080u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a0c28u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 120u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030a18b8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e5a0u, 0x000001a4u, v0, 0x00000004u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a14a8u, c1, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_030a2b20(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 12u), a1);
        writeGuestU32((a0 + 4u), 0x00008000u);
        writeGuestU32(a0, 0x00000020u);
        writeGuestU32((a0 + 8u), 0xffffffffu);
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00000000u);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 12u), a1);
            writeGuestU32((c0 + 4u), 0x00008000u);
            writeGuestU32(c0, 0x00000020u);
            writeGuestU32((c0 + 8u), 0xffffffffu);
            writeGuestU32((c0 + 20u), 0x00000000u);
            writeGuestU32((c0 + 16u), 0x00000000u);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_030a473c(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v0 = readGuestU32(0x10260ab8u);
            writeGuestU32((a0 + 8u), 0x10260a88u);
            writeGuestU32((a0 + 4u), v0);
            writeGuestU32(a0, v0);
            m3 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v2 = readGuestU32(0x10260ab8u);
                writeGuestU32((c1 + 8u), 0x10260a88u);
                writeGuestU32((c1 + 4u), v2);
                writeGuestU32(c1, v2);
            }
            m3 = c1;
        }
        writeGuestU32((a0 + 12u), a1);
        writeGuestU32((a0 + 16u), a2);
        writeGuestU32((a0 + 8u), 0x10260b10u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        m10 = m3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m8 = 0u;
            if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v5 = readGuestU32(0x10260ab8u);
                writeGuestU32((c4 + 8u), 0x10260a88u);
                writeGuestU32((c4 + 4u), v5);
                writeGuestU32(c4, v5);
                m8 = c4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v7 = readGuestU32(0x10260ab8u);
                    writeGuestU32((c6 + 8u), 0x10260a88u);
                    writeGuestU32((c6 + 4u), v7);
                    writeGuestU32(c6, v7);
                }
                m8 = c6;
            }
            writeGuestU32((c4 + 12u), a1);
            writeGuestU32((c4 + 16u), a2);
            writeGuestU32((c4 + 8u), 0x10260b10u);
            writeGuestU32((c4 + 20u), 0x00000000u);
            m9 = m8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_030a50b4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 12u), a1);
        writeGuestU32((a0 + 16u), 0x10260c64u);
        writeGuestU32((a0 + 8u), 0x105498d4u);
        writeGuestU32((a0 + 4u), 0x10549864u);
        writeGuestU32(a0, 0x10549864u);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 12u), a1);
            writeGuestU32((c0 + 16u), 0x10260c64u);
            writeGuestU32((c0 + 8u), 0x105498d4u);
            writeGuestU32((c0 + 4u), 0x10549864u);
            writeGuestU32(c0, 0x10549864u);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_030a594c(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x10260c74u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8b0u);
        [[maybe_unused]] u32 m4 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030a9eb8u, v0, a0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            writeGuestU32(a0, c1);
            [[maybe_unused]] u32 m3 = c1;
            if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a9944u, c1, a0);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                m3 = c2;
            }
            m4 = m3;
        }
        m12 = m4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
            writeGuestU32(c5, 0x00000000u);
            writeGuestU32((c5 + 8u), 0x00000000u);
            writeGuestU32((c5 + 12u), 0x10260c74u);
            writeGuestU32((c5 + 4u), 0x00000000u);
            [[maybe_unused]] u32 v6 = readGuestU32(0x1046c8b0u);
            [[maybe_unused]] u32 m10 = v6;
            if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030a9eb8u, v6, c5);
#else
                [[maybe_unused]] const u32 c7 = 0u;
#endif
                writeGuestU32(c5, c7);
                [[maybe_unused]] u32 m9 = c7;
                if (static_cast<s32>(c7) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030a9944u, c7, c5);
#else
                    [[maybe_unused]] const u32 c8 = 0u;
#endif
                    m9 = c8;
                }
                m10 = m9;
            }
            m11 = m10;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_030a5ab4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a0);
        writeGuestU32((a0 + 12u), 0x10260c74u);
        [[maybe_unused]] u32 m3 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000001u)) {
            [[maybe_unused]] u32 m2 = v0;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030a99c8u, v0, a0);
#else
                [[maybe_unused]] const u32 c1 = 0u;
#endif
                m2 = c1;
            }
            writeGuestU32(a0, 0x00000001u);
            m3 = m2;
        }
        [[maybe_unused]] u32 v4 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m6 = m3;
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

[[maybe_unused]] u32 fwdHelper2_030a7d30(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = v2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a9714u, a0, 0x00000000u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 168u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e9e8u, v7);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 152u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e9e8u, v9);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x030a5c78u, a0);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
    [[maybe_unused]] u32 m13 = c11;
    if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        m13 = c12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_030a7ff4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = v2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a6494u, a0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030a6528u, a0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    [[maybe_unused]] u32 m9 = c7;
    if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        m9 = c8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_030a8440(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a949cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 148u);
        writeGuestU32((a0 + 12u), 0x10260ed4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04211384u, v1, 0x00000008u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000009cu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a949cu, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 148u);
            writeGuestU32((c3 + 12u), 0x10260ed4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x04211384u, v5, 0x00000008u);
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

[[maybe_unused]] u32 fwdHelper2_030a84e8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 80u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 32u));
    [[maybe_unused]] u32 m4 = v2;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000001u)) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(v2 - 156u);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = (v1 + m4);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_030a8cb8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = v2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a9714u, a0, 0x00000000u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030a84d0u, a0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    writeGuestU32((a0 + 148u), c7);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030a84e8u, a0);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    writeGuestU32((a0 + 152u), c8);
    [[maybe_unused]] u32 m10 = c8;
    if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        m10 = c9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper2_030a8d3c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = v2;
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 80u));
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(v6) != static_cast<s32>(0x00000001u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030a84d0u, a0);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = readGuestU32((a0 + 148u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030a9714u, a0, c7, v8);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030a84d0u, a0);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        writeGuestU32((a0 + 148u), c10);
        [[maybe_unused]] u32 m12 = c10;
        if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            m12 = c11;
        }
        m19 = m12;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x030a84e8u, a0);
#else
        [[maybe_unused]] const u32 c13 = 0u;
#endif
        [[maybe_unused]] u32 v14 = readGuestU32((a0 + 152u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x030a9714u, a0, v14, c13);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x030a84e8u, a0);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        writeGuestU32((a0 + 152u), c16);
        [[maybe_unused]] u32 m18 = 0u;
        if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
            [[maybe_unused]] const u32 c17 = 0u;
#endif
            m18 = c17;
        } else {
            m18 = c16;
        }
        m19 = m18;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper2_030a8e14(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = v2;
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 152u));
    [[maybe_unused]] u32 v7 = readGuestU32((a0 + 148u));
    [[maybe_unused]] u32 v8 = (v6 - v7);
    [[maybe_unused]] u32 m10 = m4;
    if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        m10 = c9;
    }
    return v8;
}

[[maybe_unused]] u32 fwdHelper2_030a8fa0(u32 a0) {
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

[[maybe_unused]] u32 fwdHelper2_030a98a8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = v2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a9714u, a0, 0x00000000u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030aa2c8u, a0);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    [[maybe_unused]] u32 v8 = readGuestU32((a0 + 36u));
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(v8) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030aa208u, a0);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c9;
        if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
        }
        m15 = m11;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030a980cu, v8, a0);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 m14 = 0u;
        if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            m14 = c13;
        } else {
            m14 = c12;
        }
        m15 = m14;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper2_030aa464(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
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
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32(c2, 0x00000000u);
                m4 = c2;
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
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_030aace8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m15 = a0;
    [[maybe_unused]] u32 m16 = a1;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
        [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
        [[maybe_unused]] u32 m4 = a0;
        [[maybe_unused]] u32 m5 = 0x00000000u;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            m4 = c3;
            m5 = v2;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030aacb0u, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m12 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v7 = static_cast<u32>(c6 + 8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e808u, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = readGuestU32((a0 + 156u));
            [[maybe_unused]] u32 v10 = readGuestU32((a0 + 160u));
            [[maybe_unused]] u32 v11 = static_cast<u32>(v9 - 1u);
            writeGuestU32((a0 + 156u), v11);
            writeGuestU32(c6, v10);
            writeGuestU32((a0 + 160u), c6);
            m12 = c8;
        }
        [[maybe_unused]] u32 m14 = m12;
        if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            m14 = c13;
        }
        m15 = m14;
        m16 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper2_030ab264(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (a1 >= v0) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 32u));
        [[maybe_unused]] u32 v2 = (v0 + v1);
        [[maybe_unused]] u32 m3 = 0x00000000u;
        if (a1 < v2) {
            m3 = 0x00000001u;
        }
        m4 = m3;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_030ab310(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 144u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb668u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = v2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030ab290u, a0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    [[maybe_unused]] u32 m8 = c6;
    if (static_cast<s32>(m5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030bb69cu, m5);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_030ac8d8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8e8u);
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000024u, a0, 0x00000004u);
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
            writeGuestU32((c1 + 12u), 0x102635fcu);
            m3 = c2;
        }
        writeGuestU32(0x1046c8f0u, c1);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030ac850u, c1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(0x1046c8e8u, m5);
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_030ac96c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d4u, v0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m5 = m2;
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

[[maybe_unused]] u32 fwdHelper2_030adb68(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v1 = (v0 << 1);
    [[maybe_unused]] u32 m3 = 0x102634e8u;
    if (v1 < 0x0020u) {
        [[maybe_unused]] u32 v2 = (0x102634e8u + v1);
        m3 = v2;
    }
    [[maybe_unused]] u32 v4 = readGuestU8(m3);
    return v4;
}

[[maybe_unused]] u32 fwdHelper2_030adb8c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v1 = (v0 << 1);
    [[maybe_unused]] u32 v2 = static_cast<u32>(v1 + 1u);
    [[maybe_unused]] u32 m4 = 0x102634e8u;
    if (v2 < 0x0020u) {
        [[maybe_unused]] u32 v3 = (0x102634e8u + v2);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = readGuestU8(m4);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_030adbb4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x102635fcu);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8f0u);
        [[maybe_unused]] u32 m3 = a0;
        if (a0 == v0) {
            [[maybe_unused]] u32 v1 = readGuestU32(0x1046c8e8u);
            writeGuestU32(0x1046c8f0u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x030ac96cu, v1, 0x00000002u, a2, a3, a4, a5, v0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32(0x1046c8e8u, 0x00000000u);
            m3 = c2;
        }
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

[[maybe_unused]] u32 fwdHelper2_030b0c54(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a0);
        writeGuestU32((a0 + 4u), 0x102639a0u);
        [[maybe_unused]] u32 m2 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d4u, v0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m5 = m2;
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

[[maybe_unused]] u32 fwdHelper2_030b1f6c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m10 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a1);
        writeGuestU32(a0, v0);
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 4u));
        writeGuestU32((a0 + 4u), v1);
        [[maybe_unused]] u32 v2 = readGuestU32((a1 + 8u));
        writeGuestU32((a0 + 8u), v2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030b1f4cu, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m10 = c3;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v5 = readGuestU32(a1);
            writeGuestU32(c4, v5);
            [[maybe_unused]] u32 v6 = readGuestU32((a1 + 4u));
            writeGuestU32((c4 + 4u), v6);
            [[maybe_unused]] u32 v7 = readGuestU32((a1 + 8u));
            writeGuestU32((c4 + 8u), v7);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030b1f4cu, c4);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper2_030b4ef8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    if (static_cast<s32>(a3) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x04211eecu, a0, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU16((c0 + 2u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b4c60u, a1, a4, a5, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        return c2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04211eecu, a0, 0x00000001u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 v4 =
        static_cast<u32>(static_cast<s32>(static_cast<s16>(readGuestU16((c3 + 2u)))));
    if (static_cast<s32>(v4) < static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v5 = (0u - v4);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030b4c60u, a1, a4, a5, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        writeGuestU8(a2, static_cast<u8>(0x00000001u));
        return c6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030b4c60u, a1, a4, a5, v4);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    return c7;
}

[[maybe_unused]] u32 fwdHelper2_030b4fd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    if (static_cast<s32>(a3) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x04211eecu, a0, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32(c0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b4c60u, a1, a4, a5, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        return c2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04211eecu, a0, 0x00000001u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 v4 = readGuestU32(c3);
    if (static_cast<s32>(v4) < static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v5 = (0u - v4);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030b4c60u, a1, a4, a5, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        writeGuestU8(a2, static_cast<u8>(0x00000001u));
        return c6;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030b4c60u, a1, a4, a5, v4);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    return c7;
}

[[maybe_unused]] u32 fwdHelper2_030b7184(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
        writeGuestU32(a0, 0x1027a5acu);
        [[maybe_unused]] u32 m4 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 4u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 =
                botw::abi::call<u32>(0x0308e6d4u, v2, a1, a2, a3, a4, a5, a6, 0x1027a5acu);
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

[[maybe_unused]] u32 fwdHelper2_030b7bd8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c8f4u);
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
            writeGuestU32((c1 + 12u), 0x1027a760u);
            m3 = c2;
        }
        writeGuestU32(0x1046c8f8u, c1);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030b78ecu, c1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(0x1046c8f4u, m5);
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_030b810c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a1 + 12u));
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a1 + 12u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e808u, a1, a1, a2, a3, a4, a5, a6, 0x00000000u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 24u));
        [[maybe_unused]] u32 v3 = static_cast<u32>(v2 - 1u);
        writeGuestU32((a0 + 24u), v3);
        m4 = c1;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_030b834c(u32 a0, u32 a1) {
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
            writeGuestU32((a0 + 28u), 0x1027a73cu);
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

[[maybe_unused]] u32 fwdHelper2_030b8674(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), a1);
        writeGuestU32((a0 + 12u), a3);
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU32((a0 + 8u), a2);
        writeGuestU32(a0, 0x1027a780u);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 4u), a1);
            writeGuestU32((c0 + 12u), a3);
            writeGuestU32((c0 + 16u), 0x00000000u);
            writeGuestU32((c0 + 8u), a2);
            writeGuestU32(c0, 0x1027a780u);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_030b8920(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x1027a7c0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b946cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m4 = c0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
            writeGuestU32((a0 + 12u), 0x1027a770u);
            [[maybe_unused]] u32 m3 = c0;
            if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b946cu, a0);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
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

[[maybe_unused]] u32 fwdHelper2_030b8c00(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03098208u, v0, a1, 0x00000001u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m2 = 0x00000000u;
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
        m2 = a1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_030b8c68(u32 a0, u32 a1) {
    writeGuestU32((a0 + 4u), a1);
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03098234u, a1);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), c0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03098288u, a1);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 64u), c1);
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_030b8d74(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x1027a840u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b946cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b8b68u, v1, 0x00000002u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m6 = c2;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v3 = readGuestU32((a0 + 4u));
            writeGuestU32((a0 + 12u), 0x1027a7d0u);
            [[maybe_unused]] u32 m5 = c2;
            if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030b946cu, a0);
#else
                [[maybe_unused]] const u32 c4 = 0u;
#endif
                m5 = c4;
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

[[maybe_unused]] u32 fwdHelper2_030b8e0c(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b932cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 12u), 0x1027a850u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b89acu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 4u), v3);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030b938cu, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m12 = c4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000054u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030b932cu, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c5 + 16u);
            writeGuestU32((c5 + 12u), 0x1027a850u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030b89acu, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = static_cast<u32>(c5 + 16u);
            writeGuestU32((c5 + 4u), v9);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030b938cu, c5);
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

[[maybe_unused]] u32 fwdHelper2_030b8e88(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 12u), 0x1027a850u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030b8b68u, v0, 0x00000002u);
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

[[maybe_unused]] u32 fwdHelper2_030b8ef0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030b93c0u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030b8c68u, v3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper2_030b8f84(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), a1);
        writeGuestU32((a0 + 8u), a2);
        writeGuestU32(a0, 0x1027a8b8u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32((c0 + 4u), a1);
            writeGuestU32((c0 + 8u), a2);
            writeGuestU32(c0, 0x1027a8b8u);
            writeGuestU32((c0 + 12u), 0x00000000u);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_030b8fec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m16 = 0u;
    [[maybe_unused]] u32 m17 = 0u;
    [[maybe_unused]] u32 m18 = 0u;
    if (static_cast<s32>(a1) > static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v2 = (v0 + a1);
        [[maybe_unused]] u32 m9 = a1;
        [[maybe_unused]] u32 m10 = v2;
        if (v2 > v1) {
            [[maybe_unused]] u32 v3 = (v1 - v0);
            [[maybe_unused]] u32 m7 = v3;
            if (static_cast<s32>(v3) < static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v4 = (0u - v3);
                [[maybe_unused]] u32 m6 = v3;
                if (v0 < v4) {
                    [[maybe_unused]] u32 v5 = (0u - v0);
                    m6 = v5;
                }
                m7 = m6;
            }
            [[maybe_unused]] u32 v8 = (v0 + m7);
            m9 = m7;
            m10 = v8;
        }
        m16 = m9;
        m17 = m10;
        m18 = v1;
    } else {
        [[maybe_unused]] u32 m14 = a1;
        if (static_cast<s32>(a1) < static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v11 = (0u - a1);
            [[maybe_unused]] u32 m13 = a1;
            if (v0 < v11) {
                [[maybe_unused]] u32 v12 = (0u - v0);
                m13 = v12;
            }
            m14 = m13;
        }
        [[maybe_unused]] u32 v15 = (v0 + m14);
        m16 = m14;
        m17 = v15;
        m18 = a7;
    }
    writeGuestU32((a0 + 12u), m17);
    return m16;
}

[[maybe_unused]] u32 fwdHelper2_030b91c8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x1027a8f8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030b946cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 4u), 0x00000000u);
        [[maybe_unused]] u32 m4 = c0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
            writeGuestU32((a0 + 12u), 0x1027a8a8u);
            [[maybe_unused]] u32 m3 = c0;
            if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030b946cu, a0);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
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

[[maybe_unused]] u32 fwdHelper2_030bc110(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 24u), 0x1027abb4u);
        writeGuestU32((a0 + 12u), 0x1027abd4u);
        writeGuestU32((a0 + 132u), 0x00000003u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bbd6cu, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper2_030bc5fc(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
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
        writeGuestU32((a0 + 4u), 0x00000000u);
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32(c2, 0x00000000u);
                m4 = c2;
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
            writeGuestU32((c2 + 4u), 0x00000000u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_030bd614(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 252u));
    [[maybe_unused]] u32 m11 = 0x00000000u;
    [[maybe_unused]] u32 m12 = a2;
    [[maybe_unused]] u32 m13 = a3;
    [[maybe_unused]] u32 m14 = a4;
    [[maybe_unused]] u32 m15 = a5;
    [[maybe_unused]] u32 m16 = a6;
    [[maybe_unused]] u32 m17 = a7;
    if (static_cast<s32>(v0) >= static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 2u);
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 1u);
        [[maybe_unused]] u32 v3 = ((v0 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v0 & 0x1fu)));
        [[maybe_unused]] u32 v4 = ((v2 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v2 & 0x1fu)));
        [[maybe_unused]] u32 v5 = ((v1 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v1 & 0x1fu)));
        [[maybe_unused]] u32 v6 = (v3 | v4);
        [[maybe_unused]] u32 v7 = static_cast<u32>(v0 + 3u);
        [[maybe_unused]] u32 v8 = (v6 | v5);
        [[maybe_unused]] u32 v9 = ((v7 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v7 & 0x1fu)));
        [[maybe_unused]] u32 v10 = (v8 | v9);
        m11 = v10;
        m12 = v9;
        m13 = v2;
        m14 = v4;
        m15 = v6;
        m16 = v1;
        m17 = v5;
    }
    [[maybe_unused]] u32 v18 = readGuestU32((a0 + 256u));
    [[maybe_unused]] u32 m30 = m11;
    [[maybe_unused]] u32 m31 = m13;
    [[maybe_unused]] u32 m32 = m14;
    [[maybe_unused]] u32 m33 = m15;
    [[maybe_unused]] u32 m34 = m16;
    [[maybe_unused]] u32 m35 = m17;
    if (static_cast<s32>(v18) >= static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v19 = static_cast<u32>(v18 + 1u);
        [[maybe_unused]] u32 v20 = ((v18 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v18 & 0x1fu)));
        [[maybe_unused]] u32 v21 = ((v19 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v19 & 0x1fu)));
        [[maybe_unused]] u32 v22 = (m11 | v20);
        [[maybe_unused]] u32 v23 = static_cast<u32>(v18 + 2u);
        [[maybe_unused]] u32 v24 = (v22 | v21);
        [[maybe_unused]] u32 v25 = ((v23 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v23 & 0x1fu)));
        [[maybe_unused]] u32 v26 = static_cast<u32>(v18 + 3u);
        [[maybe_unused]] u32 v27 = (v24 | v25);
        [[maybe_unused]] u32 v28 = ((v26 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v26 & 0x1fu)));
        [[maybe_unused]] u32 v29 = (v27 | v28);
        m30 = v29;
        m31 = v20;
        m32 = 0x00000001u;
        m33 = v19;
        m34 = v21;
        m35 = v26;
    }
    return m30;
}

[[maybe_unused]] u32 fwdHelper2_030be5a0(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bceacu, a0, 0x0000001cu,
                                                             0xffffffffu, 0xffffffffu, 0x0000000fu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 308u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a594cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 304u), 0x1027b08cu);
        writeGuestU32((a0 + 320u), 0x1027b0c4u);
        writeGuestU8((a0 + 328u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 332u), 0x00000000u);
        writeGuestU32((a0 + 324u), 0x00000000u);
        writeGuestU32((a0 + 336u), 0x00000000u);
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000174u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(
                0x030bceacu, c3, 0x0000001cu, 0xffffffffu, 0xffffffffu, 0x0000000fu);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 308u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a594cu, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c3 + 304u), 0x1027b08cu);
            writeGuestU32((c3 + 320u), 0x1027b0c4u);
            writeGuestU8((c3 + 328u), static_cast<u8>(0x00000001u));
            writeGuestU32((c3 + 332u), 0x00000000u);
            writeGuestU32((c3 + 324u), 0x00000000u);
            writeGuestU32((c3 + 336u), 0x00000000u);
            m7 = c6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_030beae0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 12u), a1);
            writeGuestU32((a0 + 4u), 0x00000000u);
            writeGuestU32((a0 + 16u), 0x1027b1bcu);
            writeGuestU32((a0 + 8u), 0x00000000u);
            writeGuestU32(a0, 0x00000000u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 12u), a1);
                writeGuestU32((c0 + 4u), 0x00000000u);
                writeGuestU32((c0 + 16u), 0x1027b1bcu);
                writeGuestU32((c0 + 8u), 0x00000000u);
                writeGuestU32(c0, 0x00000000u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x1027b1f4u);
        writeGuestU8((a0 + 32u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x00000002u);
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000024u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU32((c2 + 12u), a1);
                writeGuestU32((c2 + 4u), 0x00000000u);
                writeGuestU32((c2 + 16u), 0x1027b1bcu);
                writeGuestU32((c2 + 8u), 0x00000000u);
                writeGuestU32(c2, 0x00000000u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 12u), a1);
                    writeGuestU32((c3 + 4u), 0x00000000u);
                    writeGuestU32((c3 + 16u), 0x1027b1bcu);
                    writeGuestU32((c3 + 8u), 0x00000000u);
                    writeGuestU32(c3, 0x00000000u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 28u), 0x00000000u);
            writeGuestU32((c2 + 20u), 0x00000000u);
            writeGuestU32((c2 + 16u), 0x1027b1f4u);
            writeGuestU8((c2 + 32u), static_cast<u8>(0x00000000u));
            writeGuestU32((c2 + 24u), 0x00000000u);
            writeGuestU32((c2 + 8u), 0x00000002u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_030c079c(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a594cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x1027b38cu);
        writeGuestU32((a0 + 16u), 0x00000000u);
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
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a594cu, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 20u), 0x00000000u);
            writeGuestU32((c1 + 12u), 0x1027b38cu);
            writeGuestU32((c1 + 16u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030c0d14(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1046c93cu);
    [[maybe_unused]] u32 m6 = v0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5b4u, 0x000000c8u, a0, 0x00000004u);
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
            writeGuestU32((c1 + 12u), 0x1027b470u);
            m3 = c2;
        }
        writeGuestU32(0x1046c940u, c1);
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030c0c14u, c1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        writeGuestU32(0x1046c93cu, m5);
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_030c174c(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c0eb0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32(0x1027b494u);
        [[maybe_unused]] u32 v2 = readGuestU32(0x1027b4c0u);
        writeGuestU32((a0 + 148u), v1);
        [[maybe_unused]] u32 v3 = readGuestU32(0x1027b4bcu);
        writeGuestU32((a0 + 144u), 0x1027b54cu);
        writeGuestU32((a0 + 152u), v3);
        writeGuestU32((a0 + 172u), v2);
        [[maybe_unused]] u32 v4 = readGuestU32(0x10549db0u);
        [[maybe_unused]] u32 v5 = readGuestU32(0x1027b4c4u);
        writeGuestU32((a0 + 176u), v4);
        [[maybe_unused]] u32 v6 = readGuestU32(0x10549db4u);
        writeGuestU32((a0 + 180u), v6);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030c16d0u, a0);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        writeGuestU8(a0, static_cast<u8>(0x00000001u));
        m18 = c7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x000000b8u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030c0eb0u, c8);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u32 v10 = readGuestU32(0x1027b494u);
            [[maybe_unused]] u32 v11 = readGuestU32(0x1027b4c0u);
            writeGuestU32((c8 + 148u), v10);
            [[maybe_unused]] u32 v12 = readGuestU32(0x1027b4bcu);
            writeGuestU32((c8 + 144u), 0x1027b54cu);
            writeGuestU32((c8 + 152u), v12);
            writeGuestU32((c8 + 172u), v11);
            [[maybe_unused]] u32 v13 = readGuestU32(0x10549db0u);
            [[maybe_unused]] u32 v14 = readGuestU32(0x1027b4c4u);
            writeGuestU32((c8 + 176u), v13);
            [[maybe_unused]] u32 v15 = readGuestU32(0x10549db4u);
            writeGuestU32((c8 + 180u), v15);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x030c16d0u, c8);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            writeGuestU8(c8, static_cast<u8>(0x00000001u));
            m17 = c16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper2_030c1b28(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c0eb0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32(0x1027b4b8u);
        [[maybe_unused]] u32 v2 = readGuestU32(0x1027b490u);
        [[maybe_unused]] u32 v3 = readGuestU32(0x1027b4d0u);
        writeGuestU8(a0, static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 164u), v3);
        [[maybe_unused]] u32 v4 = readGuestU32(0x1027b494u);
        writeGuestU32((a0 + 144u), 0x1027b5bcu);
        writeGuestU32((a0 + 152u), v4);
        writeGuestU32((a0 + 148u), v2);
        writeGuestU32((a0 + 168u), v1);
        writeGuestU32((a0 + 160u), v3);
        writeGuestU32((a0 + 156u), v1);
        m12 = c0;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x000000acu);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030c0eb0u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = readGuestU32(0x1027b4b8u);
            [[maybe_unused]] u32 v8 = readGuestU32(0x1027b490u);
            [[maybe_unused]] u32 v9 = readGuestU32(0x1027b4d0u);
            writeGuestU8(c5, static_cast<u8>(0x00000001u));
            writeGuestU32((c5 + 164u), v9);
            [[maybe_unused]] u32 v10 = readGuestU32(0x1027b494u);
            writeGuestU32((c5 + 144u), 0x1027b5bcu);
            writeGuestU32((c5 + 152u), v10);
            writeGuestU32((c5 + 148u), v8);
            writeGuestU32((c5 + 168u), v7);
            writeGuestU32((c5 + 160u), v9);
            writeGuestU32((c5 + 156u), v7);
            m11 = c6;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_030c4190(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v0 = readGuestU32(0x1027b784u);
            [[maybe_unused]] u32 v1 = readGuestU32(0x1027b788u);
            writeGuestU32(a0, v0);
            writeGuestU32((a0 + 8u), v1);
            writeGuestU32((a0 + 4u), v0);
            writeGuestU32((a0 + 12u), v1);
            m5 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v3 = readGuestU32(0x1027b784u);
                [[maybe_unused]] u32 v4 = readGuestU32(0x1027b788u);
                writeGuestU32(c2, v3);
                writeGuestU32((c2 + 8u), v4);
                writeGuestU32((c2 + 4u), v3);
                writeGuestU32((c2 + 12u), v4);
            }
            m5 = c2;
        }
        writeGuestU32((a0 + 20u), 0x1027b78cu);
        [[maybe_unused]] u32 v6 = readGuestU32(0x1046c930u);
        writeGuestU32((a0 + 16u), v6);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030c40dcu, a0);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m18 = c7;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m14 = 0u;
            if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v9 = readGuestU32(0x1027b784u);
                [[maybe_unused]] u32 v10 = readGuestU32(0x1027b788u);
                writeGuestU32(c8, v9);
                writeGuestU32((c8 + 8u), v10);
                writeGuestU32((c8 + 4u), v9);
                writeGuestU32((c8 + 12u), v10);
                m14 = c8;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v12 = readGuestU32(0x1027b784u);
                    [[maybe_unused]] u32 v13 = readGuestU32(0x1027b788u);
                    writeGuestU32(c11, v12);
                    writeGuestU32((c11 + 8u), v13);
                    writeGuestU32((c11 + 4u), v12);
                    writeGuestU32((c11 + 12u), v13);
                }
                m14 = c11;
            }
            writeGuestU32((c8 + 20u), 0x1027b78cu);
            [[maybe_unused]] u32 v15 = readGuestU32(0x1046c930u);
            writeGuestU32((c8 + 16u), v15);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x030c40dcu, c8);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            m17 = c16;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper2_030c485c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x1027b7a4u);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c94cu);
        [[maybe_unused]] u32 m1 = v0;
        if (a0 == v0) {
            writeGuestU32(0x1046c94cu, 0x00000000u);
            writeGuestU32(0x1046c948u, 0x00000000u);
            m1 = 0x10470000u;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x030a5ab4u, a0, 0x00000000u, a2, a3, a4, a5, a6, 0x1027b7a4u);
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

[[maybe_unused]] u32 fwdHelper2_030c6a4c(u32 a0) {
    [[maybe_unused]] u32 m24 = 0u;
    [[maybe_unused]] u32 m25 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32(a0, 0x1027b8e4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c17134u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32(a0, 0x1027ba28u);
        writeGuestU32((a0 + 4u), 0x1027baa0u);
        writeGuestU32((a0 + 336u), 0x1027bac0u);
        writeGuestU32((a0 + 340u), 0x00000000u);
        writeGuestU32((a0 + 356u), 0x00000000u);
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 388u);
        writeGuestU8((a0 + 385u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 380u), 0x00000000u);
        writeGuestU32((a0 + 376u), 0x00000000u);
        writeGuestU32((a0 + 360u), 0x00000000u);
        writeGuestU8((a0 + 384u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 368u), 0x00000000u);
        writeGuestU32((a0 + 364u), 0x00000000u);
        writeGuestU32((a0 + 352u), 0x00000000u);
        writeGuestU32((a0 + 344u), 0x00000000u);
        writeGuestU32((a0 + 372u), 0x00000000u);
        writeGuestU32((a0 + 348u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb49cu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU8((a0 + 448u), static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000234u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m6 = c4;
        [[maybe_unused]] u32 m7 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030c80c0u, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
            m7 = c5;
        }
        writeGuestU32((a0 + 372u), m6);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000028u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m10 = c8;
        if (static_cast<s32>(c8) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030c742cu, c8);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            m10 = c9;
        }
        writeGuestU32((a0 + 380u), m10);
        m24 = m10;
        m25 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x000001c4u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m23 = c11;
        if (static_cast<s32>(c11) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v12 = static_cast<u32>(c11 + 4u);
            writeGuestU32(c11, 0x1027b8e4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03c17134u, v12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            writeGuestU32(c11, 0x1027ba28u);
            writeGuestU32((c11 + 4u), 0x1027baa0u);
            writeGuestU32((c11 + 336u), 0x1027bac0u);
            writeGuestU32((c11 + 340u), 0x00000000u);
            writeGuestU32((c11 + 356u), 0x00000000u);
            [[maybe_unused]] u32 v14 = static_cast<u32>(c11 + 388u);
            writeGuestU8((c11 + 385u), static_cast<u8>(0x00000000u));
            writeGuestU32((c11 + 380u), 0x00000000u);
            writeGuestU32((c11 + 376u), 0x00000000u);
            writeGuestU32((c11 + 360u), 0x00000000u);
            writeGuestU8((c11 + 384u), static_cast<u8>(0x00000000u));
            writeGuestU32((c11 + 368u), 0x00000000u);
            writeGuestU32((c11 + 364u), 0x00000000u);
            writeGuestU32((c11 + 352u), 0x00000000u);
            writeGuestU32((c11 + 344u), 0x00000000u);
            writeGuestU32((c11 + 372u), 0x00000000u);
            writeGuestU32((c11 + 348u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x030bb49cu, v14);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            writeGuestU8((c11 + 448u), static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x0308e578u, 0x00000234u);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            [[maybe_unused]] u32 m18 = c16;
            [[maybe_unused]] u32 m19 = c16;
            if (static_cast<s32>(c16) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x030c80c0u, c16);
#else
                [[maybe_unused]] const u32 c17 = 0u;
#endif
                m18 = c17;
                m19 = c17;
            }
            writeGuestU32((c11 + 372u), m18);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x0308e578u, 0x00000028u);
#else
            [[maybe_unused]] const u32 c20 = 0u;
#endif
            [[maybe_unused]] u32 m22 = c20;
            if (static_cast<s32>(c20) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x030c742cu, c20);
#else
                [[maybe_unused]] const u32 c21 = 0u;
#endif
                m22 = c21;
            }
            writeGuestU32((c11 + 380u), m22);
            m23 = m22;
        }
        m24 = m23;
        m25 = c11;
    }
    return m25;
}

[[maybe_unused]] u32 fwdHelper2_030c6bb0(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c66dcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m9 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c18d04u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 348u));
        [[maybe_unused]] u32 m5 = v3;
        if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e6d4u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((a0 + 348u), 0x00000000u);
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = readGuestU32((a0 + 340u));
        [[maybe_unused]] u32 m8 = v6;
        if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0308e6d4u, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            writeGuestU32((a0 + 340u), 0x00000000u);
            m8 = c7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_030c6c20(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c66dcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m9 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c19088u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m8 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030c6764u, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030c6b48u, a0);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030c6bb0u, a0);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 372u));
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030c85a0u, v6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_030c6c88(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c66dcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m18 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c2dabcu, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 448u));
            [[maybe_unused]] u32 m16 = 0u;
            if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c1942cu, v3);
#else
                [[maybe_unused]] const u32 c4 = 0u;
#endif
                [[maybe_unused]] u32 v5 = readGuestU32((a0 + 380u));
                [[maybe_unused]] u32 m7 = v5;
                if (static_cast<s32>(v5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030c77d0u, v5);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    m7 = c6;
                }
                m16 = m7;
            } else {
                [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 388u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030bb668u, v8);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03c1942cu, v10);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030bb69cu, v8);
#else
                [[maybe_unused]] const u32 c12 = 0u;
#endif
                [[maybe_unused]] u32 v13 = readGuestU32((a0 + 380u));
                [[maybe_unused]] u32 m15 = v13;
                if (static_cast<s32>(v13) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x030c77d0u, v13);
#else
                    [[maybe_unused]] const u32 c14 = 0u;
#endif
                    m15 = c14;
                }
                m16 = m15;
            }
            m17 = m16;
        }
        m18 = m17;
    }
    return m18;
}

[[maybe_unused]] u32 fwdHelper2_030c6d20(u32 a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c66dcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5a0u, 0x00000054u, a2, 0x00000020u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        [[maybe_unused]] u32 m4 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030c8bd4u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
            m4 = c2;
        }
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 372u));
        writeGuestU32((a0 + 376u), m4);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030c82e8u, v5, m4);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_030c6f60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c66dcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 372u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030c81c0u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c17718u, v3, c2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        writeGuestU32((a0 + 356u), c4);
        [[maybe_unused]] u32 m6 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = (c4 + a1);
            m6 = v5;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x030c6da4u, a0, c2, m6, a2, a3, a4);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        return c7;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_030c71a4(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c65a0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32(0x1027baf0u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 16u), v1);
        writeGuestU32((a0 + 4u), 0x1027bb04u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        m6 = c0;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030c65a0u, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = readGuestU32(0x1027baf0u);
            writeGuestU32((c2 + 12u), 0x00000000u);
            writeGuestU32((c2 + 16u), v4);
            writeGuestU32((c2 + 4u), 0x1027bb04u);
            writeGuestU32((c2 + 8u), 0x00000000u);
            m5 = c3;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_030c73b4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m3 = a0;
    [[maybe_unused]] u32 m4 = 0x00000001u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030c65f0u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m2 = 0x00000001u;
        if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
            m2 = 0x00000000u;
        }
        m3 = c1;
        m4 = m2;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_030c7888(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c124c0u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c15abcu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU32((a0 + 1620u), 0x00000000u);
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_030c78d0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m15 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0x1027bc80u);
        writeGuestU32((a0 + 724u), 0x1027bcb0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c7888u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 1616u));
        [[maybe_unused]] u32 m3 = v1;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e6d4u, v1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((a0 + 1616u), 0x00000000u);
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 1596u));
        [[maybe_unused]] u32 m6 = v4;
        if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e6d4u, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((a0 + 1596u), 0x00000000u);
            m6 = c5;
        }
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 1600u));
        [[maybe_unused]] u32 m9 = v7;
        if (static_cast<s32>(v7) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e6d4u, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            writeGuestU32((a0 + 1600u), 0x00000000u);
            m9 = c8;
        }
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03c15b2cu, v10, 0x00000000u);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 v12 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m14 = c11;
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

[[maybe_unused]] u32 fwdHelper2_030c7b18(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
        writeGuestU32((a0 + 4u), 0x1027bbb4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c158c4u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 1596u), 0x00000000u);
        writeGuestU32((a0 + 1592u), a1);
        writeGuestU32((a0 + 4u), 0x1027bc80u);
        writeGuestU32((a0 + 1600u), 0x00000000u);
        writeGuestU32((a0 + 724u), 0x1027bcb0u);
        writeGuestU8((a0 + 1604u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v2 = readGuestU32(0x1046c970u);
        writeGuestU32((a0 + 1620u), 0x00000000u);
        writeGuestU32((a0 + 1608u), v2);
        writeGuestU8((a0 + 1612u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 1616u), 0x00000000u);
        m8 = c1;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000658u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            writeGuestU32(c3, 0x00000000u);
            [[maybe_unused]] u32 v4 = static_cast<u32>(c3 + 8u);
            writeGuestU32((c3 + 4u), 0x1027bbb4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03c158c4u, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c3 + 1596u), 0x00000000u);
            writeGuestU32((c3 + 1592u), a1);
            writeGuestU32((c3 + 4u), 0x1027bc80u);
            writeGuestU32((c3 + 1600u), 0x00000000u);
            writeGuestU32((c3 + 724u), 0x1027bcb0u);
            writeGuestU8((c3 + 1604u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v6 = readGuestU32(0x1046c970u);
            writeGuestU32((c3 + 1620u), 0x00000000u);
            writeGuestU32((c3 + 1608u), v6);
            writeGuestU8((c3 + 1612u), static_cast<u8>(0x00000000u));
            writeGuestU32((c3 + 1616u), 0x00000000u);
            m7 = c5;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_030c8024(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x00000001u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
        writeGuestU32((a0 + 4u), 0x1027bbb4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c16d4cu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 4u), 0x1027bd00u);
        writeGuestU32((a0 + 724u), 0x1027bd30u);
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000320u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            writeGuestU32(c2, 0x00000001u);
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 8u);
            writeGuestU32((c2 + 4u), 0x1027bbb4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c16d4cu, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c2 + 4u), 0x1027bd00u);
            writeGuestU32((c2 + 724u), 0x1027bd30u);
            m5 = c4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_030c80c0(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c14ba0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x1027bd80u);
        writeGuestU32((a0 + 532u), 0x1027bdb0u);
        writeGuestU8((a0 + 560u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 544u), 0x00000000u);
        writeGuestU32((a0 + 556u), 0x00000000u);
        writeGuestU32((a0 + 548u), 0x00000000u);
        writeGuestU32((a0 + 552u), 0x00000000u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000234u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c14ba0u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x1027bd80u);
            writeGuestU32((c1 + 532u), 0x1027bdb0u);
            writeGuestU8((c1 + 560u), static_cast<u8>(0x00000000u));
            writeGuestU32((c1 + 544u), 0x00000000u);
            writeGuestU32((c1 + 556u), 0x00000000u);
            writeGuestU32((c1 + 548u), 0x00000000u);
            writeGuestU32((c1 + 552u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030c82e8(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c8138u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m6 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 552u), a1);
        [[maybe_unused]] u32 m5 = c0;
        if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030c81c0u, a0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            [[maybe_unused]] u32 m4 = c1;
            if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v2 = readGuestU32((a0 + 552u));
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030c8cf0u, v2, a0, c1);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                m4 = c3;
            }
            m5 = m4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_030c8358(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c8138u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030c81c0u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c14c40u, a0, c1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e5b4u, c2, a1, 0x00000040u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 548u), c3);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030c81c0u, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 548u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03c15070u, a0, c4, v5, c2);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        writeGuestU8((a0 + 560u), static_cast<u8>(0x00000001u));
        return c6;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_030c8630(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c8138u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32(a1);
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c2a428u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            return 0x00000001u;
        }
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v4 = readGuestU32((a0 + 552u));
    writeGuestU32(a1, v4);
    if (static_cast<s32>(v4) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03c2a428u, v5);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
        return 0x00000001u;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_030c8bd4(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c28b4cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 68u), 0x1027be1cu);
        writeGuestU32(a0, 0x1027be04u);
        writeGuestU32((a0 + 80u), 0x00000000u);
        writeGuestU32((a0 + 72u), 0x00000000u);
        writeGuestU32((a0 + 76u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030c8b30u, a0, a1, a2);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000054u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c28b4cu, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((c2 + 68u), 0x1027be1cu);
            writeGuestU32(c2, 0x1027be04u);
            writeGuestU32((c2 + 80u), 0x00000000u);
            writeGuestU32((c2 + 72u), 0x00000000u);
            writeGuestU32((c2 + 76u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030c8b30u, c2, a1, a2);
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

[[maybe_unused]] u32 fwdHelper2_030c8c6c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x1027be04u);
        writeGuestU32((a0 + 68u), 0x1027be1cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c29148u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 72u));
        [[maybe_unused]] u32 m3 = v1;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e6d4u, v1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c29204u, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper2_030c8f34(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 132u));
    if (v0 < 0x0001u) {
        return 0x00000001u;
    }
    if (v0 == 0x0001u) {
        return 0x00000004u;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_030c99d4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 144u));
    [[maybe_unused]] u32 m5 = v0;
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 128u));
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030c984cu, a0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU8((a0 + 144u), static_cast<u8>(0x00000000u));
            m4 = c2;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030c9904u, a0);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU8((a0 + 144u), static_cast<u8>(0x00000000u));
            m4 = c3;
        }
        m5 = 0x00000000u;
        m6 = m4;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_030c9d94(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x030bbb3cu, a0, a3, a2, a1, 0x00000000u, 0x7fffffffu, a4, a5);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 152u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x1027bf8cu);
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
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x030bbb3cu, c1, a3, a2, a1, 0x00000000u, 0x7fffffffu, a4, a5);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 152u), 0x00000000u);
            writeGuestU32((c1 + 12u), 0x1027bf8cu);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030c9e24(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 132u));
        writeGuestU32((a0 + 12u), 0x1027bf8cu);
        writeGuestU32((a0 + 24u), 0x1027bf64u);
        [[maybe_unused]] u32 m3 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000003u)) {
            [[maybe_unused]] u32 m2 = a0;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000004u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(
                    0x030bcad8u, a0, 0x00000000u, a2, a3, a4, a5, a6, 0x1027bf8cu);
#else
                [[maybe_unused]] const u32 c1 = 0u;
#endif
                m2 = c1;
            }
            m3 = m2;
        }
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

[[maybe_unused]] u32 fwdHelper2_030ca808(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a1);
        writeGuestU32(a0, v0);
        [[maybe_unused]] u32 v1 = readGuestU32(a2);
        writeGuestU32((a0 + 4u), v1);
        [[maybe_unused]] u32 v2 = readGuestU32(a3);
        writeGuestU32((a0 + 8u), v2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030cb1b4u, a1, a2, a3);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 12u), c3);
        m10 = c3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = readGuestU32(a1);
            writeGuestU32(c4, v5);
            [[maybe_unused]] u32 v6 = readGuestU32(a2);
            writeGuestU32((c4 + 4u), v6);
            [[maybe_unused]] u32 v7 = readGuestU32(a3);
            writeGuestU32((c4 + 8u), v7);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030cb1b4u, a1, a2, a3);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            writeGuestU32((c4 + 12u), c8);
            m9 = c8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_030ca898(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a1);
        writeGuestU32(a0, v0);
        [[maybe_unused]] u32 v1 = readGuestU32(a2);
        writeGuestU32((a0 + 4u), v1);
        [[maybe_unused]] u32 v2 = readGuestU32(a3);
        writeGuestU32((a0 + 8u), v2);
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32(a1);
            writeGuestU32(c3, v4);
            [[maybe_unused]] u32 v5 = readGuestU32(a2);
            writeGuestU32((c3 + 4u), v5);
            [[maybe_unused]] u32 v6 = readGuestU32(a3);
            writeGuestU32((c3 + 8u), v6);
        }
        m7 = c3;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_030cae08(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a2);
        writeGuestU32((a0 + 4u), a3);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c0, a2);
            writeGuestU32((c0 + 4u), a3);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_030d6b50(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 92u));
    [[maybe_unused]] u32 m5 = v0;
    if (v0 != a1) {
        [[maybe_unused]] u32 m4 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU8((a0 + 100u));
            [[maybe_unused]] u32 m3 = v0;
            if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e6d4u, v0);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                m3 = c2;
            }
            m4 = m3;
        }
        writeGuestU32((a0 + 92u), a1);
        writeGuestU8((a0 + 100u), static_cast<u8>(a3));
        writeGuestU32((a0 + 96u), a2);
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030d7234(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = a1;
    if (static_cast<s32>(a1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 132u));
        m1 = v0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e5a0u, 0x0000008cu, m1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c2;
    [[maybe_unused]] u32 m5 = c2;
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030d3cc4u, c2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = c3;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308ee5cu, a0, m5);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030d72a0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m1 = a1;
    if (static_cast<s32>(a1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 132u));
        m1 = v0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e5a0u, 0x0000008cu, m1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c2;
    [[maybe_unused]] u32 m5 = c2;
    if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030d3cc4u, c2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = c3;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308eee4u, a0, m5);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030d7344(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030d730cu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = readGuestU8((a0 + 121u));
    [[maybe_unused]] u32 m3 = c0;
    if (c0 != v1) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030d733cu, a0, c0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    writeGuestU8((a0 + 121u), static_cast<u8>(c0));
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_030d8788(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bcba0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 348u), a2);
        writeGuestU8((a0 + 352u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 304u), 0x1027c778u);
        writeGuestU32((a0 + 308u), 0x00000005u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000164u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bcba0u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 348u), a2);
            writeGuestU8((c1 + 352u), static_cast<u8>(0x00000000u));
            writeGuestU32((c1 + 304u), 0x1027c778u);
            writeGuestU32((c1 + 308u), 0x00000005u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030d88d4(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bcba0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU8((a0 + 348u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 360u), 0x00000000u);
        writeGuestU32((a0 + 356u), 0x00000000u);
        writeGuestU8((a0 + 349u), static_cast<u8>(0x00000000u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 364u);
        writeGuestU32((a0 + 304u), 0x1027c818u);
        writeGuestU32((a0 + 352u), 0x00000003u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0420cbd8u, v1, 0x00000003u, 0x0000000cu, 0x030d8f08u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 308u), 0x00000008u);
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000190u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030bcba0u, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU8((c3 + 348u), static_cast<u8>(0x00000000u));
            writeGuestU32((c3 + 360u), 0x00000000u);
            writeGuestU32((c3 + 356u), 0x00000000u);
            writeGuestU8((c3 + 349u), static_cast<u8>(0x00000000u));
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 364u);
            writeGuestU32((c3 + 304u), 0x1027c818u);
            writeGuestU32((c3 + 352u), 0x00000003u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x0420cbd8u, v5, 0x00000003u, 0x0000000cu, 0x030d8f08u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c3 + 308u), 0x00000008u);
            m7 = c6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_030d92d4(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bcba0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 348u), a2);
        writeGuestU8((a0 + 352u), static_cast<u8>(0x000000fdu));
        writeGuestU32((a0 + 304u), 0x1027c90cu);
        writeGuestU8((a0 + 354u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 308u), 0x00000007u);
        writeGuestU8((a0 + 356u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 353u), static_cast<u8>(0x000000fdu));
        writeGuestU8((a0 + 355u), static_cast<u8>(0x00000000u));
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000168u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bcba0u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 348u), a2);
            writeGuestU8((c1 + 352u), static_cast<u8>(0x000000fdu));
            writeGuestU32((c1 + 304u), 0x1027c90cu);
            writeGuestU8((c1 + 354u), static_cast<u8>(0x00000000u));
            writeGuestU32((c1 + 308u), 0x00000007u);
            writeGuestU8((c1 + 356u), static_cast<u8>(0x00000000u));
            writeGuestU8((c1 + 353u), static_cast<u8>(0x000000fdu));
            writeGuestU8((c1 + 355u), static_cast<u8>(0x00000000u));
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030d9ce8(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030beae0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 16u), 0x1027c984u);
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
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030beae0u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 16u), 0x1027c984u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030d9e84(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 12u), a1);
            writeGuestU32((a0 + 16u), 0x1027c9ccu);
            writeGuestU32((a0 + 4u), 0x00000000u);
            writeGuestU32((a0 + 8u), 0x00000000u);
            writeGuestU32(a0, 0x00000000u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 12u), a1);
                writeGuestU32((c0 + 16u), 0x1027c9ccu);
                writeGuestU32((c0 + 4u), 0x00000000u);
                writeGuestU32((c0 + 8u), 0x00000000u);
                writeGuestU32(c0, 0x00000000u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 20u);
        writeGuestU32((a0 + 16u), 0x1027ca04u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030d9e28u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x00000008u);
        m10 = c3;
        m11 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000adcu);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c4;
        if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m6 = 0u;
            if (static_cast<s32>(c4) != static_cast<s32>(0u)) {
                writeGuestU32((c4 + 12u), a1);
                writeGuestU32((c4 + 16u), 0x1027c9ccu);
                writeGuestU32((c4 + 4u), 0x00000000u);
                writeGuestU32((c4 + 8u), 0x00000000u);
                writeGuestU32(c4, 0x00000000u);
                m6 = c4;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
                [[maybe_unused]] const u32 c5 = 0u;
#endif
                if (static_cast<s32>(c5) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c5 + 12u), a1);
                    writeGuestU32((c5 + 16u), 0x1027c9ccu);
                    writeGuestU32((c5 + 4u), 0x00000000u);
                    writeGuestU32((c5 + 8u), 0x00000000u);
                    writeGuestU32(c5, 0x00000000u);
                }
                m6 = c5;
            }
            [[maybe_unused]] u32 v7 = static_cast<u32>(c4 + 20u);
            writeGuestU32((c4 + 16u), 0x1027ca04u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030d9e28u, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            writeGuestU32((c4 + 8u), 0x00000008u);
            m9 = c8;
        }
        m10 = m9;
        m11 = c4;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_030dac1c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 92u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 4u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bb668u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 116u));
    [[maybe_unused]] u32 m7 = c2;
    if (static_cast<s32>(v3) == static_cast<s32>(0x00000001u)) {
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 92u));
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 120u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a1c6cu, v4, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        writeGuestU32((a0 + 120u), 0x00000000u);
        m7 = c6;
    }
    [[maybe_unused]] u32 v8 = readGuestU32((a0 + 92u));
    [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 124u);
    [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 256u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x030a1128u, v8, v9, v10);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030bb69cu, v1);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
    return c11;
}

[[maybe_unused]] u32 fwdHelper2_030db4b4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030da5e8u, a0, a1, 0x1027cc8cu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 112u), 0x1027cd74u);
        writeGuestU32((a0 + 32u), 0x1027ce44u);
        writeGuestU32((a0 + 488u), 0x00000000u);
        writeGuestU32((a0 + 496u), 0x00000000u);
        writeGuestU32((a0 + 492u), 0x00000000u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000200u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030da5e8u, c1, a1, 0x1027cc8cu);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 112u), 0x1027cd74u);
            writeGuestU32((c1 + 32u), 0x1027ce44u);
            writeGuestU32((c1 + 488u), 0x00000000u);
            writeGuestU32((c1 + 496u), 0x00000000u);
            writeGuestU32((c1 + 492u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_030de800(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a594cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 12u), 0x1027d1a4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04211384u, v1, 0x00000024u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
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
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a594cu, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 16u);
            writeGuestU32((c3 + 12u), 0x1027d1a4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x04211384u, v5, 0x00000024u);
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

[[maybe_unused]] u32 fwdHelper2_030de860(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a59d4u, a0, a1, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 12u), 0x1027d1a4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04211384u, v1, 0x00000024u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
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
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a59d4u, c3, a1, 0x00000001u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 16u);
            writeGuestU32((c3 + 12u), 0x1027d1a4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x04211384u, v5, 0x00000024u);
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

[[maybe_unused]] u32 fwdHelper2_030de8e4(u32 a0) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a594cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 12u), 0x1027d1a4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04211384u, v1, 0x00000024u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030de8d4u, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m10 = c3;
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
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030a594cu, c4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 16u);
            writeGuestU32((c4 + 12u), 0x1027d1a4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x04211384u, v6, 0x00000024u);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030de8d4u, c4);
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

[[maybe_unused]] u32 fwdHelper2_030de95c(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m10 = 0u;
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a59d4u, a0, a1, 0x00000001u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
        writeGuestU32((a0 + 12u), 0x1027d1a4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04211384u, v1, 0x00000024u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030de8d4u, a0, a2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m10 = c3;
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
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030a59d4u, c4, a1, 0x00000001u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            [[maybe_unused]] u32 v6 = static_cast<u32>(c4 + 16u);
            writeGuestU32((c4 + 12u), 0x1027d1a4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x04211384u, v6, 0x00000024u);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030de8d4u, c4, a2);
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

[[maybe_unused]] u32 fwdHelper2_030deb34(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
        writeGuestU32(a0, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04211384u, v0, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 4u);
            writeGuestU32(c2, 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x04211384u, v3, 0x0000003cu);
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

[[maybe_unused]] u32 fwdHelper2_030deb88(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 m2 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d4u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32(a0, 0x00000000u);
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_030dee08(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a594cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 12u), 0x1027d1b4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030dee00u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a594cu, c2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((c2 + 12u), 0x1027d1b4u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030dee00u, c2);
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

[[maybe_unused]] u32 fwdHelper2_030def84(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a2);
        writeGuestU32((a0 + 4u), a3);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c0, a2);
            writeGuestU32((c0 + 4u), a3);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] void fwdHelper2_030df1ec(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32(a1);
    [[maybe_unused]] u32 m1 = a2;
    if (static_cast<s32>(a2) == static_cast<s32>(0x00000000u)) {
        m1 = 0x00000001u;
    }
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 76u);
    [[maybe_unused]] u32 m5 = v0;
    [[maybe_unused]] u32 m6 = v2;
    if (v0 < 0x0003u) {
        [[maybe_unused]] u32 v3 = (v0 << 2);
        [[maybe_unused]] u32 v4 = (v2 + v3);
        m5 = v3;
        m6 = v4;
    }
    writeGuestU32(m6, m1);
    return;
}

[[maybe_unused]] u32 fwdHelper2_030df7e8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 120u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 112u));
    writeGuestU32((a0 + 104u), 0x00000003u);
    if (v0 >= v1) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 120u));
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 112u));
    [[maybe_unused]] u32 v4 = static_cast<u32>(v2 + 1u);
    writeGuestU32((a0 + 120u), v4);
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 116u));
    [[maybe_unused]] u32 m8 = v1;
    [[maybe_unused]] u32 m9 = v5;
    if (v2 < v3) {
        [[maybe_unused]] u32 v6 = (v2 << 2);
        [[maybe_unused]] u32 v7 = (v5 + v6);
        m8 = v6;
        m9 = v7;
    }
    writeGuestU32(m9, a1);
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper2_03c939bc(u32 a0, u32 a1, u32 a2) {
    if (static_cast<s32>(a2) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c94a94u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        if (static_cast<s32>(c1) == static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x00000001u);
            return 0x00000000u;
        }
        [[maybe_unused]] u32 v2 = readGuestU32(a2);
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c95914u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        return c1;
    }
    return 0xff676984u;
}

[[maybe_unused]] u32 fwdHelper2_03c93a6c(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c94cc0u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c1;
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 88u), 0x00000000u);
        writeGuestU32(a0, 0x00000002u);
        writeGuestU32((a0 + 100u), 0x00000000u);
        writeGuestU32((a0 + 96u), 0x00000000u);
        m2 = 0x00000000u;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03c93abc(u32 a0, u32 a1) {
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 88u));
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 96u));
            [[maybe_unused]] u32 v2 = readGuestU32((a0 + 100u));
            writeGuestU32(a1, v1);
            writeGuestU32((a1 + 4u), v2);
            return 0x00000000u;
        }
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 96u));
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 100u));
        [[maybe_unused]] u32 v5 = (v3 | v4);
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 96u));
            [[maybe_unused]] u32 v7 = readGuestU32((a0 + 100u));
            writeGuestU32(a1, v6);
            writeGuestU32((a1 + 4u), v7);
            return 0x00000000u;
        }
        return v4;
    }
    return 0xff676984u;
}

[[maybe_unused]] u32 fwdHelper2_03c93c3c(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c95914u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c1;
    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, 0xffffffffu);
        m2 = 0x00000000u;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03c941f4(u32 a0, u32 a1, u32 a2) {
    if (static_cast<s32>(a1) == static_cast<s32>(0x00000000u)) {
        return 0xff676984u;
    }
    if (static_cast<s32>(a2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(a1);
        [[maybe_unused]] u32 v1 = readGuestU32((a1 + 4u));
        writeGuestU32(a2, v0);
        writeGuestU32((a2 + 4u), v1);
        return 0x00000000u;
    }
    return 0xff676984u;
}

[[maybe_unused]] u32 fwdHelper2_03c96bbc(u32 a0, u32 a1) {
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000001u)) {
        if (static_cast<s32>(a1) != static_cast<s32>(0x00000002u)) {
            [[maybe_unused]] u32 m1 = 0x00000000u;
            if (static_cast<s32>(a1) == static_cast<s32>(0x00000003u)) {
                [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
                m1 = v0;
            }
            return m1;
        }
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 4u));
        return v2;
    }
    [[maybe_unused]] u32 v3 = readGuestU32(a0);
    return v3;
}

[[maybe_unused]] void fwdHelper2_03c970d4(u32 a0, u32 a1, u32 a2) {
    if (a1 == 0x0002u) {
        writeGuestU8((a0 + 85u), static_cast<u8>(a2));
        return;
    }
    if (a1 == 0x0003u) {
        writeGuestU8((a0 + 86u), static_cast<u8>(a2));
        return;
    }
    return;
}

[[maybe_unused]] u32 fwdHelper2_03c97208(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m4 = a0;
        if (static_cast<s32>(a2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m3 = a0;
            if (static_cast<s32>(a3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x04211a94u, a1, 0x00000022u);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                writeGuestU32((a1 + 16u), 0xffffffffu);
                writeGuestU32((a1 + 20u), 0xffffffffu);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04211a94u, a2, 0x00000022u);
#else
                [[maybe_unused]] const u32 c1 = 0u;
#endif
                writeGuestU32((a2 + 16u), 0xffffffffu);
                writeGuestU32((a2 + 20u), 0xffffffffu);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04211a94u, a3, 0x00000022u);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                writeGuestU32((a3 + 16u), 0xffffffffu);
                writeGuestU32((a3 + 20u), 0xffffffffu);
                m3 = c2;
            }
            m4 = m3;
        }
        m5 = m4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03c9a088(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c96ac8u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m4 = c1;
    if (static_cast<s32>(c1) >= static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m3 = c1;
        if (c1 == 0x000f4240u) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c99fc4u, a0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
        }
        m4 = m3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03c9a7e4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(a0);
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
    if (v0 > v1) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u32 v3 = (v2 - v0);
        [[maybe_unused]] u32 v4 = (v3 + v1);
        return v4;
    }
    [[maybe_unused]] u32 v5 = (v1 - v0);
    return v5;
}

[[maybe_unused]] u32 fwdHelper2_03c9e2b0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 974u));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU16((a0 + 972u));
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 974u);
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 972u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c9e1fcu, a0, v3, v2);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    [[maybe_unused]] u32 v7 = readGuestU16((a0 + 972u));
    return v7;
}

[[maybe_unused]] u32 fwdHelper2_03c9e304(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 974u));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU16((a0 + 972u));
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 974u);
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 972u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c9e1fcu, a0, v3, v2);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    [[maybe_unused]] u32 v7 = readGuestU16((a0 + 974u));
    return v7;
}

[[maybe_unused]] u32 fwdHelper2_03c9e570(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 88u));
    [[maybe_unused]] u32 m3 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 968u), 0x00000000u);
        m3 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 436u));
        [[maybe_unused]] u32 m2 = v1;
        if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
            writeGuestU32((a0 + 968u), 0x00000000u);
            m2 = 0x00000000u;
        }
        m3 = m2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03ca2334(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        return 0x00000000u;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1048u));
        return v0;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 1049u));
        return v1;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v2 = readGuestU8((a0 + 1050u));
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] void fwdHelper2_03ca2a78(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m1 = a1;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU8((a0 + 1068u));
        m1 = v0;
    }
    writeGuestU8((a0 + 1068u), static_cast<u8>(m1));
    [[maybe_unused]] u32 m3 = a2;
    if (static_cast<s32>(a2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU8((a0 + 1069u));
        m3 = v2;
    }
    writeGuestU8((a0 + 1069u), static_cast<u8>(m3));
    [[maybe_unused]] u32 m5 = a3;
    if (static_cast<s32>(a3) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = readGuestU8((a0 + 1070u));
        m5 = v4;
    }
    writeGuestU8((a0 + 1070u), static_cast<u8>(m5));
    return;
}

[[maybe_unused]] u32 fwdHelper2_03ca9244(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ca2fc4u, a1, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = 0xffffffffu;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((c0 + 904u));
        m2 = v1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03ca938c(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ca2fc4u, a1, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = 0xffffffffu;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((c0 + 744u));
        m2 = v1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03caccb0(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03cacab4u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m1 = c0;
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 24u), a1);
        m1 = 0x00000000u;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03cafb40(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        return 0x00000000u;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v0 = readGuestU32(a0);
        return v0;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
        return v1;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03cafb80(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        return 0x00000000u;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
        return v0;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 16u));
        return v1;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 20u));
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03cafbc0(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        return 0x00000000u;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 48u));
        return v0;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 52u));
        return v1;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 56u));
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03cafc00(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        return 0x00000000u;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 60u));
        return v0;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 64u));
        return v1;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 68u));
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03cafc40(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        return 0x00000000u;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
        return v0;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 40u));
        return v1;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 44u));
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03cafc80(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        return 0x00000000u;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
        return v0;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 28u));
        return v1;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 32u));
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03cafcc0(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        return 0x00000000u;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 76u));
        return v0;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 72u));
        return v1;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 80u));
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03cb9bf4(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 56u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c936bcu, a1, 0x00000000u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
        return 0xff676988u;
    }
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 56u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c936bcu, a2, 0x00000000u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    if (static_cast<s32>(c3) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03ca7f10u, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        if (static_cast<s32>(c4) == static_cast<s32>(static_cast<u32>(-1))) {
            writeGuestU8((a0 + 96u), static_cast<u8>(0x00000002u));
        }
        return c4;
    }
    return 0xff676988u;
}

[[maybe_unused]] u32 fwdHelper2_03cbcf38(u32 a0, u32 a1) {
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 80u));
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 84u));
        writeGuestU32(a1, v0);
        writeGuestU32((a1 + 4u), v1);
    }
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 52u));
    return v2;
}

} // namespace

BOTW_EXPORT(0x03070f8c, &fwdHelper2_03070f8c);
BOTW_EXPORT(0x03078278, &fwdHelper2_03078278);
BOTW_EXPORT(0x030783d4, &fwdHelper2_030783d4);
BOTW_EXPORT(0x03079900, &fwdHelper2_03079900);
BOTW_EXPORT(0x03079924, &fwdHelper2_03079924);
BOTW_EXPORT(0x0307a3ec, &fwdHelper2_0307a3ec);
BOTW_EXPORT(0x0307b5b0, &fwdHelper2_0307b5b0);
BOTW_EXPORT(0x03084840, &fwdHelper2_03084840);
BOTW_EXPORT(0x0308ead0, &fwdHelper2_0308ead0);
BOTW_EXPORT(0x0308ec2c, &fwdHelper2_0308ec2c);
BOTW_EXPORT(0x0308f754, &fwdHelper2_0308f754);
BOTW_EXPORT(0x0308fe90, &fwdHelper2_0308fe90);
BOTW_EXPORT(0x030916b0, &fwdHelper2_030916b0);
BOTW_EXPORT(0x0309451c, &fwdHelper2_0309451c);
BOTW_EXPORT(0x0309459c, &fwdHelper2_0309459c);
BOTW_EXPORT(0x0309660c, &fwdHelper2_0309660c);
BOTW_EXPORT(0x03096a5c, &fwdHelper2_03096a5c);
BOTW_EXPORT(0x03098a64, &fwdHelper2_03098a64);
BOTW_EXPORT(0x0309faf0, &fwdHelper2_0309faf0);
BOTW_EXPORT(0x0309fc0c, &fwdHelper2_0309fc0c);
BOTW_EXPORT(0x030a0ae4, &fwdHelper2_030a0ae4);
BOTW_EXPORT(0x030a0ce4, &fwdHelper2_030a0ce4);
BOTW_EXPORT(0x030a18b8, &fwdHelper2_030a18b8);
BOTW_EXPORT(0x030a2b20, &fwdHelper2_030a2b20);
BOTW_EXPORT(0x030a473c, &fwdHelper2_030a473c);
BOTW_EXPORT(0x030a50b4, &fwdHelper2_030a50b4);
BOTW_EXPORT(0x030a594c, &fwdHelper2_030a594c);
BOTW_EXPORT(0x030a5ab4, &fwdHelper2_030a5ab4);
BOTW_EXPORT(0x030a7d30, &fwdHelper2_030a7d30);
BOTW_EXPORT(0x030a7ff4, &fwdHelper2_030a7ff4);
BOTW_EXPORT(0x030a8440, &fwdHelper2_030a8440);
BOTW_EXPORT(0x030a84e8, &fwdHelper2_030a84e8);
BOTW_EXPORT(0x030a8cb8, &fwdHelper2_030a8cb8);
BOTW_EXPORT(0x030a8d3c, &fwdHelper2_030a8d3c);
BOTW_EXPORT(0x030a8e14, &fwdHelper2_030a8e14);
BOTW_EXPORT(0x030a8fa0, &fwdHelper2_030a8fa0);
BOTW_EXPORT(0x030a98a8, &fwdHelper2_030a98a8);
BOTW_EXPORT(0x030aa464, &fwdHelper2_030aa464);
BOTW_EXPORT(0x030aace8, &fwdHelper2_030aace8);
BOTW_EXPORT(0x030ab264, &fwdHelper2_030ab264);
BOTW_EXPORT(0x030ab310, &fwdHelper2_030ab310);
BOTW_EXPORT(0x030ac8d8, &fwdHelper2_030ac8d8);
BOTW_EXPORT(0x030ac96c, &fwdHelper2_030ac96c);
BOTW_EXPORT(0x030adb68, &fwdHelper2_030adb68);
BOTW_EXPORT(0x030adb8c, &fwdHelper2_030adb8c);
BOTW_EXPORT(0x030adbb4, &fwdHelper2_030adbb4);
BOTW_EXPORT(0x030b0c54, &fwdHelper2_030b0c54);
BOTW_EXPORT(0x030b1f6c, &fwdHelper2_030b1f6c);
BOTW_EXPORT(0x030b4ef8, &fwdHelper2_030b4ef8);
BOTW_EXPORT(0x030b4fd8, &fwdHelper2_030b4fd8);
BOTW_EXPORT(0x030b7184, &fwdHelper2_030b7184);
BOTW_EXPORT(0x030b7bd8, &fwdHelper2_030b7bd8);
BOTW_EXPORT(0x030b810c, &fwdHelper2_030b810c);
BOTW_EXPORT(0x030b834c, &fwdHelper2_030b834c);
BOTW_EXPORT(0x030b8674, &fwdHelper2_030b8674);
BOTW_EXPORT(0x030b8920, &fwdHelper2_030b8920);
BOTW_EXPORT(0x030b8c00, &fwdHelper2_030b8c00);
BOTW_EXPORT(0x030b8c68, &fwdHelper2_030b8c68);
BOTW_EXPORT(0x030b8d74, &fwdHelper2_030b8d74);
BOTW_EXPORT(0x030b8e0c, &fwdHelper2_030b8e0c);
BOTW_EXPORT(0x030b8e88, &fwdHelper2_030b8e88);
BOTW_EXPORT(0x030b8ef0, &fwdHelper2_030b8ef0);
BOTW_EXPORT(0x030b8f84, &fwdHelper2_030b8f84);
BOTW_EXPORT(0x030b8fec, &fwdHelper2_030b8fec);
BOTW_EXPORT(0x030b91c8, &fwdHelper2_030b91c8);
BOTW_EXPORT(0x030bc110, &fwdHelper2_030bc110);
BOTW_EXPORT(0x030bc5fc, &fwdHelper2_030bc5fc);
BOTW_EXPORT(0x030bd614, &fwdHelper2_030bd614);
BOTW_EXPORT(0x030be5a0, &fwdHelper2_030be5a0);
BOTW_EXPORT(0x030beae0, &fwdHelper2_030beae0);
BOTW_EXPORT(0x030c079c, &fwdHelper2_030c079c);
BOTW_EXPORT(0x030c0d14, &fwdHelper2_030c0d14);
BOTW_EXPORT(0x030c174c, &fwdHelper2_030c174c);
BOTW_EXPORT(0x030c1b28, &fwdHelper2_030c1b28);
BOTW_EXPORT(0x030c4190, &fwdHelper2_030c4190);
BOTW_EXPORT(0x030c485c, &fwdHelper2_030c485c);
BOTW_EXPORT(0x030c6a4c, &fwdHelper2_030c6a4c);
BOTW_EXPORT(0x030c6bb0, &fwdHelper2_030c6bb0);
BOTW_EXPORT(0x030c6c20, &fwdHelper2_030c6c20);
BOTW_EXPORT(0x030c6c88, &fwdHelper2_030c6c88);
BOTW_EXPORT(0x030c6d20, &fwdHelper2_030c6d20);
BOTW_EXPORT(0x030c6f60, &fwdHelper2_030c6f60);
BOTW_EXPORT(0x030c71a4, &fwdHelper2_030c71a4);
BOTW_EXPORT(0x030c73b4, &fwdHelper2_030c73b4);
BOTW_EXPORT(0x030c7888, &fwdHelper2_030c7888);
BOTW_EXPORT(0x030c78d0, &fwdHelper2_030c78d0);
BOTW_EXPORT(0x030c7b18, &fwdHelper2_030c7b18);
BOTW_EXPORT(0x030c8024, &fwdHelper2_030c8024);
BOTW_EXPORT(0x030c80c0, &fwdHelper2_030c80c0);
BOTW_EXPORT(0x030c82e8, &fwdHelper2_030c82e8);
BOTW_EXPORT(0x030c8358, &fwdHelper2_030c8358);
BOTW_EXPORT(0x030c8630, &fwdHelper2_030c8630);
BOTW_EXPORT(0x030c8bd4, &fwdHelper2_030c8bd4);
BOTW_EXPORT(0x030c8c6c, &fwdHelper2_030c8c6c);
BOTW_EXPORT(0x030c8f34, &fwdHelper2_030c8f34);
BOTW_EXPORT(0x030c99d4, &fwdHelper2_030c99d4);
BOTW_EXPORT(0x030c9d94, &fwdHelper2_030c9d94);
BOTW_EXPORT(0x030c9e24, &fwdHelper2_030c9e24);
BOTW_EXPORT(0x030ca808, &fwdHelper2_030ca808);
BOTW_EXPORT(0x030ca898, &fwdHelper2_030ca898);
BOTW_EXPORT(0x030cae08, &fwdHelper2_030cae08);
BOTW_EXPORT(0x030d6b50, &fwdHelper2_030d6b50);
BOTW_EXPORT(0x030d7234, &fwdHelper2_030d7234);
BOTW_EXPORT(0x030d72a0, &fwdHelper2_030d72a0);
BOTW_EXPORT(0x030d7344, &fwdHelper2_030d7344);
BOTW_EXPORT(0x030d8788, &fwdHelper2_030d8788);
BOTW_EXPORT(0x030d88d4, &fwdHelper2_030d88d4);
BOTW_EXPORT(0x030d92d4, &fwdHelper2_030d92d4);
BOTW_EXPORT(0x030d9ce8, &fwdHelper2_030d9ce8);
BOTW_EXPORT(0x030d9e84, &fwdHelper2_030d9e84);
BOTW_EXPORT(0x030dac1c, &fwdHelper2_030dac1c);
BOTW_EXPORT(0x030db4b4, &fwdHelper2_030db4b4);
BOTW_EXPORT(0x030de800, &fwdHelper2_030de800);
BOTW_EXPORT(0x030de860, &fwdHelper2_030de860);
BOTW_EXPORT(0x030de8e4, &fwdHelper2_030de8e4);
BOTW_EXPORT(0x030de95c, &fwdHelper2_030de95c);
BOTW_EXPORT(0x030deb34, &fwdHelper2_030deb34);
BOTW_EXPORT(0x030deb88, &fwdHelper2_030deb88);
BOTW_EXPORT(0x030dee08, &fwdHelper2_030dee08);
BOTW_EXPORT(0x030def84, &fwdHelper2_030def84);
BOTW_EXPORT(0x030df1ec, &fwdHelper2_030df1ec);
BOTW_EXPORT(0x030df7e8, &fwdHelper2_030df7e8);
BOTW_EXPORT(0x03c939bc, &fwdHelper2_03c939bc);
BOTW_EXPORT(0x03c93a6c, &fwdHelper2_03c93a6c);
BOTW_EXPORT(0x03c93abc, &fwdHelper2_03c93abc);
BOTW_EXPORT(0x03c93c3c, &fwdHelper2_03c93c3c);
BOTW_EXPORT(0x03c941f4, &fwdHelper2_03c941f4);
BOTW_EXPORT(0x03c96bbc, &fwdHelper2_03c96bbc);
BOTW_EXPORT(0x03c970d4, &fwdHelper2_03c970d4);
BOTW_EXPORT(0x03c97208, &fwdHelper2_03c97208);
BOTW_EXPORT(0x03c9a088, &fwdHelper2_03c9a088);
BOTW_EXPORT(0x03c9a7e4, &fwdHelper2_03c9a7e4);
BOTW_EXPORT(0x03c9e2b0, &fwdHelper2_03c9e2b0);
BOTW_EXPORT(0x03c9e304, &fwdHelper2_03c9e304);
BOTW_EXPORT(0x03c9e570, &fwdHelper2_03c9e570);
BOTW_EXPORT(0x03ca2334, &fwdHelper2_03ca2334);
BOTW_EXPORT(0x03ca2a78, &fwdHelper2_03ca2a78);
BOTW_EXPORT(0x03ca9244, &fwdHelper2_03ca9244);
BOTW_EXPORT(0x03ca938c, &fwdHelper2_03ca938c);
BOTW_EXPORT(0x03caccb0, &fwdHelper2_03caccb0);
BOTW_EXPORT(0x03cafb40, &fwdHelper2_03cafb40);
BOTW_EXPORT(0x03cafb80, &fwdHelper2_03cafb80);
BOTW_EXPORT(0x03cafbc0, &fwdHelper2_03cafbc0);
BOTW_EXPORT(0x03cafc00, &fwdHelper2_03cafc00);
BOTW_EXPORT(0x03cafc40, &fwdHelper2_03cafc40);
BOTW_EXPORT(0x03cafc80, &fwdHelper2_03cafc80);
BOTW_EXPORT(0x03cafcc0, &fwdHelper2_03cafcc0);
BOTW_EXPORT(0x03cb9bf4, &fwdHelper2_03cb9bf4);
BOTW_EXPORT(0x03cbcf38, &fwdHelper2_03cbcf38);
