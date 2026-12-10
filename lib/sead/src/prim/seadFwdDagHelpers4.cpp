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

[[maybe_unused]] u32 fwdHelper4_0309d2e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000074u);
        writeGuestU32((a0 + 32u), 0x10260028u);
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 196u), 0x1025fef0u);
            [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 116u);
            writeGuestU32((a0 + 156u), 0x1025ff10u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0309f8ccu, v1, a1, a2, a3, a4, a5, 0x10260028u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 144u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a5ab4u, v3, 0x00000000u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a05e8u, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper4_0309fc94(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m16 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x000000c8u);
        writeGuestU32((a0 + 32u), 0x10260660u);
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 280u), 0x10260520u);
            [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 200u);
            writeGuestU32((a0 + 240u), 0x10260540u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0309f8ccu, v1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 228u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a5ab4u, v3, 0x00000000u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x00000074u);
        [[maybe_unused]] u32 m11 = m5;
        if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 196u), 0x10260520u);
            [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 116u);
            writeGuestU32((a0 + 156u), 0x10260540u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0309f8ccu, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 144u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030a5ab4u, v9, 0x00000000u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030a05e8u, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 v13 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m15 = c12;
        if (static_cast<s32>(v13) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
    }
    return m16;
}

[[maybe_unused]] u32 fwdHelper4_030b8b68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m14 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU8((a0 + 60u));
        writeGuestU32(a0, 0x1027a800u);
        [[maybe_unused]] u32 m4 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v1 = readGuestU32((a0 + 4u));
            [[maybe_unused]] u32 m3 = v1;
            if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 =
                    botw::abi::call<u32>(0x030980b4u, v1, a1, a2, a3, a4, a5, a6, 0x1027a800u);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
                m3 = c2;
            }
            m4 = m3;
        }
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 0x0000000cu);
        [[maybe_unused]] u32 m10 = m4;
        if (static_cast<s32>(v5) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v6 = readGuestU32((a0 + 16u));
            writeGuestU32((a0 + 52u), 0x1027a7f0u);
            [[maybe_unused]] u32 m9 = v6;
            if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03096af8u, v6, v7);
#else
                [[maybe_unused]] const u32 c8 = 0u;
#endif
                m9 = c8;
            }
            m10 = m9;
        }
        [[maybe_unused]] u32 v11 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m13 = m10;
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

[[maybe_unused]] u32 fwdHelper4_030c0eb0(u32 a0) {
    [[maybe_unused]] u32 m20 = 0u;
    [[maybe_unused]] u32 m21 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU8((a0 + 1u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 144u), 0x1027b4dcu);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000004u);
        writeGuestU8(a0, static_cast<u8>(0x00000001u));
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000044u);
        [[maybe_unused]] u32 m5 = m2;
        if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        [[maybe_unused]] u32 v6 = readGuestU32(0x1046c930u);
        writeGuestU32((a0 + 132u), v6);
        [[maybe_unused]] u32 v7 = readGuestU32(0x1046c934u);
        writeGuestU32((a0 + 136u), v7);
        [[maybe_unused]] u32 v8 = readGuestU32(0x1046c938u);
        writeGuestU32((a0 + 140u), v8);
        m20 = m5;
        m21 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000094u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        [[maybe_unused]] u32 m19 = c9;
        if (static_cast<s32>(c9) != static_cast<s32>(0u)) {
            writeGuestU8((c9 + 1u), static_cast<u8>(0x00000001u));
            writeGuestU32((c9 + 144u), 0x1027b4dcu);
            [[maybe_unused]] u32 v10 = static_cast<u32>(c9 + 0x00000004u);
            writeGuestU8(c9, static_cast<u8>(0x00000001u));
            [[maybe_unused]] u32 m12 = c9;
            if (static_cast<s32>(v10) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
                [[maybe_unused]] const u32 c11 = 0u;
#endif
                m12 = c11;
            }
            [[maybe_unused]] u32 v13 = static_cast<u32>(c9 + 0x00000044u);
            [[maybe_unused]] u32 m15 = m12;
            if (static_cast<s32>(v13) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x0308e578u, 0x00000040u);
#else
                [[maybe_unused]] const u32 c14 = 0u;
#endif
                m15 = c14;
            }
            [[maybe_unused]] u32 v16 = readGuestU32(0x1046c930u);
            writeGuestU32((c9 + 132u), v16);
            [[maybe_unused]] u32 v17 = readGuestU32(0x1046c934u);
            writeGuestU32((c9 + 136u), v17);
            [[maybe_unused]] u32 v18 = readGuestU32(0x1046c938u);
            writeGuestU32((c9 + 140u), v18);
            m19 = m15;
        }
        m20 = m19;
        m21 = c9;
    }
    return m21;
}

