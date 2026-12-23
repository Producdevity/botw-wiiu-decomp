#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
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

[[maybe_unused]] inline void writeGuestF32(u32 addr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<f32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline f32 readF32(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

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
    return 0ull;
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

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] constexpr std::array<u8, 36> kColorFloatSelectors = {
    1, 1, 1, 0, 2, 2, 2, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0,
    1, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0,
};

[[maybe_unused]] constexpr std::array<u32, 9> kColorU32Values = {
    0x000000ffu, 0x808080ffu, 0xffffffffu, 0xff0000ffu, 0x00ff00ffu,
    0x0000ffffu, 0xffff00ffu, 0xff00ffffu, 0x00ffffffu,
};

[[maybe_unused]] constexpr std::array<u8, 36> kGfxAltMatrixSelectors = {
    0, 1, 2, 2, 3, 2, 2, 2, 2, 1, 1, 2, 3, 3, 2, 2, 2, 2,
    0, 0, 2, 2, 2, 3, 2, 2, 2, 1, 0, 2, 3, 2, 3, 2, 2, 2,
};

struct GlobalPairCopy {
    u32 dstAddr;
    u32 srcAddr;
};

[[maybe_unused]] constexpr std::array<GlobalPairCopy, 34> kFileDeviceGlobalInits = {{
    {0x1054966cu, 0x1025efa8u}, {0x10549670u, 0x1025efacu}, {0x10549674u, 0x1025efb0u},
    {0x10549678u, 0x1025ef8cu}, {0x1054967cu, 0x1025ef9cu}, {0x10549680u, 0x1025efa0u},
    {0x10549684u, 0x1025efa4u}, {0x10549688u, 0x1025ef8cu}, {0x1054968cu, 0x1025ef8cu},
    {0x10549690u, 0x1025efb4u}, {0x10549694u, 0x1025ef94u}, {0x10549698u, 0x1025ef8cu},
    {0x1054969cu, 0x1025efb8u}, {0x105496a0u, 0x1025efbcu}, {0x105496a4u, 0x1025efc0u},
    {0x105496a8u, 0x1025ef8cu}, {0x105496acu, 0x1025ef8cu}, {0x105496b0u, 0x1025ef8cu},
    {0x105496b4u, 0x1025ef8cu}, {0x105496b8u, 0x1025efc8u}, {0x105496bcu, 0x1025efc4u},
    {0x105496c0u, 0x1025efc4u}, {0x105496c4u, 0x1025efc4u}, {0x105496c8u, 0x1025efc8u},
    {0x105496ccu, 0x1025ef8cu}, {0x105496d0u, 0x1025efccu}, {0x105496d4u, 0x1025efd0u},
    {0x105496d8u, 0x1025ef8cu}, {0x105496dcu, 0x1025ef8cu}, {0x105496e0u, 0x1025efd4u},
    {0x105496e4u, 0x1025efd8u}, {0x105496e8u, 0x1025ef8cu}, {0x105496ecu, 0x1025efdcu},
    {0x105496f0u, 0x1025efe0u},
}};

[[maybe_unused]] constexpr std::array<u32, 36> kStaticSymbolTableEntries = {
    0x10289800u, 0x10263910u, 0x10263910u, 0x102898f4u, 0x10263910u, 0x10289818u,
    0x10263910u, 0x10289830u, 0x10263910u, 0x10289848u, 0x10263910u, 0x10289860u,
    0x10263910u, 0x10289888u, 0x10263910u, 0x102898acu, 0x10263910u, 0x102898d0u,
    0x10263910u, 0x10289918u, 0x10263910u, 0x1028993cu, 0x10263910u, 0x10289960u,
    0x10263910u, 0x10289984u, 0x10263910u, 0x102899a8u, 0x10263910u, 0x102899ccu,
    0x10263910u, 0x102899f0u, 0x10263910u, 0x10263910u, 0x10263910u, 0x10263910u,
};

[[maybe_unused]] inline void initBufferedFixedSafeString(u8* buf, u32 bufSize, u32 derivedVtbl) {
    writeU32(buf + 0x00u, toGuestAddr(buf + 0x0cu));
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, bufSize);
    callVoid(0x030b0fbcu, buf);
    writeU8(guestPtr(readU32(buf)), readGuestU8(0x10263a00u));
    writeU32(buf + 0x04u, derivedVtbl);
}

[[maybe_unused]] inline void initFileDeviceLoadArg(u8* argBuf) {
    writeU32(argBuf + 0x00u, 0x10263a00u);
    writeU32(argBuf + 0x04u, 0x10263910u);
    writeU32(argBuf + 0x08u, 0u);
    writeU32(argBuf + 0x0cu, 0u);
    writeU32(argBuf + 0x10u, 0u);
    writeU32(argBuf + 0x14u, 0u);
    writeU32(argBuf + 0x18u, 0u);
    writeU32(argBuf + 0x1cu, 0u);
    writeU8(argBuf + 0x20u, 1u);
    writeU8(argBuf + 0x21u, 1u);
    writeU32(argBuf + 0x24u, 0u);
    writeU32(argBuf + 0x28u, 0u);
    writeU8(argBuf + 0x2cu, 0u);
}

