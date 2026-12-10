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
[[maybe_unused]] u32 fwdHelper_03a64ac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 v0 = (a1 ^ 0xffffffffu);
    [[maybe_unused]] u32 m1 = a1;
    if (static_cast<s32>(v0) == static_cast<s32>(0u)) {
        m1 = 0xffffffffu;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a786d0u, a0, 0x00000000u, m1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = (a2 ^ 0xffffffffu);
    [[maybe_unused]] u32 m4 = a2;
    if (static_cast<s32>(v3) == static_cast<s32>(0u)) {
        m4 = 0xffffffffu;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a786d0u, a0, 0x00000002u, m4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] u32 v6 = (a3 ^ 0xffffffffu);
    [[maybe_unused]] u32 m7 = a3;
    if (static_cast<s32>(v6) == static_cast<s32>(0u)) {
        m7 = 0xffffffffu;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a786d0u, a0, 0x00000001u, m7);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    return c8;
}

[[maybe_unused]] u32 fwdHelper_03a73038(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a73004u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x0000006cu);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a73004u, c1);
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

[[maybe_unused]] u32 fwdHelper_03a7a528(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 88u);
        return v0;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 108u);
        return v1;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 128u);
        return v2;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 148u);
        return v3;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03a7add0(u32 a0, u32 a1) {
    if (a1 < 0x0001u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 88u);
        return v0;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 108u);
        return v1;
    }
    if (a1 < 0x0003u) {
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 128u);
        return v2;
    }
    if (a1 == 0x0003u) {
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 148u);
        return v3;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03a7e0cc(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b4cc38u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000048u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b4cc38u, c1);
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

