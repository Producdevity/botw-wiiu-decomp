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
[[maybe_unused]] u32 fwdHelper2_03b83e24(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b81d64u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 16u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b97b30u, c1, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    if (static_cast<s32>(c3) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper2_03b84460(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b81d64u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 16u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b85230u, c1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU8((a0 + 40u));
            [[maybe_unused]] u32 v5 = (v4 | 0x0001u);
            writeGuestU8((a0 + 40u), static_cast<u8>(v5));
        }
        m6 = c3;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03b87384(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b9ba28u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 1752u), 0x00000000u);
        writeGuestU32((a0 + 1756u), 0x00000000u);
        writeGuestU32((a0 + 1748u), 0x00000000u);
        writeGuestU32((a0 + 1744u), 0x00000000u);
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 1836u);
        writeGuestU32(a0, 0x103c59f0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x0420cbd8u, v1, 0x00000040u, 0x0000005cu, 0x03b8827cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU32((a0 + 7724u), 0x00000000u);
        writeGuestU8((a0 + 7728u), static_cast<u8>(0x00000001u));
        writeGuestU8((a0 + 7729u), static_cast<u8>(0x00000000u));
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00001e38u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03b9ba28u, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c3 + 1752u), 0x00000000u);
            writeGuestU32((c3 + 1756u), 0x00000000u);
            writeGuestU32((c3 + 1748u), 0x00000000u);
            writeGuestU32((c3 + 1744u), 0x00000000u);
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 1836u);
            writeGuestU32(c3, 0x103c59f0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x0420cbd8u, v5, 0x00000040u, 0x0000005cu, 0x03b8827cu);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            writeGuestU32((c3 + 7724u), 0x00000000u);
            writeGuestU8((c3 + 7728u), static_cast<u8>(0x00000001u));
            writeGuestU8((c3 + 7729u), static_cast<u8>(0x00000000u));
            m7 = c6;
        }
        m8 = m7;
        m9 = c3;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03b87b80(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (a1 < v0) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(a1) * 328);
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 1748u));
        [[maybe_unused]] u32 v3 = (v2 + v1);
        m4 = v3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03b88518(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba09c0u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 104u), 0x00000000u);
        writeGuestU32((a0 + 96u), 0x103c5bd4u);
        writeGuestU32((a0 + 112u), 0x00000000u);
        writeGuestU16((a0 + 108u), static_cast<u16>(0x0000ffffu));
        writeGuestU8((a0 + 110u), static_cast<u8>(0x00000000u));
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000078u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ba09c0u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 104u), 0x00000000u);
            writeGuestU32((c1 + 96u), 0x103c5bd4u);
            writeGuestU32((c1 + 112u), 0x00000000u);
            writeGuestU16((c1 + 108u), static_cast<u16>(0x0000ffffu));
            writeGuestU8((c1 + 110u), static_cast<u8>(0x00000000u));
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03b90660(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b9ba28u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 1748u), 0x00000000u);
        writeGuestU8((a0 + 1745u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 1756u), 0x00000000u);
        writeGuestU32(a0, 0x103c616cu);
        writeGuestU32((a0 + 1764u), 0x00000000u);
        writeGuestU32((a0 + 1752u), 0x00000000u);
        writeGuestU8((a0 + 1744u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 1760u), 0x00000000u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x000006e8u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b9ba28u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 1748u), 0x00000000u);
            writeGuestU8((c1 + 1745u), static_cast<u8>(0x00000001u));
            writeGuestU32((c1 + 1756u), 0x00000000u);
            writeGuestU32(c1, 0x103c616cu);
            writeGuestU32((c1 + 1764u), 0x00000000u);
            writeGuestU32((c1 + 1752u), 0x00000000u);
            writeGuestU8((c1 + 1744u), static_cast<u8>(0x00000000u));
            writeGuestU32((c1 + 1760u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03b90d7c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (a1 < v0) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(a1) * 156);
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 1760u));
        [[maybe_unused]] u32 v3 = (v2 + v1);
        m4 = v3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03b93164(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba0c50u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 36u), 0x00000000u);
        writeGuestU8((a0 + 32u), static_cast<u8>(0x00000000u));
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
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ba0c50u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 36u), 0x00000000u);
            writeGuestU8((c1 + 32u), static_cast<u8>(0x00000000u));
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03b94ce0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 96u));
        writeGuestU32((a0 + 84u), 0x103c6540u);
        [[maybe_unused]] u32 m2 = 0x103c6540u;
        [[maybe_unused]] u32 m3 = v0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(
                0x0420cd64u, v0, 0xffffffffu, 0x00000008u, 0x00000000u, 0x00000001u, 0x00000000u);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            writeGuestU32((a0 + 96u), 0x00000000u);
            m2 = 0x00000000u;
            m3 = c1;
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