[[maybe_unused]] inline s32 queryCafeSaveStat(u8* self, u8* pathStr, u8* statBuf) {
    botw::GuestLocal<std::array<u8, 2688>> cmdBlock;
    callVoid(0x04004ed8u, cmdBlock.ptr()->data());
    u8* const fsClient = callPtr(0x03092d38u, self);

    botw::GuestLocal<std::array<u8, 268>> formattedPath;
    initBufferedFixedSafeString(formattedPath.ptr()->data(), 0x100u, 0x1025f02cu);
    callVoid(readGuestU32(readU32(self + 0x50u) + 0xfcu), self, formattedPath.ptr()->data(),
             pathStr);
    callVoid(readGuestU32(readU32(formattedPath.ptr()->data() + 0x04u) + 0x1cu),
             formattedPath.ptr()->data());

    const s32 status =
        static_cast<s32>(callU32(0x04004eb8u, fsClient, cmdBlock.ptr()->data(),
                                 guestPtr(readU32(formattedPath.ptr()->data())), statBuf, 0x88u));
    writeU32(self + 0x58u, static_cast<u32>(status));
    return status;
}

[[maybe_unused]] inline s32 querySaveDataStat(u8* self, u8* pathSafeStr, u8* statBuf) {
    botw::GuestLocal<std::array<u8, 2692>> cmdBlock;
    callVoid(0x04004ed8u, cmdBlock.ptr()->data());
    u8* const client = callPtr(0x0309519cu, self);
    callVoid(readGuestU32(readU32(pathSafeStr + 0x04u) + 0x1cu), pathSafeStr);

    const s32 status = static_cast<s32>(callU32(0x04004c50u, client, cmdBlock.ptr()->data(),
                                                static_cast<u32>(readU8(self + 0x6cu)),
                                                guestPtr(readU32(pathSafeStr)), statBuf, 0x88u));
    writeU32(self + 0x54u, static_cast<u32>(status));
    return status;
}

} // namespace