[[maybe_unused]] u32 fwdHelper4_03c916ac(u32 a0) {
    [[maybe_unused]] u32 v0 = (a0 & 0x00000001u);
    [[maybe_unused]] u32 m1 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
        m1 = 0x000a0000u;
    }
    [[maybe_unused]] u32 v2 = (a0 & 0x00000002u);
    [[maybe_unused]] u32 m4 = m1;
    if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(m1 + 0x00120000u);
        m4 = v3;
    }
    [[maybe_unused]] u32 v5 = static_cast<u32>(0x00000000u - m4);
    [[maybe_unused]] u32 v6 = static_cast<u32>(v5 + 0x01980000u);
    return v6;
}

[[maybe_unused]] u32 fwdHelper4_03ca90e4(u32 a0, u32 a1) {
    if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
    if (a1 >= v0) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32(a0);
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = (a1 << 2);
        [[maybe_unused]] u32 v3 = readGuestU32(v2 + v1);
        return v3;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper4_03cbe87c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 56u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c9369cu, a1, 0x00000000u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 68u));
        return v2;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 52u));
    [[maybe_unused]] u32 v4 = (v3 & 0x00000100u);
    if (static_cast<s32>(v4) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v5 = readGuestU32((a0 + 68u));
        return v5;
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 84u));
    [[maybe_unused]] u32 v7 = (a1 << 4);
    [[maybe_unused]] u32 v8 = readGuestU32(v7 + v6);
    return v8;
}

[[maybe_unused]] u32 fwdHelper4_03ccc718(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(static_cast<s32>(a2) >> 3);
    [[maybe_unused]] u32 v1 = readGuestU32(a1);
    [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 1u);
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00020000u);
    [[maybe_unused]] u32 v4 = (v2 << 3);
    [[maybe_unused]] u32 v5 = static_cast<u32>(v3 - 27164u);
    [[maybe_unused]] u32 v6 = (v1 + v4);
    [[maybe_unused]] u32 v7 = (v6 - v5);
    writeGuestU32(a1, v6);
    [[maybe_unused]] u32 m9 = a0;
    if (v7 > 0x0c00u) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 =
            botw::abi::call<u32>(0x0420e6f0u, 0x103e70e0u, a1, v4, a3, a4, a5, a6, v7);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        m9 = c8;
    }
    return v1;
}

[[maybe_unused]] u32 fwdHelper4_03ccdca8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03cca248u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = (c0 & 0x00000007u);
    [[maybe_unused]] u32 m4 = c0;
    [[maybe_unused]] u32 m5 = v1;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(0x00000008u - v1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03cca1b0u, a0, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
        m5 = v2;
    }
    return m5;
}

} // namespace

BOTW_EXPORT(0x0309d2e0, &fwdHelper4_0309d2e0);
BOTW_EXPORT(0x0309fc94, &fwdHelper4_0309fc94);
BOTW_EXPORT(0x030b8b68, &fwdHelper4_030b8b68);
BOTW_EXPORT(0x030c0eb0, &fwdHelper4_030c0eb0);
BOTW_EXPORT(0x03c916ac, &fwdHelper4_03c916ac);
BOTW_EXPORT(0x03ca90e4, &fwdHelper4_03ca90e4);
BOTW_EXPORT(0x03cbe87c, &fwdHelper4_03cbe87c);
BOTW_EXPORT(0x03ccc718, &fwdHelper4_03ccc718);
BOTW_EXPORT(0x03ccdca8, &fwdHelper4_03ccdca8);