[[maybe_unused]] u32 fwdHelper2_03b95d74(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), a1);
        [[maybe_unused]] u32 v0 = (a1 << 3);
        writeGuestU32(a0, 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e5b4u, v0, a2, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 8u), c1);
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
            writeGuestU32((c2 + 4u), a1);
            [[maybe_unused]] u32 v3 = (a1 << 3);
            writeGuestU32(c2, 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0308e5b4u, v3, a2, 0x00000004u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            writeGuestU32((c2 + 8u), c4);
            m5 = c4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03b99308(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b9927cu, a0, a2, a3);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m6 = 0x00000000u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(c0);
        [[maybe_unused]] u32 v2 = (v1 >> 24);
        [[maybe_unused]] u32 v3 = (a1 ^ v2);
        [[maybe_unused]] u32 v4 = (v3 == 0u ? 32u : static_cast<u32>(__builtin_clz(v3)));
        [[maybe_unused]] u32 v5 = (v4 >> 5);
        m6 = v5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03b99c94(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 6u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 24u));
        m3 = v2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03b99d54(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU32((a0 + 152u), 0x103c6aa4u);
        writeGuestU8((a0 + 96u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 32u), 0x00000000u);
        writeGuestU32((a0 + 48u), 0x00000000u);
        writeGuestU32((a0 + 44u), 0x00000000u);
        writeGuestU32((a0 + 76u), 0x00000000u);
        writeGuestU32((a0 + 56u), 0x00000000u);
        writeGuestU32((a0 + 92u), 0x00000000u);
        writeGuestU32((a0 + 72u), 0x00000000u);
        writeGuestU32((a0 + 64u), 0x00000000u);
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU32((a0 + 40u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 36u), 0x00000000u);
        writeGuestU32(a0, 0x00000000u);
        writeGuestU32((a0 + 60u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 88u), 0x00000000u);
        writeGuestU32((a0 + 80u), 0x00000000u);
        writeGuestU32((a0 + 84u), 0x00000000u);
        writeGuestU32((a0 + 68u), 0x00000000u);
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 100u);
        writeGuestU32((a0 + 52u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b96dbcu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m6 = c1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000009cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            writeGuestU32((c2 + 16u), 0x00000000u);
            writeGuestU32((c2 + 152u), 0x103c6aa4u);
            writeGuestU8((c2 + 96u), static_cast<u8>(0x00000000u));
            writeGuestU32((c2 + 20u), 0x00000000u);
            writeGuestU32((c2 + 24u), 0x00000000u);
            writeGuestU32((c2 + 32u), 0x00000000u);
            writeGuestU32((c2 + 48u), 0x00000000u);
            writeGuestU32((c2 + 44u), 0x00000000u);
            writeGuestU32((c2 + 76u), 0x00000000u);
            writeGuestU32((c2 + 56u), 0x00000000u);
            writeGuestU32((c2 + 92u), 0x00000000u);
            writeGuestU32((c2 + 72u), 0x00000000u);
            writeGuestU32((c2 + 64u), 0x00000000u);
            writeGuestU32((c2 + 4u), 0x00000000u);
            writeGuestU32((c2 + 40u), 0x00000000u);
            writeGuestU32((c2 + 8u), 0x00000000u);
            writeGuestU32((c2 + 12u), 0x00000000u);
            writeGuestU32((c2 + 36u), 0x00000000u);
            writeGuestU32(c2, 0x00000000u);
            writeGuestU32((c2 + 60u), 0x00000000u);
            writeGuestU32((c2 + 28u), 0x00000000u);
            writeGuestU32((c2 + 88u), 0x00000000u);
            writeGuestU32((c2 + 80u), 0x00000000u);
            writeGuestU32((c2 + 84u), 0x00000000u);
            writeGuestU32((c2 + 68u), 0x00000000u);
            [[maybe_unused]] u32 v3 = static_cast<u32>(c2 + 100u);
            writeGuestU32((c2 + 52u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03b96dbcu, v3);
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

[[maybe_unused]] u32 fwdHelper2_03b9aefc(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b9a020u, v0, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 136u));
    [[maybe_unused]] u32 m4 = v2;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ba745cu, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU8((a0 + 64u), static_cast<u8>(0x00000001u));
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03b9b640(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a2) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a2 + 12u));
        [[maybe_unused]] u32 v1 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e808u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32((a2 + 8u));
        [[maybe_unused]] u32 v4 = static_cast<u32>(v3 - 1u);
        writeGuestU32((a2 + 8u), v4);
        m5 = c2;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b954dcu, a1);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    return c6;
}

[[maybe_unused]] u32 fwdHelper2_03b9bd6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    writeGuestU32((a0 + 132u), a2);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x0000009cu, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b99d54u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    writeGuestU32((a0 + 4u), m2);
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 96u);
    writeGuestU32((a0 + 28u), a3);
    writeGuestU32((a0 + 32u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 =
        botw::abi::call<u32>(0x0308eaccu, v3, 0x00000060u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e5a0u, 0x00004d78u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] u32 m7 = c5;
    [[maybe_unused]] u32 m8 = c5;
    if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ba3a64u, c5, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
        m8 = c6;
    }
    writeGuestU32((a0 + 68u), m7);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e5a0u, 0x00000c60u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    [[maybe_unused]] u32 m11 = c9;
    if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03b961b8u, c9, a0, a1);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    writeGuestU32((a0 + 72u), m11);
    return m11;
}

[[maybe_unused]] u32 fwdHelper2_03b9ed50(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
    if (static_cast<s32>(v0) <= static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 20u));
    if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 v3 = (v1 - v2);
    return v3;
}

[[maybe_unused]] u32 fwdHelper2_03b9f39c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 80u));
    [[maybe_unused]] u32 v1 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
    [[maybe_unused]] u32 m9 = a0;
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 24u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b9e7e0u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m8 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU8((c3 + 80u));
            [[maybe_unused]] u32 m7 = c3;
            if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 60u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b9d104u, v5);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
            }
            m8 = m7;
        }
        m9 = m8;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03b9faec(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b9e7e0u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU8((c1 + 80u));
    [[maybe_unused]] u32 m5 = c1;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 60u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03b9de88u, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03b9fb60(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b9e7e0u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU8((c1 + 80u));
    [[maybe_unused]] u32 m5 = c1;
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 60u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03b9e020u, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03ba0c50(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, a1);
        writeGuestU32((a0 + 4u), a2);
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00000000u);
        m1 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000020u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
            writeGuestU32(c0, a1);
            writeGuestU32((c0 + 4u), a2);
            writeGuestU32((c0 + 12u), 0x00000000u);
            writeGuestU32((c0 + 28u), 0x00000000u);
            writeGuestU32((c0 + 20u), 0x00000000u);
            writeGuestU32((c0 + 24u), 0x00000000u);
            writeGuestU32((c0 + 8u), 0x00000000u);
            writeGuestU32((c0 + 16u), 0x00000000u);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03ba25f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), a2);
            writeGuestU32(a0, a1);
            writeGuestU32((a0 + 8u), 0x103c71ccu);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), a2);
                writeGuestU32(c0, a1);
                writeGuestU32((c0 + 8u), 0x103c71ccu);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 12u), a3);
        writeGuestU32((a0 + 20u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x103c71e4u);
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU8((a0 + 32u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 24u), 0x00000000u);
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
                writeGuestU32((c2 + 4u), a2);
                writeGuestU32(c2, a1);
                writeGuestU32((c2 + 8u), 0x103c71ccu);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), a2);
                    writeGuestU32(c3, a1);
                    writeGuestU32((c3 + 8u), 0x103c71ccu);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 12u), a3);
            writeGuestU32((c2 + 20u), 0x00000000u);
            writeGuestU32((c2 + 8u), 0x103c71e4u);
            writeGuestU32((c2 + 28u), 0x00000000u);
            writeGuestU32((c2 + 16u), 0x00000000u);
            writeGuestU8((c2 + 32u), static_cast<u8>(0x00000000u));
            writeGuestU32((c2 + 24u), 0x00000000u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03ba3074(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), a2);
            writeGuestU32(a0, a1);
            writeGuestU32((a0 + 8u), 0x103c71fcu);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), a2);
                writeGuestU32(c0, a1);
                writeGuestU32((c0 + 8u), 0x103c71fcu);
            }
            m1 = c0;
        }
        writeGuestU8((a0 + 12u), static_cast<u8>(0x00000001u));
        writeGuestU32((a0 + 8u), 0x103c7214u);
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
                writeGuestU32((c2 + 4u), a2);
                writeGuestU32(c2, a1);
                writeGuestU32((c2 + 8u), 0x103c71fcu);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), a2);
                    writeGuestU32(c3, a1);
                    writeGuestU32((c3 + 8u), 0x103c71fcu);
                }
                m4 = c3;
            }
            writeGuestU8((c2 + 12u), static_cast<u8>(0x00000001u));
            writeGuestU32((c2 + 8u), 0x103c7214u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03ba992c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 136u));
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 72u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bb668u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 136u));
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 68u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bc35f0u, v3, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bb69cu, v1);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] void fwdHelper2_03ba99c0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 252u));
    [[maybe_unused]] u32 v1 = (v0 & 0x00000001u);
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = (v0 & 0xfffffffdu);
        writeGuestU8((a0 + 252u), static_cast<u8>(v2));
        return;
    }
    if (static_cast<s32>(a1) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = (v0 & 0xfffffffdu);
        writeGuestU8((a0 + 252u), static_cast<u8>(v3));
        return;
    }
    [[maybe_unused]] u32 v4 = (v0 | 0x0002u);
    writeGuestU8((a0 + 252u), static_cast<u8>(v4));
    return;
}