namespace sead {

u32 initPtclResourceSet(u8* self, u8* resData, u32 bufSize, u32 workSize, u32 shaderMode, u8* heap);

void lerpColor4u8(f32 t, u8* outColor, const u8* colorA, const u8* colorB) {
    const f32 minT = readGuestF32(0x1027b314u);
    const f32 maxT = readGuestF32(0x1027b310u);
    if (t < minT) {
        t = minT;
    } else if (t > maxT) {
        t = maxT;
    }

    constexpr std::array<u8, 4> kChannels = {3u, 0u, 1u, 2u};
    for (const u8 ch : kChannels) {
        const s32 base = static_cast<s32>(colorA[ch]);
        const s32 diff = static_cast<s32>(colorB[ch]) - base;
        const f32 baseF = static_cast<f32>(base);
        const f32 diffF = static_cast<f32>(diff);
        const f32 blended = static_cast<f32>(
            std::fma(static_cast<f64>(diffF), static_cast<f64>(t), static_cast<f64>(baseF)));
        outColor[ch] = static_cast<u8>(ppcFctiwz(static_cast<f64>(blended)));
    }
}

u8* openFileWithFormattedArg(u8* fileDeviceMgr, u8* arg) {
    botw::GuestLocal<std::array<u8, 268>> pathStr;
    initBufferedFixedSafeString(pathStr.ptr()->data(), 0x100u, 0x1025fa60u);

    u8* const device = callPtr(0x03098c74u, fileDeviceMgr, arg, pathStr.ptr()->data());
    if (device == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 48>> fileArg;
    writeU32(fileArg.ptr()->data() + 0x00u, readU32(arg + 0x00u));
    writeU32(fileArg.ptr()->data() + 0x04u, 0x10263910u);
    writeU32(fileArg.ptr()->data() + 0x08u, readU32(arg + 0x08u));
    writeU32(fileArg.ptr()->data() + 0x0cu, readU32(arg + 0x0cu));
    writeU32(fileArg.ptr()->data() + 0x10u, readU32(arg + 0x10u));
    writeU32(fileArg.ptr()->data() + 0x14u, readU32(arg + 0x14u));
    writeU32(fileArg.ptr()->data() + 0x18u, readU32(arg + 0x18u));
    writeU32(fileArg.ptr()->data() + 0x1cu, readU32(arg + 0x1cu));
    writeU8(fileArg.ptr()->data() + 0x20u, readU8(arg + 0x20u));
    writeU8(fileArg.ptr()->data() + 0x21u, readU8(arg + 0x21u));
    writeU32(fileArg.ptr()->data() + 0x24u, readU32(arg + 0x24u));
    writeU32(fileArg.ptr()->data() + 0x28u, readU32(arg + 0x28u));
    writeU8(fileArg.ptr()->data() + 0x2cu, readU8(arg + 0x2cu));

    callVoid(readGuestU32(readU32(pathStr.ptr()->data() + 0x04u) + 0x1cu), pathStr.ptr()->data());
    botw::GuestLocal<std::array<u8, 8>> safeStr;
    writeU32(safeStr.ptr()->data() + 0x00u, readU32(pathStr.ptr()->data() + 0x00u));
    writeU32(safeStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, fileArg.ptr()->data(), safeStr.ptr()->data());

    u8* const result = callPtr(0x03096c94u, device, fileArg.ptr()->data());
    writeU32(arg + 0x24u, readU32(fileArg.ptr()->data() + 0x24u));
    writeU8(arg + 0x2cu, readU8(fileArg.ptr()->data() + 0x2cu));
    writeU32(arg + 0x28u, readU32(fileArg.ptr()->data() + 0x28u));
    return result;
}

u32 checkItemOrFlagStatus0306db3c(u8* itemName, u32 optA, u32 optB, u32 count) {
    botw::GuestLocal<std::array<u8, 248>> ctxBuf;
    u8* const ctxPtr = ctxBuf.ptr()->data();
    writeU32(ctxPtr + 0x00u, 0xffffffffu);
    callVoid(0x0420cbd8u, ctxPtr + 0x04u, 3u, 0x50u, 0x0306ec04u);
    writeU32(ctxPtr + 0xf4u, 0u);

    callVoid(0x0306da0cu, ctxPtr, itemName, optA, optB);
    const u32 status = callU32(0x0306d66cu, ctxPtr);
    if (status != 0u) {
        callVoid(0x0420cd64u, ctxPtr + 0x04u, 3u, 0x50u, 0x0306ed1cu, 0u, 0u);
        return status;
    }

    u8* const aocMgr = readGuestPtr(0x10469978u);
    if (aocMgr == nullptr || callU32(0x02eb7b64u, aocMgr, itemName, count, 0u) != 0u) {
        callVoid(0x0420cd64u, ctxPtr + 0x04u, 3u, 0x50u, 0x0306ed1cu, 0u, 0u);
        return 0u;
    }

    callVoid(0x0420cd64u, ctxPtr + 0x04u, 3u, 0x50u, 0x0306ed1cu, 0u, 0u);
    return 7u;
}

void initSeadColorConstants() {
    const u32 oneBits = readGuestU32(0x1027b310u);
    const u32 zeroBits = readGuestU32(0x1027b314u);
    const u32 halfBits = readGuestU32(0x1027b330u);

    for (u32 i = 0u; i < 36u; ++i) {
        const u8 sel = kColorFloatSelectors[i];
        const u32 bits = sel == 0u ? oneBits : (sel == 1u ? zeroBits : halfBits);
        writeGuestU32(0x1054a4fcu + i * 4u, bits);
    }

    for (u32 i = 0u; i < 9u; ++i) {
        writeGuestU32(0x1054a58cu + i * 4u, kColorU32Values[i]);
    }
}

void initSeadFileDeviceConstants() {
    for (const auto& entry : kFileDeviceGlobalInits) {
        writeGuestU32(entry.dstAddr, readGuestU32(entry.srcAddr));
    }
    writeGuestU32(0x105496f4u, readGuestU32(0x1025ef8cu));
    writeGuestU32(0x105496f8u, readGuestU32(0x1027b334u));
}

u8* openCafeSaveFile(u8* self, u8* outHandle, u8* pathStr, u32 mode) {
    botw::GuestLocal<std::array<u8, 2688>> cmdBlock;
    callVoid(0x04004ed8u, cmdBlock.ptr()->data());
    u8* const fsClient = callPtr(0x03092d38u, self);
    u8* const fileHandle = callPtr(0x03092d54u, self, outHandle);

    u32 modeStrAddr = 0x1025f29cu;
    if (mode != 0u && mode <= 3u) {
        modeStrAddr = readGuestU32(0x1025f29cu + mode * 4u);
    }

    botw::GuestLocal<std::array<u8, 268>> formattedPath;
    initBufferedFixedSafeString(formattedPath.ptr()->data(), 0x100u, 0x1025f02cu);
    callVoid(readGuestU32(readU32(self + 0x50u) + 0xfcu), self, formattedPath.ptr()->data(),
             pathStr);
    callVoid(readGuestU32(readU32(formattedPath.ptr()->data() + 0x04u) + 0x1cu),
             formattedPath.ptr()->data());

    const s32 status =
        static_cast<s32>(callU32(0x04004ef0u, fsClient, cmdBlock.ptr()->data(),
                                 guestPtr(readU32(formattedPath.ptr()->data())),
                                 guestPtr(modeStrAddr), fileHandle, readU32(self + 0x5cu)));
    writeU32(fileHandle + 0x04u, 0u);
    writeU32(self + 0x58u, static_cast<u32>(status));
    if (status == 0) {
        return self;
    }
    writeU32(fileHandle + 0x00u, 0u);
    return nullptr;
}

u32 isCafeSaveEntryExist(u8* self, u8* outExists, u8* pathStr) {
    botw::GuestLocal<std::array<u8, 100>> statBuf;
    const s32 status = queryCafeSaveStat(self, pathStr, statBuf.ptr()->data());
    if (status == 0) {
        writeU8(outExists, (readU32(statBuf.ptr()->data()) & 0xc0000000u) == 0u ? 1u : 0u);
        return 1u;
    }
    if (status == -6) {
        writeU8(outExists, 0u);
        return 1u;
    }
    return 0u;
}

void openTrackBlockSaveFile(u8* self, u32 slotIdx) {
    u8* const mgrA = readGuestPtr(0x1046d618u);
    callVoid(readGuestU32(readU32(mgrA + 0x58u) + 0x1cu), mgrA + 0x54u);

    botw::GuestLocal<std::array<u8, 80>> pathBuf;
    callVoid(0x03065c00u, pathBuf.ptr()->data(), guestPtr(0x1025b530u), readU32(mgrA + 0x54u),
             slotIdx);

    u8* const hardFlag = readGuestPtr(0x1046ce34u);
    if (hardFlag != nullptr && (readU32(hardFlag + 0x18u) & 1u) != 0u) {
        u8* const mgrB = readGuestPtr(0x1046d618u);
        callVoid(readGuestU32(readU32(mgrB + 0x58u) + 0x1cu), mgrB + 0x54u);
        callVoid(0x030b0e10u, pathBuf.ptr()->data(), guestPtr(0x1025b550u), readU32(mgrB + 0x54u),
                 slotIdx);
    }

    botw::GuestLocal<std::array<u8, 48>> fileArg;
    initFileDeviceLoadArg(fileArg.ptr()->data());
    callVoid(0x030b0cb8u, fileArg.ptr()->data(), pathBuf.ptr()->data());
    writeU32(fileArg.ptr()->data() + 0x10u, readU32(self + 0x1cu));
    openFileWithFormattedArg(readGuestPtr(0x1046c86cu), fileArg.ptr()->data());
}

u32 isCafeSaveFileExist(u8* self, u8* outExists, u8* pathStr) {
    botw::GuestLocal<std::array<u8, 100>> statBuf;
    const s32 status = queryCafeSaveStat(self, pathStr, statBuf.ptr()->data());
    if (status == 0) {
        writeU8(outExists, static_cast<u8>(readU8(statBuf.ptr()->data()) >> 7));
        return 1u;
    }
    if (status == -6) {
        writeU8(outExists, 0u);
        return 1u;
    }
    return 0u;
}

void loadThreeResFilesAndProcess(u8* param1, u8* heap, u8* pathA, u8* pathB, u8* pathC) {
    botw::GuestLocal<std::array<u8, 48>> fileArg;
    initFileDeviceLoadArg(fileArg.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> safeStr;
    writeU32(safeStr.ptr()->data() + 0x00u, toGuestAddr(pathA));
    writeU32(safeStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, fileArg.ptr()->data(), safeStr.ptr()->data());
    writeU32(fileArg.ptr()->data() + 0x10u, toGuestAddr(heap));
    writeU32(fileArg.ptr()->data() + 0x14u, 0xffffffc0u);
    u8* const resA = openFileWithFormattedArg(readGuestPtr(0x1046c86cu), fileArg.ptr()->data());

    writeU32(safeStr.ptr()->data() + 0x00u, toGuestAddr(pathB));
    writeU32(safeStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, fileArg.ptr()->data(), safeStr.ptr()->data());
    u8* const resB = openFileWithFormattedArg(readGuestPtr(0x1046c86cu), fileArg.ptr()->data());

    writeU32(safeStr.ptr()->data() + 0x00u, toGuestAddr(pathC));
    writeU32(safeStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, fileArg.ptr()->data(), safeStr.ptr()->data());
    writeU32(fileArg.ptr()->data() + 0x14u, 0x40u);
    u8* const resC = openFileWithFormattedArg(readGuestPtr(0x1046c86cu), fileArg.ptr()->data());

    callVoid(0x030a3904u, param1, heap, resA, resB, resC);
    callVoid(0x03098f90u, readGuestPtr(0x1046c86cu), resA);
    callVoid(0x03098f90u, readGuestPtr(0x1046c86cu), resB);
}

void initGraphicsDefaultMatricesAlt(u8* dstA, u8* dstB) {
    if (readGuestU32(0x1054ae3cu) == 0u) {
        for (u32 i = 0u; i < 36u; ++i) {
            const u32 srcAddr = 0x1027d068u + static_cast<u32>(kGfxAltMatrixSelectors[i]) * 4u;
            writeGuestU32(0x1054ac44u + i * 4u, readGuestU32(srcAddr));
        }
        writeGuestU32(0x1054ae3cu, 1u);
    }
    if (dstA != nullptr) {
        callVoid(0x04004fd0u, dstA, guestPtr(0x1054ac44u), 0x90u, 0u);
    }
    if (dstB != nullptr) {
        callVoid(0x04004fd0u, dstB, guestPtr(0x1027d014u), 0x0cu, 0u);
    }
}

u8* openCafeSaveDir(u8* self, u8* outHandle, u8* pathStr) {
    botw::GuestLocal<std::array<u8, 2692>> cmdBlock;
    callVoid(0x04004ed8u, cmdBlock.ptr()->data());
    u8* const fsClient = callPtr(0x03092d38u, self);
    u8* const dirHandle = callPtr(0x030937ccu, self, outHandle);

    botw::GuestLocal<std::array<u8, 268>> formattedPath;
    initBufferedFixedSafeString(formattedPath.ptr()->data(), 0x100u, 0x1025f02cu);
    callVoid(readGuestU32(readU32(self + 0x50u) + 0xfcu), self, formattedPath.ptr()->data(),
             pathStr);
    callVoid(readGuestU32(readU32(formattedPath.ptr()->data() + 0x04u) + 0x1cu),
             formattedPath.ptr()->data());

    const s32 status =
        static_cast<s32>(callU32(0x04004ee8u, fsClient, cmdBlock.ptr()->data(),
                                 guestPtr(readU32(formattedPath.ptr()->data())), dirHandle, 0xeau));
    writeU32(self + 0x58u, static_cast<u32>(status));
    return status == 0 ? self : nullptr;
}

void formatActorTypeAndDesc(u8* actorNameSafeStr, u8* outTypeBufStr, u8* outDescBufStr) {
    const u8 nul = readGuestU8(0x10263a00u);
    if (readGuestU8(readU32(actorNameSafeStr)) == nul) {
        return;
    }

    botw::GuestLocal<std::array<u8, 76>> tempBufStr;
    initBufferedFixedSafeString(tempBufStr.ptr()->data(), 0x40u, 0x1025d768u);
    callVoid(0x03083154u, actorNameSafeStr, tempBufStr.ptr()->data());

    if (outTypeBufStr != nullptr) {
        callVoid(readGuestU32(readU32(tempBufStr.ptr()->data() + 0x04u) + 0x1cu),
                 tempBufStr.ptr()->data());
        botw::GuestLocal<be<u32>> resolvedStr;
        callVoid(0x0310f1a0u, readGuestPtr(0x1046ca84u), resolvedStr.ptr(),
                 guestPtr(readU32(tempBufStr.ptr()->data())));
        callVoid(0x030b0e10u, outTypeBufStr, guestPtr(0x1025dd78u),
                 guestPtr(static_cast<u32>(*resolvedStr)));
    }

    if (outDescBufStr != nullptr) {
        callVoid(readGuestU32(readU32(tempBufStr.ptr()->data() + 0x04u) + 0x1cu),
                 tempBufStr.ptr()->data());
        callVoid(0x030b0e10u, outDescBufStr, guestPtr(0x1025dd70u),
                 guestPtr(readU32(tempBufStr.ptr()->data())));
    }
}

void formatSaveDrivePath(u8* self, u8* dstBufSafeStr, u8* subPathSafeStr) {
    botw::GuestLocal<std::array<u8, 268>> fullPath;
    initBufferedFixedSafeString(fullPath.ptr()->data(), 0x100u, 0x1025f02cu);

    botw::GuestLocal<std::array<u8, 80>> driveStr;
    u8* const drivePtr =
        callPtr(0x03094a3cu, driveStr.ptr()->data(), guestPtr(0x1025f2b4u), readU32(self + 0x54u));
    callVoid(readGuestU32(readU32(drivePtr + 0x04u) + 0x1cu), drivePtr);
    u8* const driveCstr = guestPtr(readU32(drivePtr));

    callVoid(readGuestU32(readU32(subPathSafeStr + 0x04u) + 0x1cu), subPathSafeStr);
    callVoid(0x0309b394u, fullPath.ptr()->data(), driveCstr, guestPtr(readU32(subPathSafeStr)));
    callVoid(0x0309b85cu, fullPath.ptr()->data(), 0x2fu);

    callVoid(readGuestU32(readU32(dstBufSafeStr + 0x04u) + 0x1cu), dstBufSafeStr);
    u8* const dstCstr = guestPtr(readU32(dstBufSafeStr));

    callVoid(readGuestU32(readU32(fullPath.ptr()->data() + 0x04u) + 0x1cu), fullPath.ptr()->data());
    callVoid(0x030b48e8u, dstCstr, readU32(dstBufSafeStr + 0x08u),
             guestPtr(readU32(fullPath.ptr()->data())), 0xffffffffu);
}

void initFileDeviceNode0309ed98(u8* self, u8* callParam1, u8* callParam2, u8* callParam3) {
    callVoid(readGuestU32(readU32(self) + 0x5cu), self, callParam1, callParam2, callParam3);

    botw::GuestLocal<std::array<u8, 8>> strPair;
    writeU32(strPair.ptr()->data() + 0x00u, 0x10260264u);
    writeU32(strPair.ptr()->data() + 0x04u, 0x10263910u);

    u8* const objA = callPtr(0x030a5fa0u, 0u, strPair.ptr()->data(), callParam1, 4u, 1u, 0u);
    const u32 slotRes = callU32(readGuestU32(readU32(self) + 0x74u), self, objA);
    writeU32(self + 0x20u, slotRes);
    callVoid(readGuestU32(readU32(objA + 0x0cu) + 0x2cu), objA);
    writeU32(self + 0x24u, toGuestAddr(objA));

    botw::GuestLocal<std::array<u8, 28>> infoBuf;
    callVoid(0x030a2b20u, infoBuf.ptr()->data(), callParam2);
    writeU32(infoBuf.ptr()->data() + 0x10u, toGuestAddr(callParam1));
    writeU32(infoBuf.ptr()->data() + 0x14u, toGuestAddr(self));
    const u32 a3Field0 = readU32(callParam3 + 0x00u);
    if (a3Field0 != 0u) {
        writeU32(infoBuf.ptr()->data() + 0x04u, a3Field0);
    }
    const s32 a3Field1 = static_cast<s32>(readU32(callParam3 + 0x04u));
    if (a3Field1 != -1) {
        writeU32(infoBuf.ptr()->data() + 0x08u, static_cast<u32>(a3Field1));
    }

    const u32 res7 = callU32(0x030a18b8u, infoBuf.ptr()->data());
    writeU32(self + 0x1cu, res7);
    callVoid(readGuestU32(readU32(self) + 0x6cu), self);
    callVoid(readGuestU32(readU32(self) + 0x64u), self, callParam1);
}

u32 lookupMessageText03082c70(u8* archiveNameStr, u8* keySafeStr, u8* outWideStr) {
    u8* const entry = callPtr(0x03a37d9cu, readGuestPtr(0x1047e628u), archiveNameStr);
    if (entry == nullptr) {
        callVoid(0x03a38d9cu, outWideStr, guestPtr(0x105494d4u));
        return 1u;
    }

    callVoid(readGuestU32(readU32(keySafeStr + 0x04u) + 0x1cu), keySafeStr);
    botw::GuestLocal<std::array<u8, 12>> tmpWideStr;
    callVoid(0x03a38ad0u, entry, tmpWideStr.ptr()->data(), guestPtr(readU32(keySafeStr)));
    callVoid(0x03a38d9cu, outWideStr, tmpWideStr.ptr()->data());

    const u32 outPtrAddr = readU32(outWideStr);
    if (outPtrAddr == 0u) {
        callVoid(0x03a38d9cu, outWideStr, guestPtr(0x105494ccu));
        return 2u;
    }
    if (readGuestU16(outPtrAddr) == readGuestU16(0x10263a02u)) {
        callVoid(0x03a38d9cu, outWideStr, guestPtr(0x105494dcu));
    }
    return 0u;
}

void drawQuad2D030a5294(u8* self, u8* quadArg) {
    const f32 valA = readF32(quadArg + 0x0cu);
    const f32 valB = readF32(quadArg + 0x10u);
    const f32 valC = readGuestF32(0x10260c50u);

    botw::GuestLocal<std::array<u8, 48>> mtxBuf;
    botw::GuestLocal<std::array<u8, 52>> xformBuf;

    if (readU8(quadArg + 0x34u) == 0u) {
        botw::GuestLocal<std::array<u8, 12>> vecBuf;
        writeF32(vecBuf.ptr()->data() + 0x00u, valA);
        writeF32(vecBuf.ptr()->data() + 0x04u, valB);
        writeF32(vecBuf.ptr()->data() + 0x08u, valC);
        callVoid(0x02523e94u, mtxBuf.ptr()->data(), vecBuf.ptr()->data(), quadArg);
    } else {
        const f32 c4c = readGuestF32(0x10260c4cu);
        const f32 c54 = readGuestF32(0x10260c54u);
        botw::GuestLocal<std::array<u8, 24>> argPair;
        writeF32(argPair.ptr()->data() + 0x00u, valB);
        writeF32(argPair.ptr()->data() + 0x04u, valA);
        writeF32(argPair.ptr()->data() + 0x08u, valC);
        writeF32(argPair.ptr()->data() + 0x0cu, c4c);
        writeF32(argPair.ptr()->data() + 0x10u, c4c);
        writeF32(argPair.ptr()->data() + 0x14u, c54);
        callVoid(0x0243f28cu, mtxBuf.ptr()->data(), argPair.ptr()->data(),
                 argPair.ptr()->data() + 0x0cu, quadArg);
    }

    callVoid(0x03c6fe90u, guestPtr(readU32(self)), mtxBuf.ptr()->data(), xformBuf.ptr()->data());
    u8* const drawer = callPtr(0x030a51ccu);
    callVoid(readGuestU32(readU32(drawer) + 0x2cu), drawer, guestPtr(readU32(self + 0x0cu)),
             xformBuf.ptr()->data(), quadArg + 0x14u, quadArg + 0x24u);
}

void calcProjectionMatrix030c1990(u8* proj, u8* outMtx) {
    const f32 nearA = readF32(proj + 0x94u);
    const f32 twoNear = nearA + nearA;
    const f32 fA = twoNear * readF32(proj + 0xa8u);
    const f32 fB = fA * readF32(proj + 0xacu);
    const f32 kScale = readGuestF32(0x1027b4b8u);
    const f32 fC = fB * readF32(proj + 0xb0u);
    const f32 fD = fB * kScale;
    const f32 fE = fA * readF32(proj + 0xb4u);
    const f32 fF = fA * kScale;

    const f32 left = fC - fD;
    const f32 right = fD + fC;
    const f32 bottom = fE - fF;
    const f32 top = fF + fE;

    const f32 one = readGuestF32(0x1027b494u);
    const f32 zero = readGuestF32(0x1027b490u);
    const f32 invW = one / (right - left);

    writeF32(outMtx + 0x04u, zero);
    writeF32(outMtx + 0x10u, zero);
    writeF32(outMtx + 0x00u, twoNear * invW);
    writeF32(outMtx + 0x0cu, zero);

    const f32 invH = one / (top - bottom);
    writeF32(outMtx + 0x08u, (right + left) * invW);
    writeF32(outMtx + 0x1cu, zero);
    writeF32(outMtx + 0x18u, (top + bottom) * invH);

    const f32 nearB = readF32(proj + 0x94u);
    writeF32(outMtx + 0x14u, (nearB + nearB) * invH);

    const f32 farA = readF32(proj + 0x98u);
    const f32 nearC = readF32(proj + 0x94u);
    writeF32(outMtx + 0x20u, zero);
    writeF32(outMtx + 0x24u, zero);

    const f32 invDepth = one / (farA - nearC);
    writeF32(outMtx + 0x28u, -((readF32(proj + 0x98u) + readF32(proj + 0x94u)) * invDepth));

    const f32 farB = readF32(proj + 0x98u);
    const f32 nearD = readF32(proj + 0x94u);
    writeF32(outMtx + 0x34u, zero);
    writeF32(outMtx + 0x38u, readGuestF32(0x1027b4ccu));
    writeF32(outMtx + 0x30u, zero);
    writeF32(outMtx + 0x3cu, zero);
    writeF32(outMtx + 0x2cu, -((farB + farB) * nearD * invDepth));
}

void initSeadStaticUnit0315def4() {
    writeGuestU32(0x1054b58cu, readGuestU32(0x102883ecu));
    writeGuestU32(0x1054b594u, 0x008004efu);
    writeGuestU32(0x1054b588u, 0u);
    writeGuestU32(0x1054b590u, readGuestU32(0x102883f0u));

    writeGuestU64(0x1054b578u, callU64(0x040050a8u));
    writeGuestU32(0x1054b580u, 0u);
    writeGuestU32(0x1054b584u, 0u);

    writeGuestU32(0x1054b598u, 0x1054b5a4u);
    writeGuestU32(0x1054b59cu, 0x10263950u);
    writeGuestU32(0x1054b5a0u, 0x40u);
    callVoid(0x030b0fbcu, guestPtr(0x1054b598u));
    writeGuestU8(readGuestU32(0x1054b598u), readGuestU8(0x10263a00u));
    writeGuestU32(0x1054b59cu, 0x10288280u);

    callVoid(0x0420ce6cu, guestPtr(0x1046cd14u));
    writeGuestU32(0x1054b570u, 3u);
    writeGuestU32(0x1054b574u, 0x1046cd3cu);

    const f32 zeroVal = readGuestF32(0x102883b0u);
    writeGuestF32(0x1054b5e4u, zeroVal);
    writeGuestF32(0x1054b5e8u, zeroVal);
    writeGuestF32(0x1054b5ecu, zeroVal);
}

u32 isSaveDataEntryExist(u8* self, u8* outExists, u8* pathSafeStr) {
    botw::GuestLocal<std::array<u8, 100>> statBuf;
    const s32 status = querySaveDataStat(self, pathSafeStr, statBuf.ptr()->data());
    if (status == 0) {
        writeU8(outExists, (readU32(statBuf.ptr()->data()) & 0xc0000000u) == 0u ? 1u : 0u);
        return 1u;
    }
    if (status == -6) {
        writeU8(outExists, 0u);
        return 1u;
    }
    return 0u;
}

u32 initPtclResourceSetWithHeader(u8* self, u8* initInfo) {
    if (callU32(0x030c66dcu, self) == 0u) {
        return 0u;
    }

    u8* const resData = callPtr(0x030c81c0u, readU32(self + 0x174u));
    const u32 numFrames = callU32(0x03c17718u, self + 4u, resData);
    writeU32(self + 0x164u, numFrames);

    u32 frameSize = 0u;
    if (numFrames != 0u) {
        const f32 scaled = static_cast<f32>(numFrames) * readF32(initInfo);
        const f32 limit = readGuestF32(0x1027ba18u);
        if (!(scaled < limit)) {
            frameSize = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled - limit))) + 0x80000000u;
        } else {
            frameSize = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled)));
        }
    }

    return initPtclResourceSet(self, resData, frameSize, readU32(initInfo + 0x04u),
                               readU32(initInfo + 0x08u), guestPtr(readU32(initInfo + 0x0cu)));
}

