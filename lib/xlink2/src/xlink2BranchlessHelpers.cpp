// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u32 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }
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

[[maybe_unused]] u32 branchlessFn_03b92430([[maybe_unused]] u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bb14f0u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03ba8858u, c0, a1);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] u32 branchlessFn_03b95700(u8* a0, u32 a1) {
    [[maybe_unused]] const u32 v0 = readU32(a0);
    [[maybe_unused]] const u32 v1 = (v0 | 0x0004u);
    writeU32(a0, v1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b95524u, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] const u32 v3 = readU32(a0);
    [[maybe_unused]] const u32 v4 = (v3 & 0xfffffffbu);
    [[maybe_unused]] const u32 v5 = (v4 & 0xffffffcfu);
    writeU32(a0, v5);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x03b95428u, a0);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    [[maybe_unused]] const u32 v7 = readU32(a0 + 16u);
    writeU32(a0 + 20u, a1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03b9560cu, a0, readU32(a0 + 0x10u), a1);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    return c8;
}

[[maybe_unused]] void branchlessFn_03b96448() {
    [[maybe_unused]] const u32 v0 = readGuestU32(0x1047f03cu);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(v0 + 1u);
    writeGuestU32(0x1047f03cu, v1);
}

[[maybe_unused]] u32 branchlessFn_03b9a84c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b9a3b0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b9a5ccu, a0, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] u32 branchlessFn_03b9fc28(u8* a0, u32 a1, u32 a2) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 24u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b9e8e4u, v0, a1, a2);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b9f188u, a0, a1, a2);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn_03ba3458(u8* a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba3654u, a0, a1, a2);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU32(a0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b99c94u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return 0x00000001u;
}

[[maybe_unused]] void branchlessFn_03ba7030(u8* a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba6af4u, a0, a2);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU32(a0 + 88u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03ba6bacu, v1, a1, a2);
#endif
}

[[maybe_unused]] void branchlessFn_03ba7f90(u32 a0) {
    writeGuestU32(0x1047f054u, a0);
    writeGuestU8(0x1047f058u, static_cast<u8>(0x00000001u));
}

[[maybe_unused]] u32 branchlessFn_03ba88f8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ba9000u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = (c0 * a0);
    return v1;
}

[[maybe_unused]] void branchlessFn_03bb14ac() { writeGuestU32(0x10598020u, 0x103c8a04u); }

[[maybe_unused]] u32 branchlessFn_03bb4f20(u32 a0, u8* a1) {
    [[maybe_unused]] const u32 v0 = readU32(a1);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(v0 + 123u);
    return v1;
}

[[maybe_unused]] u32 branchlessFn_03bb8e94(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 252u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030dead4u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeU8(a0 + 77u, static_cast<u8>(0x00000000u));
    return c1;
}

[[maybe_unused]] void branchlessFn_03bbeb94(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 244u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bbf7d4u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeU32(a0 + 256u, 0x00000000u);
    writeU32(a0 + 264u, 0x00000000u);
    writeU32(a0 + 260u, 0x00000000u);
    writeU32(a0 + 252u, 0x00000000u);
    writeU32(a0 + 248u, 0x00000000u);
}

[[maybe_unused]] u32 branchlessFn_03bc2970(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc28f4u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0 + 20u, 0x00000002u);
    return c0;
}

[[maybe_unused]] u32 branchlessFn_03bc2aac(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc2a30u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0 + 20u, 0x00000004u);
    return c0;
}

[[maybe_unused]] u32 branchlessFn_03bc2b50(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bc2a30u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0 + 20u, 0x00000005u);
    return c0;
}

[[maybe_unused]] void branchlessFn_03bc38e0(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bec2a8u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU8(a0 + 12u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_03bc9f30() {
    writeGuestU32(0x10598248u, 0x10263910u);
    writeGuestU32(0x10598244u, 0x103ce128u);
}

[[maybe_unused]] u32 branchlessFn_03bcbee8(u8* a0, u32 a1) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 40u);
    [[maybe_unused]] const u32 v1 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e808u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] const u32 v3 = readU32(a0 + 36u);
    [[maybe_unused]] const u32 v4 = static_cast<u32>(v3 - 1u);
    writeU32(a0 + 36u, v4);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bcb110u, a0);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn_03bcbfc0(u8* a0, u32 a1) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 60u);
    [[maybe_unused]] const u32 v1 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e808u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] const u32 v3 = readU32(a0 + 56u);
    [[maybe_unused]] const u32 v4 = static_cast<u32>(v3 - 1u);
    writeU32(a0 + 56u, v4);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bcb110u, a0);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn_03bcc098(u8* a0, u32 a1) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 80u);
    [[maybe_unused]] const u32 v1 = (a1 + v0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0308e808u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] const u32 v3 = readU32(a0 + 76u);
    [[maybe_unused]] const u32 v4 = static_cast<u32>(v3 - 1u);
    writeU32(a0 + 76u, v4);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03bcb110u, a0);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn_03bcc170(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03bcbe70u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bcbf30u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bcc008u, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03bcc0e0u, a0);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

} // namespace

BOTW_EXPORT(0x03b92430, &branchlessFn_03b92430);
BOTW_EXPORT(0x03b95700, &branchlessFn_03b95700);
BOTW_EXPORT(0x03b96448, &branchlessFn_03b96448);
BOTW_EXPORT(0x03b9a84c, &branchlessFn_03b9a84c);
BOTW_EXPORT(0x03b9fc28, &branchlessFn_03b9fc28);
BOTW_EXPORT(0x03ba3458, &branchlessFn_03ba3458);
BOTW_EXPORT(0x03ba7030, &branchlessFn_03ba7030);
BOTW_EXPORT(0x03ba7f90, &branchlessFn_03ba7f90);
BOTW_EXPORT(0x03ba88f8, &branchlessFn_03ba88f8);
BOTW_EXPORT(0x03bb14ac, &branchlessFn_03bb14ac);
BOTW_EXPORT(0x03bb4f20, &branchlessFn_03bb4f20);
BOTW_EXPORT(0x03bb8e94, &branchlessFn_03bb8e94);
BOTW_EXPORT(0x03bbeb94, &branchlessFn_03bbeb94);
BOTW_EXPORT(0x03bc2970, &branchlessFn_03bc2970);
BOTW_EXPORT(0x03bc2aac, &branchlessFn_03bc2aac);
BOTW_EXPORT(0x03bc2b50, &branchlessFn_03bc2b50);
BOTW_EXPORT(0x03bc38e0, &branchlessFn_03bc38e0);
BOTW_EXPORT(0x03bc9f30, &branchlessFn_03bc9f30);
BOTW_EXPORT(0x03bcbee8, &branchlessFn_03bcbee8);
BOTW_EXPORT(0x03bcbfc0, &branchlessFn_03bcbfc0);
BOTW_EXPORT(0x03bcc098, &branchlessFn_03bcc098);
BOTW_EXPORT(0x03bcc170, &branchlessFn_03bcc170);
