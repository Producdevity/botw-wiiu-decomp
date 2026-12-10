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

[[maybe_unused]] u32 fwdHelper_03e5e520(u32 a0) {
    [[maybe_unused]] u32 m4 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03f9c210u, v2, 0x00000002u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        m4 = c3;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper_03f434b0(u32 a0) {
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 540u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03eb798cu, a0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper_03f4e7f0(u32 a0) {
    if (a0 < 0x0001u) {
        return 0x00000001u;
    }
    if (a0 != 0x0001u) {
        return 0xffffffffu;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03ff6ce8(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = a0;
    if (static_cast<s32>(a2) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03fff174u, a2);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m1 = c0;
    }
    [[maybe_unused]] u32 v2 = static_cast<u32>(a2 + 64u);
    return v2;
}

[[maybe_unused]] u32 fwdHelper_041cdd30(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = a0;
    [[maybe_unused]] u32 m2 = a2;
    if (static_cast<s32>(a2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f787e0u, a1, a2);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m1 = c0;
        m2 = c0;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9b7e8u, v3, m2, a1);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper_0420166c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f79c34u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    [[maybe_unused]] u32 m3 = 0x00000001u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f79c34u, a0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
        m3 = c1;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper_04217964(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m0 = a1;
    if (static_cast<s32>(a1) == static_cast<s32>(0u)) {
        m0 = 0x00000001u;
    }
    [[maybe_unused]] u32 v1 = static_cast<u32>(m0 + 3u);
    [[maybe_unused]] u32 v2 = (v1 & 0xfffffffcu);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04217de8u, a0);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 m9 = 0u;
    [[maybe_unused]] u32 m10 = 0u;
    if (static_cast<s32>(a2) < static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v4 = (0u - a2);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x042178e0u, a0, v2, v4);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x04217decu, a0);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m9 = c6;
        m10 = c5;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x0421784cu, a0, v2);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x04217decu, a0);
#else
        [[maybe_unused]] const u32 c8 = 0u;
#endif
        m9 = c8;
        m10 = c7;
    }
    return m10;
}

[[maybe_unused]] u32 fwdHelper_04217bcc(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x04217b04u, 0x105caf38u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = 0x105caf38u;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = static_cast<u32>(c0 + 24u);
        m2 = v1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_0423d678(u32 a0) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 52u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03f9c210u, v2, 0x00000002u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03f9c210u, v4, 0x00000002u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03f9c210u, a0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper_0423d708(u32 a0) {
    [[maybe_unused]] u32 m7 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 52u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03f9c210u, v2, 0x00000002u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03f9c210u, v4, 0x00000002u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03f9c210u, a0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c6 = 0u;
#endif
        m7 = c6;
    }
    return m7;
}

[[maybe_unused]] u32 fwdHelper_0423d798(u32 a0) {
    [[maybe_unused]] u32 m11 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 96u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 84u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03f9c210u, v2, 0x00000002u);
#else
        [[maybe_unused]] const u32 c3 = 0u;
#endif
        [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 72u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03f9c210u, v4, 0x00000002u);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 16u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03f9c210u, v6, 0x00000002u);
#else
        [[maybe_unused]] const u32 c7 = 0u;
#endif
        [[maybe_unused]] u32 v8 = static_cast<u32>(a0 + 8u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03f9c210u, v8, 0x00000002u);
#else
        [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03f9c210u, a0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c10 = 0u;
#endif
        m11 = c10;
    }
    return m11;
}

[[maybe_unused]] u32 fwdHelper_04240920(u32 a0) {
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03f9c210u, a0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper_0428cfb0(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 m1 = a0;
    [[maybe_unused]] u32 m2 = a2;
    if (static_cast<s32>(a2) == static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f787e0u, a1, a2);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m1 = c0;
        m2 = c0;
    }
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 12u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03f9b7e8u, v3, m2, a1);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 fwdHelper_04342ba0(u32 a0) {
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03f9c210u, a0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

[[maybe_unused]] u32 fwdHelper_04343b10(u32 a0) {
    [[maybe_unused]] u32 m3 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f9c210u, v0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03f9c210u, a0, 0x00000002u);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        m3 = c2;
    }
    return m3;
}

} // namespace

BOTW_EXPORT(0x03e5e520, &fwdHelper_03e5e520);
BOTW_EXPORT(0x03f434b0, &fwdHelper_03f434b0);
BOTW_EXPORT(0x03f4e7f0, &fwdHelper_03f4e7f0);
BOTW_EXPORT(0x03ff6ce8, &fwdHelper_03ff6ce8);
BOTW_EXPORT(0x041cdd30, &fwdHelper_041cdd30);
BOTW_EXPORT(0x0420166c, &fwdHelper_0420166c);
BOTW_EXPORT(0x04217964, &fwdHelper_04217964);
BOTW_EXPORT(0x04217bcc, &fwdHelper_04217bcc);
BOTW_EXPORT(0x0423d678, &fwdHelper_0423d678);
BOTW_EXPORT(0x0423d708, &fwdHelper_0423d708);
BOTW_EXPORT(0x0423d798, &fwdHelper_0423d798);
BOTW_EXPORT(0x04240920, &fwdHelper_04240920);
BOTW_EXPORT(0x0428cfb0, &fwdHelper_0428cfb0);
BOTW_EXPORT(0x04342ba0, &fwdHelper_04342ba0);
BOTW_EXPORT(0x04343b10, &fwdHelper_04343b10);