[[maybe_unused]] u32 fwdHelper_03a81d18(u32 a0) {
    if (a0 < 0x0001u) {
        return 0x00000010u;
    }
    if (a0 == 0x0001u) {
        return 0x00000001u;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03a81f9c(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 - 1u);
    if (v0 < 0x0011u) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 - 47u);
    if (v1 >= 0x000cu) {
        return 0x00000001u;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03aad2f0(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03aad2b0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m5 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 2676u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a4d9d8u, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 2648u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a4d9d8u, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m5 = c4;
    }
    return m5;
}

[[maybe_unused]] u32 fwdHelper_03acd794(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x105978bcu);
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(0x105978bcu, 0x00000001u);
        writeGuestU32(0x105978b4u, 0x1036b33cu);
        writeGuestU32(0x105978b8u, 0x10263910u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0420ce6cu, 0x1047ebb4u, a1, a2, a3,
                                                             a4, a5, 0x00000001u, 0x10263910u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    return 0x105978b4u;
}

[[maybe_unused]] u32 fwdHelper_03ad5e4c(u32 a0, u32 a1, u32 a2) {
    if (a1 < 0x0001u) {
        [[maybe_unused]] u32 v0 = ((a2 & 0x3fu) >= 32u ? 0u : (a0 >> (a2 & 0x1fu)));
        [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 3);
        return v1;
    }
    if (a1 == 0x0001u) {
        [[maybe_unused]] u32 v2 = ((a2 & 0x3fu) >= 32u ? 0u : (a0 >> (a2 & 0x1fu)));
        [[maybe_unused]] u32 v3 = (v2 << 2);
        return v3;
    }
    if (a1 == 0x0002u) {
        [[maybe_unused]] u32 v4 = ((a2 & 0x3fu) >= 32u ? 0u : (a0 >> (a2 & 0x1fu)));
        return v4;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03ad7e6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m0 = 0x00000004u;
    if (static_cast<s32>(a2) == static_cast<s32>(0x00000000u)) {
        m0 = 0x00000006u;
    }
    [[maybe_unused]] u32 v1 = ((a3 & 0x3fu) >= 32u ? 0u : (a0 >> (a3 & 0x1fu)));
    [[maybe_unused]] u32 v2 = ((a3 & 0x3fu) >= 32u ? 0u : (a1 >> (a3 & 0x1fu)));
    [[maybe_unused]] u32 v3 = (v1 * v2);
    [[maybe_unused]] u32 v4 = (v3 * m0);
    return v4;
}

[[maybe_unused]] u32 fwdHelper_03adb844(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a4d844u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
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
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a4d844u, c1);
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

[[maybe_unused]] u32 fwdHelper_03adb970(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000003u, 0x0000001cu, 0x03adb91cu);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000054u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0420cbd8u, c1, 0x00000003u, 0x0000001cu, 0x03adb91cu);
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

[[maybe_unused]] u32 fwdHelper_03adb9c8(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000003u, 0x00000020u, 0x03a756f4u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000060u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0420cbd8u, c1, 0x00000003u, 0x00000020u, 0x03a756f4u);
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

[[maybe_unused]] u32 fwdHelper_03adba20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = (a2 << 1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a4db98u, a0, v0, a3, a4, a5);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m6 = 0u;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a4d844u, a1, a0, 0x00000000u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m6 = c2;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000000cu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a4d844u, c3, a0, 0x00000000u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper_03af21d8(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000002u, 0x00000098u, 0x030c0928u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000130u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0420cbd8u, c1, 0x00000002u, 0x00000098u, 0x030c0928u);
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

[[maybe_unused]] u32 fwdHelper_03b24458(u32 a0) {
    [[maybe_unused]] u32 m12 = 0u;
    [[maybe_unused]] u32 m13 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a75964u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 64u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a7732cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 408u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a82f34u, v3);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m12 = c4;
        m13 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x0308e578u, 0x00000314u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m11 = c5;
        if (static_cast<s32>(c5) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a75964u, c5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(c5 + 64u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a7732cu, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            [[maybe_unused]] u32 v9 = static_cast<u32>(c5 + 408u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03a82f34u, v9);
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

[[maybe_unused]] u32 fwdHelper_03b4a608() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 =
        botw::abi::call<u32>(0x03a819bcu, 0x00000001u, 0x0000000au, 0x000000a0u, 0x00000230u,
                             0x00000001u, 0x00000001u, 0x00000002u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 =
        botw::abi::call<u32>(0x03a819bcu, 0x00000001u, 0x0000000au, 0x000000a0u, 0x00000230u,
                             0x00000001u, 0x00000001u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c1;
    if (c0 > c1) {
        m2 = c0;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_03b4a91c() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 =
        botw::abi::call<u32>(0x03a819bcu, 0x00000001u, 0x00000001u, 0x00000040u, 0x00000010u,
                             0x00000001u, 0x00000001u, 0x00000002u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 =
        botw::abi::call<u32>(0x03a819bcu, 0x00000001u, 0x00000001u, 0x00000040u, 0x00000010u,
                             0x00000001u, 0x00000001u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c1;
    if (c0 > c1) {
        m2 = c0;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_03b4ce78(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(a1) > static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308eaccu, v0, a1, a3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308eaccu, v2, a1, a3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    [[maybe_unused]] u32 m9 = m4;
    if (static_cast<s32>(a2) > static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v5 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x0308eaccu, v5, a2, a3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 52u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x0308eaccu, v7, a2, a3, 0x00000004u);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        m9 = c8;
    }
    return m9;
}

[[maybe_unused]] void fwdHelper_03b5f36c() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x104861ecu);
    [[maybe_unused]] u32 m1 = v0;
    [[maybe_unused]] u32 m2 = 0x104861ecu;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(0x104861ecu, 0x00000001u);
        writeGuestU32(0x1049761cu, 0x6c078965u);
        m1 = 0x6c078965u;
        m2 = 0x10490000u;
    }
    writeGuestU32(0x10597bf4u, 0x00000001u);
    writeGuestU32(0x10597bf8u, 0x6c078967u);
    writeGuestU32(0x10597bfcu, 0x714acb41u);
    writeGuestU32(0x10597c00u, 0x48077044u);
    return;
}

} // namespace

BOTW_EXPORT(0x03a64ac4, &fwdHelper_03a64ac4);
BOTW_EXPORT(0x03a73038, &fwdHelper_03a73038);
BOTW_EXPORT(0x03a7a528, &fwdHelper_03a7a528);
BOTW_EXPORT(0x03a7add0, &fwdHelper_03a7add0);
BOTW_EXPORT(0x03a7e0cc, &fwdHelper_03a7e0cc);
BOTW_EXPORT(0x03a81d18, &fwdHelper_03a81d18);
BOTW_EXPORT(0x03a81f9c, &fwdHelper_03a81f9c);
BOTW_EXPORT(0x03aad2f0, &fwdHelper_03aad2f0);
BOTW_EXPORT(0x03acd794, &fwdHelper_03acd794);
BOTW_EXPORT(0x03ad5e4c, &fwdHelper_03ad5e4c);
BOTW_EXPORT(0x03ad7e6c, &fwdHelper_03ad7e6c);
BOTW_EXPORT(0x03adb844, &fwdHelper_03adb844);
BOTW_EXPORT(0x03adb970, &fwdHelper_03adb970);
BOTW_EXPORT(0x03adb9c8, &fwdHelper_03adb9c8);
BOTW_EXPORT(0x03adba20, &fwdHelper_03adba20);
BOTW_EXPORT(0x03af21d8, &fwdHelper_03af21d8);
BOTW_EXPORT(0x03b24458, &fwdHelper_03b24458);
BOTW_EXPORT(0x03b4a608, &fwdHelper_03b4a608);
BOTW_EXPORT(0x03b4a91c, &fwdHelper_03b4a91c);
BOTW_EXPORT(0x03b4ce78, &fwdHelper_03b4ce78);
BOTW_EXPORT(0x03b5f36c, &fwdHelper_03b5f36c);
