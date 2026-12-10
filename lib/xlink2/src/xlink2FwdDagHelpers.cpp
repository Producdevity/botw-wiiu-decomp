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
[[maybe_unused]] u32 fwdHelper_03b84bec(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b84bbcu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m3 = 0u;
    [[maybe_unused]] u32 m4 = 0u;
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        m3 = c0;
        m4 = 0x00000000u;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b84908u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m2 = c0;
        if (static_cast<s32>(c1) == static_cast<s32>(0x00000000u)) {
            m2 = 0x00000000u;
        }
        m3 = c1;
        m4 = m2;
    }
    return m4;
}

[[maybe_unused]] u32 fwdHelper_03b86378(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b99200u, a0, a2, 0x0000000eu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b855f8u, a0, a1, a3);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        return c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b86174u, a0, a2, a3);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper_03b878c4(u32 a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000028u, a2, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b8679cu, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_03b88708(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba0b74u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d0u, a1);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_03b90a2c(u32 a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0308e5a0u, 0x00000024u, a2, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m2 = c0;
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b93cc4u, c0);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_03b9448c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 m2 = a0;
    if (static_cast<s32>(a1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba2300u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e6d0u, a1);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        m2 = c1;
    }
    return m2;
}

[[maybe_unused]] u32 fwdHelper_03b99360(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b9927cu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v1 = readGuestU32(0x103c6970u);
        return c0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b98990u, a0, c0, a3);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper_03bb0110(u32 a0) {
    [[maybe_unused]] u32 m4 = 0u;
    [[maybe_unused]] u32 m5 = 0u;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 =
            botw::abi::call<u32>(0x0420cbd8u, a0, 0x00000002u, 0x00000018u, 0x03bb00c0u);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
        m4 = c0;
        m5 = a0;
    } else {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0308e578u, 0x00000030u);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 =
                botw::abi::call<u32>(0x0420cbd8u, c1, 0x00000002u, 0x00000018u, 0x03bb00c0u);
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

[[maybe_unused]] u32 fwdHelper_03bc0450(u32 a0, u32 a1) {
    if (static_cast<s32>(a0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
    if (static_cast<s32>(a1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bbe708u, a0);
#else
        [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bbe708u, a1);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        [[maybe_unused]] u32 v2 = (c0 - c1);
        return v2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03bc330c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bb14d8u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        return 0x00000000u;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bbffb8u, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    if (static_cast<s32>(c1) != static_cast<s32>(0u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bc31a0u, a0, c1);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        return c2;
    }
    return 0x00000000u;
}

[[maybe_unused]] u32 fwdHelper_03bc43c8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc40e4u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        return c0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc42c0u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] u32 fwdHelper_03bc442c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc40e4u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        return c0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc4300u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] u32 fwdHelper_03bc4518(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc4198u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        return c0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc42c0u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] u32 fwdHelper_03bc457c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc4198u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) != static_cast<s32>(0x00000000u)) {
        return c0;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bc4300u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

} // namespace

BOTW_EXPORT(0x03b84bec, &fwdHelper_03b84bec);
BOTW_EXPORT(0x03b86378, &fwdHelper_03b86378);
BOTW_EXPORT(0x03b878c4, &fwdHelper_03b878c4);
BOTW_EXPORT(0x03b88708, &fwdHelper_03b88708);
BOTW_EXPORT(0x03b90a2c, &fwdHelper_03b90a2c);
BOTW_EXPORT(0x03b9448c, &fwdHelper_03b9448c);
BOTW_EXPORT(0x03b99360, &fwdHelper_03b99360);
BOTW_EXPORT(0x03bb0110, &fwdHelper_03bb0110);
BOTW_EXPORT(0x03bc0450, &fwdHelper_03bc0450);
BOTW_EXPORT(0x03bc330c, &fwdHelper_03bc330c);
BOTW_EXPORT(0x03bc43c8, &fwdHelper_03bc43c8);
BOTW_EXPORT(0x03bc442c, &fwdHelper_03bc442c);
BOTW_EXPORT(0x03bc4518, &fwdHelper_03bc4518);
BOTW_EXPORT(0x03bc457c, &fwdHelper_03bc457c);
