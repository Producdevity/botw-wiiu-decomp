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

[[maybe_unused]] u32 fwdHelper4_03a688bc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 32u), 0x10362340u);
        writeGuestU32((a0 + 396u), 0x10362330u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x03a686b4u, a0, a1, a2, a3, a4, a5, 0x10362340u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x000007acu);
        [[maybe_unused]] u32 m6 = c0;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 1976u), 0x10360fb0u);
            [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 1964u);
            writeGuestU32((a0 + 1980u), 0x10360fc0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03abdcd4u, v2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 1964u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030a5ab4u, v4, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper4_03a9d4f4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 832u), 0x10366a84u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x000004c4u);
        writeGuestU32((a0 + 1196u), 0x10366aecu);
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 1232u), 0x103662bcu);
            [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 1220u);
            writeGuestU32((a0 + 1236u), 0x103662ccu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03abdcd4u, v1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 1220u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a5ab4u, v3, 0x00000000u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03aa27b8u, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper4_03aa5420(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m12 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 880u), 0x10367e40u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 2140u);
        writeGuestU32((a0 + 1244u), 0x10367e30u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0420cd64u, v0, 0x00000002u, 0x00000268u, 0x03aab828u,
                                 0x00000000u, 0x00000000u, a6, 0x10367e40u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 0x00000674u);
        [[maybe_unused]] u32 m7 = c1;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 1664u), 0x10367300u);
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 1652u);
            writeGuestU32((a0 + 1668u), 0x10367310u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03abdcd4u, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 1652u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a5ab4u, v5, 0x00000000u);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            m7 = c6;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03aabee0u, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper4_03aab828(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m15 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 584u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a757e4u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 404u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a842bcu, v2, 0x00000002u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 56u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a84994u, v4, 0x00000002u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 0x0000001cu);
        [[maybe_unused]] u32 m9 = c5;
        if (static_cast<s32>(v6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a4da8cu, v7, 0x00000000u);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m9 = c8;
        }
        [[maybe_unused]] u32 m11 = m9;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a4da8cu, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            m11 = c10;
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

[[maybe_unused]] u32 fwdHelper4_03add9b4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x1036cf7cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03add93cu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x0000007cu);
        [[maybe_unused]] u32 m6 = c0;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 136u), 0x1036cdccu);
            [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 124u);
            writeGuestU32((a0 + 140u), 0x1036cddcu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03abdcd4u, v2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 124u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030a5ab4u, v4, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper4_03b065f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 0x00000648u);
        writeGuestU32((a0 + 16u), 0x103700c4u);
        [[maybe_unused]] u32 m5 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 1620u), 0x1036fec8u);
            [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 1608u);
            writeGuestU32((a0 + 1624u), 0x1036fed8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x03abdcd4u, v1, a1, a2, a3, a4, a5, 0x103700c4u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 1608u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a5ab4u, v3, 0x00000000u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030a5ab4u, a0, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper4_03b22dec(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m20 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x1037270cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b22da8u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 0x00000b90u);
        [[maybe_unused]] u32 m6 = c0;
        if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 2972u), 0x103725a0u);
            [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 2960u);
            writeGuestU32((a0 + 2976u), 0x103725b0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03abdcd4u, v2);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 2960u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030a5ab4u, v4, 0x00000000u);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            m6 = c5;
        }
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 2656u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030c1dd4u, v7, 0x00000002u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 2568u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030bf26cu, v9, 0x00000002u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 v11 = static_cast<u32>(a0 + 820u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(
            0x0420cd64u, v11, 0x00000002u, 0x00000314u, 0x03b244b0u, 0x00000000u, 0x00000000u);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 72u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a77990u, v13, 0x00000002u);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03a75b14u, v15, 0x00000002u);
#else
        [[maybe_unused]] const u32 c16 = 0u;
#endif
        [[maybe_unused]] u32 v17 = (a1 & 0x00000001u);
        [[maybe_unused]] u32 m19 = c16;
        if (static_cast<s32>(v17) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x0308e6d0u, a0);
#else
            [[maybe_unused]] const u32 c18 = 0u;
#endif
            m19 = c18;
        }
        m20 = m19;
    }
    return m20;
}

[[maybe_unused]] u32 fwdHelper4_03b3e97c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, 0x10375074u);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1047ee6cu);
        [[maybe_unused]] u32 m2 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x03b4cb44u, a0, a1, a2, a3, a4, a5, a6, 0x10375074u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
        }
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 0x00000048u);
        [[maybe_unused]] u32 m6 = m2;
        if (static_cast<s32>(v3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 72u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a4da8cu, v4, 0x00000000u);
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

} // namespace

BOTW_EXPORT(0x03a688bc, &fwdHelper4_03a688bc);
BOTW_EXPORT(0x03a9d4f4, &fwdHelper4_03a9d4f4);
BOTW_EXPORT(0x03aa5420, &fwdHelper4_03aa5420);
BOTW_EXPORT(0x03aab828, &fwdHelper4_03aab828);
BOTW_EXPORT(0x03add9b4, &fwdHelper4_03add9b4);
BOTW_EXPORT(0x03b065f8, &fwdHelper4_03b065f8);
BOTW_EXPORT(0x03b22dec, &fwdHelper4_03b22dec);
BOTW_EXPORT(0x03b3e97c, &fwdHelper4_03b3e97c);