void createSingleFileDeviceThread030a832c(u8* outPtr, u8* heap, u8* nameCstr, u32 maxEntries,
                                          u32 opt) {
    if (readU32(outPtr) != 0u) {
        return;
    }

    u8* const allocObj = callPtr(0x04004fb8u, 8u);
    const u32 cap = callU32(0x04004fb0u, allocObj, 4u);
    if (cap < maxEntries) {
        maxEntries = cap;
    }

    u8* const buf = callPtr(0x04004f70u, allocObj, maxEntries, 4u);
    const u32 nameLen = callU32(0x030aa888u, nameCstr);
    u8* const heapMem = callPtr(readGuestU32(readU32(heap + 0x0cu) + 0x34u), heap, nameLen, 4u);

    botw::GuestLocal<std::array<u8, 8>> strPair;
    writeU32(strPair.ptr()->data() + 0x00u, 0x10260e14u);
    writeU32(strPair.ptr()->data() + 0x04u, 0x10263910u);

    const u32 created =
        callU32(0x030aa83cu, strPair.ptr()->data(), heapMem, nameLen, buf, maxEntries, opt);
    writeU32(outPtr, created);

    const s32 count = static_cast<s32>(readGuestU32(0x1054977cu));
    const s32 limit = static_cast<s32>(readGuestU32(0x10549780u));
    if (count < limit) {
        writeGuestU32(readGuestU32(0x10549784u) + static_cast<u32>(count) * 4u, created);
        writeGuestU32(0x1054977cu, static_cast<u32>(count + 1));
    }
}

