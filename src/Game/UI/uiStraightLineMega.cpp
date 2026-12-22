#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kCounterInitFlag = 0x10486770u;
constexpr u32 kSharedCounter = 0x10490b54u;
constexpr u32 kDefaultTag = 0x1055890cu;
constexpr u32 kAltTag = 0x105584dcu;
constexpr u32 kStateParamType = 0xcu;
constexpr u32 kPresetModeFlags = 0x008004efu;
constexpr u8 kPresetByteTail = 0xfeu;

constexpr std::array<u8, 79> kPresetFloatPattern = {
    0, 0, 0, 1, 0, 0, 0, 2, 2, 2, 2, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 0, 0,
    1, 1, 0, 0, 2, 0, 1, 0, 1, 0, 1, 0, 2, 0, 0, 1, 1, 0, 0, 1, 2, 1, 1, 0, 1, 1, 1,
    0, 2, 1, 0, 1, 1, 1, 0, 1, 2, 0, 1, 1, 1, 0, 1, 1, 2, 0, 0, 0, 0, 3, 3, 3,
};

struct StateArgPair {
    be<u32> value;
    be<u32> type;
};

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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void writeSafeString(u32 addr, u32 textAddr) {
    writeGuestU32(addr, textAddr);
    writeGuestU32(addr + 4u, kSafeStringVtable);
}

template <std::size_t N>
[[maybe_unused]] inline void writeSafeStringArray(u32 baseAddr, u32 stride,
                                                  const std::array<u32, N>& textAddrs) {
    for (std::size_t i = 0u; i < N; ++i) {
        writeSafeString(baseAddr + static_cast<u32>(i) * stride, textAddrs[i]);
    }
}

[[maybe_unused]] inline void writePresetFloatTable(u32 baseAddr, u32 k0Addr, u32 k1Addr, u32 k2Addr,
                                                   u32 k3Addr) {
    const std::array<u32, 4> values = {
        readGuestU32(k0Addr),
        readGuestU32(k1Addr),
        readGuestU32(k2Addr),
        readGuestU32(k3Addr),
    };
    for (std::size_t i = 0u; i < kPresetFloatPattern.size(); ++i) {
        writeGuestU32(baseAddr + static_cast<u32>(i) * 4u, values[kPresetFloatPattern[i]]);
    }
}

[[maybe_unused]] inline u32 acquireSharedCounterBase() {
    if (readGuestU32(kCounterInitFlag) == 0u) {
        writeGuestU32(kCounterInitFlag, 1u);
        return 0u;
    }
    return readGuestU32(kSharedCounter);
}

[[maybe_unused]] inline void writeStateDescriptor(u32 addr, u32 id, u32 nameAddr, u32 groupNameAddr,
                                                  u32 firstSlotId, u32 tagAddr) {
    writeGuestU32(addr + 0x00u, id);
    writeGuestU32(addr + 0x04u, nameAddr);
    writeGuestU32(addr + 0x08u, groupNameAddr);
    for (u32 slot = 0u; slot < 4u; ++slot) {
        writeGuestU32(addr + 0x0cu + slot * 8u, firstSlotId + slot);
        writeGuestU32(addr + 0x10u + slot * 8u, kStateParamType);
    }
    writeGuestU32(addr + 0x2cu, tagAddr);
}

} // namespace

