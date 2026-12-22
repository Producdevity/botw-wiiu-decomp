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

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, args...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

struct UiEntryDesc {
    u32 titleAddr;
    u32 keys[4];
    u32 vtblAddr;
};

[[maybe_unused]] inline s32 nextUiStateBaseIndex() {
    if (readGuestS32(0x10486770u) == 0) {
        writeGuestS32(0x10490b54u, 0);
        writeGuestS32(0x10486770u, 1);
    }
    return readGuestS32(0x10490b54u);
}

[[maybe_unused]] inline void initAnchorTableBlock(u32 tableAddr, u32 c0Addr, u32 c1Addr, u32 c2Addr,
                                                  u32 trailValAddr) {
    static constexpr std::array<u8, 76> kAnchorPattern = {
        0u, 0u, 0u, 1u, 0u, 0u, 0u, 2u, 2u, 2u, 2u, 1u, 2u, 2u, 2u, 2u, 1u, 1u, 1u,
        1u, 1u, 1u, 1u, 2u, 1u, 0u, 0u, 1u, 1u, 0u, 0u, 2u, 0u, 1u, 0u, 1u, 0u, 1u,
        0u, 2u, 0u, 0u, 1u, 1u, 0u, 0u, 1u, 2u, 1u, 1u, 0u, 1u, 1u, 1u, 0u, 2u, 1u,
        0u, 1u, 1u, 1u, 0u, 1u, 2u, 0u, 1u, 1u, 1u, 0u, 1u, 1u, 2u, 0u, 0u, 0u, 0u,
    };

    const u32 vals[3] = {readGuestU32(c0Addr), readGuestU32(c1Addr), readGuestU32(c2Addr)};
    const u32 trailVal = readGuestU32(trailValAddr);

    writeGuestU8(tableAddr - 4u, 0u);
    writeGuestU8(tableAddr - 3u, 0xfeu);

    for (u32 i = 0u; i < static_cast<u32>(kAnchorPattern.size()); ++i) {
        writeGuestU32(tableAddr + i * 4u, vals[kAnchorPattern[i]]);
    }

    writeGuestU32(tableAddr + 0x130u, trailVal);
    writeGuestU32(tableAddr + 0x134u, trailVal);
    writeGuestU32(tableAddr + 0x138u, trailVal);
}

[[maybe_unused]] inline void initSimpleAnchorHeader(u32 headerAddr, u32 descNameAddr, u32 valA0Addr,
                                                    u32 valA1Addr) {
    writeGuestU32(headerAddr + 0x00u, descNameAddr);
    writeGuestU32(headerAddr + 0x04u, 0x10263910u);
    writeGuestU32(headerAddr + 0x08u, 0u);
    writeGuestU32(headerAddr + 0x0cu, readGuestU32(valA0Addr));
    writeGuestU32(headerAddr + 0x10u, readGuestU32(valA1Addr));
    writeGuestU32(headerAddr + 0x14u, 0x8004efu);
}

[[maybe_unused]] inline void registerUiEntries(u32 entriesBase, u32 subDataAddr, u32 entryVal,
                                               const UiEntryDesc* entries, u32 count) {
    const s32 baseIndex = nextUiStateBaseIndex();
    for (u32 i = 0u; i < count; ++i) {
        const u32 entryAddr = entriesBase + i * 0x30u;
        const UiEntryDesc& desc = entries[i];
        writeGuestS32(entryAddr + 0x00u, baseIndex + static_cast<s32>(i + 1u));
        writeGuestU32(entryAddr + 0x04u, desc.titleAddr);
        writeGuestU32(entryAddr + 0x08u, subDataAddr);
        for (u32 k = 0u; k < 4u; ++k) {
            writeGuestU32(entryAddr + 0x0cu + k * 8u, desc.keys[k]);
            writeGuestU32(entryAddr + 0x10u + k * 8u, entryVal);
        }
        writeGuestU32(entryAddr + 0x2cu, desc.vtblAddr);
    }
    writeGuestS32(0x10490b54u, baseIndex + static_cast<s32>(count));
}

} // namespace