u32 isSaveDataFileExist(u8* self, u8* outExists, u8* pathSafeStr) {
    botw::GuestLocal<std::array<u8, 100>> statBuf;
    const s32 status = querySaveDataStat(self, pathSafeStr, statBuf.ptr()->data());
    if (status == 0) {
        writeU8(outExists, static_cast<u8>(readU8(statBuf.ptr()->data()) >> 7));
        return 1u;
    }
    if (status == -6) {
        writeU8(outExists, 0u);
        return 1u;
    }
    return 0u;
}

void loadTwoResFilesAndProcess(u8* param1, u8* heap, u8* pathA, u8* pathB) {
    botw::GuestLocal<std::array<u8, 48>> fileArg;
    initFileDeviceLoadArg(fileArg.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> safeStr;
    writeU32(safeStr.ptr()->data() + 0x00u, toGuestAddr(pathA));
    writeU32(safeStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, fileArg.ptr()->data(), safeStr.ptr()->data());
    writeU32(fileArg.ptr()->data() + 0x10u, toGuestAddr(heap));
    writeU32(fileArg.ptr()->data() + 0x14u, 0xffffffc0u);
    u8* const resA = openFileWithFormattedArg(readGuestPtr(0x1046c86cu), fileArg.ptr()->data());

    writeU32(safeStr.ptr()->data() + 0x00u, toGuestAddr(pathB));
    writeU32(safeStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, fileArg.ptr()->data(), safeStr.ptr()->data());
    u8* const resB = openFileWithFormattedArg(readGuestPtr(0x1046c86cu), fileArg.ptr()->data());

    callVoid(0x030a2d9cu, param1, heap, resA, resB);
    callVoid(0x03098f90u, readGuestPtr(0x1046c86cu), resA);
    callVoid(0x03098f90u, readGuestPtr(0x1046c86cu), resB);
}

BOTW_EXPORT(0x030bfba0, &lerpColor4u8);
BOTW_EXPORT(0x03098e20, &openFileWithFormattedArg);
BOTW_EXPORT(0x0306db3c, &checkItemOrFlagStatus0306db3c);
BOTW_EXPORT(0x030c060c, &initSeadColorConstants);
BOTW_EXPORT(0x03092410, &initSeadFileDeviceConstants);
BOTW_EXPORT(0x03092d74, &openCafeSaveFile);
BOTW_EXPORT(0x03093554, &isCafeSaveEntryExist);
BOTW_EXPORT(0x03063488, &openTrackBlockSaveFile);
BOTW_EXPORT(0x03093694, &isCafeSaveFileExist);
BOTW_EXPORT(0x030a3e70, &loadThreeResFilesAndProcess);
BOTW_EXPORT(0x030dd2b0, &initGraphicsDefaultMatricesAlt);
BOTW_EXPORT(0x030937ec, &openCafeSaveDir);
BOTW_EXPORT(0x030835e8, &formatActorTypeAndDesc);
BOTW_EXPORT(0x03093bb4, &formatSaveDrivePath);
BOTW_EXPORT(0x0309ed98, &initFileDeviceNode0309ed98);
BOTW_EXPORT(0x03082c70, &lookupMessageText03082c70);
BOTW_EXPORT(0x030a5294, &drawQuad2D030a5294);
BOTW_EXPORT(0x030c1990, &calcProjectionMatrix030c1990);
BOTW_EXPORT(0x0315def4, &initSeadStaticUnit0315def4);
BOTW_EXPORT(0x03095940, &isSaveDataEntryExist);
BOTW_EXPORT(0x030c6ffc, &initPtclResourceSetWithHeader);
BOTW_EXPORT(0x030a832c, &createSingleFileDeviceThread030a832c);
BOTW_EXPORT(0x03095a48, &isSaveDataFileExist);
BOTW_EXPORT(0x030a3304, &loadTwoResFilesAndProcess);

} // namespace sead