[[maybe_unused]] u32 fwdHelper2_03bab8d8(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 56u), 0x103c895cu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bab8ccu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000003cu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
            writeGuestU32((c1 + 56u), 0x103c895cu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bab8ccu, c1);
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

[[maybe_unused]] u32 fwdHelper2_03babee0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 208u));
    [[maybe_unused]] u32 m7 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 376u));
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ba9428u, v0, a0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m6 = c2;
        } else {
            [[maybe_unused]] u32 v3 = readGuestU32((a0 + 372u));
            [[maybe_unused]] u32 m5 = v0;
            if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03ba9428u, v0, a0);
#else
                [[maybe_unused]] const u32 c4 = 0u;
#endif
                m5 = c4;
            }
            m6 = m5;
        }
        writeGuestU32((a0 + 208u), 0x00000000u);
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03bac234(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 204u));
    [[maybe_unused]] u32 m2 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc2170u, v0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 204u), 0x00000000u);
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03baddb8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 328u));
    [[maybe_unused]] u32 v1 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 340u));
    if (static_cast<s32>(v2) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03badda0u, a0);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    if (static_cast<s32>(a1) < static_cast<s32>(c3)) {
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 340u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bd40dcu, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        return c5;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03bade3c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 12u));
    [[maybe_unused]] u32 v1 = (((v0 << 31) | (v0 >> 1)) & 0x00000001u);
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32(0x103c8978u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03bac0c0u, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    writeGuestU32((a0 + 208u), 0x00000000u);
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03bade8c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 348u));
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03babf48u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    writeGuestU32((a0 + 348u), 0x00000000u);
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03bae0c8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU8(a0);
    [[maybe_unused]] u32 m20 = a0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x0308e5a0u, 0x0000005cu, a1, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03be52acu, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m3 = c2;
        }
        writeGuestU32((a0 + 216u), m3);
        [[maybe_unused]] u32 m5 = m3;
        if (static_cast<s32>(m3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03be53f4u, m3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 =
            botw::abi::call<u32>(0x0308e5b4u, 0x00000040u, a1, 0x00000020u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        writeGuestU32((a0 + 168u), c6);
        [[maybe_unused]] u32 m8 = c6;
        [[maybe_unused]] u32 m9 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03bab888u, c6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
            m8 = c7;
            m9 = c7;
        }
        writeGuestU32((a0 + 164u), m8);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 =
            botw::abi::call<u32>(0x0308e5a0u, 0x00000014u, a1, 0x00000004u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c10;
        [[maybe_unused]] u32 m14 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v11 = readGuestU32(0x103c8980u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03bb5748u, c10);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
            m14 = c12;
        }
        writeGuestU32((a0 + 220u), m14);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c15 =
            botw::abi::call<u32>(0x0308e5a0u, 0x0000001cu, a1, 0x00000004u);
#else
        [[maybe_unused]] const u32 c15 = 0u;
#endif
        [[maybe_unused]] u32 m17 = c15;
        [[maybe_unused]] u32 m18 = c15;
        if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03baa40cu, c15);
#else
            [[maybe_unused]] const u32 c16 = 0u;
#endif
            m17 = c16;
            m18 = c16;
        }
        writeGuestU32((a0 + 352u), m17);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x03bac278u, a0);
#else
        [[maybe_unused]] const u32 c19 = 0u;
#endif
        writeGuestU8(a0, static_cast<u8>(0x00000001u));
        m20 = c19;
    }
    return m20;
}

