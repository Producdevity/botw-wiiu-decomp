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

[[maybe_unused]] u32 fwdHelper3_03077480(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ebcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030770b4u, 0x00000001u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = readU32(stackBuf.ptr()->data() + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x02fd7160u, v3, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper3_03077504(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ebcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030770b4u, 0x00000002u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = readU32(stackBuf.ptr()->data() + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x02fd71c8u, v3, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper3_0307763c(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ebcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030770b4u, 0x00000003u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = readU32(stackBuf.ptr()->data() + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x02fd7314u, v3, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper3_030776c0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ebcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030770b4u, 0x00000004u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = readU32(stackBuf.ptr()->data() + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x02fd735cu, v3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] u32 v5 = readU32(stackBuf.ptr()->data() + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x02fd73c4u, v5, a0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper3_030777a0(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ebcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030770b4u, 0x00000006u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v3 = readU32(stackBuf.ptr()->data() + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x02fd7484u, v3, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper3_03082394(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m15 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU8((a0 + 85u));
        [[maybe_unused]] u32 m6 = 0u;
        if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m1 = 0x00000001u;
            if (static_cast<s32>(a2) != static_cast<s32>(0x00000000u)) {
                m1 = 0x00000000u;
            }
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x03a31898u, a0, 0x00000000u, m1, 0x00000001u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            m6 = c2;
        } else {
            [[maybe_unused]] u32 m5 = a0;
            if (static_cast<s32>(v0) == static_cast<s32>(0x00000003u)) {
                [[maybe_unused]] u32 m3 = 0x00000001u;
                if (static_cast<s32>(a2) != static_cast<s32>(0x00000000u)) {
                    m3 = 0x00000000u;
                }
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c4 =
                    botw::abi::call<u32>(0x03a31898u, a0, 0x00000000u, m3, 0x00000001u);
#else
                [[maybe_unused]] const u32 c4 = 0u;
#endif
                m5 = c4;
            }
            m6 = m5;
        }
        [[maybe_unused]] u32 v7 = readGuestU32((a0 + 68u));
        [[maybe_unused]] u32 m14 = v7;
        if (static_cast<s32>(v7) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u32 m13 = v7;
            if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
                [[maybe_unused]] u32 v8 = readGuestU8((a1 + 85u));
                [[maybe_unused]] u32 m12 = v7;
                if (static_cast<s32>(v8) != static_cast<s32>(0x00000000u)) {
                    [[maybe_unused]] u32 v9 = readGuestU32((a1 + 68u));
                    [[maybe_unused]] u32 m11 = v7;
                    if (static_cast<s32>(v9) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a3bc0cu, v7, v9);
#else
                        [[maybe_unused]] const u32 c10 = 0u;
#endif
                        m11 = c10;
                    }
                    m12 = m11;
                }
                m13 = m12;
            }
            m14 = m13;
        }
        m15 = m14;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper3_03088268(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
    writeU32(stackBuf.ptr()->data() + 20u, 0x00000000u);
    writeU32(stackBuf.ptr()->data() + 12u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03087758u, a0, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32((a0 + 8u));
    [[maybe_unused]] u32 v3 = readU32(stackBuf.ptr()->data() + 12u);
    [[maybe_unused]] u32 m6 = v2;
    [[maybe_unused]] u32 m7 = v3;
    if (static_cast<s32>(v2) == static_cast<s32>(0x00000001u)) {
        [[maybe_unused]] u32 m5 = v3;
        if (static_cast<s32>(0x00000000u) > static_cast<s32>(0x00000001u)) {
            [[maybe_unused]] u32 v4 = (v3 * 0x00000000u);
            m5 = v4;
        }
        m6 = 0x00000000u;
        m7 = m5;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper3_030882d0(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m25 = 0u;
    [[maybe_unused]] u32 m26 = 0u;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000003u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x024b3d60u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 m22 = c0;
        [[maybe_unused]] u32 m23 = c0;
        if (static_cast<s32>(a1) == static_cast<s32>(0x00000001u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x024b3b50u, a0);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            [[maybe_unused]] u32 m20 = 0u;
            [[maybe_unused]] u32 m21 = 0u;
            if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030e0578u, a0);
#else
                [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03087670u, c2);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                [[maybe_unused]] u32 m5 = c0;
                if (static_cast<s32>(c3) > static_cast<s32>(0x00000001u)) {
                    [[maybe_unused]] u32 v4 = (c0 * c3);
                    m5 = v4;
                }
                m20 = c3;
                m21 = m5;
            } else {
                [[maybe_unused]] u32 v6 = readGuestU32(c1);
                [[maybe_unused]] u32 v7 = (((v6 << 28) | (v6 >> 4)) & 0x00000001u);
                [[maybe_unused]] u32 m18 = 0u;
                [[maybe_unused]] u32 m19 = 0u;
                if (static_cast<s32>(v7) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030e0578u, a0);
#else
                    [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03087670u, c8);
#else
                    [[maybe_unused]] const u32 c9 = 0u;
#endif
                    [[maybe_unused]] u32 m11 = c0;
                    if (static_cast<s32>(c9) > static_cast<s32>(0x00000001u)) {
                        [[maybe_unused]] u32 v10 = (c0 * c9);
                        m11 = v10;
                    }
                    m18 = c9;
                    m19 = m11;
                } else {
                    [[maybe_unused]] u32 v12 = (v6 & 0x00000010u);
                    [[maybe_unused]] u32 m16 = c1;
                    [[maybe_unused]] u32 m17 = c0;
                    if (static_cast<s32>(v12) != static_cast<s32>(0u)) {
                        [[maybe_unused]] u32 v13 = readGuestU32((c1 + 4u));
                        [[maybe_unused]] u32 m15 = c0;
                        if (static_cast<s32>(v13) > static_cast<s32>(0x00000001u)) {
                            [[maybe_unused]] u32 v14 = (c0 * v13);
                            m15 = v14;
                        }
                        m16 = v13;
                        m17 = m15;
                    }
                    m18 = m16;
                    m19 = m17;
                }
                m20 = m18;
                m21 = m19;
            }
            m22 = m20;
            m23 = m21;
        }
        m25 = m22;
        m26 = m23;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c24 = botw::abi::call<u32>(0x024b3e58u, a0);
#else
        [[maybe_unused]] const u32 c24 = 0u;
#endif
        m25 = c24;
        m26 = c24;
    }
    return m26;
}

[[maybe_unused]] u32 fwdHelper3_03093d64(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x1046c86cu);
        [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, 0x1025f2d0u);
        [[maybe_unused]] u32 v2 = static_cast<u32>(v0 + 5924u);
        writeU32(stackBuf.ptr()->data() + 20u, 0x10263910u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 16u;
        writeU32(stackBuf.ptr()->data() + 16u, v2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 =
            botw::abi::call<u32>(0x03092adcu, a0, v1, v3, a3, a4, a5, a6, 0x1025f2d0u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        writeGuestU32((a0 + 80u), 0x1025f3fcu);
        writeGuestU32((a0 + 28u), 0x1025f4fcu);
        m12 = c4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000070u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
            writeU32(stackBuf.ptr()->data() + 12u, 0x10263910u);
            [[maybe_unused]] u32 v6 = readGuestU32(0x1046c86cu);
            [[maybe_unused]] u8* v7 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, 0x1025f2d0u);
            [[maybe_unused]] u32 v8 = static_cast<u32>(v6 + 5924u);
            writeU32(stackBuf.ptr()->data() + 20u, 0x10263910u);
            [[maybe_unused]] u8* v9 = stackBuf.ptr()->data() + 16u;
            writeU32(stackBuf.ptr()->data() + 16u, v8);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03092adcu, c5, v7, v9);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            writeGuestU32((c5 + 80u), 0x1025f3fcu);
            writeGuestU32((c5 + 28u), 0x1025f4fcu);
            m11 = c10;
        }
        m12 = m11;
        m13 = c5;
    }
    return m13;
}

[[maybe_unused]] u32 fwdHelper3_030a59d4(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m41 = 0u;
    [[maybe_unused]] u32 m42 = 0u;
    [[maybe_unused]] u32 m43 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        writeGuestU32(a0, a1);
        writeGuestU32((a0 + 4u), 0x00000000u);
        writeGuestU32((a0 + 8u), 0x00000000u);
        writeGuestU32((a0 + 12u), 0x10260c74u);
        [[maybe_unused]] u32 m17 = 0u;
        [[maybe_unused]] u32 m18 = 0u;
        if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030a9944u, a1, a0);
#else
            [[maybe_unused]] const u32 c0 = 0u;
#endif
            m17 = c0;
            m18 = a1;
        } else {
            [[maybe_unused]] u32 m15 = 0u;
            [[maybe_unused]] u32 m16 = 0u;
            if (a2 <= 0x0001u) {
                [[maybe_unused]] u32 v1 = readGuestU32(0x1046c8b0u);
                [[maybe_unused]] u32 m5 = v1;
                [[maybe_unused]] u32 m6 = a1;
                if (static_cast<s32>(v1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a9eb8u, v1, a0);
#else
                    [[maybe_unused]] const u32 c2 = 0u;
#endif
                    writeGuestU32(a0, c2);
                    [[maybe_unused]] u32 m4 = c2;
                    if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030a9944u, c2, a0);
#else
                        [[maybe_unused]] const u32 c3 = 0u;
#endif
                        m4 = c3;
                    }
                    m5 = m4;
                    m6 = c2;
                }
                m15 = m5;
                m16 = m6;
            } else {
                [[maybe_unused]] u32 m13 = 0u;
                [[maybe_unused]] u32 m14 = 0u;
                if (a2 == 0x0003u) {
                    [[maybe_unused]] u32 v7 = readGuestU32(0x1046c8b0u);
                    [[maybe_unused]] u32 m11 = v7;
                    [[maybe_unused]] u32 m12 = a1;
                    if (static_cast<s32>(v7) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x030aa1acu, v7);
#else
                        [[maybe_unused]] const u32 c8 = 0u;
#endif
                        writeGuestU32(a0, c8);
                        [[maybe_unused]] u32 m10 = c8;
                        if (static_cast<s32>(c8) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c9 =
                                botw::abi::call<u32>(0x030a9944u, c8, a0);
#else
                            [[maybe_unused]] const u32 c9 = 0u;
#endif
                            m10 = c9;
                        }
                        m11 = m10;
                        m12 = c8;
                    }
                    m13 = m11;
                    m14 = m12;
                } else {
                    m13 = a0;
                    m14 = a1;
                }
                m15 = m13;
                m16 = m14;
            }
            m17 = m15;
            m18 = m16;
        }
        m41 = m17;
        m42 = a0;
        m43 = m18;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x0308e578u, 0x00000010u);
