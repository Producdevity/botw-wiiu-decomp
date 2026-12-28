#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kFloatZeroAddr = 0x1021f534u;
[[maybe_unused]] constexpr u32 kFloatOneAddr = 0x1021f548u;
[[maybe_unused]] constexpr u32 kHudMgrGlobalAddr = 0x104698f8u;
[[maybe_unused]] constexpr u32 kWorldMapDataGlobalAddr = 0x1046d6acu;
[[maybe_unused]] constexpr u32 kOperatorNewAddr = 0x0308e578u;
[[maybe_unused]] constexpr u32 kOperatorNewAlignedAddr = 0x0308e5a0u;
[[maybe_unused]] constexpr u32 kPtrArrayFreeBufferAddr = 0x0308ead0u;
[[maybe_unused]] constexpr u32 kVecNewAddr = 0x0420cbd8u;
[[maybe_unused]] constexpr u32 kVecDeleteAddr = 0x0420cd64u;
[[maybe_unused]] constexpr u32 kAtExitRegisterAddr = 0x0420ce6cu;
[[maybe_unused]] constexpr u32 kMemMoveAddr = 0x0434bff8u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringInitAddr = 0x030b0fbcu;
[[maybe_unused]] constexpr u32 kBufferedSafeStringFormatAddr = 0x030b0e10u;
[[maybe_unused]] constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
[[maybe_unused]] constexpr u32 kFormatFixedSafeString64CtorAddr = 0x02ee72c4u;
[[maybe_unused]] constexpr u32 kEnumCriticalSectionAddr = 0x030ac724u;
[[maybe_unused]] constexpr u32 kEnumParseTextAddr = 0x030ac648u;
[[maybe_unused]] constexpr u32 kCriticalSectionLockAddr = 0x030bb668u;
[[maybe_unused]] constexpr u32 kCriticalSectionUnlockAddr = 0x030bb69cu;
[[maybe_unused]] constexpr u32 kLookupMapAreaAddr = 0x032af85cu;
[[maybe_unused]] constexpr u32 kHudPartArrayCount = 33u;
[[maybe_unused]] constexpr u32 kHudPartArrayStartOff = 0xa4u;
[[maybe_unused]] constexpr u32 kHudPartArrayStride = 0x0cu;
[[maybe_unused]] constexpr s32 kMaxBoundedStringLen = 0x80000;

struct UiUnit02ee66b0LazyEnumSpec {
    u32 guardFlagAddr;
    u32 tablePtrAddr;
    u32 textGuardFlagAddr;
    u32 textBufAddr;
    u32 tableArrAddr;
    u32 sourceTextAddr;
    u32 initVtblAddr;
    u32 finalVtblAddr;
    u32 dtorNodeAddr;
    u32 textBufCap;
    s32 expectedTextLen;
    u32 entryCount;
};

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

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
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestS32(u32 addr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<s32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *ptr = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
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

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtblAddr = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtblAddr + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] s32 boundedGuestStrLen(u32 strAddr, u8 nulByte) {
    if (readGuestU8(strAddr) == nulByte) {
        return 0;
    }
    s32 length = 0;
    u32 cursor = strAddr;
    while (true) {
        ++length;
        ++cursor;
        if (length > kMaxBoundedStringLen) {
            return 0;
        }
        if (readGuestU8(cursor) == nulByte) {
            return length;
        }
    }
}

[[maybe_unused]] void clearHudFlagBuffer(u8* self, u32 bufferFieldOff, u32 countFieldOff) {
    if (readPtr(self + bufferFieldOff) == nullptr) {
        return;
    }
    const u8* const hudMgr = readGuestPtr(kHudMgrGlobalAddr);
    const s32 count = readS32(hudMgr + countFieldOff);
    u32 index = 0u;
    for (s32 remaining = count; remaining > 0; --remaining) {
        u8* const flagObj = readPtr(self + bufferFieldOff);
        const u32 capacity = readU32(flagObj + 0x160u);
        u8* const bytes = readPtr(flagObj + 0x164u);
        writeU8(bytes + (index < capacity ? index : 0u), 0u);
        ++index;
    }
}