[[maybe_unused]] u32 fwdHelper2_03baf754(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU16((a0 + 12u));
    [[maybe_unused]] u32 v1 = (((v0 << 29) | (v0 >> 3)) & 0x00000001u);
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(v1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 216u));
        [[maybe_unused]] u32 v3 = readGuestU32((a0 + 20u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03be5d14u, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        writeGuestU32((a0 + 20u), c4);
        if (static_cast<s32>(c4) >= static_cast<s32>(0x00000000u)) {
            if (static_cast<s32>(c4) < static_cast<s32>(v3)) {
                [[maybe_unused]] u32 v5 = readGuestU32((a0 + 24u));
                [[maybe_unused]] u32 v6 = static_cast<u32>(v5 + 1u);
                writeGuestU32((a0 + 24u), v6);
            }
        }
        m7 = c4;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03baffbc(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 216u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03be5c8cu, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c1;
    if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03babf48u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03bb102c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 76u));
    [[maybe_unused]] u32 m2 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03be101cu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    [[maybe_unused]] u32 v3 = readGuestU32((a0 + 68u));
    [[maybe_unused]] u32 m5 = v3;
    if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03be6920u, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    [[maybe_unused]] u32 v6 = readGuestU32((a0 + 76u));
    [[maybe_unused]] u32 m8 = v6;
    if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03be1020u, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    [[maybe_unused]] u32 v9 = readGuestU32((a0 + 136u));
    [[maybe_unused]] u32 m11 = v9;
    if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x030c63b8u, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    [[maybe_unused]] u32 m13 = m11;
    if (static_cast<s32>(a1) > static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03c2887cu, a1);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        m13 = c12;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper2_03bb11b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 12u), 0x103c8a78u);
        [[maybe_unused]] u32 v0 = readGuestU32(0x1047f060u);
        [[maybe_unused]] u32 m3 = a0;
        if (a0 == v0) {
            [[maybe_unused]] u32 v1 = readGuestU32(0x1047f05cu);
            writeGuestU32(0x1047f060u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x03bb0714u, v1, 0x00000002u, a2, a3, a4, a5, v0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32(0x1047f05cu, 0x00000000u);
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

[[maybe_unused]] u32 fwdHelper2_03bb15a4(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32((a0 + 4u), 0x10263910u);
            writeGuestU32(a0, 0x103c8ac0u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32((c0 + 4u), 0x10263910u);
                writeGuestU32(c0, 0x103c8ac0u);
            }
            m1 = c0;
        }
        writeGuestU32((a0 + 8u), 0x103c8ac4u);
        writeGuestU32((a0 + 12u), 0x103c8adcu);
        writeGuestU32((a0 + 16u), 0x00000000u);
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32((a0 + 20u), 0x00000000u);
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
                writeGuestU32(c2, 0x103c8ac0u);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c3 + 4u), 0x10263910u);
                    writeGuestU32(c3, 0x103c8ac0u);
                }
                m4 = c3;
            }
            writeGuestU32((c2 + 8u), 0x103c8ac4u);
            writeGuestU32((c2 + 12u), 0x103c8adcu);
            writeGuestU32((c2 + 16u), 0x00000000u);
            writeGuestU32((c2 + 24u), 0x00000000u);
            writeGuestU32((c2 + 20u), 0x00000000u);
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03bb472c(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 4u), 0x103c8ea4u);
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
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bb4720u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            writeGuestU32((c3 + 4u), 0x103c8ea4u);
            [[maybe_unused]] u32 m5 = 0u;
            if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
                writeGuestU32(c3, 0x00000000u);
                m5 = c3;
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
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bb4720u, c3);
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

[[maybe_unused]] u32 fwdHelper2_03bb4a84(u32 a0) {
    [[maybe_unused]] u32 m22 = 0u;
    [[maybe_unused]] u32 m23 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m6 = 0u;
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m1 = 0u;
            if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
                writeGuestU32((a0 + 4u), a0);
                writeGuestU32((a0 + 8u), 0x00000000u);
                writeGuestU32(a0, a0);
                m1 = a0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c0 + 4u), c0);
                    writeGuestU32((c0 + 8u), 0x00000000u);
                    writeGuestU32(c0, c0);
                }
                m1 = c0;
            }
            writeGuestU32((a0 + 12u), 0xffffffffu);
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
                    writeGuestU32((c2 + 4u), c2);
                    writeGuestU32((c2 + 8u), 0x00000000u);
                    writeGuestU32(c2, c2);
                    m4 = c2;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c3 + 4u), c3);
                        writeGuestU32((c3 + 8u), 0x00000000u);
                        writeGuestU32(c3, c3);
                    }
                    m4 = c3;
                }
                writeGuestU32((c2 + 12u), 0xffffffffu);
                m5 = m4;
            }
            m6 = m5;
            m7 = c2;
        }
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x030bb49cu, v8);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU8((a0 + 76u), static_cast<u8>(0x00000000u));
        writeGuestU32(0x1047f078u, a0);
        m22 = c9;
        m23 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0308e578u, 0x00000050u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u32 m21 = c10;
        if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m17 = 0u;
            [[maybe_unused]] u32 m18 = 0u;
            if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 m12 = 0u;
                if (static_cast<s32>(c10) != static_cast<s32>(0u)) {
                    writeGuestU32((c10 + 4u), c10);
                    writeGuestU32((c10 + 8u), 0x00000000u);
                    writeGuestU32(c10, c10);
                    m12 = c10;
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
                writeGuestU32((c10 + 12u), 0xffffffffu);
                m17 = m12;
                m18 = c10;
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
            [[maybe_unused]] u32 v19 = static_cast<u32>(c10 + 16u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x030bb49cu, v19);
#else
            [[maybe_unused]] const u32 c20 = 0u;
#endif
            writeGuestU32((c10 + 12u), 0x00000000u);
            writeGuestU8((c10 + 76u), static_cast<u8>(0x00000000u));
            writeGuestU32(0x1047f078u, c10);
            m21 = c20;
        }
        m22 = m21;
        m23 = c10;
    }
    return m23;
}

[[maybe_unused]] u32 fwdHelper2_03bb4c2c(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb668u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e9e8u, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = readGuestU8((a0 + 76u));
    [[maybe_unused]] u32 m5 = c2;
    if (static_cast<s32>(v3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03bb4bccu, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030bb69cu, v0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    return c6;
}

[[maybe_unused]] u32 fwdHelper2_03bb5058(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 8u), a2);
        writeGuestU32((a0 + 4u), a1);
        writeGuestU32(a0, 0x103cba3cu);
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
            writeGuestU32(c0, 0x103cba3cu);
        }
        m1 = c0;
    }
    return m1;
}

[[maybe_unused]] u32 fwdHelper2_03bb50b8(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bb5058u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32(a0, 0x103cba5cu);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bb5058u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32(c1, 0x103cba5cu);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03bb6198(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x030bbb3cu, a0, a1, a2, a3, 0x00000000u, 0x7fffffffu, a4, a5);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 152u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x103cbb78u);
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
                botw::abi::call<u32>(0x030bbb3cu, c1, a1, a2, a3, 0x00000000u, 0x7fffffffu, a4, a5);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 152u), 0x00000000u);
            writeGuestU32((c1 + 12u), 0x103cbb78u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03bb6228(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 132u));
        writeGuestU32((a0 + 12u), 0x103cbb78u);
        writeGuestU32((a0 + 24u), 0x103cbb68u);
        [[maybe_unused]] u32 m3 = a0;
        if (static_cast<s32>(v0) != static_cast<s32>(0x00000003u)) {
            [[maybe_unused]] u32 m2 = a0;
            if (static_cast<s32>(v0) != static_cast<s32>(0x00000004u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(
                    0x030bcad8u, a0, 0x00000000u, a2, a3, a4, a5, a6, 0x103cbb78u);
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

[[maybe_unused]] u32 fwdHelper2_03bb80b4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 248u));
    [[maybe_unused]] u32 m3 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bb4e28u, v0, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    writeGuestU8((a0 + 29u), static_cast<u8>(0x00000000u));
    return m3;
}