#else
        [[maybe_unused]] const u32 c19 = 0u;
#endif
        [[maybe_unused]] u32 m39 = c19;
        [[maybe_unused]] u32 m40 = a1;
        if (static_cast<s32>(c19) != static_cast<s32>(0u)) {
            writeGuestU32(c19, a1);
            writeGuestU32((c19 + 4u), 0x00000000u);
            writeGuestU32((c19 + 8u), 0x00000000u);
            writeGuestU32((c19 + 12u), 0x10260c74u);
            [[maybe_unused]] u32 m37 = 0u;
            [[maybe_unused]] u32 m38 = 0u;
            if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x030a9944u, a1, c19);
#else
                [[maybe_unused]] const u32 c20 = 0u;
#endif
                m37 = c20;
                m38 = a1;
            } else {
                [[maybe_unused]] u32 m35 = 0u;
                [[maybe_unused]] u32 m36 = 0u;
                if (a2 <= 0x0001u) {
                    [[maybe_unused]] u32 v21 = readGuestU32(0x1046c8b0u);
                    [[maybe_unused]] u32 m25 = v21;
                    [[maybe_unused]] u32 m26 = a1;
                    if (static_cast<s32>(v21) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                        [[maybe_unused]] const u32 c22 =
                            botw::abi::call<u32>(0x030a9eb8u, v21, c19);
#else
                        [[maybe_unused]] const u32 c22 = 0u;
#endif
                        writeGuestU32(c19, c22);
                        [[maybe_unused]] u32 m24 = c22;
                        if (static_cast<s32>(c22) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c23 =
                                botw::abi::call<u32>(0x030a9944u, c22, c19);
#else
                            [[maybe_unused]] const u32 c23 = 0u;
#endif
                            m24 = c23;
                        }
                        m25 = m24;
                        m26 = c22;
                    }
                    m35 = m25;
                    m36 = m26;
                } else {
                    [[maybe_unused]] u32 m33 = 0u;
                    [[maybe_unused]] u32 m34 = 0u;
                    if (a2 == 0x0003u) {
                        [[maybe_unused]] u32 v27 = readGuestU32(0x1046c8b0u);
                        [[maybe_unused]] u32 m31 = v27;
                        [[maybe_unused]] u32 m32 = a1;
                        if (static_cast<s32>(v27) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                            [[maybe_unused]] const u32 c28 = botw::abi::call<u32>(0x030aa1acu, v27);
#else
                            [[maybe_unused]] const u32 c28 = 0u;
#endif
                            writeGuestU32(c19, c28);
                            [[maybe_unused]] u32 m30 = c28;
                            if (static_cast<s32>(c28) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
                                [[maybe_unused]] const u32 c29 =
                                    botw::abi::call<u32>(0x030a9944u, c28, c19);
#else
                                [[maybe_unused]] const u32 c29 = 0u;
#endif
                                m30 = c29;
                            }
                            m31 = m30;
                            m32 = c28;
                        }
                        m33 = m31;
                        m34 = m32;
                    } else {
                        m33 = c19;
                        m34 = a1;
                    }
                    m35 = m33;
                    m36 = m34;
                }
                m37 = m35;
                m38 = m36;
            }
            m39 = m37;
            m40 = m38;
        }
        m41 = m39;
        m42 = c19;
        m43 = m40;
    }
    return m42;
}