[[maybe_unused]] u32 resolveLazyEnumLabel(const UiUnit02ee66b0LazyEnumSpec& spec, u32 index) {
    if (readGuestS32(spec.guardFlagAddr) == 0) {
        writeGuestS32(spec.guardFlagAddr, 1);
        writeGuestU32(spec.tablePtrAddr, 0u);
    }
    if (index >= spec.entryCount) {
        return 0u;
    }
    if (readGuestU32(spec.tablePtrAddr) == 0u) {
        const u32 lockAddr = callU32(kEnumCriticalSectionAddr);
        callVoid(kCriticalSectionLockAddr, guestPtr(lockAddr));
        if (readGuestU32(spec.tablePtrAddr) == 0u) {
            u8 nulByte = readGuestU8(kNullCharAddr);
            u8* const textBuf = guestPtr(spec.textBufAddr);
            if (readGuestS32(spec.textGuardFlagAddr) == 0) {
                botw::GuestLocal<std::array<u8, 0x08>> srcStrLocal;
                u8* const srcStr = srcStrLocal.ptr()->data();
                writeU32(srcStr + 0x00u, spec.sourceTextAddr);
                writeU32(srcStr + 0x04u, kSafeStringVtblAddr);

                writeGuestU32(spec.textBufAddr + 0x00u, spec.textBufAddr + 0x0cu);
                writeGuestU32(spec.textBufAddr + 0x04u, kBufferedSafeStringVtblAddr);
                writeGuestU32(spec.textBufAddr + 0x08u, spec.textBufCap);
                writeGuestS32(spec.textGuardFlagAddr, 1);

                callVoid(kBufferedSafeStringInitAddr, textBuf);
                writeGuestU32(spec.textBufAddr + 0x04u, spec.initVtblAddr);
                const u32 dstAddr = readGuestU32(spec.textBufAddr + 0x00u);
                vcallAt<void>(srcStr, 0x04u, 0x1cu);
                const u32 srcAddr = readU32(srcStr + 0x00u);
                if (dstAddr == srcAddr) {
                    nulByte = readGuestU8(kNullCharAddr);
                    writeGuestU32(spec.textBufAddr + 0x04u, spec.finalVtblAddr);
                    callVoid(kAtExitRegisterAddr, guestPtr(spec.dtorNodeAddr));
                } else {
                    vcallAt<void>(srcStr, 0x04u, 0x1cu);
                    nulByte = readGuestU8(kNullCharAddr);
                    s32 copyLen = boundedGuestStrLen(readU32(srcStr + 0x00u), nulByte);
                    const s32 bufCap = static_cast<s32>(readGuestU32(spec.textBufAddr + 0x08u));
                    if (copyLen >= bufCap) {
                        copyLen = bufCap - 1;
                    }
                    callVoid(kMemMoveAddr, guestPtr(dstAddr), guestPtr(srcAddr),
                             static_cast<u32>(copyLen), 0u);
                    writeGuestU8(dstAddr + static_cast<u32>(copyLen), nulByte);
                    writeGuestU32(spec.textBufAddr + 0x04u, spec.finalVtblAddr);
                    callVoid(kAtExitRegisterAddr, guestPtr(spec.dtorNodeAddr));
                }
            }
            vcallAt<void>(textBuf, 0x04u, 0x1cu);
            if (boundedGuestStrLen(readGuestU32(spec.textBufAddr + 0x00u), nulByte) ==
                spec.expectedTextLen) {
                vcallAt<void>(textBuf, 0x04u, 0x1cu);
                callVoid(kEnumParseTextAddr, guestPtr(spec.tableArrAddr),
                         readGuestPtr(spec.textBufAddr + 0x00u), spec.entryCount);
            }
            writeGuestU32(spec.tablePtrAddr, spec.tableArrAddr);
        }
        callVoid(kCriticalSectionUnlockAddr, guestPtr(lockAddr));
    }
    const u32 tableAddr = readGuestU32(spec.tablePtrAddr);
    return readGuestU32(tableAddr + (index << 2u));
}

