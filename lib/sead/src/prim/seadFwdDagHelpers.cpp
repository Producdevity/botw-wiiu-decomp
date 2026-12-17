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
[[maybe_unused]] u32 fwdHelper_03072b04(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ed0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32(0x1046bdd8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03058b60u, v1, 0x00000000u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x02fbc724u, c0, 0x00000000u, 0x00000001u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 fwdHelper_03072d78(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ed0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32(0x1046bdd8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03058b60u, v1, 0x00000001u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x02fbc724u, c0, 0x00000004u, 0x00000001u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 fwdHelper_03072de0(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ed0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32(0x1046bdd8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03058b60u, v1, 0x00000005u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x02fbd394u, c0, 0x00000002u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x02fbc724u, c0, 0x00000006u, 0x00000001u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper_03072e54(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ed0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32(0x1046bdd8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03058b60u, v1, 0x00000005u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x02fbd394u, c0, 0x00000003u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x02fbc724u, c0, 0x00000006u, 0x00000001u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper_03072ec8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ed0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v1 = readGuestU32(0x1046bdd8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03058b60u, v1, 0x00000005u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x02fbd394u, c0, 0x00000004u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x02fbc724u, c0, 0x00000006u, 0x00000001u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper_03073184(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03089a30u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m6 = c0;
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03070ed0u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m5 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x02fbcaf8u, c1, a0, a1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 v3 = readGuestU32(0x1046bdd8u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03058b44u, v3, 0x00000000u);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            m5 = c4;
        }
        m6 = m5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper_03075c38() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10469a30u);
    [[maybe_unused]] u32 m3 = v0;
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02ec812cu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m2 = 0x00000000u;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            m2 = 0x00000001u;
        }
        m3 = c1;
        m4 = m2;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper_03076e94(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10469978u);
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02eb7a70u, v0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    [[maybe_unused]] u32 m4 = m2;
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030731ecu, 0x0000000bu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper_0307844c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03070ed0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    [[maybe_unused]] u32 m3 = 0x00000000u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02fc1a2cu, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
        m3 = c1;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper_030796e0() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03089ab0u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m3 = c0;
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02d386ecu, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m2 = 0x00000000u;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            m2 = 0x00000001u;
        }
        m3 = c1;
        m4 = m2;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper_03079bb8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03079b80u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m6 = 0x00000000u;
    if (static_cast<s32>(c0) != static_cast<s32>(static_cast<u32>(-1))) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x10463798u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x02a2d71cu, v1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 v3 = (c2 ^ c0);
        [[maybe_unused]] u32 v4 = (v3 == 0u ? 32u : static_cast<u32>(__builtin_clz(v3)));
        [[maybe_unused]] u32 v5 = (v4 >> 5);
        m6 = v5;
    }
    return m6;
}

[[maybe_unused]] u32 fwdHelper_0307a120(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03079bb8u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m6 = c0;
    [[maybe_unused]] u32 m7 = 0x00000000u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03079ed4u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m4 = c1;
        [[maybe_unused]] u32 m5 = 0x00000000u;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0307a00cu, a0);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m3 = 0x00000000u;
            if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
                m3 = 0x00000001u;
            }
            m4 = c2;
            m5 = m3;
        }
        m6 = m4;
        m7 = m5;
    }
    [[maybe_unused]] u32 v8 = (m7 & 0x000000ffu);
    return v8;
}

[[maybe_unused]] u32 fwdHelper_0307ddd8(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10469900u);
    [[maybe_unused]] u32 m4 = v0;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02eab368u, v0, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = readGuestU32(0x10469900u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x02eab344u, v2, 0x00000000u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper_0308060c() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10464064u);
    [[maybe_unused]] u32 m3 = v0;
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02dbeeb0u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m2 = 0x00000000u;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            m2 = 0x00000001u;
        }
        m3 = c1;
        m4 = m2;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper_03080658() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10464064u);
    [[maybe_unused]] u32 m3 = v0;
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02dbef38u, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m2 = 0x00000000u;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            m2 = 0x00000001u;
        }
        m3 = c1;
        m4 = m2;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper_030806a4() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10464064u);
    [[maybe_unused]] u32 m3 = v0;
    [[maybe_unused]] u32 m4 = 0x00000000u;
    if (static_cast<s32>(v0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02dbf05cu, v0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m2 = 0x00000000u;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
            m2 = 0x00000001u;
        }
        m3 = c1;
        m4 = m2;
    }
    [[maybe_unused]] u32 v5 = (m4 & 0x000000ffu);
    return v5;
}

[[maybe_unused]] u32 fwdHelper_03088524(u32 a0) {
    if (static_cast<s32>(a0) != static_cast<s32>(static_cast<u32>(-1))) {
        [[maybe_unused]] u32 v0 = readGuestU32(0x105491e4u);
        [[maybe_unused]] u32 v1 = readGuestU32(0x105491e8u);
        if (a0 >= v0) {
            return v1;
        }
        [[maybe_unused]] u32 v2 = (a0 << 3);
        [[maybe_unused]] u32 v3 = (v1 + v2);
        return v3;
    }
    return 0x10549fecu;
}

