// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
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

[[maybe_unused]] void initStaticBlock_03bab3c4() {
    writeGuestU32(0x10597f64u, 0x00000001u);
    writeGuestU32(0x10597f5cu, 0x00000002u);
    writeGuestU32(0x10597f60u, 0x00000003u);
    writeGuestU32(0x10597f68u, 0x00000004u);
    writeGuestU32(0x10597f6cu, 0x00000005u);
}

[[maybe_unused]] void initStaticBlock_03bb69bc() {
    writeGuestU32(0x10598068u, 0x10263910u);
    writeGuestU32(0x10598064u, 0x103cbea8u);
    writeGuestU32(0x10598070u, 0x10263910u);
    writeGuestU32(0x1059806cu, 0x103cbe94u);
}

[[maybe_unused]] void initStaticBlock_03bc1938() {
    writeGuestU32(0x10598228u, 0x10263910u);
    writeGuestU32(0x10598224u, 0x103cd69cu);
    writeGuestU32(0x10598230u, 0x10263910u);
    writeGuestU32(0x1059822cu, 0x103cd694u);
    writeGuestU32(0x10598234u, 0x103cd6a4u);
    writeGuestU32(0x10598238u, 0x10263910u);
}

[[maybe_unused]] void initStaticBlock_03bc66f0() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x1047f088u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x04348b78u, 0x00000000u, rd0);
#endif
    writeGuestU32(0x1047f088u, 0x00000000u);
}

[[maybe_unused]] void initStaticBlock_03bc672c() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x1047f08cu);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x04348b78u, 0x00000001u, rd0);
#endif
    writeGuestU32(0x1047f08cu, 0x00000000u);
}

} // namespace

BOTW_EXPORT(0x03bab3c4, &initStaticBlock_03bab3c4);
BOTW_EXPORT(0x03bb69bc, &initStaticBlock_03bb69bc);
BOTW_EXPORT(0x03bc1938, &initStaticBlock_03bc1938);
