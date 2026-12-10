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

[[maybe_unused]] u32 fwdHelper3_03baa5f4(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 4u));
    [[maybe_unused]] u32 m24 = 0u;
    [[maybe_unused]] u32 m25 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(a0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bad768u, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m9 = c2;
        [[maybe_unused]] u32 m10 = 0xffffffffu;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03bdd8dcu, c2, v3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 m7 = c4;
            [[maybe_unused]] u32 m8 = 0xffffffffu;
            if (static_cast<s32>(c4) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u8* v5 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03baa4d8u, a0, v5, a1);
#else
                [[maybe_unused]] const u32 c6 = 0u;
#endif
                m7 = c6;
                m8 = c6;
            }
            m9 = m7;
            m10 = m8;
        }
        m24 = m9;
        m25 = m10;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03baa4d8u, a0, v0, a1);
#else
        [[maybe_unused]] const u32 c11 = 0u;
#endif
        [[maybe_unused]] u32 m22 = c11;
        [[maybe_unused]] u32 m23 = c11;
        if (static_cast<s32>(c11) < static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v12 = readGuestU32(a0);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03bad768u, v12);
#else
            [[maybe_unused]] const u32 c13 = 0u;
#endif
            [[maybe_unused]] u32 m20 = c13;
            [[maybe_unused]] u32 m21 = c11;
            if (static_cast<s32>(c13) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u8* v14 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03bdd8dcu, c13, v14);
#else
                [[maybe_unused]] const u32 c15 = 0u;
#endif
                [[maybe_unused]] u32 m18 = c15;
                [[maybe_unused]] u32 m19 = c11;
                if (static_cast<s32>(c15) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u8* v16 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x03baa4d8u, a0, v16, a1);
#else
                    [[maybe_unused]] const u32 c17 = 0u;
#endif
                    m18 = c17;
                    m19 = c17;
                }
                m20 = m18;
                m21 = m19;
            }
            m22 = m20;
            m23 = m21;
        }
        m24 = m22;
        m25 = m23;
    }
    return m25;
}

[[maybe_unused]] u32 fwdHelper3_03baa68c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    [[maybe_unused]] u32 v0 = readGuestU8(a4);
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m2 = 0x00000000u;
        if (static_cast<s32>(a2) <= static_cast<s32>(a1)) {
            [[maybe_unused]] u32 m1 = 0x00000000u;
            if (static_cast<s32>(a1) < static_cast<s32>(a3)) {
                m1 = 0x00000001u;
            }
            m2 = m1;
        }
        [[maybe_unused]] u32 v3 = (m2 & 0x000000ffu);
        return v3;
    }
    if (static_cast<s32>(a2) <= static_cast<s32>(a3)) {
        [[maybe_unused]] u32 m5 = 0x00000000u;
        if (static_cast<s32>(a2) <= static_cast<s32>(a1)) {
            [[maybe_unused]] u32 m4 = 0x00000000u;
            if (static_cast<s32>(a1) < static_cast<s32>(a3)) {
                m4 = 0x00000001u;
            }
            m5 = m4;
        }
        [[maybe_unused]] u32 v6 = (m5 & 0x000000ffu);
        return v6;
    }
    if (static_cast<s32>(a2) > static_cast<s32>(a1)) {
        [[maybe_unused]] u32 v7 = readGuestU32((a4 + 4u));
        if (static_cast<s32>(v7) > static_cast<s32>(a1)) {
            return 0x00000000u;
        }
        if (static_cast<s32>(a1) >= static_cast<s32>(a3)) {
            return 0x00000000u;
        }
        return 0x00000001u;
    }
    [[maybe_unused]] u32 v8 = readGuestU32((a4 + 8u));
    if (static_cast<s32>(a1) <= static_cast<s32>(v8)) {
        return 0x00000001u;
    }
    [[maybe_unused]] u32 v9 = readGuestU32((a4 + 4u));
    if (static_cast<s32>(v9) > static_cast<s32>(a1)) {
        return 0x00000000u;
    }
    if (static_cast<s32>(a1) >= static_cast<s32>(a3)) {
        return 0x00000000u;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper3_03bc34d4(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 14u));
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 8u));
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, v1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03bad954u, a1, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 v5 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u8* v6 = stackBuf.ptr()->data() + 12u;
    writeU32(stackBuf.ptr()->data() + 12u, v5);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03badd28u, a1, v6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    return c7;
}

[[maybe_unused]] u32 fwdHelper3_03bc498c(u32 a0, u32 a1, u32 a2) {
    botw::GuestLocal<std::array<u8, 72>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 200u));
    [[maybe_unused]] u32 m15 = 0u;
    [[maybe_unused]] u32 m16 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 208u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c6fe5cu, v2, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03c6fdb4u, v4, a2, a1);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = readGuestU8((a0 + 192u));
        if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v7 = readGuestU32(0x103cd978u);
            writeGuestU32((a1 + 8u), v7);
        }
        m15 = v6;
        m16 = c5;
    } else {
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 304u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03c6fe5cu, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u8* v11 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03c6fdb4u, v11, a2, a1);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 v13 = readGuestU8((a0 + 192u));
        if (static_cast<s32>(v13) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v14 = readGuestU32(0x103cd978u);
            writeGuestU32((a1 + 8u), v14);
        }
        m15 = v13;
        m16 = c12;
    }
    return m16;
}