namespace uking::ui {

void initUiLayoutPreset1() {
    const u32 valA0 = readGuestU32(0x10216a08u);
    const u32 valA1 = readGuestU32(0x10216a0cu);

    writeGuestU32(0x1052a254u, valA1);
    writeGuestU32(0x1052a258u, valA1);
    writeGuestU32(0x1052a25cu, 0u);
    writeGuestU32(0x1052a260u, valA1);
    writeGuestU32(0x1052a264u, valA0);
    writeGuestU32(0x1052a268u, valA1);
    writeGuestU32(0x1052a26cu, 0x8004efu);

    initAnchorTableBlock(0x1052a274u, 0x102169b0u, 0x102169e4u, 0x10216a10u, 0x10216a0cu);

    static constexpr UiEntryDesc kEntries[7] = {
        {0x10216a6cu, {7u, 8u, 9u, 10u}, 0x1055890cu},
        {0x10216a2cu, {0xbu, 0xcu, 0xdu, 0xeu}, 0x1055890cu},
        {0x10216a80u, {0xfu, 0x10u, 0x11u, 0x12u}, 0x1055890cu},
        {0x10216a14u, {0x13u, 0x14u, 0x15u, 0x16u}, 0x1055890cu},
        {0x10216aa8u, {0x17u, 0x18u, 0x19u, 0x1au}, 0x1055890cu},
        {0x10216ac0u, {0x1bu, 0x1cu, 0x1du, 0x1eu}, 0x1055890cu},
        {0x10216a50u, {0x1fu, 0x20u, 0x21u, 0x22u}, 0x1055890cu},
    };
    registerUiEntries(0x1052a3b0u, 0x10216830u, 0x20cu, kEntries, 7u);
}

void initUiLayoutPreset2() {
    initSimpleAnchorHeader(0x10544724u, 0x1024d1f0u, 0x1024d1ccu, 0x1024d1d0u);
    initAnchorTableBlock(0x10544740u, 0x1024d124u, 0x1024d128u, 0x1024d1d4u, 0x1024d1d0u);

    static constexpr UiEntryDesc kEntries[5] = {
        {0x1024d1fcu, {0x45u, 0x46u, 0x47u, 0x48u}, 0x105584dcu},
        {0x1024d224u, {0x9au, 0x9bu, 0x9cu, 0x9du}, 0x1055890cu},
        {0x1024d234u, {0x9eu, 0x9fu, 0xa0u, 0xa1u}, 0x1055890cu},
        {0x1024d1d8u, {0xa2u, 0xa3u, 0xa4u, 0xa5u}, 0x1055890cu},
        {0x1024d248u, {0xa6u, 0xa7u, 0xa8u, 0xa9u}, 0x1055890cu},
    };
    registerUiEntries(0x1054487cu, 0x1024d0d4u, 0xcu, kEntries, 5u);
}

void initUiLayoutPreset3() {
    const u32 valA0 = readGuestU32(0x10243e4cu);
    const u32 valA1 = readGuestU32(0x10243e50u);

    writeGuestU32(0x10542598u, 0x10243e58u);
    writeGuestU32(0x1054259cu, 0x10263910u);
    writeGuestU32(0x105425a0u, 5u);
    writeGuestU32(0x105425a4u, 0x105427c4u);
    writeGuestU32(0x105425a8u, valA1);
    writeGuestU32(0x105425acu, valA1);
    writeGuestU32(0x105425b0u, 0u);
    writeGuestU32(0x105425b4u, valA0);
    writeGuestU32(0x105425b8u, valA1);
    writeGuestU32(0x105425bcu, 0x8004efu);
    writeGuestU32(0x105425c0u, valA1);

    initAnchorTableBlock(0x105425c8u, 0x10243c7cu, 0x10243c80u, 0x10243e54u, 0x10243e50u);

    static constexpr u32 kSubItemNames[5] = {
        0x10243e68u, 0x10243e78u, 0x10243e88u, 0x10243e98u, 0x10243edcu,
    };
    for (u32 i = 0u; i < 5u; ++i) {
        writeGuestU32(0x105427c4u + i * 8u, kSubItemNames[i]);
        writeGuestU32(0x105427c8u + i * 8u, 0x10263910u);
    }

    static constexpr UiEntryDesc kEntries[4] = {
        {0x10243eecu, {0x9au, 0x9bu, 0x9cu, 0x9du}, 0x1055890cu},
        {0x10243efcu, {0x9eu, 0x9fu, 0xa0u, 0xa1u}, 0x1055890cu},
        {0x10243ea8u, {0xa2u, 0xa3u, 0xa4u, 0xa5u}, 0x1055890cu},
        {0x10243ec0u, {0xa6u, 0xa7u, 0xa8u, 0xa9u}, 0x1055890cu},
    };
    registerUiEntries(0x10542704u, 0x10243c2cu, 0xcu, kEntries, 4u);
}

void initUiLayoutPreset4() {
    const u32 valA0 = readGuestU32(0x1022d2acu);
    const u32 valA1 = readGuestU32(0x1022d074u);
    const u32 valB0 = readGuestU32(0x1022d2b0u);
    const u32 valB1 = readGuestU32(0x1022d2b4u);

    writeGuestU32(0x10531da0u, valA1);
    writeGuestU32(0x10531da4u, valA1);
    writeGuestU32(0x10531da8u, valB0);
    writeGuestU32(0x10531dacu, valB0);
    writeGuestU32(0x10531db0u, valB1);
    writeGuestU32(0x10531db4u, valB1);
    writeGuestU32(0x10531db8u, 0x1022d324u);
    writeGuestU32(0x10531dbcu, 0x10263910u);
    writeGuestU32(0x10531dc8u, 0u);
    writeGuestU32(0x10531dccu, valA0);
    writeGuestU32(0x10531dd0u, valA1);
    writeGuestU32(0x10531dd4u, 0x8004efu);
    writeGuestU32(0x10531dd8u, valA1);

    initAnchorTableBlock(0x10531de0u, 0x1022d070u, 0x1022d0a0u, 0x1022d088u, 0x1022d074u);

    static constexpr UiEntryDesc kEntries[3] = {
        {0x1022d2e8u, {0x9au, 0x9bu, 0x9cu, 0x9du}, 0x1055890cu},
        {0x1022d2f8u, {0x9eu, 0x9fu, 0xa0u, 0xa1u}, 0x1055890cu},
        {0x1022d30cu, {0xa2u, 0xa3u, 0xa4u, 0xa5u}, 0x1055890cu},
    };
    registerUiEntries(0x10531f1cu, 0x1022d020u, 0xcu, kEntries, 3u);

    static constexpr u32 kItemDescs[6] = {
        0x1022d2b8u, 0x1022d2c0u, 0x1022d2c8u, 0x1022d2d0u, 0x1022d2d8u, 0x1022d2e0u,
    };
    for (u32 i = 0u; i < 6u; ++i) {
        writeGuestU32(0x10469d98u + i * 0x10u, kItemDescs[i]);
        writeGuestU32(0x10469d9cu + i * 0x10u, 0x10263910u);
    }

    callVoid(0x0420ce6cu, 0x10469d84u);

    writeGuestU32(0x10531dc0u, 6u);
    writeGuestU32(0x10531dc4u, 0x10469d90u);
}

void initUiLayoutPreset5() {
    initSimpleAnchorHeader(0x1053f53cu, 0x10233778u, 0x10233750u, 0x10233754u);
    initAnchorTableBlock(0x1053f558u, 0x10233560u, 0x10233564u, 0x10233758u, 0x10233754u);

    callVoid(0x02f8297cu, 0x1053f754u);

    static constexpr UiEntryDesc kEntries[4] = {
        {0x10233790u, {0x9au, 0x9bu, 0x9cu, 0x9du}, 0x1055890cu},
        {0x102337a8u, {0x9eu, 0x9fu, 0xa0u, 0xa1u}, 0x1055890cu},
        {0x102337b8u, {0xa2u, 0xa3u, 0xa4u, 0xa5u}, 0x1055890cu},
        {0x1023375cu, {0xa6u, 0xa7u, 0xa8u, 0xa9u}, 0x1055890cu},
    };
    registerUiEntries(0x1053f694u, 0x10233510u, 0xcu, kEntries, 4u);
}

void initUiLayoutPreset6() {
    writeGuestU32(0x105308b4u, 0x1022921cu);
    writeGuestU32(0x105308b8u, 0x10263910u);
    initSimpleAnchorHeader(0x105308bcu, 0x1022927cu, 0x10229210u, 0x10229214u);
    initAnchorTableBlock(0x105308d8u, 0x10229114u, 0x10229118u, 0x10229218u, 0x10229214u);

    static constexpr UiEntryDesc kEntries[4] = {
        {0x10229294u, {0x69u, 0x6au, 0x6bu, 0x6cu}, 0x1055890cu},
        {0x10229234u, {0x6du, 0x6eu, 0x6fu, 0x70u}, 0x1055890cu},
        {0x1022924cu, {0x71u, 0x72u, 0x73u, 0x74u}, 0x1055890cu},
        {0x10229264u, {0x75u, 0x76u, 0x77u, 0x78u}, 0x1055890cu},
    };
    registerUiEntries(0x10530a14u, 0x10229028u, 0x10u, kEntries, 4u);
}

void initUiLayoutPreset7() {
    initSimpleAnchorHeader(0x10531270u, 0x1022ac28u, 0x1022ac04u, 0x1022ac08u);
    initAnchorTableBlock(0x1053128cu, 0x1022ab88u, 0x1022ab8cu, 0x1022ac0cu, 0x1022ac08u);

    static constexpr UiEntryDesc kEntries[4] = {
        {0x1022ac38u, {0x45u, 0x46u, 0x47u, 0x48u}, 0x105584dcu},
        {0x1022ac60u, {0x9au, 0x9bu, 0x9cu, 0x9du}, 0x1055890cu},
        {0x1022ac70u, {0x9eu, 0x9fu, 0xa0u, 0xa1u}, 0x1055890cu},
        {0x1022ac10u, {0xa2u, 0xa3u, 0xa4u, 0xa5u}, 0x1055890cu},
    };
    registerUiEntries(0x105313c8u, 0x1022ab38u, 0xcu, kEntries, 4u);
}

void initUiLayoutPreset8() {
    initSimpleAnchorHeader(0x10540030u, 0x102376f0u, 0x102376ccu, 0x102376d0u);
    initAnchorTableBlock(0x1054004cu, 0x102375e0u, 0x102375e4u, 0x102376d4u, 0x102376d0u);

    static constexpr UiEntryDesc kEntries[4] = {
        {0x10237708u, {0x45u, 0x46u, 0x47u, 0x48u}, 0x105584dcu},
        {0x10237730u, {0x9au, 0x9bu, 0x9cu, 0x9du}, 0x1055890cu},
        {0x10237740u, {0x9eu, 0x9fu, 0xa0u, 0xa1u}, 0x1055890cu},
        {0x102376d8u, {0xa2u, 0xa3u, 0xa4u, 0xa5u}, 0x1055890cu},
    };
    registerUiEntries(0x10540188u, 0x10237590u, 0xcu, kEntries, 4u);
}

void initUiLayoutPreset9() {
    initSimpleAnchorHeader(0x105416e8u, 0x1023ea84u, 0x1023ea78u, 0x1023ea7cu);
    initAnchorTableBlock(0x10541704u, 0x1023e9c8u, 0x1023e9ccu, 0x1023ea80u, 0x1023ea7cu);

    static constexpr UiEntryDesc kEntries[4] = {
        {0x1023eaa8u, {0x45u, 0x46u, 0x47u, 0x48u}, 0x105584dcu},
        {0x1023ead0u, {0x9au, 0x9bu, 0x9cu, 0x9du}, 0x1055890cu},
        {0x1023eae0u, {0x9eu, 0x9fu, 0xa0u, 0xa1u}, 0x1055890cu},
        {0x1023ea90u, {0xa2u, 0xa3u, 0xa4u, 0xa5u}, 0x1055890cu},
    };
    registerUiEntries(0x10541840u, 0x1023e978u, 0xcu, kEntries, 4u);
}

void initUiLayoutPreset10() {
    initSimpleAnchorHeader(0x105427ecu, 0x1024476cu, 0x10244748u, 0x1024474cu);
    initAnchorTableBlock(0x10542808u, 0x102446a8u, 0x102446acu, 0x10244750u, 0x1024474cu);

    static constexpr UiEntryDesc kEntries[4] = {
        {0x10244778u, {0x45u, 0x46u, 0x47u, 0x48u}, 0x105584dcu},
        {0x102447a0u, {0x9au, 0x9bu, 0x9cu, 0x9du}, 0x1055890cu},
        {0x102447b0u, {0x9eu, 0x9fu, 0xa0u, 0xa1u}, 0x1055890cu},
        {0x10244754u, {0xa2u, 0xa3u, 0xa4u, 0xa5u}, 0x1055890cu},
    };
    registerUiEntries(0x10542944u, 0x10244658u, 0xcu, kEntries, 4u);
}

BOTW_EXPORT(0x02e66ee8, &initUiLayoutPreset1);
BOTW_EXPORT(0x02fffe0c, &initUiLayoutPreset2);
BOTW_EXPORT(0x02fcb348, &initUiLayoutPreset3);
BOTW_EXPORT(0x02f4a750, &initUiLayoutPreset4);
BOTW_EXPORT(0x02f829c4, &initUiLayoutPreset5);
BOTW_EXPORT(0x02f2f59c, &initUiLayoutPreset6);
BOTW_EXPORT(0x02f39aa4, &initUiLayoutPreset7);
BOTW_EXPORT(0x02f8fb14, &initUiLayoutPreset8);
BOTW_EXPORT(0x02fa8ab8, &initUiLayoutPreset9);
BOTW_EXPORT(0x02fcd780, &initUiLayoutPreset10);

} // namespace uking::ui