[[maybe_unused]] u32 fwdHelper_030899d0(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x02de09a4u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m9 = c0;
    [[maybe_unused]] u32 m10 = 0x00000001u;
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x02de0780u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c1;
        [[maybe_unused]] u32 m8 = 0x00000001u;
        if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x02de09e0u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            [[maybe_unused]] u32 m5 = c2;
            [[maybe_unused]] u32 m6 = 0x00000001u;
            if (static_cast<s32>(c2) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
                [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x02de09ecu, c2);
#else
                [[maybe_unused]] const u32 c3 = 0u;
#endif
                [[maybe_unused]] u32 m4 = 0x00000001u;
                if (static_cast<s32>(c3) == static_cast<s32>(0x00000000u)) {
                    m4 = 0x00000000u;
                }
                m5 = c3;
                m6 = m4;
            }
            m7 = m5;
            m8 = m6;
        }
        m9 = m7;
        m10 = m8;
    }
    [[maybe_unused]] u32 v11 = (m10 & 0x000000ffu);
    return v11;
}

[[maybe_unused]] u32 fwdHelper_0308ea48(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (static_cast<s32>(a1) <= static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v0 = (a1 << 2);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e60cu, v0, a2, a3, 0x1025e780u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308ea24u, a0, a1, c1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper_0308f704(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308f5acu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308f5f4u, a0, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_0309900c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03098b7cu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03098f98u, a0, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_0309d4e8(u32 a0, u32 a1) {
    if (a1 > 0x0001u) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 116u);
    return v0;
}

[[maybe_unused]] u32 fwdHelper_030a003c(u32 a0, u32 a1) {
    if (a1 <= 0x0001u) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 116u);
        return v0;
    }
    if (a1 <= 0x0004u) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 200u);
        return v1;
    }
    return 0x00000000u;
}

[[maybe_unused]] f32 fwdHelper_030a3fa0(u32 a0, u32 a1) {
    (void)a0;
    const u32 bits = (a1 > 0x007eu) ? readGuestU32(0x102609f4u) : readGuestU32(0x102609f0u);
    f32 out = 0.0f;
    std::memcpy(&out, &bits, sizeof(out));
    return out;
}

[[maybe_unused]] u32 fwdHelper_030a5fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    [[maybe_unused]] u32 v0 = (a1 & 0xfffffffcu);
    if (v0 > 0x00c8u) {
        [[maybe_unused]] u32 m2 = a0;
        [[maybe_unused]] u32 m3 = a0;
        if (static_cast<s32>(a0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c1 =
                botw::abi::call<u32>(0x030a5b2cu, a0, a2, 0x00000000u, a0, v0, 0x00000001u, a3);
#else
            [[maybe_unused]] const u32 c1 = 0u;
#endif
            m2 = c1;
            m3 = c1;
        }
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030a5dccu, m3, 0x00000000u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        return m3;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_030ac724(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10492390u);
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(0x10492390u, 0x00000001u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb49cu, 0x10492394u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0420ce6cu, 0x1046c8b8u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return 0x10492394u;
}

[[maybe_unused]] u32 fwdHelper_030ac77c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1049240cu);
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(v0) == static_cast<s32>(0x00000000u)) {
        writeGuestU32(0x1049240cu, 0x00000001u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb49cu, 0x104923d0u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0420ce6cu, 0x1046c8c4u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return 0x104923d0u;
}

[[maybe_unused]] u32 fwdHelper_030c758c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c7558u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m11 = 0u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c1ca68u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c1c9d4u, c1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c1c67cu, c2, 0x00000000u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m11 = c3;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c1ca68u, c0);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03c1c9d4u, c4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03c1c6f0u, c5);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        [[maybe_unused]] u32 m10 = c6;
        if (static_cast<s32>(c6) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03c1ca68u, c6);
#else
            [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03c1c9d4u, c7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03c1c67cu, c8, 0x00000000u);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            m10 = c9;
        }
        m11 = m10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper_030c798c(u32 a0) {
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
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03c16e84u, v2);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper_030ca908(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] u32 m8 = 0u;
    [[maybe_unused]] u32 m9 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030ca808u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030ca898u, v1, a4, a5, a6);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m8 = c2;
        m9 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e578u, 0x0000001cu);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 m7 = c3;
        if (static_cast<s32>(c3) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030ca808u, c3);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u32 v5 = static_cast<u32>(c3 + 16u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x030ca898u, v5, a4, a5, a6);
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

[[maybe_unused]] u32 fwdHelper_030dab6c(u32 a0, u32 a1) {
    if (a1 > 0x0001u) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 316u);
    return v0;
}

[[maybe_unused]] u32 fwdHelper_030dd268(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bb49cu, a0);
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