[[maybe_unused]] u32 fwdHelper3_03bc4a38(u32 a0, u32 a1, u32 a2) {
    botw::GuestLocal<std::array<u8, 72>> stackBuf;
    [[maybe_unused]] u32 v0 = readGuestU8((a0 + 200u));
    [[maybe_unused]] u32 m15 = 0u;
    [[maybe_unused]] u32 m16 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 208u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c6fe5cu, v2, v1);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03c6fe90u, v4, a2, a1);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = readGuestU8((a0 + 192u));
        if (static_cast<s32>(v6) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v7 = readGuestU32(0x103cd978u);
            writeGuestU32((a1 + 44u), v7);
        }
        m15 = v6;
        m16 = c5;
    } else {
        [[maybe_unused]] u8* v8 = stackBuf.ptr()->data() + 8u;
        [[maybe_unused]] u32 v9 = static_cast<u32>(a0 + 304u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03c6fe5cu, v9, v8);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        [[maybe_unused]] u8* v11 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03c6fe90u, v11, a2, a1);
#else
        [[maybe_unused]] const u32 c12 = 0u;
#endif
        [[maybe_unused]] u32 v13 = readGuestU8((a0 + 192u));
        if (static_cast<s32>(v13) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 v14 = readGuestU32(0x103cd978u);
            writeGuestU32((a1 + 44u), v14);
        }
        m15 = v13;
        m16 = c12;
    }
    return m16;
}

[[maybe_unused]] u32 fwdHelper3_03bc6ab8(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 8u, 0x103cdda8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc69b8u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x103cdd00u);
        writeGuestU32((a0 + 12u), 0x103cdd30u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x03bc69acu, a0, 0x40000000u, 0x40000000u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000038u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            writeU32(stackBuf.ptr()->data() + 8u, 0x103cdda8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bc69b8u, c3, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c3 + 8u), 0x103cdd00u);
            writeGuestU32((c3 + 12u), 0x103cdd30u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x03bc69acu, c3, 0x40000000u, 0x40000000u);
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

[[maybe_unused]] u32 fwdHelper3_03bc6b44(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 8u, 0x103cddccu);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc69b8u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x103cdc80u);
        writeGuestU32((a0 + 12u), 0x103cdcb0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x03bc69acu, a0, 0x15555560u, 0x4e38e380u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000038u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            writeU32(stackBuf.ptr()->data() + 8u, 0x103cddccu);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bc69b8u, c3, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c3 + 8u), 0x103cdc80u);
            writeGuestU32((c3 + 12u), 0x103cdcb0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x03bc69acu, c3, 0x15555560u, 0x4e38e380u);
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

[[maybe_unused]] u32 fwdHelper3_03bc6bd8(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 8u, 0x103cdde8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc69b8u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x103cdcc0u);
        writeGuestU32((a0 + 12u), 0x103cdcf0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x03bc69acu, a0, 0x15555560u, 0x4e38e380u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000038u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            writeU32(stackBuf.ptr()->data() + 8u, 0x103cdde8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bc69b8u, c3, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c3 + 8u), 0x103cdcc0u);
            writeGuestU32((c3 + 12u), 0x103cdcf0u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x03bc69acu, c3, 0x15555560u, 0x4e38e380u);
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

[[maybe_unused]] u32 fwdHelper3_03bc6c6c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 8u, 0x103cde04u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc69b8u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x103cdc00u);
        writeGuestU32((a0 + 12u), 0x103cdc30u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x03bc69acu, a0, 0x20000000u, 0x60000000u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000038u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            writeU32(stackBuf.ptr()->data() + 8u, 0x103cde04u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bc69b8u, c3, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c3 + 8u), 0x103cdc00u);
            writeGuestU32((c3 + 12u), 0x103cdc30u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x03bc69acu, c3, 0x20000000u, 0x60000000u);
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

[[maybe_unused]] u32 fwdHelper3_03bc6cf8(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
        writeU32(stackBuf.ptr()->data() + 8u, 0x103cde28u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc69b8u, a0, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 8u), 0x103cdc40u);
        writeGuestU32((a0 + 12u), 0x103cdc70u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 =
            botw::abi::call<u32>(0x03bc69acu, a0, 0x2aaaaac0u, 0x4e38e380u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x00000038u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
            [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            writeU32(stackBuf.ptr()->data() + 8u, 0x103cde28u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bc69b8u, c3, v4);
#else
            [[maybe_unused]] const u32 c5 = 0u;
#endif
            writeGuestU32((c3 + 8u), 0x103cdc40u);
            writeGuestU32((c3 + 12u), 0x103cdc70u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 =
                botw::abi::call<u32>(0x03bc69acu, c3, 0x2aaaaac0u, 0x4e38e380u);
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

} // namespace

BOTW_EXPORT(0x03baa5f4, &fwdHelper3_03baa5f4);
BOTW_EXPORT(0x03baa68c, &fwdHelper3_03baa68c);
BOTW_EXPORT(0x03bc34d4, &fwdHelper3_03bc34d4);
BOTW_EXPORT(0x03bc498c, &fwdHelper3_03bc498c);
BOTW_EXPORT(0x03bc4a38, &fwdHelper3_03bc4a38);
BOTW_EXPORT(0x03bc6ab8, &fwdHelper3_03bc6ab8);
BOTW_EXPORT(0x03bc6b44, &fwdHelper3_03bc6b44);
BOTW_EXPORT(0x03bc6bd8, &fwdHelper3_03bc6bd8);
BOTW_EXPORT(0x03bc6c6c, &fwdHelper3_03bc6c6c);
BOTW_EXPORT(0x03bc6cf8, &fwdHelper3_03bc6cf8);