[[maybe_unused]] bool matchesGuestRtti(const u8* obj, u32 targetRttiAddr) {
    if (obj == nullptr) {
        return false;
    }
    u32 rttiAddr = vcallAt<u32>(obj, 0x08u, 0x14u);
    while (rttiAddr != 0u) {
        if (rttiAddr == targetRttiAddr) {
            return true;
        }
        rttiAddr = readGuestU32(rttiAddr);
    }
    return false;
}

[[maybe_unused]] void ensureRootRttiInitialized() {
    if (readGuestS32(0x10486668u) == 0) {
        writeGuestU32(0x10491704u, 0u);
        writeGuestS32(0x10486668u, 1);
    }
}

[[maybe_unused]] u8* allocAndInitHudPart(u8* heap, u32 zeroFloatBits, u32 oneFloatBits) {
    u8* const part = callPtr(kOperatorNewAlignedAddr, 0x4cu, heap, 4u);
    if (part == nullptr) {
        return nullptr;
    }
    callVoid(0x02ed6450u, part);
    writeU32(part + 0x1cu, 0u);
    writeU32(part + 0x20u, 0u);
    writeU32(part + 0x18u, 0x1021fed4u);
    writeU32(part + 0x24u, 0u);
    writeU32(part + 0x28u, 0u);
    writeU32(part + 0x2cu, 0u);
    writeU32(part + 0x18u, 0x102207bcu);

    u8* const transform = part + 0x30u;
    writeU32(transform + 0x00u, zeroFloatBits);
    writeU32(transform + 0x04u, zeroFloatBits);
    writeU32(transform + 0x08u, zeroFloatBits);
    writeU32(transform + 0x0cu, zeroFloatBits);
    writeU32(transform + 0x10u, oneFloatBits);
    writeU8(transform + 0x14u, 0u);
    writeU8(part + 0x48u, 0u);
    return part;
}

} // namespace