namespace uking::ui {

void initLayoutPresets03005694() {
    writeSafeString(0x1054496cu, 0x1024dffcu);

    writeGuestU32(0x10544974u, 0u);
    writeGuestU32(0x10544978u, readGuestU32(0x1024dff0u));
    writeGuestU32(0x1054497cu, readGuestU32(0x1024dff4u));
    writeGuestU32(0x10544980u, kPresetModeFlags);
    writeGuestU32(0x10544984u, 0u);
    writeGuestU32(0x10544988u, 0u);
    writeGuestU32(0x1054498cu, 0u);
    writeGuestU8(0x10544990u, 0u);
    writeGuestU8(0x10544991u, kPresetByteTail);
    writePresetFloatTable(0x10544994u, 0x1024df08u, 0x1024de10u, 0x1024dff8u, 0x1024dff4u);

    constexpr std::array<u32, 23> kDescriptorNames = {
        0x1024e144u, 0x1024e160u, 0x1024e01cu, 0x1024e2f4u, 0x1024e318u, 0x1024e33cu,
        0x1024e03cu, 0x1024e17cu, 0x1024e360u, 0x1024e37cu, 0x1024e054u, 0x1024e1a8u,
        0x1024e1d4u, 0x1024e398u, 0x1024e3b8u, 0x1024e078u, 0x1024e094u, 0x1024e1f4u,
        0x1024e3d8u, 0x1024e3fcu, 0x1024e420u, 0x1024e0b0u, 0x1024e444u,
    };

    const u32 baseId = acquireSharedCounterBase();
    for (std::size_t i = 0u; i < kDescriptorNames.size(); ++i) {
        const u32 idx = static_cast<u32>(i);
        writeStateDescriptor(0x10544ad0u + idx * 0x30u, baseId + idx + 1u, kDescriptorNames[i],
                             0x1024dd5cu, 0x9au + idx * 4u, kDefaultTag);
    }
    writeGuestU32(kSharedCounter, baseId + static_cast<u32>(kDescriptorNames.size()));

    constexpr std::array<u32, 18> kExtraCallNames = {
        0x1024e0d4u, 0x1024e218u, 0x1024e244u, 0x1024e0f0u, 0x1024e460u, 0x1024e480u,
        0x1024e4a4u, 0x1024e270u, 0x1024e4c8u, 0x1024e290u, 0x1024e2b0u, 0x1024e10cu,
        0x1024e4e8u, 0x1024e130u, 0x1024e510u, 0x1024e2ccu, 0x1024e528u, 0x1024e54cu,
    };

    botw::GuestLocal<std::array<StateArgPair, 4>> args;
    for (std::size_t i = 0u; i < kExtraCallNames.size(); ++i) {
        const u32 idx = static_cast<u32>(i);
        for (u32 j = 0u; j < 4u; ++j) {
            (*args)[j].value = readGuestU32(0x1024d7f8u + idx * 0x20u + j * 8u);
            (*args)[j].type = kStateParamType;
        }
        callVoid(0x03007570u, guestPtr(0x10544f20u + idx * 0x30u), guestPtr(kDefaultTag),
                 guestPtr(kExtraCallNames[i]), args->data(), args->data() + 1, args->data() + 2,
                 args->data() + 3);
    }
}

void initLayoutPresets02fa240c() {
    constexpr std::array<u32, 9> kSafeStrings = {
        0x1023c85cu, 0x1023c7a8u, 0x1023c6a4u, 0x1023c6acu, 0x1023c6b4u,
        0x1023c6bcu, 0x1023c6c4u, 0x1023c6ccu, 0x1023c6d4u,
    };
    writeSafeStringArray(0x10540e40u, 8u, kSafeStrings);

    writeGuestU32(0x10540e88u, 0u);
    writeGuestU32(0x10540e8cu, readGuestU32(0x1023c694u));
    writeGuestU32(0x10540e90u, readGuestU32(0x1023c698u));
    writeGuestU32(0x10540e94u, kPresetModeFlags);
    writeGuestU8(0x10540e98u, 0u);
    writeGuestU8(0x10540e99u, kPresetByteTail);
    writePresetFloatTable(0x10540e9cu, 0x1023c69cu, 0x1023c590u, 0x1023c6a0u, 0x1023c698u);

    constexpr std::array<u32, 22> kDescriptorNames = {
        0x1023c6dcu, 0x1023c870u, 0x1023c8a4u, 0x1023c8d8u, 0x1023c90cu, 0x1023c7c4u,
        0x1023c7f8u, 0x1023c82cu, 0x1023c940u, 0x1023c970u, 0x1023c9a0u, 0x1023c9d0u,
        0x1023c70cu, 0x1023c73cu, 0x1023ca00u, 0x1023c76cu, 0x1023ca1cu, 0x1023ca48u,
        0x1023ca74u, 0x1023caa0u, 0x1023caccu, 0x1023cae4u,
    };

    const u32 baseId = acquireSharedCounterBase();
    for (std::size_t i = 0u; i < kDescriptorNames.size(); ++i) {
        const u32 idx = static_cast<u32>(i);
        writeStateDescriptor(0x10540fd8u + idx * 0x30u, baseId + idx + 1u, kDescriptorNames[i],
                             0x1023c538u, 0x9au + idx * 4u, kDefaultTag);
    }
    writeGuestU32(kSharedCounter, baseId + static_cast<u32>(kDescriptorNames.size()));

    botw::GuestLocal<std::array<StateArgPair, 4>> args;
    for (u32 j = 0u; j < 4u; ++j) {
        (*args)[j].value = readGuestU32(0x1023c2a0u + j * 8u);
        (*args)[j].type = kStateParamType;
    }
    callVoid(0x02fa39e4u, guestPtr(0x105413f8u), guestPtr(kDefaultTag), guestPtr(0x1023c794u),
             args->data(), args->data() + 1, args->data() + 2, args->data() + 3);
}

void initLayoutPresets02ff7fdc() {
    const u32 defaultScalar = readGuestU32(0x1024add0u);
    writeGuestU32(0x10543e34u, defaultScalar);
    writeGuestU32(0x10543e38u, defaultScalar);
    writeGuestU32(0x10543e3cu, 0u);
    writeGuestU32(0x10543e40u, defaultScalar);
    writeGuestU32(0x10543e44u, readGuestU32(0x1024b01cu));
    writeGuestU32(0x10543e48u, defaultScalar);
    writeGuestU32(0x10543e4cu, kPresetModeFlags);
    writeGuestU8(0x10543e50u, 0u);
    writeGuestU8(0x10543e51u, kPresetByteTail);
    writePresetFloatTable(0x10543e54u, 0x1024adccu, 0x1024add8u, 0x1024afecu, 0x1024add0u);

    writeSafeString(0x10543decu, 0x1024b3ecu);
    writeGuestU32(0x10543df4u, 3u);
    writeGuestU32(0x10543df8u, 0x105441a0u);
    constexpr std::array<u32, 3> kPrimaryTabStrings = {
        0x1024b3fcu,
        0x1024b408u,
        0x1024b414u,
    };
    writeSafeStringArray(0x105441a0u, 8u, kPrimaryTabStrings);

    writeGuestU32(0x10543dfcu, 3u);
    writeGuestU32(0x10543e00u, 0x1046b264u);
    constexpr std::array<u32, 14> kGroupAStrings = {
        0x1024b0e8u, 0x1024b0f8u, 0x1024b108u, 0x1024b118u, 0x1024b420u, 0x1024b25cu, 0x1024b1b0u,
        0x1024b1c4u, 0x1024b1d8u, 0x1024b1ecu, 0x1024b438u, 0x1024b44cu, 0x1024b460u, 0x1024b474u,
    };
    writeSafeStringArray(0x1046b274u, 0xcu, kGroupAStrings);
    callVoid(0x0420ce6cu, guestPtr(0x1046b234u));

    writeGuestU32(0x10543e04u, 0xeu);
    writeGuestU32(0x10543e08u, 0x1046b270u);
    constexpr std::array<u32, 12> kGroupBStrings = {
        0x1024b270u, 0x1024b0a8u, 0x1024b0b0u, 0x1024b0b8u, 0x1024b488u, 0x1024b128u,
        0x1024b498u, 0x1024b27cu, 0x1024b138u, 0x1024b0c0u, 0x1024b0c8u, 0x1024b200u,
    };
    writeSafeStringArray(0x1046b31cu, 0x10u, kGroupBStrings);
    callVoid(0x0420ce6cu, guestPtr(0x1046b240u));

    writeGuestU32(0x10543e0cu, 0xcu);
    writeGuestU32(0x10543e10u, 0x1046b318u);
    constexpr std::array<u32, 11> kGroupCStrings = {
        0x1024b4acu, 0x1024b0a8u, 0x1024b0b0u, 0x1024b0b8u, 0x1024b27cu, 0x1024b288u,
        0x1024b148u, 0x1024b270u, 0x1024b294u, 0x1024b4c0u, 0x1024b0c8u,
    };
    writeSafeStringArray(0x1046b3dcu, 0x10u, kGroupCStrings);
    callVoid(0x0420ce6cu, guestPtr(0x1046b24cu));

    writeGuestU32(0x10543e14u, 0xbu);
    writeGuestU32(0x10543e18u, 0x1046b3d8u);
    writeGuestU32(0x10543e1cu, 0x10u);
    writeGuestU32(0x10543e20u, 0x105441b8u);
    constexpr std::array<u32, 16> kSecondaryStrings = {
        0x1024b158u, 0x1024b020u, 0x1024b024u, 0x1024b028u, 0x1024b02cu, 0x1024b030u,
        0x1024b2acu, 0x1024b2b8u, 0x1024b2c4u, 0x1024b2d0u, 0x1024b2dcu, 0x1024b2e8u,
        0x1024b2f4u, 0x1024b300u, 0x1024b30cu, 0x1024b318u,
    };
    writeSafeStringArray(0x105441b8u, 8u, kSecondaryStrings);

    constexpr std::array<u32, 46> kPairedStrings = {
        0x1024b034u, 0x1024b4d4u, 0x1024b038u, 0x1024b324u, 0x1024b03cu, 0x1024b330u, 0x1024b040u,
        0x1024b4e4u, 0x1024b044u, 0x1024b0d0u, 0x1024b048u, 0x1024b33cu, 0x1024b04cu, 0x1024b348u,
        0x1024b050u, 0x1024b35cu, 0x1024b054u, 0x1024b374u, 0x1024b058u, 0x1024b380u, 0x1024b05cu,
        0x1024b38cu, 0x1024b060u, 0x1024b4f4u, 0x1024b064u, 0x1024b508u, 0x1024b068u, 0x1024b3a4u,
        0x1024b06cu, 0x1024b518u, 0x1024b070u, 0x1024b0d8u, 0x1024b074u, 0x1024b168u, 0x1024b078u,
        0x1024b528u, 0x1024b07cu, 0x1024b53cu, 0x1024b080u, 0x1024b550u, 0x1024b084u, 0x1024b3b0u,
        0x1024b088u, 0x1024b578u, 0x1024b08cu, 0x1024b5a0u,
    };
    writeSafeStringArray(0x10544238u, 8u, kPairedStrings);
    callVoid(0x0420ce6cu, guestPtr(0x1046b258u));

    writeGuestU32(0x10543e24u, 0x17u);
    writeGuestU32(0x10543e28u, 0x10544238u);
    writeGuestU32(0x10543e2cu, 3u);
    writeGuestU32(0x10543e30u, 0x105443b0u);
    writeSafeString(0x105443a8u, 0x1024b090u);
    constexpr std::array<u32, 3> kTrailingTabStrings = {
        0x1024b0e0u,
        0x1024b098u,
        0x1024b0a0u,
    };
    writeSafeStringArray(0x105443b0u, 8u, kTrailingTabStrings);

    const u32 baseId = acquireSharedCounterBase();
    writeStateDescriptor(0x10543f90u, baseId + 1u, 0x1024b5c8u, 0x1024ad7cu, 0x45u, kAltTag);

    constexpr std::array<u32, 10> kDescriptorNames = {
        0x1024b178u, 0x1024b5f0u, 0x1024b60cu, 0x1024b21cu, 0x1024b238u,
        0x1024b3d4u, 0x1024b624u, 0x1024b63cu, 0x1024b188u, 0x1024b198u,
    };
    for (std::size_t i = 0u; i < kDescriptorNames.size(); ++i) {
        const u32 idx = static_cast<u32>(i);
        writeStateDescriptor(0x10543fc0u + idx * 0x30u, baseId + idx + 2u, kDescriptorNames[i],
                             0x1024ad7cu, 0x9au + idx * 4u, kDefaultTag);
    }
    writeGuestU32(kSharedCounter, baseId + static_cast<u32>(kDescriptorNames.size()) + 1u);
}

BOTW_EXPORT(0x03005694, &initLayoutPresets03005694);
BOTW_EXPORT(0x02fa240c, &initLayoutPresets02fa240c);
BOTW_EXPORT(0x02ff7fdc, &initLayoutPresets02ff7fdc);

} // namespace uking::ui