[[maybe_unused]] u32 fwdHelper2_03bbd960(u32 a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030d5274u, a1, a2);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030d61dcu, c0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        return c1;
    }
    if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
        writeGuestU32((a0 + 4u), 0x10263910u);
        [[maybe_unused]] u32 v2 = readGuestU32(0x10549fecu);
        writeGuestU32(a0, v2);
        return a0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    if (static_cast<s32>(c3) == static_cast<s32>(0x00000000u)) {
        return c3;
    }
    writeGuestU32((c3 + 4u), 0x10263910u);
    [[maybe_unused]] u32 v4 = readGuestU32(0x10549fecu);
    writeGuestU32(c3, v4);
    return c3;
}

[[maybe_unused]] u32 fwdHelper2_03bbf3c8(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bbe8bcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x103cd51cu);
        writeGuestU32((a0 + 56u), 0x103cd5fcu);
        writeGuestU32((a0 + 80u), 0x103cd624u);
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000114u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bbe8bcu, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 8u), 0x103cd51cu);
            writeGuestU32((c1 + 56u), 0x103cd5fcu);
            writeGuestU32((c1 + 80u), 0x103cd624u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03bbfe98(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 4u));
    [[maybe_unused]] u32 m3 = v0;
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bbfd64u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bbfe30u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        writeGuestU8((a0 + 4u), static_cast<u8>(0x00000000u));
        m3 = 0x00000000u;
        m4 = c2;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03bc0b34(u32 a0, u32 a1) {
    if (static_cast<s32>(a0) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000014u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc3914u, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v2 = readGuestU32((a0 + 244u));
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03bbfc44u, v2, c1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        return c1;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper2_03bc1118(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 5u));
    [[maybe_unused]] u32 m2 = v0;
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bbfd64u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU8((a0 + 5u), static_cast<u8>(0x00000000u));
        m2 = 0x00000000u;
        m3 = c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03bc0f98u, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m8 = c4;
    if (static_cast<s32>(c4) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bbfd64u, a0);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bc02f4u, a0, a2);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03bc1074u, a0, a2);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    writeGuestU8((a0 + 5u), static_cast<u8>(0x00000001u));
    return m8;
}

[[maybe_unused]] u32 fwdHelper2_03bc154c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc0190u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
        m2 = v1;
    }
    return m2;
}

[[maybe_unused]] void fwdHelper2_03bc1f1c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m0 = a1;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        m0 = 0x000000ffu;
    }
    writeGuestU8((a0 + 280u), static_cast<u8>(m0));
    return;
}

[[maybe_unused]] u32 fwdHelper2_03bc1fa8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 300u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 288u);
        [[maybe_unused]] u32 v2 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e7e8u, v1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 296u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(v4 + 1u);
        writeGuestU32((a0 + 296u), v5);
        m6 = c3;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03bc2108(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 300u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 288u);
        [[maybe_unused]] u32 v2 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e978u, v1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c3;
        if (static_cast<s32>(c3) >= static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32((a0 + 300u));
            [[maybe_unused]] u32 v5 = (a1 + v4);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e808u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = readGuestU32((a0 + 296u));
            [[maybe_unused]] u32 v8 = static_cast<u32>(v7 - 1u);
            writeGuestU32((a0 + 296u), v8);
            m9 = c6;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper2_03bc2fa0(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc2b84u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bc2d28u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03bc2f14u, a0);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper2_03bc30ec(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m10 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 40u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 28u);
        [[maybe_unused]] u32 v2 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e978u, v1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c3;
        if (static_cast<s32>(c3) >= static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v4 = readGuestU32((a0 + 40u));
            [[maybe_unused]] u32 v5 = (a1 + v4);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e808u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = readGuestU32((a0 + 36u));
            [[maybe_unused]] u32 v8 = static_cast<u32>(v7 - 1u);
            writeGuestU32((a0 + 36u), v8);
            m9 = c6;
        }
        m10 = m9;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper2_03bc342c(u32 a0) {
    [[maybe_unused]] u32 m6 = 0u;
    [[maybe_unused]] u32 m7 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 16u), 0x103cd858u);
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU8((a0 + 5u), static_cast<u8>(0x00000000u));
            writeGuestU8((a0 + 4u), static_cast<u8>(0x00000000u));
            writeGuestU32(a0, 0xffffffffu);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU8((c0 + 5u), static_cast<u8>(0x00000000u));
                writeGuestU8((c0 + 4u), static_cast<u8>(0x00000000u));
                writeGuestU32(c0, 0xffffffffu);
            }
            m1 = c0;
        }
        writeGuestU8((a0 + 12u), static_cast<u8>(0x00000000u));
        writeGuestU8((a0 + 14u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 8u), 0x00000001u);
        writeGuestU8((a0 + 13u), static_cast<u8>(0x00000000u));
        m6 = m1;
        m7 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
            writeGuestU32((c2 + 16u), 0x103cd858u);
            [[maybe_unused]] u32 m4 = 0u;
            if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
                writeGuestU8((c2 + 5u), static_cast<u8>(0x00000000u));
                writeGuestU8((c2 + 4u), static_cast<u8>(0x00000000u));
                writeGuestU32(c2, 0xffffffffu);
                m4 = c2;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                    writeGuestU8((c3 + 5u), static_cast<u8>(0x00000000u));
                    writeGuestU8((c3 + 4u), static_cast<u8>(0x00000000u));
                    writeGuestU32(c3, 0xffffffffu);
                }
                m4 = c3;
            }
            writeGuestU8((c2 + 12u), static_cast<u8>(0x00000000u));
            writeGuestU8((c2 + 14u), static_cast<u8>(0x00000000u));
            writeGuestU32((c2 + 8u), 0x00000001u);
            writeGuestU8((c2 + 13u), static_cast<u8>(0x00000000u));
            m5 = m4;
        }
        m6 = m5;
        m7 = c2;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03bc3914(u32 a0) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 16u), 0x103cd888u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bec1f4u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = readGuestU32(0x103cd884u);
        writeGuestU8((a0 + 12u), static_cast<u8>(0x00000000u));
        writeGuestU32((a0 + 8u), v1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bc38e0u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000014u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            writeGuestU32((c3 + 16u), 0x103cd888u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03bec1f4u, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = readGuestU32(0x103cd884u);
            writeGuestU8((c3 + 12u), static_cast<u8>(0x00000000u));
            writeGuestU32((c3 + 8u), v5);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bc38e0u, c3);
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

[[maybe_unused]] u32 fwdHelper2_03bc3ae0(u32 a0) {
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32((a0 + 24u), 0x103cd8a0u);
        [[maybe_unused]] u32 m5 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v0 = readGuestU32(0x103cd89cu);
            writeGuestU32(a0, 0xffffffffu);
            [[maybe_unused]] u32 v1 = readGuestU32(0x103cd898u);
            writeGuestU32((a0 + 4u), 0x00000000u);
            writeGuestU32((a0 + 8u), v1);
            writeGuestU32((a0 + 12u), v0);
            writeGuestU8((a0 + 20u), static_cast<u8>(0x00000000u));
            writeGuestU32((a0 + 16u), v0);
            m5 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v3 = readGuestU32(0x103cd89cu);
                writeGuestU32(c2, 0xffffffffu);
                [[maybe_unused]] u32 v4 = readGuestU32(0x103cd898u);
                writeGuestU32((c2 + 4u), 0x00000000u);
                writeGuestU32((c2 + 8u), v4);
                writeGuestU32((c2 + 12u), v3);
                writeGuestU8((c2 + 20u), static_cast<u8>(0x00000000u));
                writeGuestU32((c2 + 16u), v3);
            }
            m5 = c2;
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
            writeGuestU32((c6 + 24u), 0x103cd8a0u);
            [[maybe_unused]] u32 m12 = 0u;
            if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v7 = readGuestU32(0x103cd89cu);
                writeGuestU32(c6, 0xffffffffu);
                [[maybe_unused]] u32 v8 = readGuestU32(0x103cd898u);
                writeGuestU32((c6 + 4u), 0x00000000u);
                writeGuestU32((c6 + 8u), v8);
                writeGuestU32((c6 + 12u), v7);
                writeGuestU8((c6 + 20u), static_cast<u8>(0x00000000u));
                writeGuestU32((c6 + 16u), v7);
                m12 = c6;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000018u);
