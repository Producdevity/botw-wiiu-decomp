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
[[maybe_unused]] u32 fwdHelper3_03ce14b4(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ce12b8u, a0, 0x0000000au);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ce1350u, a0, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03ce1384u, v3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 m13 = 0u;
    [[maybe_unused]] u32 m14 = 0u;
    if (a1 >= c4) {
        [[maybe_unused]] u8* v5 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03ce1384u, v5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u8* v7 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03ce1400u, v7, c6);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        [[maybe_unused]] u32 m9 = 0x00000001u;
        if (c8 != c0) {
            m9 = 0x00000000u;
        }
        m13 = c8;
        m14 = m9;
    } else {
        [[maybe_unused]] u8* v10 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03ce1400u, v10);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m12 = 0x00000001u;
        if (c11 != c0) {
            m12 = 0x00000000u;
        }
        m13 = c11;
        m14 = m12;
    }
    return m14;
}

[[maybe_unused]] u32 fwdHelper3_03ceb3ec(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x103ef260u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_03e5d308(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x103f3cb8u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 12u);
        [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 12u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03f9c1c4u, v5, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        writeGuestU32((a0 + 16u), 0x00000000u);
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper3_03e5d578(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x103f3e4cu);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 12u);
        [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 12u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03f9c1c4u, v5, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        writeGuestU32((a0 + 16u), 0x00000000u);
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper3_03e5f468(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_03e5f5a0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_03e60988(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x103f5ae0u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 84u);
        [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 12u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03f9c1c4u, v5, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        m8 = c7;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper3_03eb7bc4(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f7e688u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03e65e20u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_03f8dd44(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x103fdfd4u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_03fb2cd8(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 24u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03fb78e8u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03fb787cu, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 24u;
    [[maybe_unused]] u8* v5 = stackBuf.ptr()->data() + 8u;
    writeU8(stackBuf.ptr()->data() + 8u, static_cast<u8>(0x00000001u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03fba0b4u, v4, a0, v5);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    [[maybe_unused]] u32 m9 = c6;
    if (static_cast<s32>(c6) != static_cast<s32>(static_cast<u32>(-1))) {
        [[maybe_unused]] u8* v7 = stackBuf.ptr()->data() + 24u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 =
            botw::abi::call<u32>(0x03fbbabcu, v7, 0x00000001u, a1, 0xffffffffu, 0x00000001u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        m9 = c8;
    }
    [[maybe_unused]] u8* v10 = stackBuf.ptr()->data() + 24u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03fb7e70u, v10, 0x00000002u);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
    return c11;
}

[[maybe_unused]] u32 fwdHelper3_040bee84(u32 a0, u32 a1, u32 a2) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 12u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 20u));
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v3 = (v2 - v1);
    [[maybe_unused]] u32 m5 = a2;
    if (v1 == v0) {
        [[maybe_unused]] u32 v4 = static_cast<u32>(a2 + 1u);
        m5 = v4;
    }
    [[maybe_unused]] u32 v6 = static_cast<u32>(v3 - 16u);
    [[maybe_unused]] u32 v7 = (m5 << 7);
    if (static_cast<s32>(v7) <= static_cast<s32>(v6)) {
        [[maybe_unused]] u32 v8 = ((v6 & ~0x000000ffu) | (0x00000001u & 0x000000ffu));
        writeU8(stackBuf.ptr()->data() + 8u, static_cast<u8>(v8));
        [[maybe_unused]] u32 v9 = readU32(stackBuf.ptr()->data() + 8u);
        return v9;
    }
    [[maybe_unused]] u32 v10 = ((v6 & ~0x000000ffu) | (0x00000000u & 0x000000ffu));
    writeU8(stackBuf.ptr()->data() + 8u, static_cast<u8>(v10));
    [[maybe_unused]] u32 v11 = readU32(stackBuf.ptr()->data() + 8u);
    return v11;
}

[[maybe_unused]] void fwdHelper3_040e388c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = (a0 << 12);
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x3b800000u);
    [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, v1);
    if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readGuestU32(0x1040cdc8u);
        return;
    }
    [[maybe_unused]] u32 v4 = readU32(v2);
    return;
}

[[maybe_unused]] u32 fwdHelper3_041c6c70(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10412374u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 12u);
        [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 12u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03f9c1c4u, v5, v6);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 16u);
        [[maybe_unused]] u8* v9 = stackBuf.ptr()->data() + 16u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c1c4u, v8, v9);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper3_041f95d0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 16u));
    [[maybe_unused]] u32 v1 = readGuestU32((a0 + 12u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03f78c20u, v0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = readU8(stackBuf.ptr()->data() + 8u);
    [[maybe_unused]] u32 v4 = (v3 & 0x000000ffu);
    [[maybe_unused]] u32 m5 = 0x00000000u;
    if (static_cast<s32>(v4) == static_cast<s32>(0u)) {
        m5 = v0;
    }
    return v1;
}

[[maybe_unused]] u32 fwdHelper3_041f96a4(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 12u);
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 28u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0428b72cu, v1, v0, a1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = readGuestU32(c2);
    [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 20u;
    writeU32(stackBuf.ptr()->data() + 20u, v3);
    [[maybe_unused]] u32 v5 = readGuestU32((c2 + 4u));
    writeU32(stackBuf.ptr()->data() + 24u, v5);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0428b7dcu, v4);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    writeU32(stackBuf.ptr()->data() + 16u, c6);
    [[maybe_unused]] u32 v7 = readU8(stackBuf.ptr()->data() + 16u);
    [[maybe_unused]] u32 v8 = (v7 & 0x000000ffu);
    if (static_cast<s32>(v8) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u8* v9 = stackBuf.ptr()->data() + 20u;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x0428b804u, v9);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
    return a0;
}