[[maybe_unused]] u32 fwdHelper3_030a6c88(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU16((a0 + 144u));
        [[maybe_unused]] u32 v2 = (v1 & 0x00000001u);
        [[maybe_unused]] u32 m6 = a0;
        [[maybe_unused]] u32 m7 = v0;
        [[maybe_unused]] u32 m8 = 0x00000000u;
        if (static_cast<s32>(v2) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030bb668u, v3, a1, a2, v1);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = readGuestU32((a0 + 36u));
            m6 = c4;
            m7 = v5;
            m8 = v3;
        }
        [[maybe_unused]] u32 v9 = readGuestU16((m7 + 144u));
        [[maybe_unused]] u32 v10 = (v9 & 0x00000001u);
        [[maybe_unused]] u32 m13 = m6;
        if (static_cast<s32>(v10) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v11 = static_cast<u32>(m7 + 84u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030bb668u, v11);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            m13 = c12;
        }
        [[maybe_unused]] u32 v14 = readGuestU32((a0 + 80u));
        [[maybe_unused]] u32 m27 = 0u;
        [[maybe_unused]] u32 m28 = 0u;
        if (static_cast<s32>(v14) != static_cast<s32>(0x00000001u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x030a6bc0u, a0);
#else
            [[maybe_unused]] const u32 c15 = 0u;
#endif
            [[maybe_unused]] u32 v16 = readGuestU16((m7 + 144u));
            [[maybe_unused]] u32 v17 = (v16 & 0x00000001u);
            [[maybe_unused]] u32 m20 = c15;
            if (static_cast<s32>(v17) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v18 = static_cast<u32>(m7 + 84u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x030bb69cu, v18);
#else
                [[maybe_unused]] const u32 c19 = 0u;
#endif
                m20 = c19;
            }
            m27 = m20;
            m28 = c15;
        } else {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c21 = botw::abi::call<u32>(0x030a69f4u, a0);
#else
            [[maybe_unused]] const u32 c21 = 0u;
#endif
            [[maybe_unused]] u32 v22 = readGuestU16((m7 + 144u));
            [[maybe_unused]] u32 v23 = (v22 & 0x00000001u);
            [[maybe_unused]] u32 m26 = c21;
            if (static_cast<s32>(v23) != static_cast<s32>(0u)) {
                [[maybe_unused]] u32 v24 = static_cast<u32>(m7 + 84u);
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c25 = botw::abi::call<u32>(0x030bb69cu, v24);
#else
                [[maybe_unused]] const u32 c25 = 0u;
#endif
                m26 = c25;
            }
            m27 = m26;
            m28 = c21;
        }
        [[maybe_unused]] u32 m30 = m27;
        if (static_cast<s32>(m8) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x030bb69cu, m8);
