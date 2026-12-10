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

[[maybe_unused]] u32 fwdHelper3_039f3a30(u32 a0, u32 a1, u32 a2) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u8* v0 = stackBuf.ptr()->data() + 8u;
    writeU8(stackBuf.ptr()->data() + 8u, static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03998180u, a0, a1, v0, 0x00000128u, a2);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 m7 = 0u;
    [[maybe_unused]] u32 m8 = 0u;
    if (static_cast<s32>(c1) == static_cast<s32>(0u)) {
        m7 = c1;
        m8 = 0x00000000u;
    } else {
        [[maybe_unused]] u32 m3 = c1;
        if (static_cast<s32>(c1) != static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0399e5d8u, c1);
#else
            [[maybe_unused]] const u32 c2 = 0u;
#endif
            writeGuestU32((c1 + 16u), 0x1035426cu);
            m3 = c2;
        }
        [[maybe_unused]] u8* v4 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03998278u, a0, c1, a1, v4, a2);
#else
        [[maybe_unused]] const u32 c5 = 0u;
#endif
        [[maybe_unused]] u32 m6 = c1;
        if (static_cast<s32>(c5) == static_cast<s32>(0x00000000u)) {
            m6 = 0x00000000u;
        }
        m7 = c5;
        m8 = m6;
    }
    return m8;
}

[[maybe_unused]] u32 fwdHelper3_03a33384(u32 a0) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c540d4u, 0x00000024u, 0x00000004u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 m16 = 0u;
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
        [[maybe_unused]] u32 v1 = readGuestU32((a0 + 28u));
        [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 24u);
        [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
        writeU32(stackBuf.ptr()->data() + 8u, v1);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03c0e660u, v2, v3, 0x00000000u);
#else
        [[maybe_unused]] const u32 c4 = 0u;
#endif
        m16 = c4;
    } else {
        [[maybe_unused]] u32 m15 = 0u;
        if (static_cast<s32>(c0) == static_cast<s32>(0u)) {
            [[maybe_unused]] u32 v5 = readGuestU32((a0 + 28u));
            [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 24u);
            [[maybe_unused]] u8* v7 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, v5);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03c0e660u, v6, v7, 0x00000000u);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
            m15 = c8;
        } else {
            [[maybe_unused]] u32 v9 = static_cast<u32>(c0 + 8u);
            writeGuestU32(c0, 0x00000000u);
            writeGuestU32((c0 + 4u), 0x00000000u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x03c4728cu, v9);
#else
            [[maybe_unused]] const u32 c10 = 0u;
#endif
            [[maybe_unused]] u32 v11 = readGuestU32((a0 + 28u));
            [[maybe_unused]] u32 v12 = static_cast<u32>(a0 + 24u);
            [[maybe_unused]] u8* v13 = stackBuf.ptr()->data() + 8u;
            writeU32(stackBuf.ptr()->data() + 8u, v11);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03c0e660u, v12, v13, c0);
#else
            [[maybe_unused]] const u32 c14 = 0u;
#endif
            m15 = c14;
        }
        m16 = m15;
    }
    return m16;
}

[[maybe_unused]] u32 fwdHelper3_03a42588(u32 a0, u32 a1) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    [[maybe_unused]] u32 m20 = a0;
    if (static_cast<s32>(a0) != static_cast<s32>(0u)) {
        [[maybe_unused]] u32 v0 = readGuestU32((a0 + 24u));
        writeGuestU32(a0, 0x1035dddcu);
        [[maybe_unused]] u32 v1 = readGuestU32(0x1046c8b0u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a9eb8u, v1, v0);
#else
        [[maybe_unused]] const u32 c2 = 0u;
#endif
        [[maybe_unused]] u32 m12 = c2;
        if (static_cast<s32>(c2) != static_cast<s32>(0x00000000u)) {
            [[maybe_unused]] u8* v3 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a3e184u, v3, c2);
#else
            [[maybe_unused]] const u32 c4 = 0u;
#endif
            [[maybe_unused]] u8* v5 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03c47fc4u, v5);
#else
            [[maybe_unused]] const u32 c6 = 0u;
#endif
            [[maybe_unused]] u32 v7 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03c52f0cu, v7);
#else
            [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03c47fc4u, 0x00000000u);
#else
            [[maybe_unused]] const u32 c9 = 0u;
#endif
            [[maybe_unused]] u8* v10 = stackBuf.ptr()->data() + 8u;
#if BOTW_GUEST_LAYOUT
            [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x03a3e1d4u, v10, 0x00000002u);
#else
            [[maybe_unused]] const u32 c11 = 0u;
#endif
            m12 = c11;
        }
        [[maybe_unused]] u32 v13 = static_cast<u32>(a0 + 808u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x03a42fa0u, v13, 0x00000002u);
#else
        [[maybe_unused]] const u32 c14 = 0u;
#endif
        [[maybe_unused]] u32 v15 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x03c52f9cu, v15, 0x00000002u);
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

} // namespace

BOTW_EXPORT(0x039f3a30, &fwdHelper3_039f3a30);
BOTW_EXPORT(0x03a33384, &fwdHelper3_03a33384);
BOTW_EXPORT(0x03a42588, &fwdHelper3_03a42588);
