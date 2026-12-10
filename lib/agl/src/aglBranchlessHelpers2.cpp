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

[[maybe_unused]] void branchlessFn2_03a64044() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10360d98u);
    writeGuestU32(0x105963d4u, v0);
}

[[maybe_unused]] u32 branchlessFn2_03a8a514(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 1580u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030bb668u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 452u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0308e9e8u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x030bb69cu, v0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 branchlessFn2_03a9d638(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03abc33cu, a0, 0x00000000u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a9d594u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn2_03aa5f18(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03aa56a4u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03aa5e34u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03abc33cu, a0, 0x00000000u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    return c4;
}

[[maybe_unused]] u32 branchlessFn2_03adb0e0(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ad8a90u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03ad8ee0u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03ad92f8u, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ad99a0u, a0);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03ad9f9cu, a0, 0x00000020u, a1);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 =
        botw::abi::call<u32>(0x03ada138u, a0, 0x00000020u, 0x00000010u, a1);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 =
        botw::abi::call<u32>(0x03ada2ecu, a0, 0x00000020u, 0x00000010u, a1);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 =
        botw::abi::call<u32>(0x03ada4a0u, a0, 0x00000020u, 0x00000010u, a1);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 =
        botw::abi::call<u32>(0x03ada794u, a0, 0x00000020u, 0x00000008u, 0x00000008u, a1);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 =
        botw::abi::call<u32>(0x03adaaacu, a0, 0x00000020u, 0x00000010u, a1);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    [[maybe_unused]] u32 v10 = readGuestU32(0x1036cd24u);
    [[maybe_unused]] u32 v11 = readGuestU32(0x1036cd28u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x03adada0u, a0, 0x00000020u, 0x00000020u,
                                                          a1, 0x00000000u, 0x00000001u);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
    return c12;
}