#else
            [[maybe_unused]] const u32 c29 = 0u;
#endif
            m30 = c29;
        }
        return m28;
    }
    [[maybe_unused]] u32 v31 = readGuestU32((a0 + 32u));
    return v31;
}

[[maybe_unused]] void fwdHelper3_030ac534() {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    writeU16(stackBuf.ptr()->data() + 8u, static_cast<u16>(0x0000feffu));
    [[maybe_unused]] u32 v0 = readU8(stackBuf.ptr()->data() + 8u);
    [[maybe_unused]] u32 m4 = 0u;
    if (static_cast<s32>(v0) == static_cast<s32>(0x000000ffu)) {
        writeGuestU32(0x10549fe8u, 0x00000001u);
        m4 = 0x00000001u;
    } else {
        [[maybe_unused]] u32 m3 = 0u;
        if (static_cast<s32>(v0) != static_cast<s32>(0x000000feu)) {
            writeGuestU32(0x10549fe8u, 0x00000001u);
            m3 = 0x00000001u;
        } else {
            [[maybe_unused]] u32 v1 = readU8(stackBuf.ptr()->data() + 9u);
            [[maybe_unused]] u32 m2 = 0u;
            if (static_cast<s32>(v1) != static_cast<s32>(0x000000ffu)) {
                writeGuestU32(0x10549fe8u, 0x00000001u);
                m2 = 0x00000001u;
            } else {
                writeGuestU32(0x10549fe8u, 0x00000000u);
                m2 = 0x00000000u;
            }
            m3 = m2;
        }
        m4 = m3;
    }
    return;
}

