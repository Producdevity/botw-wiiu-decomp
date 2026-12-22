#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>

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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeAnchorTableEntries(u32 tableAddr, u32 c0Addr, u32 c1Addr,
                                                     u32 c2Addr, u32 trailValAddr) {
    static constexpr std::array<u8, 76> kAnchorPattern = {
        0u, 0u, 0u, 1u, 0u, 0u, 0u, 2u, 2u, 2u, 2u, 1u, 2u, 2u, 2u, 2u, 1u, 1u, 1u,
        1u, 1u, 1u, 1u, 2u, 1u, 0u, 0u, 1u, 1u, 0u, 0u, 2u, 0u, 1u, 0u, 1u, 0u, 1u,
        0u, 2u, 0u, 0u, 1u, 1u, 0u, 0u, 1u, 2u, 1u, 1u, 0u, 1u, 1u, 1u, 0u, 2u, 1u,
        0u, 1u, 1u, 1u, 0u, 1u, 2u, 0u, 1u, 1u, 1u, 0u, 1u, 1u, 2u, 0u, 0u, 0u, 0u,
    };

    const u32 vals[3] = {readGuestU32(c0Addr), readGuestU32(c1Addr), readGuestU32(c2Addr)};
    const u32 trailVal = readGuestU32(trailValAddr);

    for (u32 i = 0u; i < static_cast<u32>(kAnchorPattern.size()); ++i) {
        writeGuestU32(tableAddr + i * 4u, vals[kAnchorPattern[i]]);
    }

    writeGuestU32(tableAddr + 0x130u, trailVal);
    writeGuestU32(tableAddr + 0x134u, trailVal);
    writeGuestU32(tableAddr + 0x138u, trailVal);
}

[[maybe_unused]] inline void initAnchorTableBlock(u32 tableAddr, u32 c0Addr, u32 c1Addr, u32 c2Addr,
                                                  u32 trailValAddr) {
    writeGuestU8(tableAddr - 4u, 0u);
    writeGuestU8(tableAddr - 3u, 0xfeu);
    writeAnchorTableEntries(tableAddr, c0Addr, c1Addr, c2Addr, trailValAddr);
}

[[maybe_unused]] inline void initUntimedAnchorConfig(u32 baseAddr, u32 valA0Addr, u32 valA1Addr,
                                                     u32 c0Addr, u32 c1Addr, u32 c2Addr,
                                                     u32 trailingZeroCount) {
    writeGuestU32(baseAddr + 0x00u, 0u);
    writeGuestU32(baseAddr + 0x04u, readGuestU32(valA0Addr));
    writeGuestU32(baseAddr + 0x08u, readGuestU32(valA1Addr));
    writeGuestU32(baseAddr + 0x0cu, 0x8004efu);
    for (u32 i = 0u; i < trailingZeroCount; ++i) {
        writeGuestU32(baseAddr + 0x10u + i * 4u, 0u);
    }
    const u32 tableAddr = baseAddr + 0x14u + trailingZeroCount * 4u;
    initAnchorTableBlock(tableAddr, c0Addr, c1Addr, c2Addr, valA1Addr);
}

} // namespace