#else
                [[maybe_unused]] const u32 c9 = 0u;
#endif
                if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v10 = readGuestU32(0x103cd89cu);
                    writeGuestU32(c9, 0xffffffffu);
                    [[maybe_unused]] u32 v11 = readGuestU32(0x103cd898u);
                    writeGuestU32((c9 + 4u), 0x00000000u);
                    writeGuestU32((c9 + 8u), v11);
                    writeGuestU32((c9 + 12u), v10);
                    writeGuestU8((c9 + 20u), static_cast<u8>(0x00000000u));
                    writeGuestU32((c9 + 16u), v10);
                }
                m12 = c9;
            }
            m13 = m12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper2_03bc4884(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 208u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c6fdb4u, v0, a2, a1);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU8((a0 + 192u));
    if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32(0x103cd978u);
        writeGuestU32((a1 + 8u), v3);
    }
    return c1;
}

[[maybe_unused]] u32 fwdHelper2_03bc5df4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 44u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 32u);
    [[maybe_unused]] u32 v2 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e978u, v1, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 m9 = c3;
    if (static_cast<s32>(c3) >= static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 44u));
        [[maybe_unused]] u32 v5 = (a1 + v4);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e808u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 40u));
        [[maybe_unused]] u32 v8 = static_cast<u32>(v7 - 1u);
        writeGuestU32((a0 + 40u), v8);
        m9 = c6;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03bc654c(u32 a0) {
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

[[maybe_unused]] u32 fwdHelper2_03bc74a8(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32(a1);
    [[maybe_unused]] u32 m1 = v0;
    if (static_cast<s32>(v0) <= static_cast<s32>(0x00000000u)) {
        m1 = 0x00000001u;
    }
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308eaccu, v2, m1, a2, 0x00000004u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03bc7400u, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper2_03bc7848(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 m3 = v0;
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc7208u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m2 = c1;
        if (static_cast<s32>(c1) < static_cast<s32>(0x00000000u)) {
            m2 = 0x00000000u;
        }
        m3 = c1;
        m4 = m2;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 m8 = v5;
    [[maybe_unused]] u32 m9 = m4;
    if (static_cast<s32>(v5) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bc7208u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m7 = m4;
        if (static_cast<s32>(c6) > static_cast<s32>(m4)) {
            m7 = c6;
        }
        m8 = c6;
        m9 = m7;
    }
    return m9;
}

[[maybe_unused]] u32 fwdHelper2_03bc7afc(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc7900u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 24u), 0x00000000u);
        writeGuestU32(a0, 0x103cdf5cu);
        writeGuestU32((a0 + 20u), 0x00000000u);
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
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bc7900u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 24u), 0x00000000u);
            writeGuestU32(c1, 0x103cdf5cu);
            writeGuestU32((c1 + 20u), 0x00000000u);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03bc7d0c(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc7afcu, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        writeGuestU32((a0 + 28u), 0x00000000u);
        writeGuestU32(a0, 0x103cdf9cu);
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
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bc7afcu, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 28u), 0x00000000u);
            writeGuestU32(c1, 0x103cdf9cu);
            m3 = c2;
        }
        m4 = m3;
        m5 = c1;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper2_03bc7df0(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc7c20u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 28u));
    [[maybe_unused]] u32 m3 = v1;
    if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bc9d2cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] void fwdHelper2_03bc83f4(u32 a0, u32 a1) {
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        writeGuestU32(a0, 0x80000000u);
        writeGuestU32((a0 + 4u), 0xffffffffu);
        return;
    }
    writeGuestU32(a0, 0x00000000u);
    writeGuestU32((a0 + 4u), 0x7fffffffu);
    return;
}

[[maybe_unused]] u32 fwdHelper2_03bc972c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 4u));
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 80u));
        [[maybe_unused]] u32 m3 = v1;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e6d0u, v1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((a0 + 80u), 0x00000000u);
            m3 = c2;
        }
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 84u));
        [[maybe_unused]] u32 m6 = v4;
        if (static_cast<s32>(v4) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e6d4u, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((a0 + 84u), 0x00000000u);
            m6 = c5;
        }
        writeGuestU8((a0 + 4u), static_cast<u8>(0x00000000u));
        m7 = m6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03bc9aa4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 5u));
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU8((a0 + 6u));
    if (static_cast<s32>(v1) == static_cast<s32>(0x00000000u)) {
        return 0x00000001u;
    }
    return 0x00000002u;
}

