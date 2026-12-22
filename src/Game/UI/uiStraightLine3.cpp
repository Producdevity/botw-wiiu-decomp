#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <utility>

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<s32>>(addr);
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline void writeGuestS32(u32 addr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<s32>>(addr) = val;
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

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline void initTimedAnchorConfig(u32 baseAddr, u32 valA0Addr, u32 valA1Addr,
                                                   u32 c0Addr, u32 c1Addr, u32 c2Addr,
                                                   u32 trailingZeroCount) {
    const u64 tickVal = callU64(0x040050a8u);
    writeGuestU32(baseAddr + 0x00u, static_cast<u32>(tickVal >> 32));
    writeGuestU32(baseAddr + 0x04u, static_cast<u32>(tickVal & 0xffffffffu));
    writeGuestU32(baseAddr + 0x08u, 0u);
    writeGuestU32(baseAddr + 0x0cu, 0u);
    writeGuestU32(baseAddr + 0x10u, 0u);
    writeGuestU32(baseAddr + 0x14u, readGuestU32(valA0Addr));
    writeGuestU32(baseAddr + 0x18u, readGuestU32(valA1Addr));
    writeGuestU32(baseAddr + 0x1cu, 0x8004efu);
    for (u32 i = 0u; i < trailingZeroCount; ++i) {
        writeGuestU32(baseAddr + 0x20u + i * 4u, 0u);
    }
    const u32 tableAddr = baseAddr + 0x24u + trailingZeroCount * 4u;
    initAnchorTableBlock(tableAddr, c0Addr, c1Addr, c2Addr, valA1Addr);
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

void initUiLayoutPreset11() {
    initTimedAnchorConfig(0x105253d8u, 0x101e85dcu, 0x101e85e0u, 0x101e7e64u, 0x101e8064u,
                          0x101e8038u, 4u);
}

void initUiLayoutPreset12() {
    writeGuestU32(0x10525938u, 0x101e89d4u);
    writeGuestU32(0x1052593cu, 0x10263910u);
    initTimedAnchorConfig(0x10525940u, 0x101e89c0u, 0x101e89c4u, 0x101e89c8u, 0x101e89ccu,
                          0x101e89d0u, 0u);
}

void initUiLayoutPreset13() {
    initUntimedAnchorConfig(0x10523b8cu, 0x101e4214u, 0x101e4218u, 0x101e421cu, 0x101e4220u,
                            0x101e4224u, 0u);

    static constexpr std::array<u32, 12> kExtraAddrs = {
        0x101e4228u, 0x101e422cu, 0x101e4230u, 0x101e4228u, 0x101e4220u, 0x101e4230u,
        0x101e421cu, 0x101e4224u, 0x101e421cu, 0x101e4228u, 0x101e422cu, 0x101e4230u,
    };
    for (u32 i = 0u; i < static_cast<u32>(kExtraAddrs.size()); ++i) {
        writeGuestU32(0x10523cdcu + i * 4u, readGuestU32(kExtraAddrs[i]));
    }
}

void initUiLayoutPreset14() {
    initTimedAnchorConfig(0x10512f90u, 0x101c45ecu, 0x101c45f0u, 0x101c4444u, 0x101c45f4u,
                          0x101c45f8u, 0u);
}

void initUiLayoutPreset15() {
    initTimedAnchorConfig(0x1050ff00u, 0x101c01a8u, 0x101c0164u, 0x101c0158u, 0x101c015cu,
                          0x101c016cu, 0u);
}

void initUiLayoutPreset16() {
    writeGuestU32(0x10525aa0u, 0u);
    writeGuestU32(0x10525aa4u, readGuestU32(0x101e8a4cu));
    writeGuestU32(0x10525aa8u, readGuestU32(0x101e8a50u));
    writeGuestU32(0x10525aacu, 0x8004efu);
    writeAnchorTableEntries(0x10525ab0u, 0x101e8a54u, 0x101e8a58u, 0x101e8a5cu, 0x101e8a50u);

    static constexpr std::array<u32, 4> kSubNames = {
        0x101e8a60u,
        0x101e8a6cu,
        0x101e8a78u,
        0x101e8a8cu,
    };
    for (u32 i = 0u; i < static_cast<u32>(kSubNames.size()); ++i) {
        writeGuestU32(0x10525becu + i * 8u, kSubNames[i]);
        writeGuestU32(0x10525bf0u + i * 8u, 0x10263910u);
    }
}

void initUiLayoutPreset17() {
    initTimedAnchorConfig(0x10513700u, 0x101c6d00u, 0x101c6d04u, 0x101c6d08u, 0x101c6d0cu,
                          0x101c6d10u, 0u);
}

void initUiLayoutPreset18() {
    initUntimedAnchorConfig(0x1050f444u, 0x101bc57cu, 0x101bc580u, 0x101bc448u, 0x101bc44cu,
                            0x101bc454u, 4u);
}

void initUiLayoutPreset19() {
    initUntimedAnchorConfig(0x10523d0cu, 0x101e4310u, 0x101e4314u, 0x101e4318u, 0x101e431cu,
                            0x101e4320u, 0u);

    static constexpr std::array<u32, 4> kExtraAddrs = {
        0x101e431cu,
        0x101e4324u,
        0x101e4328u,
        0x101e4320u,
    };
    for (u32 i = 0u; i < static_cast<u32>(kExtraAddrs.size()); ++i) {
        writeGuestU32(0x10523e5cu + i * 4u, readGuestU32(kExtraAddrs[i]));
    }
}

void initUiLayoutPreset20() {
    for (u32 i = 0u; i < 5u; ++i) {
        writeGuestU32(0x105105b0u + i * 4u, 0u);
    }
    writeGuestU32(0x105105c4u, readGuestU32(0x101c060cu));
    writeGuestU32(0x105105c8u, readGuestU32(0x101c0610u));
    writeGuestU32(0x105105ccu, 0x8004efu);
    initAnchorTableBlock(0x105105d4u, 0x101c05b8u, 0x101c05bcu, 0x101c05c0u, 0x101c0610u);
}

void initUiLayoutPreset21() {
    initUntimedAnchorConfig(0x10524938u, 0x101e73ecu, 0x101e7318u, 0x101e72e4u, 0x101e72fcu,
                            0x101e72e8u, 4u);
}

void initUiLayoutPreset22() {
    initUntimedAnchorConfig(0x10524fd8u, 0x101e7a88u, 0x101e7a8cu, 0x101e7a90u, 0x101e7a94u,
                            0x101e7a98u, 4u);
}

void initUiLayoutPreset23() {
    static constexpr std::array<u32, 9> kValueAddrs = {
        0x10229dc8u, 0x10229dc4u, 0x10229da8u, 0x10229da8u, 0x10229da8u,
        0x10229e0cu, 0x10229e0cu, 0x10229dacu, 0x10229dacu,
    };
    for (u32 i = 0u; i < static_cast<u32>(kValueAddrs.size()); ++i) {
        writeGuestU32(0x10469cd8u + i * 8u, readGuestU32(kValueAddrs[i]));
    }

    writeGuestU32(0x10530c24u, 9u);
    writeGuestU32(0x10530c28u, 0x10469cd4u);
    writeGuestU32(0x10530c2cu, 0u);
    writeGuestU32(0x10530c30u, readGuestU32(0x10229e04u));
    writeGuestU32(0x10530c34u, readGuestU32(0x10229e08u));
    writeGuestU32(0x10530c38u, 0x8004efu);

    if (readGuestS32(0x10486770u) == 0) {
        writeGuestS32(0x10490b54u, 0);
        writeGuestS32(0x10486770u, 1);
    }
    const s32 baseIndex = readGuestS32(0x10490b54u);

    struct EntryDesc {
        u32 titleAddr;
        u32 keys[4];
    };
    static constexpr std::array<EntryDesc, 2> kEntries = {{
        {0x10229e10u, {0x69u, 0x6au, 0x6bu, 0x6cu}},
        {0x10229e20u, {0x6du, 0x6eu, 0x6fu, 0x70u}},
    }};

    for (u32 i = 0u; i < static_cast<u32>(kEntries.size()); ++i) {
        const u32 entryAddr = 0x10530c3cu + i * 0x30u;
        writeGuestS32(entryAddr + 0x00u, baseIndex + static_cast<s32>(i + 1u));
        writeGuestU32(entryAddr + 0x04u, kEntries[i].titleAddr);
        writeGuestU32(entryAddr + 0x08u, 0x10229d04u);
        for (u32 k = 0u; k < 4u; ++k) {
            writeGuestU32(entryAddr + 0x0cu + k * 8u, kEntries[i].keys[k]);
            writeGuestU32(entryAddr + 0x10u + k * 8u, 0x10u);
        }
        writeGuestU32(entryAddr + 0x2cu, 0x1055890cu);
    }
    writeGuestS32(0x10490b54u, baseIndex + 2);
}

BOTW_EXPORT(0x02d9ed94, &initUiLayoutPreset11);
BOTW_EXPORT(0x02da62f0, &initUiLayoutPreset12);
BOTW_EXPORT(0x02d46288, &initUiLayoutPreset13);
BOTW_EXPORT(0x02c42088, &initUiLayoutPreset14);
BOTW_EXPORT(0x02c10d0c, &initUiLayoutPreset15);
BOTW_EXPORT(0x02da6614, &initUiLayoutPreset16);
BOTW_EXPORT(0x02c57550, &initUiLayoutPreset17);
BOTW_EXPORT(0x02bf2738, &initUiLayoutPreset18);
BOTW_EXPORT(0x02d46658, &initUiLayoutPreset19);
BOTW_EXPORT(0x02c17a3c, &initUiLayoutPreset20);
BOTW_EXPORT(0x02d896d8, &initUiLayoutPreset21);
BOTW_EXPORT(0x02d92ebc, &initUiLayoutPreset22);
BOTW_EXPORT(0x02f33aa8, &initUiLayoutPreset23);

} // namespace uking::ui