namespace uking::ui {

void releaseHudPartArrays_02edaaac(u8* self) {
    for (u32 arrayIdx = 0u; arrayIdx < kHudPartArrayCount; ++arrayIdx) {
        const u32 fieldOff = kHudPartArrayStartOff + arrayIdx * kHudPartArrayStride;
        const u32 count = readU32(self + fieldOff);
        u32 curAddr = readU32(self + fieldOff + 0x08u);
        const u32 endAddr = curAddr + (count << 2u);
        while (curAddr != endAddr) {
            u8* const elem = readGuestPtr(curAddr);
            if (elem != nullptr) {
                vcallAt<void>(elem, 0x18u, 0x1cu, 3u);
            }
            curAddr += 4u;
        }
        writeU32(self + fieldOff, 0u);
        callVoid(kPtrArrayFreeBufferAddr, self + fieldOff);
    }
}

void drawPinDebugInfo_02ee372c(u8* self) {
    if (callS32(0x02ead6a0u, readGuestPtr(kHudMgrGlobalAddr)) == 0) {
        return;
    }
    if (callS32(0x02ea48dcu, readGuestPtr(kHudMgrGlobalAddr)) == 0) {
        return;
    }

    const u32 zeroFloatBits = readGuestU32(kFloatZeroAddr);
    const u32 oneFloatBits = readGuestU32(kFloatOneAddr);
    const u32 stepYBits = readGuestU32(0x1021fcacu);

    botw::GuestLocal<std::array<u8, 0x8c>> drawCtxLocal;
    u8* const drawCtx = drawCtxLocal.ptr()->data();
    writeU32(drawCtx + 0x00u, 0u);
    writeU32(drawCtx + 0x04u, 3u);
    writeU32(drawCtx + 0x08u, kNullCharAddr);
    writeU32(drawCtx + 0x0cu, kSafeStringVtblAddr);
    writeU32(drawCtx + 0x10u, oneFloatBits);
    writeU32(drawCtx + 0x14u, 1u);
    writeU32(drawCtx + 0x18u, readGuestU32(0x1054a51cu));
    writeU32(drawCtx + 0x1cu, readGuestU32(0x1054a520u));
    writeU32(drawCtx + 0x20u, readGuestU32(0x1054a524u));
    writeU32(drawCtx + 0x24u, readGuestU32(0x1054a528u));
    writeU32(drawCtx + 0x28u, readGuestU32(0x1054a4fcu));
    writeU32(drawCtx + 0x2cu, readGuestU32(0x1054a500u));
    writeU32(drawCtx + 0x30u, readGuestU32(0x1054a504u));
    writeU32(drawCtx + 0x34u, readGuestU32(0x1054a508u));
    writeU32(drawCtx + 0x38u, zeroFloatBits);
    writeU32(drawCtx + 0x3cu, zeroFloatBits);
    writeU32(drawCtx + 0x40u, readGuestU32(0x1021fd1cu));
    writeU32(drawCtx + 0x44u, stepYBits);
    for (u32 off = 0x48u; off <= 0x6cu; off += 4u) {
        writeU32(drawCtx + off, zeroFloatBits);
    }
    writeU32(drawCtx + 0x70u, readGuestU32(0x1021fd18u));
    writeU32(drawCtx + 0x74u, zeroFloatBits);
    writeU32(drawCtx + 0x78u, zeroFloatBits);
    writeU32(drawCtx + 0x7cu, readGuestU32(0x1054a4fcu));
    writeU32(drawCtx + 0x80u, readGuestU32(0x1054a500u));
    writeU32(drawCtx + 0x84u, readGuestU32(0x1054a504u));
    writeU32(drawCtx + 0x88u, readGuestU32(0x1054a508u));

    u8* const selectedPin = callPtr(0x02edb66cu, self);
    if (selectedPin == nullptr) {
        u8* const coordSrc = callPtr(0x02eaa178u, readGuestPtr(kHudMgrGlobalAddr));
        botw::GuestLocal<std::array<u8, 0x08>> inputCoordLocal;
        botw::GuestLocal<std::array<u8, 0x08>> worldCoordLocal;
        u8* const inputCoord = inputCoordLocal.ptr()->data();
        u8* const worldCoord = worldCoordLocal.ptr()->data();
        writeU32(inputCoord + 0x00u, readU32(coordSrc + 0x00u));
        writeU32(inputCoord + 0x04u, readU32(coordSrc + 0x04u));
        callVoid(0x02ea8dd0u, readGuestPtr(kHudMgrGlobalAddr), inputCoord, worldCoord);

        u8* const mapData = readGuestPtr(kWorldMapDataGlobalAddr);
        const f32 worldX = std::bit_cast<f32>(readU32(worldCoord + 0x00u));
        const f32 worldZ = std::bit_cast<f32>(readU32(worldCoord + 0x04u));
        const u32 areaNameAddr =
            callU32(kLookupMapAreaAddr, mapData, mapData + 0x120u, worldX, worldZ);

        botw::GuestLocal<std::array<u8, 0x4c>> lineBufLocal;
        u8* const lineBuf = lineBufLocal.ptr()->data();
        writeU32(lineBuf + 0x00u, guestAddrOf(lineBuf + 0x0cu));
        writeU32(lineBuf + 0x04u, kBufferedSafeStringVtblAddr);
        writeU32(lineBuf + 0x08u, 0x40u);
        callVoid(kBufferedSafeStringInitAddr, lineBuf);
        writeU8(readPtr(lineBuf + 0x00u), readGuestU8(kNullCharAddr));
        writeU32(lineBuf + 0x04u, 0x1021e48cu);
        callVoid(kBufferedSafeStringFormatAddr, lineBuf, guestPtr(0x1021fd48u), areaNameAddr);
        callVoid(kSafeStringAssignAddr, drawCtx + 0x08u, lineBuf);
        return;
    }

    botw::GuestLocal<std::array<u8, 5u * 0x4cu>> linesLocal;
    u8* const lines = linesLocal.ptr()->data();
    callVoid(kVecNewAddr, lines, 5u, 0x4cu, 0x02ee7700u);

    const f32 posX = std::bit_cast<f32>(readU32(selectedPin + 0x18u));
    const f32 posY = std::bit_cast<f32>(readU32(selectedPin + 0x1cu));
    const f32 posZ = std::bit_cast<f32>(readU32(selectedPin + 0x20u));
    const f32 extra0 = std::bit_cast<f32>(readU32(selectedPin + 0x24u));
    const f32 extra1 = std::bit_cast<f32>(readU32(selectedPin + 0x28u));

    u8* const mapData = readGuestPtr(kWorldMapDataGlobalAddr);
    const u32 areaNameAddr = callU32(kLookupMapAreaAddr, mapData, mapData + 0x120u, posX, posZ);

    static constexpr UiUnit02ee66b0LazyEnumSpec kCategoryEnumSpec{
        0x104865d8u, 0x10491dc4u, 0x104865dcu, 0x10491a50u, 0x10491b48u, 0x1021f448u,
        0x1021e5a4u, 0x1021e5d4u, 0x10469adcu, 0xecu,       235,         26u,
    };
    const u32 categoryIdx = readU32(selectedPin + 0x10u);
    const u32 categoryLabel = resolveLazyEnumLabel(kCategoryEnumSpec, categoryIdx);
    callVoid(kBufferedSafeStringFormatAddr, lines + 0u * 0x4cu, guestPtr(0x1021fd64u),
             categoryLabel);

    static constexpr UiUnit02ee66b0LazyEnumSpec kSubTypeEnumSpec{
        0x104865d0u, 0x10491bbcu, 0x104865d4u, 0x10491bc0u, 0x10491998u, 0x1021f250u,
        0x1021e53cu, 0x1021e56cu, 0x10469ad0u, 0x1f5u,      500,         46u,
    };
    const u32 subTypeIdx = readU32(selectedPin + 0x0cu);
    const u32 subTypeLabel = resolveLazyEnumLabel(kSubTypeEnumSpec, subTypeIdx);
    callVoid(kBufferedSafeStringFormatAddr, lines + 1u * 0x4cu, guestPtr(0x1021fd7cu),
             subTypeLabel);

    callVoid(kBufferedSafeStringFormatAddr, lines + 2u * 0x4cu, guestPtr(0x1021fd48u),
             areaNameAddr);
    callVoid(kBufferedSafeStringFormatAddr, lines + 3u * 0x4cu, guestPtr(0x1021fd20u), posX, posY,
             posZ);
    callVoid(kBufferedSafeStringFormatAddr, lines + 4u * 0x4cu, guestPtr(0x1021fd8cu), extra0,
             extra1);

    const f32 stepY = std::bit_cast<f32>(stepYBits);
    for (u32 lineIdx = 0u; lineIdx < 5u; ++lineIdx) {
        const f32 curY = std::bit_cast<f32>(readU32(drawCtx + 0x74u));
        writeU32(drawCtx + 0x74u, std::bit_cast<u32>(curY - stepY));
        callVoid(kSafeStringAssignAddr, drawCtx + 0x08u, lines + lineIdx * 0x4cu);
    }
    callVoid(kVecDeleteAddr, lines, 5u, 0x4cu, 0x02ee745cu, 0u, 0u);
}

u8* constructHudPartManager_02eda1c4(u8* self, u32 owner) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x2c8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02f07670u, self, owner);
    writeU32(self + 0x10u, 0x102209dcu);

    for (u32 arrayIdx = 0u; arrayIdx < kHudPartArrayCount; ++arrayIdx) {
        const u32 fieldOff = kHudPartArrayStartOff + arrayIdx * kHudPartArrayStride;
        u8* const arrayPtr = self + fieldOff;
        writeU32(arrayPtr + 0x04u, 0u);
        writeU32(arrayPtr + 0x00u, 0u);
        writeU32(arrayPtr + 0x08u, 0u);
    }

    const u32 zeroFloatBits = readGuestU32(kFloatZeroAddr);
    const u32 oneFloatBits = readGuestU32(kFloatOneAddr);
    writeU8(self + 0x230u, 0u);
    writeU32(self + 0x234u, 0u);
    writeU32(self + 0x238u, 0u);
    writeU8(self + 0x23cu, 0u);
    writeU32(self + 0x240u, zeroFloatBits);
    writeU32(self + 0x244u, zeroFloatBits);
    writeU32(self + 0x248u, oneFloatBits);
    writeU32(self + 0x24cu, 0u);
    writeU32(self + 0x250u, 0u);
    writeU32(self + 0x254u, 0u);
    writeU32(self + 0x258u, 0u);

    for (u32 wordOff = 0u; wordOff < 0x48u; wordOff += 4u) {
        writeU32(self + 0x25cu + wordOff, 0u);
    }

    writeU32(self + 0x2a4u, 0u);
    writeU32(self + 0x2a8u, 0u);
    writeU32(self + 0x2acu, 0u);
    writeU32(self + 0x2b0u, 0u);
    callVoid(kVecNewAddr, self + 0x2b4u, 5u, 4u, 0x02ee7a94u);
    return self;
}