[[maybe_unused]] u32 fwdHelper_03c9367c(u32 a0, u32 a1, u32 a2) {
    if (static_cast<s32>(a0) < static_cast<s32>(a1)) {
        return 0xffffffffu;
    }
    if (static_cast<s32>(a0) < static_cast<s32>(a2)) {
        return 0x00000000u;
    }
    return 0xffffffffu;
}

[[maybe_unused]] u32 fwdHelper_03c9369c(u32 a0, u32 a1, u32 a2) {
    if (a0 < a1) {
        return 0xffffffffu;
    }
    if (a0 < a2) {
        return 0x00000000u;
    }
    return 0xffffffffu;
}

[[maybe_unused]] u32 fwdHelper_03c936bc(u32 a0, u32 a1, u32 a2) {
    if (a0 < a1) {
        return 0xffffffffu;
    }
    if (a0 <= a2) {
        return 0x00000000u;
    }
    return 0xffffffffu;
}

[[maybe_unused]] u32 fwdHelper_03c936dc(u32 a0) {
    if (a0 == 0x0002u) {
        return 0x00000001u;
    }
    if (a0 == 0x0003u) {
        return 0x00000002u;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03caac30(u32 a0, u32 a1) {
    if (static_cast<s32>(a1) < static_cast<s32>(0u)) {
        return 0xffffffffu;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ca9244u, a0, 0x00000001u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (a1 != c0) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03ca9244u, a0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        if (a1 != c1) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ca9244u, a0, 0x00000003u);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            if (a1 != c2) {
                return 0xffffffffu;
            }
            return 0x00000003u;
        }
        return 0x00000002u;
    }
    return 0x00000001u;
}

[[maybe_unused]] u32 fwdHelper_03cad5a8(u32 a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03cad4fcu, a0, a2, a1);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m1 = 0x00000002u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        m1 = 0x00000000u;
    }
    return m1;
}

} // namespace

BOTW_EXPORT(0x03072b04, &fwdHelper_03072b04);
BOTW_EXPORT(0x03072d78, &fwdHelper_03072d78);
BOTW_EXPORT(0x03072de0, &fwdHelper_03072de0);
BOTW_EXPORT(0x03072e54, &fwdHelper_03072e54);
BOTW_EXPORT(0x03072ec8, &fwdHelper_03072ec8);
BOTW_EXPORT(0x03073184, &fwdHelper_03073184);
BOTW_EXPORT(0x03075c38, &fwdHelper_03075c38);
BOTW_EXPORT(0x03076e94, &fwdHelper_03076e94);
BOTW_EXPORT(0x0307844c, &fwdHelper_0307844c);
BOTW_EXPORT(0x030796e0, &fwdHelper_030796e0);
BOTW_EXPORT(0x03079bb8, &fwdHelper_03079bb8);
BOTW_EXPORT(0x0307a120, &fwdHelper_0307a120);
BOTW_EXPORT(0x0307ddd8, &fwdHelper_0307ddd8);
BOTW_EXPORT(0x0308060c, &fwdHelper_0308060c);
BOTW_EXPORT(0x03080658, &fwdHelper_03080658);
BOTW_EXPORT(0x030806a4, &fwdHelper_030806a4);
BOTW_EXPORT(0x03088524, &fwdHelper_03088524);
BOTW_EXPORT(0x030899d0, &fwdHelper_030899d0);
BOTW_EXPORT(0x0308ea48, &fwdHelper_0308ea48);
BOTW_EXPORT(0x0308f704, &fwdHelper_0308f704);
BOTW_EXPORT(0x0309900c, &fwdHelper_0309900c);
BOTW_EXPORT(0x0309d4e8, &fwdHelper_0309d4e8);
BOTW_EXPORT(0x030a003c, &fwdHelper_030a003c);
BOTW_EXPORT(0x030a3fa0, &fwdHelper_030a3fa0);
BOTW_EXPORT(0x030a5fa4, &fwdHelper_030a5fa4);
BOTW_EXPORT(0x030ac724, &fwdHelper_030ac724);
BOTW_EXPORT(0x030ac77c, &fwdHelper_030ac77c);
BOTW_EXPORT(0x030c758c, &fwdHelper_030c758c);
BOTW_EXPORT(0x030c798c, &fwdHelper_030c798c);
BOTW_EXPORT(0x030ca908, &fwdHelper_030ca908);
BOTW_EXPORT(0x030dab6c, &fwdHelper_030dab6c);
BOTW_EXPORT(0x030dd268, &fwdHelper_030dd268);
BOTW_EXPORT(0x03c9367c, &fwdHelper_03c9367c);
BOTW_EXPORT(0x03c9369c, &fwdHelper_03c9369c);
BOTW_EXPORT(0x03c936bc, &fwdHelper_03c936bc);
BOTW_EXPORT(0x03c936dc, &fwdHelper_03c936dc);
BOTW_EXPORT(0x03caac30, &fwdHelper_03caac30);
BOTW_EXPORT(0x03cad5a8, &fwdHelper_03cad5a8);