[[maybe_unused]] u32 fwdHelper3_0423db84(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 12u);
        writeGuestU32(a0, 0x10425e50u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_0423dcd4(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_0423e36c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10425fbcu);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_0423e838(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10426060u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_0423f0f4(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 12u);
        writeGuestU32(a0, 0x10426420u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_042408c8(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c1c4u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_04240bf4(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = a0;
        if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e578u, 0x00000004u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m1 = c0;
        }
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_04240ea0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x10426d9cu);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_04274978(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 48u);
        writeGuestU32(a0, 0x103f7894u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f7e688u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_04275e7c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f7e688u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0427096cu, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_0427863c(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m2 = a1;
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, a1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03ed2e08u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32(a0, 0x10435434u);
        m2 = 0x10435434u;
        m3 = c1;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper3_0428f4b8(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 m1 = 0u;
        if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
            writeGuestU32(a0, 0x103fe8a4u);
            m1 = a0;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f922f0u, 0x00000008u);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
                writeGuestU32(c0, 0x103fe8a4u);
            }
            m1 = c0;
        }
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
        writeGuestU32(a0, 0x104394c0u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_042e9850(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m2 = a1;
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, a1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x040420dcu, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU8((a0 + 8u), static_cast<u8>(0x0000001du));
        writeGuestU32(a0, 0x10441c70u);
        m2 = 0x0000001du;
        m3 = c1;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper3_043057ac(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0405b640u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 16u);
        writeGuestU32(a0, 0x10406ee4u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 12u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x0405e420u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_04305c90(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0405b640u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 16u);
        writeGuestU32(a0, 0x1044818cu);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 12u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x04305aacu, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_043067b0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0405b640u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 16u);
        writeGuestU32(a0, 0x10407074u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 12u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x040603a0u, v2, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_04342b48(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c1c4u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper3_04343ab8(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m5 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c1c4u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 12u;
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9c1c4u, v3, v2);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

} // namespace

BOTW_EXPORT(0x03ce14b4, &fwdHelper3_03ce14b4);
BOTW_EXPORT(0x03ceb3ec, &fwdHelper3_03ceb3ec);
BOTW_EXPORT(0x03e5d308, &fwdHelper3_03e5d308);
BOTW_EXPORT(0x03e5d578, &fwdHelper3_03e5d578);
BOTW_EXPORT(0x03e5f468, &fwdHelper3_03e5f468);
BOTW_EXPORT(0x03e5f5a0, &fwdHelper3_03e5f5a0);
BOTW_EXPORT(0x03e60988, &fwdHelper3_03e60988);
BOTW_EXPORT(0x03eb7bc4, &fwdHelper3_03eb7bc4);
BOTW_EXPORT(0x03f8dd44, &fwdHelper3_03f8dd44);
BOTW_EXPORT(0x03fb2cd8, &fwdHelper3_03fb2cd8);
BOTW_EXPORT(0x040bee84, &fwdHelper3_040bee84);
BOTW_EXPORT(0x040e388c, &fwdHelper3_040e388c);
BOTW_EXPORT(0x041c6c70, &fwdHelper3_041c6c70);
BOTW_EXPORT(0x041f95d0, &fwdHelper3_041f95d0);
BOTW_EXPORT(0x041f96a4, &fwdHelper3_041f96a4);
BOTW_EXPORT(0x0423db84, &fwdHelper3_0423db84);
BOTW_EXPORT(0x0423dcd4, &fwdHelper3_0423dcd4);
BOTW_EXPORT(0x0423e36c, &fwdHelper3_0423e36c);
BOTW_EXPORT(0x0423e838, &fwdHelper3_0423e838);
BOTW_EXPORT(0x0423f0f4, &fwdHelper3_0423f0f4);
BOTW_EXPORT(0x042408c8, &fwdHelper3_042408c8);
BOTW_EXPORT(0x04240bf4, &fwdHelper3_04240bf4);
BOTW_EXPORT(0x04240ea0, &fwdHelper3_04240ea0);
BOTW_EXPORT(0x04274978, &fwdHelper3_04274978);
BOTW_EXPORT(0x04275e7c, &fwdHelper3_04275e7c);
BOTW_EXPORT(0x0427863c, &fwdHelper3_0427863c);
BOTW_EXPORT(0x0428f4b8, &fwdHelper3_0428f4b8);
BOTW_EXPORT(0x042e9850, &fwdHelper3_042e9850);
BOTW_EXPORT(0x043057ac, &fwdHelper3_043057ac);
BOTW_EXPORT(0x04305c90, &fwdHelper3_04305c90);
BOTW_EXPORT(0x043067b0, &fwdHelper3_043067b0);
BOTW_EXPORT(0x04342b48, &fwdHelper3_04342b48);
BOTW_EXPORT(0x04343ab8, &fwdHelper3_04343ab8);