void resetHudPartArrays_02ee4490(u8* self) {
    clearHudFlagBuffer(self, 0x254u, 0x1acu);
    clearHudFlagBuffer(self, 0x258u, 0x1d4u);

    for (u32 arrayIdx = 0u; arrayIdx < kHudPartArrayCount; ++arrayIdx) {
        const u32 fieldOff = kHudPartArrayStartOff + arrayIdx * kHudPartArrayStride;
        const u32 count = readU32(self + fieldOff);
        u32 curAddr = readU32(self + fieldOff + 0x08u);
        const u32 endAddr = curAddr + (count << 2u);
        while (curAddr != endAddr) {
            u8* const elem = readGuestPtr(curAddr);
            vcallAt<void>(elem, 0x18u, 0x24u);
            curAddr += 4u;
        }
    }
}

void createLayoutHudParts_02ef41cc(u8* self, u8* heap, u8* baseNameStr, s32 count, u8* altNameStr) {
    botw::GuestLocal<std::array<u8, 0x08>> prefixStrLocal;
    botw::GuestLocal<std::array<u8, 0x4c>> primaryNameBufLocal;
    botw::GuestLocal<std::array<u8, 0x4c>> itemNameBufLocal;
    u8* const prefixStr = prefixStrLocal.ptr()->data();
    u8* const primaryNameBuf = primaryNameBufLocal.ptr()->data();
    u8* const itemNameBuf = itemNameBufLocal.ptr()->data();

    writeU32(prefixStr + 0x00u, 0x1021eaf8u);
    writeU32(prefixStr + 0x04u, kSafeStringVtblAddr);

    vcallAt<void>(prefixStr, 0x04u, 0x1cu);
    const u32 prefixCStr = readU32(prefixStr + 0x00u);
    vcallAt<void>(baseNameStr, 0x04u, 0x1cu);
    const u32 baseCStr = readU32(baseNameStr + 0x00u);
    callVoid(kFormatFixedSafeString64CtorAddr, primaryNameBuf, guestPtr(0x1021eb08u), prefixCStr,
             baseCStr, 0u);

    u8* basePane = callPtr(0x03009e04u, readPtr(self + 0xa0u), primaryNameBuf, 0u);
    if (readGuestS32(0x104866bcu) == 0) {
        writeGuestS32(0x104866bcu, 1);
        if (readGuestS32(0x10486670u) == 0) {
            writeGuestS32(0x10486670u, 1);
            ensureRootRttiInitialized();
            writeGuestU32(0x10491790u, 0x10491704u);
        }
        writeGuestU32(0x1049178cu, 0x10491790u);
    }
    if (!matchesGuestRtti(basePane, 0x1049178cu)) {
        basePane = nullptr;
    }

    u8* altPane = nullptr;
    if (readGuestU8(readU32(altNameStr + 0x00u)) != readGuestU8(kNullCharAddr)) {
        vcallAt<void>(prefixStr, 0x04u, 0x1cu);
        const u32 altPrefixCStr = readU32(prefixStr + 0x00u);
        vcallAt<void>(altNameStr, 0x04u, 0x1cu);
        const u32 altCStr = readU32(altNameStr + 0x00u);
        callVoid(kFormatFixedSafeString64CtorAddr, itemNameBuf, guestPtr(0x1021e29cu),
                 altPrefixCStr, altCStr);

        altPane = callPtr(0x03009f84u, readPtr(self + 0xa0u), itemNameBuf, 0u);
        if (readGuestS32(0x10491898u) == 0) {
            writeGuestS32(0x10491898u, 1);
            if (readGuestS32(0x1048845cu) == 0) {
                writeGuestS32(0x1048845cu, 1);
                if (readGuestS32(0x10486678u) == 0) {
                    writeGuestS32(0x10486678u, 1);
                    ensureRootRttiInitialized();
                    writeGuestU32(0x10491bb0u, 0x10491704u);
                }
                writeGuestU32(0x10491bb4u, 0x10491bb0u);
            }
            writeGuestU32(0x10491bb8u, 0x10491bb4u);
        }
        if (!matchesGuestRtti(altPane, 0x10491bb8u)) {
            altPane = nullptr;
        }
    }

    const u32 zeroFloatBits = readGuestU32(kFloatZeroAddr);
    const u32 oneFloatBits = readGuestU32(kFloatOneAddr);

    if (basePane == nullptr) {
        if (altPane == nullptr || count <= 0) {
            return;
        }
        writeU8(altPane + 0x44u, static_cast<u8>((readU8(altPane + 0x44u) & 0xfeu) + 1u));
        callVoid(0x03a3264cu, altPane, heap, static_cast<u32>(count));
        for (s32 remaining = count; remaining > 0; --remaining) {
            callVoid(0x02ead63cu, readGuestPtr(kHudMgrGlobalAddr), heap);
            u8* const part = allocAndInitHudPart(heap, zeroFloatBits, oneFloatBits);
            callVoid(0x02edcfccu, self, part, nullptr, altPane);
            callVoid(0x02ead67cu, readGuestPtr(kHudMgrGlobalAddr), heap, part);
        }
        return;
    }

    if (count <= 0) {
        u8* const childNode = readPtr(readPtr(basePane + 0xacu) + 0x0cu);
        u8* const parentNode = readPtr(childNode + 0x0cu);
        if (parentNode != nullptr) {
            callVoid(0x03c49ea8u, parentNode, childNode);
        }
        return;
    }

    if (altPane != nullptr) {
        writeU8(altPane + 0x44u, static_cast<u8>((readU8(altPane + 0x44u) & 0xfeu) + 1u));
        callVoid(0x03a3264cu, altPane, heap, static_cast<u32>(count));
    }

    for (s32 cloneIdx = count - 1; cloneIdx > 0; --cloneIdx) {
        vcallAt<void>(baseNameStr, 0x04u, 0x1cu);
        callVoid(kFormatFixedSafeString64CtorAddr, itemNameBuf, guestPtr(0x1021e3a4u),
                 readU32(baseNameStr + 0x00u), static_cast<u32>(cloneIdx));
        callVoid(0x02ead63cu, readGuestPtr(kHudMgrGlobalAddr), heap);
        u8* const part = allocAndInitHudPart(heap, zeroFloatBits, oneFloatBits);
        u8* const animNode = readPtr(basePane + 0xacu);
        u8* const clonedPane = callPtr(0x03009c58u, readPtr(self + 0xa0u), heap, 1u, animNode,
                                       itemNameBuf, basePane, 1u, 1u);
        callVoid(0x02edcfccu, self, part, clonedPane, altPane);
        callVoid(0x02ead67cu, readGuestPtr(kHudMgrGlobalAddr), heap, part);
    }

    u8* const rootPart = allocAndInitHudPart(heap, zeroFloatBits, oneFloatBits);
    callVoid(0x02edcfccu, self, rootPart, readPtr(basePane + 0xacu), altPane);
}

} // namespace uking::ui

BOTW_EXPORT(0x02edaaac, &uking::ui::releaseHudPartArrays_02edaaac);
BOTW_EXPORT(0x02ee372c, &uking::ui::drawPinDebugInfo_02ee372c);
BOTW_EXPORT(0x02eda1c4, &uking::ui::constructHudPartManager_02eda1c4);
BOTW_EXPORT(0x02ee4490, &uking::ui::resetHudPartArrays_02ee4490);
BOTW_EXPORT(0x02ef41cc, &uking::ui::createLayoutHudParts_02ef41cc);