[[maybe_unused]] u32 branchlessFn2_03ae4124(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 1276u);
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 16u);
    [[maybe_unused]] u32 v2 = readGuestU32(0x1047ebc0u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a8431cu, v0, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 v4 = static_cast<u32>(v2 + 104u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 =
        botw::abi::call<u32>(0x03a84518u, v0, 0x00000000u, v4, 0x00000000u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03a8458cu, v0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    [[maybe_unused]] u32 v7 = static_cast<u32>(v1 + 180u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03a8431cu, v7, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    [[maybe_unused]] u32 v9 = static_cast<u32>(v2 + 1096u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 =
        botw::abi::call<u32>(0x03a84518u, v7, 0x00000000u, v9, 0x00000000u);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
    [[maybe_unused]] u32 v11 = static_cast<u32>(v2 + 1096u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c12 =
        botw::abi::call<u32>(0x03a84518u, v7, 0x00000001u, v11, 0x00000001u);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x03a8458cu, v7);
#else
    [[maybe_unused]] const u32 c13 = 0u;
#endif
    [[maybe_unused]] u32 v14 = static_cast<u32>(v1 + 360u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x03a8431cu, v14, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c15 = 0u;
#endif
    [[maybe_unused]] u32 v16 = static_cast<u32>(v2 + 6420u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c17 =
        botw::abi::call<u32>(0x03a84518u, v14, 0x00000000u, v16, 0x00000000u);
#else
    [[maybe_unused]] const u32 c17 = 0u;
#endif
    [[maybe_unused]] u32 v18 = static_cast<u32>(v2 + 6420u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c19 =
        botw::abi::call<u32>(0x03a84518u, v14, 0x00000001u, v18, 0x00000001u);
#else
    [[maybe_unused]] const u32 c19 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x03a8458cu, v14);
#else
    [[maybe_unused]] const u32 c20 = 0u;
#endif
    [[maybe_unused]] u32 v21 = static_cast<u32>(v1 + 540u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c22 = botw::abi::call<u32>(0x03a8431cu, v21, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c22 = 0u;
#endif
    [[maybe_unused]] u32 v23 = static_cast<u32>(v2 + 4948u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c24 =
        botw::abi::call<u32>(0x03a84518u, v21, 0x00000000u, v23, 0x00000000u);
#else
    [[maybe_unused]] const u32 c24 = 0u;
#endif
    [[maybe_unused]] u32 v25 = static_cast<u32>(v2 + 4948u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c26 =
        botw::abi::call<u32>(0x03a84518u, v21, 0x00000001u, v25, 0x00000001u);
#else
    [[maybe_unused]] const u32 c26 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c27 = botw::abi::call<u32>(0x03a8458cu, v21);
#else
    [[maybe_unused]] const u32 c27 = 0u;
#endif
    [[maybe_unused]] u32 v28 = static_cast<u32>(v1 + 720u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c29 = botw::abi::call<u32>(0x03a8431cu, v28, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c29 = 0u;
#endif
    [[maybe_unused]] u32 v30 = static_cast<u32>(v2 + 5684u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c31 =
        botw::abi::call<u32>(0x03a84518u, v28, 0x00000000u, v30, 0x00000000u);
#else
    [[maybe_unused]] const u32 c31 = 0u;
#endif
    [[maybe_unused]] u32 v32 = static_cast<u32>(v2 + 5684u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c33 =
        botw::abi::call<u32>(0x03a84518u, v28, 0x00000001u, v32, 0x00000001u);
#else
    [[maybe_unused]] const u32 c33 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c34 = botw::abi::call<u32>(0x03a8458cu, v28);
#else
    [[maybe_unused]] const u32 c34 = 0u;
#endif
    [[maybe_unused]] u32 v35 = static_cast<u32>(v1 + 1080u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c36 = botw::abi::call<u32>(0x03a8431cu, v35, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c36 = 0u;
#endif
    [[maybe_unused]] u32 v37 = static_cast<u32>(v2 + 3200u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c38 =
        botw::abi::call<u32>(0x03a84518u, v35, 0x00000000u, v37, 0x00000000u);
#else
    [[maybe_unused]] const u32 c38 = 0u;
#endif
    [[maybe_unused]] u32 v39 = static_cast<u32>(v2 + 3200u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c40 =
        botw::abi::call<u32>(0x03a84518u, v35, 0x00000001u, v39, 0x00000001u);
#else
    [[maybe_unused]] const u32 c40 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c41 = botw::abi::call<u32>(0x03a8458cu, v35);
#else
    [[maybe_unused]] const u32 c41 = 0u;
#endif
    [[maybe_unused]] u32 v42 = static_cast<u32>(v1 + 1440u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c43 = botw::abi::call<u32>(0x03a8431cu, v42, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c43 = 0u;
#endif
    [[maybe_unused]] u32 v44 = static_cast<u32>(v2 + 600u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c45 =
        botw::abi::call<u32>(0x03a84518u, v42, 0x00000000u, v44, 0x00000000u);
#else
    [[maybe_unused]] const u32 c45 = 0u;
#endif
    [[maybe_unused]] u32 v46 = static_cast<u32>(v2 + 600u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c47 =
        botw::abi::call<u32>(0x03a84518u, v42, 0x00000001u, v46, 0x00000002u);
#else
    [[maybe_unused]] const u32 c47 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c48 = botw::abi::call<u32>(0x03a8458cu, v42);
#else
    [[maybe_unused]] const u32 c48 = 0u;
#endif
    [[maybe_unused]] u32 v49 = static_cast<u32>(v1 + 1620u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c50 = botw::abi::call<u32>(0x03a8431cu, v49, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c50 = 0u;
#endif
    [[maybe_unused]] u32 v51 = static_cast<u32>(v2 + 2284u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c52 =
        botw::abi::call<u32>(0x03a84518u, v49, 0x00000000u, v51, 0x00000000u);
#else
    [[maybe_unused]] const u32 c52 = 0u;
#endif
    [[maybe_unused]] u32 v53 = static_cast<u32>(v2 + 2284u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c54 =
        botw::abi::call<u32>(0x03a84518u, v49, 0x00000001u, v53, 0x00000002u);
#else
    [[maybe_unused]] const u32 c54 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c55 = botw::abi::call<u32>(0x03a8458cu, v49);
#else
    [[maybe_unused]] const u32 c55 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c56 = botw::abi::call<u32>(0x03a8431cu, v1, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c56 = 0u;
#endif
    [[maybe_unused]] u32 v57 = static_cast<u32>(v2 + 1096u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c58 =
        botw::abi::call<u32>(0x03a84518u, v1, 0x00000000u, v57, 0x00000000u);
#else
    [[maybe_unused]] const u32 c58 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c59 = botw::abi::call<u32>(0x03a8458cu, v1);
#else
    [[maybe_unused]] const u32 c59 = 0u;
#endif
    [[maybe_unused]] u32 v60 = static_cast<u32>(v1 + 900u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c61 = botw::abi::call<u32>(0x03a8431cu, v60, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c61 = 0u;
#endif
    [[maybe_unused]] u32 v62 = static_cast<u32>(v2 + 3200u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c63 =
        botw::abi::call<u32>(0x03a84518u, v60, 0x00000000u, v62, 0x00000000u);
#else
    [[maybe_unused]] const u32 c63 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c64 = botw::abi::call<u32>(0x03a8458cu, v60);
#else
    [[maybe_unused]] const u32 c64 = 0u;
#endif
    [[maybe_unused]] u32 v65 = static_cast<u32>(v1 + 1800u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c66 = botw::abi::call<u32>(0x03a8431cu, v65, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c66 = 0u;
#endif
    [[maybe_unused]] u32 v67 = static_cast<u32>(v2 + 1592u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c68 =
        botw::abi::call<u32>(0x03a84518u, v65, 0x00000000u, v67, 0x00000000u);
#else
    [[maybe_unused]] const u32 c68 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c69 = botw::abi::call<u32>(0x03a8458cu, v65);
#else
    [[maybe_unused]] const u32 c69 = 0u;
#endif
    [[maybe_unused]] u32 v70 = static_cast<u32>(v1 + 1980u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c71 = botw::abi::call<u32>(0x03a8431cu, v70, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c71 = 0u;
#endif
    [[maybe_unused]] u32 v72 = static_cast<u32>(v2 + 1592u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c73 =
        botw::abi::call<u32>(0x03a84518u, v70, 0x00000000u, v72, 0x00000000u);
#else
    [[maybe_unused]] const u32 c73 = 0u;
#endif
    [[maybe_unused]] u32 v74 = static_cast<u32>(v2 + 1592u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c75 =
        botw::abi::call<u32>(0x03a84518u, v70, 0x00000001u, v74, 0x00000001u);
#else
    [[maybe_unused]] const u32 c75 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c76 = botw::abi::call<u32>(0x03a8458cu, v70);
#else
    [[maybe_unused]] const u32 c76 = 0u;
#endif
    return c76;
}

[[maybe_unused]] u32 branchlessFn2_03af8e70(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a8431cu, v0, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32(0x1047ebc0u);
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 28u);
    [[maybe_unused]] u32 v4 = static_cast<u32>(v2 + 3200u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 =
        botw::abi::call<u32>(0x03a84518u, v3, 0x00000000u, v4, 0x00000000u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a8458cu, v6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    return c7;
}

[[maybe_unused]] u32 branchlessFn2_03af9780(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a8431cu, v0, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32(0x1047ebc0u);
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 32u);
    [[maybe_unused]] u32 v4 = static_cast<u32>(v2 + 6420u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 =
        botw::abi::call<u32>(0x03a84518u, v3, 0x00000000u, v4, 0x00000000u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a8458cu, v6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    return c7;
}

[[maybe_unused]] u32 branchlessFn2_03afb2e8(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a8431cu, v0, 0x00000001u, a1);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = readGuestU32(0x1047ebc0u);
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 28u);
    [[maybe_unused]] u32 v4 = static_cast<u32>(v2 + 1096u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 =
        botw::abi::call<u32>(0x03a84518u, v3, 0x00000000u, v4, 0x00000000u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] u32 v6 = static_cast<u32>(a0 + 28u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03a8458cu, v6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    return c7;
}

[[maybe_unused]] u32 branchlessFn2_03b26d08(u32 a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c6fe5cu, a1, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 48u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c6ff74u, a1, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b26b84u, a0, a2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_03b27000(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c6fe5cu, a1, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 48u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03c6ff74u, a1, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b25ebcu, a0);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_03b36ab4(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a8431cu, a1, 0x00000002u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 8164u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 =
        botw::abi::call<u32>(0x03a84518u, a1, 0x00000000u, v1, 0x00000000u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 8164u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 =
        botw::abi::call<u32>(0x03a84518u, a1, 0x00000001u, v3, 0x00000001u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a8458cu, a1);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn2_03b36b24(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a8431cu, a1, 0x00000002u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 8600u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 =
        botw::abi::call<u32>(0x03a84518u, a1, 0x00000000u, v1, 0x00000000u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 8600u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 =
        botw::abi::call<u32>(0x03a84518u, a1, 0x00000001u, v3, 0x00000001u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a8458cu, a1);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn2_03b36b94(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a8431cu, a1, 0x00000002u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 9036u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 =
        botw::abi::call<u32>(0x03a84518u, a1, 0x00000000u, v1, 0x00000000u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 9036u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 =
        botw::abi::call<u32>(0x03a84518u, a1, 0x00000001u, v3, 0x00000001u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a8458cu, a1);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn2_03b36c04(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a8431cu, a1, 0x00000002u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 9472u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 =
        botw::abi::call<u32>(0x03a84518u, a1, 0x00000000u, v1, 0x00000000u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] u32 v3 = static_cast<u32>(a0 + 9472u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 =
        botw::abi::call<u32>(0x03a84518u, a1, 0x00000001u, v3, 0x00000001u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a8458cu, a1);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn2_03b66e04(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 1172u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b67c3cu, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 1236u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b67c3cu, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 1300u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b67c3cu, v4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn2_03b67300(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 1172u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b67e10u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 1236u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03b67e10u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] u32 v4 = static_cast<u32>(a0 + 1300u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03b67e10u, v4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

} // namespace

BOTW_EXPORT(0x03a64044, &branchlessFn2_03a64044);
BOTW_EXPORT(0x03a8a514, &branchlessFn2_03a8a514);
BOTW_EXPORT(0x03a9d638, &branchlessFn2_03a9d638);
BOTW_EXPORT(0x03aa5f18, &branchlessFn2_03aa5f18);
BOTW_EXPORT(0x03adb0e0, &branchlessFn2_03adb0e0);
BOTW_EXPORT(0x03ae4124, &branchlessFn2_03ae4124);
BOTW_EXPORT(0x03af8e70, &branchlessFn2_03af8e70);
BOTW_EXPORT(0x03af9780, &branchlessFn2_03af9780);
BOTW_EXPORT(0x03afb2e8, &branchlessFn2_03afb2e8);
BOTW_EXPORT(0x03b26d08, &branchlessFn2_03b26d08);
BOTW_EXPORT(0x03b27000, &branchlessFn2_03b27000);
BOTW_EXPORT(0x03b36ab4, &branchlessFn2_03b36ab4);
BOTW_EXPORT(0x03b36b24, &branchlessFn2_03b36b24);
BOTW_EXPORT(0x03b36b94, &branchlessFn2_03b36b94);
BOTW_EXPORT(0x03b36c04, &branchlessFn2_03b36c04);
BOTW_EXPORT(0x03b66e04, &branchlessFn2_03b66e04);
BOTW_EXPORT(0x03b67300, &branchlessFn2_03b67300);
