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

[[maybe_unused]] u32 branchlessFn2_039a98dc(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 16576u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a24bbcu, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 4672u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x039ddb98u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] void branchlessFn2_039bc914(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 48u);
}

[[maybe_unused]] void branchlessFn2_039bc934(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 32u);
}

[[maybe_unused]] u32 branchlessFn2_039d3b7c(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 1024u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03acdde8u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 1104u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03acdde8u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_03a068a8(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c078cu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 3000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030c44ccu, v1, a1, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn2_03a12464(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 124u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0309f8ccu, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 208u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0309f8ccu, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_03a1af94(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 4u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 =
        botw::abi::call<u32>(0x0308eaccu, v0, 0x00000080u, a1, 0x00000004u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 =
        botw::abi::call<u32>(0x03a1bd38u, a0, 0x00000000u, 0x00000002u, a2);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

} // namespace

BOTW_EXPORT(0x039a98dc, &branchlessFn2_039a98dc);
BOTW_EXPORT(0x039bc914, &branchlessFn2_039bc914);
BOTW_EXPORT(0x039bc934, &branchlessFn2_039bc934);
BOTW_EXPORT(0x039d3b7c, &branchlessFn2_039d3b7c);
BOTW_EXPORT(0x03a068a8, &branchlessFn2_03a068a8);
BOTW_EXPORT(0x03a12464, &branchlessFn2_03a12464);
BOTW_EXPORT(0x03a1af94, &branchlessFn2_03a1af94);