namespace uking::ui {

void initUiLayoutPreset24() {
    initUntimedAnchorConfig(0x1050cbd8u, 0x101b0c48u, 0x101b0c04u, 0x101b0c20u, 0x101b0c08u,
                            0x101b0c28u, 0u);
}

void initUiLayoutPreset25() {
    initUntimedAnchorConfig(0x105238ecu, 0x101e3e04u, 0x101e3e08u, 0x101e3df0u, 0x101e3e0cu,
                            0x101e3e10u, 0u);
}

void initUiLayoutPreset26() {
    initUntimedAnchorConfig(0x1050ca88u, 0x101b0be8u, 0x101b0becu, 0x101b0bb4u, 0x101b0bf0u,
                            0x101b0bf4u, 0u);
}

void initUiLayoutPreset27() {
    initUntimedAnchorConfig(0x1050cd8cu, 0x101b0ee0u, 0x101b0ee4u, 0x101b0ee8u, 0x101b0eecu,
                            0x101b0ef0u, 0u);
}

void initUiLayoutPreset28() {
    initUntimedAnchorConfig(0x1050cf00u, 0x101b0fd8u, 0x101b0fdcu, 0x101b0fe0u, 0x101b0fe4u,
                            0x101b0fe8u, 0u);
}

void initUiLayoutPreset29() {
    initUntimedAnchorConfig(0x1050d060u, 0x101b1054u, 0x101b1058u, 0x101b105cu, 0x101b1060u,
                            0x101b1064u, 0u);
}

void initUiLayoutPreset30() {
    initUntimedAnchorConfig(0x1050d214u, 0x101b1300u, 0x101b1304u, 0x101b1308u, 0x101b130cu,
                            0x101b1310u, 0u);
}

void initUiLayoutPreset31() {
    initUntimedAnchorConfig(0x1050d3acu, 0x101b14dcu, 0x101b14e0u, 0x101b14e4u, 0x101b14e8u,
                            0x101b14ecu, 0u);
}

void initUiLayoutPreset32() {
    initUntimedAnchorConfig(0x1050d54cu, 0x101b15f8u, 0x101b15fcu, 0x101b1600u, 0x101b1604u,
                            0x101b1608u, 0u);
}

void initUiLayoutPreset33() {
    initUntimedAnchorConfig(0x1050d76cu, 0x101b1994u, 0x101b1998u, 0x101b199cu, 0x101b19a0u,
                            0x101b19a4u, 0u);
}

void initUiLayoutPreset34() {
    initUntimedAnchorConfig(0x1050d8bcu, 0x101b19f0u, 0x101b19f4u, 0x101b19f8u, 0x101b19fcu,
                            0x101b1a00u, 0u);
}

void initUiLayoutPreset35() {
    initUntimedAnchorConfig(0x1050f8e8u, 0x101be658u, 0x101be65cu, 0x101be660u, 0x101be664u,
                            0x101be668u, 0u);
}

void initUiLayoutPreset36() {
    initUntimedAnchorConfig(0x105102ecu, 0x101c0418u, 0x101c041cu, 0x101c040cu, 0x101c0420u,
                            0x101c0410u, 0u);
}

void initUiLayoutPreset37() {
    initUntimedAnchorConfig(0x10510460u, 0x101c0560u, 0x101c0564u, 0x101c0568u, 0x101c04f4u,
                            0x101c056cu, 0u);
}

void initUiLayoutPreset38() {
    initUntimedAnchorConfig(0x10510710u, 0x101c0684u, 0x101c0688u, 0x101c0618u, 0x101c061cu,
                            0x101c062cu, 0u);
}

void initUiLayoutPreset39() {
    initUntimedAnchorConfig(0x105133e0u, 0x101c5ed4u, 0x101c5ed8u, 0x101c5edcu, 0x101c5ee0u,
                            0x101c5e20u, 0u);
}

BOTW_EXPORT(0x02b83fcc, &initUiLayoutPreset24);
BOTW_EXPORT(0x02d448a4, &initUiLayoutPreset25);
BOTW_EXPORT(0x02b82d0c, &initUiLayoutPreset26);
BOTW_EXPORT(0x02b86e9c, &initUiLayoutPreset27);
BOTW_EXPORT(0x02b873a4, &initUiLayoutPreset28);
BOTW_EXPORT(0x02b87988, &initUiLayoutPreset29);
BOTW_EXPORT(0x02b89b40, &initUiLayoutPreset30);
BOTW_EXPORT(0x02b8a760, &initUiLayoutPreset31);
BOTW_EXPORT(0x02b8ab80, &initUiLayoutPreset32);
BOTW_EXPORT(0x02b8c9f0, &initUiLayoutPreset33);
BOTW_EXPORT(0x02b8ceb8, &initUiLayoutPreset34);
BOTW_EXPORT(0x02bff734, &initUiLayoutPreset35);
BOTW_EXPORT(0x02c14c48, &initUiLayoutPreset36);
BOTW_EXPORT(0x02c16300, &initUiLayoutPreset37);
BOTW_EXPORT(0x02c19124, &initUiLayoutPreset38);
BOTW_EXPORT(0x02c4c160, &initUiLayoutPreset39);

} // namespace uking::ui