[[maybe_unused]] u32 fwdHelper2_03bca718(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32(a1);
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bddb58u, a1);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bca6e8u, a0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03bddb80u, a1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03bca700u, a0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bddba8u, a1);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        writeGuestU8((a0 + 68u), static_cast<u8>(c5));
        m6 = c5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03bcb05c(u32 a0) {
    [[maybe_unused]] u32 m18 = 0u;
    [[maybe_unused]] u32 m19 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m6 = 0u;
        [[maybe_unused]] u32 m7 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 m1 = 0u;
            if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
                writeGuestU32((a0 + 4u), 0x00000000u);
                writeGuestU32(a0, 0x103ce5e0u);
                m1 = a0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                    writeGuestU32((c0 + 4u), 0x00000000u);
                    writeGuestU32(c0, 0x103ce5e0u);
                }
                m1 = c0;
            }
            writeGuestU32((a0 + 8u), 0x00000000u);
            writeGuestU32(a0, 0x103ce5f8u);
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
                    writeGuestU32(c2, 0x103ce5e0u);
                    m4 = c2;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                    [[maybe_unused]] const u32 c3 = 0u;
#endif
                    if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c3 + 4u), 0x00000000u);
                        writeGuestU32(c3, 0x103ce5e0u);
                    }
                    m4 = c3;
                }
                writeGuestU32((c2 + 8u), 0x00000000u);
                writeGuestU32(c2, 0x103ce5f8u);
                m5 = m4;
            }
            m6 = m5;
            m7 = c2;
        }
        writeGuestU32((a0 + 12u), 0x00000000u);
        writeGuestU32(a0, 0x103ce7d8u);
        m18 = m6;
        m19 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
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
                    writeGuestU32(c8, 0x103ce5e0u);
                    m10 = c8;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    if (static_cast<s32>(c9) != static_cast<s32>(0x00000000u)) {
                        writeGuestU32((c9 + 4u), 0x00000000u);
                        writeGuestU32(c9, 0x103ce5e0u);
                    }
                    m10 = c9;
                }
                writeGuestU32((c8 + 8u), 0x00000000u);
                writeGuestU32(c8, 0x103ce5f8u);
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
                        writeGuestU32(c11, 0x103ce5e0u);
                        m13 = c11;
                    } else {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c12 =
                            botw::abi::call<u32>(0x0308e578u, 0x00000008u);
#else
                        [[maybe_unused]] const u32 c12 = 0u;
#endif
                        if (static_cast<s32>(c12) != static_cast<s32>(0x00000000u)) {
                            writeGuestU32((c12 + 4u), 0x00000000u);
                            writeGuestU32(c12, 0x103ce5e0u);
                        }
                        m13 = c12;
                    }
                    writeGuestU32((c11 + 8u), 0x00000000u);
                    writeGuestU32(c11, 0x103ce5f8u);
                    m14 = m13;
                }
                m15 = m14;
                m16 = c11;
            }
            writeGuestU32((c8 + 12u), 0x00000000u);
            writeGuestU32(c8, 0x103ce7d8u);
            m17 = m15;
        }
        m18 = m17;
        m19 = c8;
    }
    return m19;
}

[[maybe_unused]] u32 fwdHelper2_03bcb1f0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 40u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 28u);
        [[maybe_unused]] u32 v2 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e7e8u, v1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 36u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(v4 + 1u);
        writeGuestU32((a0 + 36u), v5);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bcb110u, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03bcb2e8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m6 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 20u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 8u);
        [[maybe_unused]] u32 v2 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e7e8u, v1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 16u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(v4 + 1u);
        writeGuestU32((a0 + 16u), v5);
        m6 = c3;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper2_03bcb5a4(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 92u));
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bcb3d8u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 88u), c1);
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03bcbda4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 140u));
    [[maybe_unused]] u32 m16 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU8((a0 + 172u));
        [[maybe_unused]] u32 m9 = a0;
        if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v2 = readGuestU8((a0 + 173u));
            [[maybe_unused]] u32 m8 = a0;
            if (static_cast<s32>(v2) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 144u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c4 =
                    botw::abi::call<u32>(0x03ba9c30u, v3, a1, a2, a3, a4, a5, a6, v2);
#else
                [[maybe_unused]] const u32 c4 = 0u;
#endif
                [[maybe_unused]] u32 m7 = c4;
                if (static_cast<s32>(c4) == static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 164u));
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bcbda0u, a0, v5);
#else
                    [[maybe_unused]] const u32 c6 = 0u;
#endif
                    m7 = c6;
                }
                m8 = m7;
            }
            m9 = m8;
        }
        [[maybe_unused]] u32 v10 = static_cast<u32>(a0 + 144u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03ba9c30u, v10);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m15 = c11;
        if (static_cast<s32>(c11) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v12 = readGuestU32((a0 + 168u));
            [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 144u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03ba9d2cu, v13);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
    }
    writeGuestU8((a0 + 268u), static_cast<u8>(0x00000000u));
    return m16;
}

[[maybe_unused]] u32 fwdHelper2_03bcc968(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 60u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 48u);
        [[maybe_unused]] u32 v2 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e7e8u, v1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 56u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(v4 + 1u);
        writeGuestU32((a0 + 56u), v5);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bcb110u, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03bccc08(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 80u));
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 68u);
        [[maybe_unused]] u32 v2 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e7e8u, v1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = readGuestU32((a0 + 76u));
        [[maybe_unused]] u32 v5 = static_cast<u32>(v4 + 1u);
        writeGuestU32((a0 + 76u), v5);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03bcb110u, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper2_03bceab8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bcb3d8u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 88u));
        m2 = v1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper2_03bced38(u32 a0, u32 a1) {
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
            writeGuestU32((a0 + 28u), 0x103ce6e0u);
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

} // namespace