[[maybe_unused]] u32 fwdHelper3_030bc184(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readU32(stackBuf.ptr()->data() + 56u);
    [[maybe_unused]] u32 m5 = 0u;
    [[maybe_unused]] u32 m6 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 =
            botw::abi::call<u32>(0x030bbb3cu, a0, a1, a3, a4, a5, a6, a7, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        writeGuestU32((a0 + 152u), a2);
        writeGuestU32((a0 + 12u), 0x1027ad3cu);
        m5 = c1;
        m6 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e578u, 0x0000009cu);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m4 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c3 =
                botw::abi::call<u32>(0x030bbb3cu, c2, a1, a3, a4, a5, a6, a7, v0);
#else
            [[maybe_unused]] const u32 c3 = 0u;
#endif
            writeGuestU32((c2 + 152u), a2);
            writeGuestU32((c2 + 12u), 0x1027ad3cu);
            m4 = c3;
        }
        m5 = m4;
        m6 = c2;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper3_030bf4c8(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m14 = 0u;
    [[maybe_unused]] u32 m15 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x1027b22cu);
        [[maybe_unused]] u32 v1 = readGuestU32(0x1027b268u);
        writeU32(stackBuf.ptr()->data() + 12u, v0);
        writeU32(stackBuf.ptr()->data() + 16u, v1);
        writeU32(stackBuf.ptr()->data() + 24u, v0);
        writeU32(stackBuf.ptr()->data() + 36u, v1);
        writeU32(stackBuf.ptr()->data() + 28u, v0);
        [[maybe_unused]] u8* v2 = stackBuf.ptr()->data() + 32u;
        writeU32(stackBuf.ptr()->data() + 32u, v0);
        writeU32(stackBuf.ptr()->data() + 20u, v0);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, v0);
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 20u;
        writeU32(stackBuf.ptr()->data() + 40u, v0);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x030bf118u, a0, v3, v4, v2);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        writeGuestU32((a0 + 48u), 0x1027b2bcu);
        m14 = c5;
        m15 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308e578u, 0x00000058u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m13 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v7 = readGuestU32(0x1027b22cu);
            [[maybe_unused]] u32 v8 = readGuestU32(0x1027b268u);
            writeU32(stackBuf.ptr()->data() + 12u, v7);
            writeU32(stackBuf.ptr()->data() + 16u, v8);
            writeU32(stackBuf.ptr()->data() + 24u, v7);
            writeU32(stackBuf.ptr()->data() + 36u, v8);
            writeU32(stackBuf.ptr()->data() + 28u, v7);
            [[maybe_unused]] u8* v9 = stackBuf.ptr()->data() + 32u;
            writeU32(stackBuf.ptr()->data() + 32u, v7);
            writeU32(stackBuf.ptr()->data() + 20u, v7);
            [[maybe_unused]] u8* v10 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, v7);
            [[maybe_unused]] u8* v11 = stackBuf.ptr()->data() + 20u;
            writeU32(stackBuf.ptr()->data() + 40u, v7);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x030bf118u, c6, v10, v11, v9);
#else
            [[maybe_unused]] const u32 c12 = 0u;
#endif
            writeGuestU32((c6 + 48u), 0x1027b2bcu);
            m13 = c12;
        }
        m14 = m13;
        m15 = c6;
    }
    return m15;
}

