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

[[maybe_unused]] u32 fwdHelper4_03b862e0(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b99200u, a0, a2, 0x0000000du);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b8552cu, a0, a1, a3);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        return c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b86168u, a0, a2, a3);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper4_03b86410(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b99200u, a0, a2, 0x0000000fu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b856c4u, a0, a1, a3);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        return c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b86180u, a0, a2, a3);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper4_03b864a8(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b99200u, a0, a2, 0x00000010u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b85790u, a0, a1, a3);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        return c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b8618cu, a0, a2, a3);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper4_03b86540(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b99200u, a0, a2, 0x00000011u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b8585cu, a0, a1, a3);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        return c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b86198u, a0, a2, a3);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper4_03b865d8(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b99200u, a0, a2, 0x00000012u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    if (static_cast<s32>(c0) == static_cast<s32>(0x00000000u)) {
#if BOTW_GUEST_LAYOUT
        [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b85928u, a0, a1, a3);
#else
        [[maybe_unused]] const u32 c1 = 0u;
#endif
        return c1;
    }
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b861a4u, a0, a2, a3);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 fwdHelper4_03b97c28(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(0x00000020u - a2);
    [[maybe_unused]] u32 v1 = static_cast<u32>(a2 + 32u);
    [[maybe_unused]] u32 v2 = ((a2 & 0x3fu) >= 32u ? 0u : (0x00000000u << (a2 & 0x1fu)));
    [[maybe_unused]] u32 v3 = ((v0 & 0x3fu) >= 32u ? 0u : (0x00000001u >> (v0 & 0x1fu)));
    [[maybe_unused]] u32 v4 = ((v1 & 0x3fu) >= 32u ? 0u : (0x00000001u << (v1 & 0x1fu)));
    [[maybe_unused]] u32 v5 = readGuestU32((a1 + 4u));
    [[maybe_unused]] u32 v6 = (v2 | v3);
    [[maybe_unused]] u32 v7 = ((a2 & 0x3fu) >= 32u ? 0u : (0x00000001u << (a2 & 0x1fu)));
    [[maybe_unused]] u32 v8 = readGuestU32(a1);
    [[maybe_unused]] u32 v9 = (v4 | v6);
    [[maybe_unused]] u32 v10 = (v5 & v7);
    [[maybe_unused]] u32 v11 = (v8 & v9);
    [[maybe_unused]] u32 v12 = (v11 | v10);
    if (static_cast<s32>(v12) == static_cast<s32>(0u)) {
        return 0x00000000u;
    }
    [[maybe_unused]] u32 v13 = static_cast<u32>(a1 + 8u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c14 =
        botw::abi::call<u32>(0x030ac390u, v8, v5, a2, v10, 0x00000001u, v4, v9, v6);
#else
    [[maybe_unused]] const u32 c14 = 0u;
#endif
    [[maybe_unused]] u32 v15 = (c14 << 2);
    [[maybe_unused]] u32 v16 = (v13 + v15);
    [[maybe_unused]] u32 v17 = static_cast<u32>(v16 - 4u);
    return v17;
}

[[maybe_unused]] u32 fwdHelper4_03b9b53c(u32 a0) {
    [[maybe_unused]] u32 v0 = readGuestU32((a0 + 36u));
    [[maybe_unused]] u32 v1 = static_cast<u32>(v0 + 0x00000001u);
    [[maybe_unused]] u32 m2 = v1;
    if (static_cast<s32>(v1) == static_cast<s32>(0u)) {
        m2 = 0x00000001u;
    }
    writeGuestU32((a0 + 36u), m2);
    return v0;
}

} // namespace

BOTW_EXPORT(0x03b862e0, &fwdHelper4_03b862e0);
BOTW_EXPORT(0x03b86410, &fwdHelper4_03b86410);
BOTW_EXPORT(0x03b864a8, &fwdHelper4_03b864a8);
BOTW_EXPORT(0x03b86540, &fwdHelper4_03b86540);
BOTW_EXPORT(0x03b865d8, &fwdHelper4_03b865d8);
BOTW_EXPORT(0x03b97c28, &fwdHelper4_03b97c28);
BOTW_EXPORT(0x03b9b53c, &fwdHelper4_03b9b53c);