BOTW_EXPORT(0x03b83e24, &fwdHelper2_03b83e24);
BOTW_EXPORT(0x03b84460, &fwdHelper2_03b84460);
BOTW_EXPORT(0x03b87384, &fwdHelper2_03b87384);
BOTW_EXPORT(0x03b87b80, &fwdHelper2_03b87b80);
BOTW_EXPORT(0x03b88518, &fwdHelper2_03b88518);
BOTW_EXPORT(0x03b90660, &fwdHelper2_03b90660);
BOTW_EXPORT(0x03b90d7c, &fwdHelper2_03b90d7c);
BOTW_EXPORT(0x03b93164, &fwdHelper2_03b93164);
BOTW_EXPORT(0x03b94ce0, &fwdHelper2_03b94ce0);
BOTW_EXPORT(0x03b95d74, &fwdHelper2_03b95d74);
BOTW_EXPORT(0x03b99308, &fwdHelper2_03b99308);
BOTW_EXPORT(0x03b99c94, &fwdHelper2_03b99c94);
BOTW_EXPORT(0x03b99d54, &fwdHelper2_03b99d54);
BOTW_EXPORT(0x03b9aefc, &fwdHelper2_03b9aefc);
BOTW_EXPORT(0x03b9b640, &fwdHelper2_03b9b640);
BOTW_EXPORT(0x03b9bd6c, &fwdHelper2_03b9bd6c);
BOTW_EXPORT(0x03b9ed50, &fwdHelper2_03b9ed50);
BOTW_EXPORT(0x03b9f39c, &fwdHelper2_03b9f39c);
BOTW_EXPORT(0x03b9faec, &fwdHelper2_03b9faec);
BOTW_EXPORT(0x03b9fb60, &fwdHelper2_03b9fb60);
BOTW_EXPORT(0x03ba0c50, &fwdHelper2_03ba0c50);
BOTW_EXPORT(0x03ba25f0, &fwdHelper2_03ba25f0);
BOTW_EXPORT(0x03ba3074, &fwdHelper2_03ba3074);
BOTW_EXPORT(0x03ba992c, &fwdHelper2_03ba992c);
BOTW_EXPORT(0x03ba99c0, &fwdHelper2_03ba99c0);
BOTW_EXPORT(0x03bab8d8, &fwdHelper2_03bab8d8);
BOTW_EXPORT(0x03babee0, &fwdHelper2_03babee0);
BOTW_EXPORT(0x03bac234, &fwdHelper2_03bac234);
BOTW_EXPORT(0x03baddb8, &fwdHelper2_03baddb8);
BOTW_EXPORT(0x03bade3c, &fwdHelper2_03bade3c);
BOTW_EXPORT(0x03bade8c, &fwdHelper2_03bade8c);
BOTW_EXPORT(0x03bae0c8, &fwdHelper2_03bae0c8);
BOTW_EXPORT(0x03baf754, &fwdHelper2_03baf754);
BOTW_EXPORT(0x03baffbc, &fwdHelper2_03baffbc);
BOTW_EXPORT(0x03bb102c, &fwdHelper2_03bb102c);
BOTW_EXPORT(0x03bb11b8, &fwdHelper2_03bb11b8);
BOTW_EXPORT(0x03bb15a4, &fwdHelper2_03bb15a4);
BOTW_EXPORT(0x03bb472c, &fwdHelper2_03bb472c);
BOTW_EXPORT(0x03bb4a84, &fwdHelper2_03bb4a84);
BOTW_EXPORT(0x03bb4c2c, &fwdHelper2_03bb4c2c);
BOTW_EXPORT(0x03bb5058, &fwdHelper2_03bb5058);
BOTW_EXPORT(0x03bb50b8, &fwdHelper2_03bb50b8);
BOTW_EXPORT(0x03bb6198, &fwdHelper2_03bb6198);
BOTW_EXPORT(0x03bb6228, &fwdHelper2_03bb6228);
BOTW_EXPORT(0x03bb80b4, &fwdHelper2_03bb80b4);
BOTW_EXPORT(0x03bbd960, &fwdHelper2_03bbd960);
BOTW_EXPORT(0x03bbf3c8, &fwdHelper2_03bbf3c8);
BOTW_EXPORT(0x03bbfe98, &fwdHelper2_03bbfe98);
BOTW_EXPORT(0x03bc0b34, &fwdHelper2_03bc0b34);
BOTW_EXPORT(0x03bc1118, &fwdHelper2_03bc1118);
BOTW_EXPORT(0x03bc154c, &fwdHelper2_03bc154c);
BOTW_EXPORT(0x03bc1f1c, &fwdHelper2_03bc1f1c);
BOTW_EXPORT(0x03bc1fa8, &fwdHelper2_03bc1fa8);
BOTW_EXPORT(0x03bc2108, &fwdHelper2_03bc2108);
BOTW_EXPORT(0x03bc2fa0, &fwdHelper2_03bc2fa0);
BOTW_EXPORT(0x03bc30ec, &fwdHelper2_03bc30ec);
BOTW_EXPORT(0x03bc342c, &fwdHelper2_03bc342c);
BOTW_EXPORT(0x03bc3914, &fwdHelper2_03bc3914);
BOTW_EXPORT(0x03bc3ae0, &fwdHelper2_03bc3ae0);
BOTW_EXPORT(0x03bc4884, &fwdHelper2_03bc4884);
BOTW_EXPORT(0x03bc5df4, &fwdHelper2_03bc5df4);
BOTW_EXPORT(0x03bc654c, &fwdHelper2_03bc654c);
BOTW_EXPORT(0x03bc74a8, &fwdHelper2_03bc74a8);
BOTW_EXPORT(0x03bc7848, &fwdHelper2_03bc7848);
BOTW_EXPORT(0x03bc7afc, &fwdHelper2_03bc7afc);
BOTW_EXPORT(0x03bc7d0c, &fwdHelper2_03bc7d0c);
BOTW_EXPORT(0x03bc7df0, &fwdHelper2_03bc7df0);
BOTW_EXPORT(0x03bc83f4, &fwdHelper2_03bc83f4);
BOTW_EXPORT(0x03bc972c, &fwdHelper2_03bc972c);
BOTW_EXPORT(0x03bc9aa4, &fwdHelper2_03bc9aa4);
BOTW_EXPORT(0x03bca718, &fwdHelper2_03bca718);
BOTW_EXPORT(0x03bcb05c, &fwdHelper2_03bcb05c);
BOTW_EXPORT(0x03bcb1f0, &fwdHelper2_03bcb1f0);
BOTW_EXPORT(0x03bcb2e8, &fwdHelper2_03bcb2e8);
BOTW_EXPORT(0x03bcb5a4, &fwdHelper2_03bcb5a4);
BOTW_EXPORT(0x03bcbda4, &fwdHelper2_03bcbda4);
BOTW_EXPORT(0x03bcc968, &fwdHelper2_03bcc968);
BOTW_EXPORT(0x03bccc08, &fwdHelper2_03bccc08);
BOTW_EXPORT(0x03bceab8, &fwdHelper2_03bceab8);
BOTW_EXPORT(0x03bced38, &fwdHelper2_03bced38);