[[maybe_unused]] u32 fwdHelper3_03c972a4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    if (static_cast<s32>(a4) == static_cast<s32>(0u)) {
        return 0xff676984u;
    }
    if (static_cast<s32>(a5) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 m4 = 0u;
        if (static_cast<s32>(a1) != static_cast<s32>(0x00000002u)) {
            if (static_cast<s32>(a3) == static_cast<s32>(0x00000000u)) {
                writeGuestU32(a5, a4);
            }
            m4 = a0;
        } else {
            [[maybe_unused]] u32 m3 = 0u;
            if (static_cast<s32>(a3) == static_cast<s32>(0x00000000u)) {
                writeGuestU32(a5, a4);
                m3 = a0;
            } else {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c96bbcu, a0, a2);
#else
                [[maybe_unused]] const u32 c0 = 0u;
#endif
                [[maybe_unused]] u32 m2 = 0u;
                if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
                    writeGuestU32(a5, a4);
                    m2 = c0;
                } else {
#if BOTW_GUEST_LAYOUT
                    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c9a7e4u, c0);
#else
                    [[maybe_unused]] const u32 c1 = 0u;
#endif
                    if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
                        writeGuestU32(a5, a4);
                    }
                    m2 = c1;
                }
                m3 = m2;
            }
            m4 = m3;
        }
        return 0x00000000u;
    }
    return 0xff676984u;
}

[[maybe_unused]] u32 fwdHelper3_03cb5450(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 304u);
    [[maybe_unused]] u8* v1 = stackBuf.ptr()->data() + 8u;
    writeU32(stackBuf.ptr()->data() + 8u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ca15acu, v0, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v3 = readU32(stackBuf.ptr()->data() + 8u);
        return v3;
    }
    [[maybe_unused]] u32 v4 = readGuestU32((a0 + 544u));
    [[maybe_unused]] u32 v5 = (v4 >> 16);
    return v5;
}

[[maybe_unused]] u32 fwdHelper3_03cd33e4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                         u32 a7) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 v0 = readU32(stackBuf.ptr()->data() + 80u);
    [[maybe_unused]] u32 v1 = readU32(stackBuf.ptr()->data() + 68u);
    [[maybe_unused]] u32 v2 = readU32(stackBuf.ptr()->data() + 72u);
    [[maybe_unused]] u32 v3 = readU32(stackBuf.ptr()->data() + 64u);
    [[maybe_unused]] u32 v4 = readU32(stackBuf.ptr()->data() + 88u);
    [[maybe_unused]] u32 v5 = readU32(stackBuf.ptr()->data() + 76u);
    [[maybe_unused]] u32 v6 = readU32(stackBuf.ptr()->data() + 84u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03cd31acu, a0, a1, v0, a6, a4, a7, v4);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03cd32f4u, a0, a3, a7, v3, a5, v4);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 m11 = c8;
    if (static_cast<s32>(v6) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03cd85d4u, a1, a2, 0x00000000u,
                                                             0x00000000u, v1, 0x00000000u, v2);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 =
            botw::abi::call<u32>(0x03cd88a0u, a3, 0x00000000u, 0x00000000u, v5);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

} // namespace

BOTW_EXPORT(0x03077480, &fwdHelper3_03077480);
BOTW_EXPORT(0x03077504, &fwdHelper3_03077504);
BOTW_EXPORT(0x0307763c, &fwdHelper3_0307763c);
BOTW_EXPORT(0x030776c0, &fwdHelper3_030776c0);
BOTW_EXPORT(0x030777a0, &fwdHelper3_030777a0);
BOTW_EXPORT(0x03082394, &fwdHelper3_03082394);
BOTW_EXPORT(0x03088268, &fwdHelper3_03088268);
BOTW_EXPORT(0x030882d0, &fwdHelper3_030882d0);
BOTW_EXPORT(0x03093d64, &fwdHelper3_03093d64);
BOTW_EXPORT(0x030a59d4, &fwdHelper3_030a59d4);
BOTW_EXPORT(0x030a6c88, &fwdHelper3_030a6c88);
BOTW_EXPORT(0x030ac534, &fwdHelper3_030ac534);
BOTW_EXPORT(0x030bc184, &fwdHelper3_030bc184);
BOTW_EXPORT(0x030bf4c8, &fwdHelper3_030bf4c8);
BOTW_EXPORT(0x03c972a4, &fwdHelper3_03c972a4);
BOTW_EXPORT(0x03cb5450, &fwdHelper3_03cb5450);
BOTW_EXPORT(0x03cd33e4, &fwdHelper3_03cd33e4);
