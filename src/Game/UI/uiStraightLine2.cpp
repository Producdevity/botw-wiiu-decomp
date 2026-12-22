#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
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
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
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

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtable;
};

struct LayoutTransformWorkspace {
    be<u32> words[14];
};

[[maybe_unused]] inline void writeGuestSlotSequence(u32 baseAddr, const u32* values, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        writeGuestU32(baseAddr + static_cast<u32>(i * 4u), values[i]);
    }
}

} // namespace

namespace uking::ui {

void initUiAudioConfig() {
    writeGuestU32(0x10527b98u, 0u);

    const u32 cA684 = readGuestU32(0x101ea684u);
    const u32 cA680 = readGuestU32(0x101ea680u);
    const u32 cA67c = readGuestU32(0x101ea67cu);
    const u32 cA3f8 = readGuestU32(0x101ea3f8u);
    const u32 cA3f4 = readGuestU32(0x101ea3f4u);

    const std::array<u32, 82> initWords = {
        cA67c, cA680, 0x8004efu, cA3f8, cA3f8, cA3f8, cA3f4, cA3f8, cA3f8, cA3f8, cA684, cA684,
        cA684, cA684, cA3f4,     cA684, cA684, cA684, cA684, cA3f4, cA3f4, cA3f4, cA3f4, cA3f4,
        cA3f4, cA3f4, cA684,     cA3f4, cA3f8, cA3f8, cA3f4, cA3f4, cA3f8, cA3f8, cA684, cA3f8,
        cA3f4, cA3f8, cA3f4,     cA3f8, cA3f4, cA3f8, cA684, cA3f8, cA3f8, cA3f4, cA3f4, cA3f8,
        cA3f8, cA3f4, cA684,     cA3f4, cA3f4, cA3f8, cA3f4, cA3f4, cA3f4, cA3f8, cA684, cA3f4,
        cA3f8, cA3f4, cA3f4,     cA3f4, cA3f8, cA3f4, cA684, cA3f8, cA3f4, cA3f4, cA3f4, cA3f8,
        cA3f4, cA3f4, cA684,     cA3f8, cA3f8, cA3f8, cA3f8, cA680, cA680, cA680,
    };
    writeGuestSlotSequence(0x10527bccu, initWords.data(), initWords.size());

    struct NamedEntry {
        u32 nameAddr;
        u32 id;
    };
    static constexpr std::array<NamedEntry, 13> kEntries = {{
        {0x101ea688u, 0xffffffffu},
        {0x101ea6a0u, 1u},
        {0x101ea6d0u, 2u},
        {0x101ea6dcu, 4u},
        {0x101ea70cu, 5u},
        {0x101ea718u, 6u},
        {0x101ea728u, 10u},
        {0x101ea6e8u, 0xbu},
        {0x101ea6f4u, 0xcu},
        {0x101ea6acu, 0xdu},
        {0x101ea6b8u, 0xeu},
        {0x101ea6c4u, 0xfu},
        {0x101ea700u, 0x10u},
    }};
    for (size_t i = 0; i < kEntries.size(); ++i) {
        const u32 base = 0x10527d14u + static_cast<u32>(i * 12u);
        writeGuestU32(base + 0u, kEntries[i].nameAddr);
        writeGuestU32(base + 4u, 0x10263910u);
        writeGuestU32(base + 8u, kEntries[i].id);
    }

    callVoid(0x0420ce6cu, 0x1046403cu);

    static constexpr std::array<u32, 12> kHashStrings = {
        0x101ea6a0u, 0x101ea690u, 0x101ea734u, 0x101ea6d0u, 0x101ea6dcu, 0x101ea70cu,
        0x101ea718u, 0x101ea744u, 0x101ea728u, 0x101ea6e8u, 0x101ea6f4u, 0x101ea700u,
    };
    for (size_t i = 0; i < kHashStrings.size(); ++i) {
        const u32 hash = callU32(0x030c5d30u, kHashStrings[i]);
        writeGuestU32(0x10527b9cu + static_cast<u32>(i * 4u), hash);
    }
}

void initUiSystemWindowConfig() {
    const u32 cA8c8 = readGuestU32(0x1023a8c8u);
    const u32 cA8cc = readGuestU32(0x1023a8ccu);
    const u32 cA8d0 = readGuestU32(0x1023a8d0u);
    const u32 cA85c = readGuestU32(0x1023a85cu);
    const u32 cA854 = readGuestU32(0x1023a854u);

    writeGuestU32(0x105409a8u, 0x1023a8d4u);
    writeGuestU32(0x105409acu, 0x10263910u);
    writeGuestU32(0x105409b0u, 0u);
    writeGuestU32(0x105409b4u, cA8c8);
    writeGuestU32(0x105409b8u, cA8cc);
    writeGuestU32(0x105409bcu, 0x8004efu);
    writeGuestU8(0x105409c0u, 0u);
    writeGuestU8(0x105409c1u, 0xfeu);

    const std::array<u32, 79> initWords = {
        cA85c, cA85c, cA85c, cA854, cA85c, cA85c, cA85c, cA8d0, cA8d0, cA8d0, cA8d0, cA854,
        cA8d0, cA8d0, cA8d0, cA8d0, cA854, cA854, cA854, cA854, cA854, cA854, cA854, cA8d0,
        cA854, cA85c, cA85c, cA854, cA854, cA85c, cA85c, cA8d0, cA85c, cA854, cA85c, cA854,
        cA85c, cA854, cA85c, cA8d0, cA85c, cA85c, cA854, cA854, cA85c, cA85c, cA854, cA8d0,
        cA854, cA854, cA85c, cA854, cA854, cA854, cA85c, cA8d0, cA854, cA85c, cA854, cA854,
        cA854, cA85c, cA854, cA8d0, cA85c, cA854, cA854, cA854, cA85c, cA854, cA854, cA8d0,
        cA85c, cA85c, cA85c, cA85c, cA8cc, cA8cc, cA8cc,
    };
    writeGuestSlotSequence(0x105409c4u, initWords.data(), initWords.size());

    if (readGuestU32(0x10486770u) == 0u) {
        writeGuestU32(0x10490b54u, 0u);
        writeGuestU32(0x10486770u, 1u);
    }

    const u32 firstId = readGuestU32(0x10490b54u) + 1u;
    const u32 secondId = firstId + 1u;
    writeGuestU32(0x10490b54u, secondId);

    const std::array<u32, 24> enumWords = {
        firstId, 0x1023a8e0u, 0x1023a7f4u, 0x9au,    0xcu,        0x9bu,       0xcu,  0x9cu, 0xcu,
        0x9du,   0xcu,        0x1055890cu, secondId, 0x1023a8f0u, 0x1023a7f4u, 0x9eu, 0xcu,  0x9fu,
        0xcu,    0xa0u,       0xcu,        0xa1u,    0xcu,        0x1055890cu,
    };
    writeGuestSlotSequence(0x10540b00u, enumWords.data(), enumWords.size());
}

void initUiLayoutStaticConfig() {
    const u32 c5268 = readGuestU32(0x101c5268u);
    const u32 c5270 = readGuestU32(0x101c5270u);
    const u32 c527c = readGuestU32(0x101c527cu);
    const u32 c5764 = readGuestU32(0x101c5764u);
    const u32 c5768 = readGuestU32(0x101c5768u);

    writeGuestU32(0x10513260u, 0u);
    writeGuestU32(0x10513264u, c5764);
    writeGuestU32(0x10513268u, c5270);
    writeGuestU32(0x1051326cu, 0x8004efu);
    writeGuestU8(0x10513270u, 0u);
    writeGuestU8(0x10513271u, 0xfeu);

    const std::array<u32, 79> initWords = {
        c5268, c5268, c5268, c5768, c5268, c5268, c5268, c527c, c527c, c527c, c527c, c5768,
        c527c, c527c, c527c, c527c, c5768, c5768, c5768, c5768, c5768, c5768, c5768, c527c,
        c5768, c5268, c5268, c5768, c5768, c5268, c5268, c527c, c5268, c5768, c5268, c5768,
        c5268, c5768, c5268, c527c, c5268, c5268, c5768, c5768, c5268, c5268, c5768, c527c,
        c5768, c5768, c5268, c5768, c5768, c5768, c5268, c527c, c5768, c5268, c5768, c5768,
        c5768, c5268, c5768, c527c, c5268, c5768, c5768, c5768, c5268, c5768, c5768, c527c,
        c5268, c5268, c5268, c5268, c5270, c5270, c5270,
    };
    writeGuestSlotSequence(0x10513274u, initWords.data(), initWords.size());

    const u64 tickVal = callU64(0x040050a8u);
    writeGuestU32(0x10513250u, static_cast<u32>(tickVal >> 32));
    writeGuestU32(0x10513254u, static_cast<u32>(tickVal & 0xffffffffu));
    writeGuestU32(0x10513258u, 0u);
    writeGuestU32(0x1051325cu, 0u);

    u32 entryId = 1u;
    if (readGuestU32(0x10486770u) == 0u) {
        writeGuestU32(0x10486770u, 1u);
    } else {
        entryId = readGuestU32(0x10490b54u) + 1u;
    }

    const std::array<u32, 12> enumWords = {
        entryId, 0x101c576cu, 0x101c4fd4u, 0x1cu, 0u, 0x1du, 0u, 0x1eu, 0u, 0x1fu, 0u, 0x1055890cu,
    };
    writeGuestSlotSequence(0x105133b0u, enumWords.data(), enumWords.size());
    writeGuestU32(0x10490b54u, entryId);
}

void resetUiScreenParameters(u8* screen) {
    const u32 paramMgrAddr = readGuestU32(0x1046d5b0u);
    if (paramMgrAddr == 0u) {
        return;
    }

    u8* paramMgr = guestPtr(paramMgrAddr);
    if (callU32(0x02e3c4e8u, screen) == 0u && screen[0x18acu] != 0u) {
        struct ResetCall {
            u32 target;
            u32 offset;
            bool isByte;
        };
        static constexpr std::array<ResetCall, 31> kResetCalls = {{
            {0x02e176f4u, 0x18adu, true},  {0x02e177c4u, 0x18afu, true},
            {0x02e177a4u, 0x18b0u, true},  {0x02e1acfcu, 0x18b1u, true},
            {0x02e199b4u, 0x18b2u, true},  {0x02e1acdcu, 0x18b4u, false},
            {0x02e19064u, 0x18b8u, true},  {0x02e1a240u, 0x18b9u, true},
            {0x02e164a8u, 0x18bau, true},  {0x02e19ac4u, 0x18bbu, true},
            {0x02e1ad1cu, 0x18bcu, false}, {0x02e1ae1cu, 0x18c0u, false},
            {0x02e1a580u, 0x18c4u, false}, {0x02e1ad3cu, 0x18c8u, false},
            {0x02e1a440u, 0x18d0u, false}, {0x02e19474u, 0x18d4u, true},
            {0x02e1ad5cu, 0x18ccu, false}, {0x02e1a5c0u, 0x18d8u, false},
            {0x02e1a600u, 0x18dcu, false}, {0x02e1a5a0u, 0x18e0u, false},
            {0x02e1a5e0u, 0x18e4u, false}, {0x02e1a320u, 0x190cu, false},
            {0x02e1a380u, 0x1910u, false}, {0x02e1a340u, 0x1914u, false},
            {0x02e1a360u, 0x1918u, false}, {0x02e1a400u, 0x191cu, false},
            {0x02e1a3e0u, 0x1920u, false}, {0x02e1a2e0u, 0x1924u, true},
            {0x02e1a300u, 0x1925u, true},  {0x02e1a3a0u, 0x1928u, false},
            {0x02e1a3c0u, 0x192cu, false},
        }};
        for (const auto& entry : kResetCalls) {
            const u32 value = entry.isByte ? static_cast<u32>(screen[entry.offset])
                                           : readU32(screen + entry.offset);
            callVoid(entry.target, value, 0u);
        }

        struct NamedParamReset {
            u32 offset;
            u32 nameAddr;
        };
        static constexpr std::array<NamedParamReset, 9> kNamedResets = {{
            {0x18e8u, 0x10214e48u},
            {0x18ecu, 0x10214db4u},
            {0x18f0u, 0x10214decu},
            {0x18f4u, 0x10214e64u},
            {0x18f8u, 0x10214e84u},
            {0x18fcu, 0x10214dccu},
            {0x1900u, 0x10214e08u},
            {0x1904u, 0x10214ea8u},
            {0x1908u, 0x10214e2cu},
        }};
        botw::GuestLocal<GuestSafeString> paramName;
        for (const auto& entry : kNamedResets) {
            paramName->cstr = entry.nameAddr;
            paramName->vtable = 0x10263910u;
            callVoid(0x0320400cu, paramMgr, readU32(screen + entry.offset), paramName.ptr());
        }
    }

    if (screen[0x1b70u] != 0u) {
        u8* refObj = guestPtr(readU32(screen + 0x1b54u));
        if (refObj != nullptr) {
            writeU32(screen + 0x1b54u, 0u);
            callVoid(0x0308e808u, screen + 0x1b48u);
            const s32 refCount = static_cast<s32>(readU32(refObj + 8u)) - 1;
            writeU32(refObj + 8u, static_cast<u32>(refCount));
        }
        screen[0x1b70u] = 0u;
    }
}

void initLayoutIconMappings(u8* layoutObj) {
    struct IconMapping {
        u32 offset;
        u32 nameAddr;
    };
    static constexpr std::array<IconMapping, 22> kMappings = {{
        {0x0d8u, 0x101bc488u}, {0x0dcu, 0x101bc490u}, {0x0e0u, 0x101bc4f4u}, {0x0e4u, 0x101bc52cu},
        {0x0e8u, 0x101bc4b0u}, {0x0ecu, 0x101bc4e8u}, {0x0f4u, 0x101bc504u}, {0x0f8u, 0x101bc53cu},
        {0x0fcu, 0x101bc4b8u}, {0x100u, 0x101bc4c0u}, {0x0f0u, 0x101bc54cu}, {0x104u, 0x101bc4c8u},
        {0x108u, 0x101bc498u}, {0x10cu, 0x101bc4d0u}, {0x110u, 0x101bc4d8u}, {0x114u, 0x101bc4e0u},
        {0x118u, 0x101bc55cu}, {0x11cu, 0x101bc514u}, {0x120u, 0x101bc520u}, {0x124u, 0x101bc568u},
        {0x128u, 0x101bc4a0u}, {0x12cu, 0x101bc4a8u},
    }};
    botw::GuestLocal<GuestSafeString> iconName;
    for (const auto& entry : kMappings) {
        iconName->cstr = entry.nameAddr;
        iconName->vtable = 0x10263910u;
        callVoid(0x030e9be0u, layoutObj, layoutObj + entry.offset, iconName.ptr());
    }
}

void initPaneAnimatorConfig() {
    const u32 c0318 = readGuestU32(0x101c0318u);
    const u32 c031c = readGuestU32(0x101c031cu);
    const u32 c0320 = readGuestU32(0x101c0320u);
    const u32 c0324 = readGuestU32(0x101c0324u);
    const u32 c0328 = readGuestU32(0x101c0328u);

    writeGuestU32(0x10510070u, 0u);
    writeGuestU32(0x10510074u, 0u);
    writeGuestU32(0x10510078u, 0u);
    writeGuestU32(0x1051007cu, 0u);
    writeGuestU32(0x10510080u, 0u);
    writeGuestU32(0x10510084u, c0318);
    writeGuestU32(0x10510088u, c031c);
    writeGuestU32(0x1051008cu, 0x8004efu);
    writeGuestU8(0x10510090u, 0u);
    writeGuestU8(0x10510091u, 0xfeu);

    const std::array<u32, 79> initWords = {
        c0320, c0320, c0320, c0324, c0320, c0320, c0320, c0328, c0328, c0328, c0328, c0324,
        c0328, c0328, c0328, c0328, c0324, c0324, c0324, c0324, c0324, c0324, c0324, c0328,
        c0324, c0320, c0320, c0324, c0324, c0320, c0320, c0328, c0320, c0324, c0320, c0324,
        c0320, c0324, c0320, c0328, c0320, c0320, c0324, c0324, c0320, c0320, c0324, c0328,
        c0324, c0324, c0320, c0324, c0324, c0324, c0320, c0328, c0324, c0320, c0324, c0324,
        c0324, c0320, c0324, c0328, c0320, c0324, c0324, c0324, c0320, c0324, c0324, c0328,
        c0320, c0320, c0320, c0320, c031c, c031c, c031c,
    };
    writeGuestSlotSequence(0x10510094u, initWords.data(), initWords.size());

    callVoid(0x02c13e90u, 0x105101d0u);
    callVoid(0x0420ce6cu, 0x10463d8cu);
    callVoid(0x02c17c84u, 0x1051021cu);
    callVoid(0x0420ce6cu, 0x10463d98u);
}

BOTW_EXPORT(0x02dbb3fc, &initUiAudioConfig);
BOTW_EXPORT(0x02f9bb9c, &initUiSystemWindowConfig);
BOTW_EXPORT(0x02c477e0, &initUiLayoutStaticConfig);
BOTW_EXPORT(0x02e41d48, &resetUiScreenParameters);
BOTW_EXPORT(0x02bf1038, &initLayoutIconMappings);
BOTW_EXPORT(0x02c136ac, &initPaneAnimatorConfig);

} // namespace uking::ui
