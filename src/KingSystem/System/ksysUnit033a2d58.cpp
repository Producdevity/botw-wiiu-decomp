#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kUnit033a2d58FnOSBlockMove = 0x04004fd0u;
constexpr u32 kUnit033a2d58FnOSBlockSet = 0x04004fd8u;
constexpr u32 kUnit033a2d58FnBufferedAssureTerm = 0x030b0fbcu;
constexpr u32 kUnit033a2d58FnSafeStringAssign = 0x030b0cb8u;
constexpr u32 kUnit033a2d58FnRandomGetU32 = 0x030c499cu;
constexpr u32 kUnit033a2d58FnGetActorNameSafeStr = 0x030e0578u;
constexpr u32 kUnit033a2d58FnGetActorMtxPtr = 0x030e3a9cu;
constexpr u32 kUnit033a2d58FnGetEntryName = 0x031378ecu;
constexpr u32 kUnit033a2d58FnGetEntryRotVec = 0x031380f0u;
constexpr u32 kUnit033a2d58FnGetEntryProc = 0x031385acu;
constexpr u32 kUnit033a2d58FnInitActorHandle = 0x031f9dc0u;
constexpr u32 kUnit033a2d58FnEcoGetAreaItems = 0x032aefb8u;
constexpr u32 kUnit033a2d58FnEcoFindAreaIndex = 0x032af85cu;
constexpr u32 kUnit033a2d58FnLayerBitIdx = 0x0332ebe4u;
constexpr u32 kUnit033a2d58FnLayerBitMask = 0x0332ec0cu;
constexpr u32 kUnit033a2d58FnResolveResourceEntry = 0x0339a630u;
constexpr u32 kUnit033a2d58FnGetSlotEntry = 0x0339ab74u;
constexpr u32 kUnit033a2d58FnCheckSlotEntry = 0x0339ab90u;
constexpr u32 kUnit033a2d58FnResolveItemTypeName = 0x0339c5c4u;
constexpr u32 kUnit033a2d58FnResolveSpecialDrop = 0x033a020cu;
constexpr u32 kUnit033a2d58FnIsHighPriorityThread = 0x0378f210u;

constexpr u32 kUnit033a2d58SafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit033a2d58FixedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kUnit033a2d58NullCharAddr = 0x10263a00u;
constexpr u32 kUnit033a2d58ZeroF32Addr = 0x102b90f0u;
constexpr u32 kUnit033a2d58OneF32Addr = 0x102b90f8u;
constexpr u32 kUnit033a2d58KeyStrInitVtblAddr = 0x102b9154u;
constexpr u32 kUnit033a2d58KeyStrFinalVtblAddr = 0x102b9184u;
constexpr u32 kUnit033a2d58ActorRttiBaseAddr = 0x102b9314u;
constexpr u32 kUnit033a2d58DropScaleF32Addr = 0x102b9a38u;
constexpr u32 kUnit033a2d58DropGroupBChoice1Addr = 0x102b9a3cu;
constexpr u32 kUnit033a2d58DropGroupBChoice2Addr = 0x102b9a58u;
constexpr u32 kUnit033a2d58DropEcoTagAddr = 0x102b9a74u;
constexpr u32 kUnit033a2d58DropGroupATagAddr = 0x102b9a84u;
constexpr u32 kUnit033a2d58DropGroupAChoice0Addr = 0x102b9a98u;
constexpr u32 kUnit033a2d58DropSpecialTagAddr = 0x102b9aacu;
constexpr u32 kUnit033a2d58DropGroupAChoice1Addr = 0x102b9abcu;
constexpr u32 kUnit033a2d58DropGroupAChoice2Addr = 0x102b9ad4u;
constexpr u32 kUnit033a2d58DropGroupBTagAddr = 0x102b9aecu;
constexpr u32 kUnit033a2d58DropGroupBChoice0Addr = 0x102b9b00u;
constexpr u32 kUnit033a2d58KeySuffixStrAddr = 0x102b9b1cu;
constexpr u32 kUnit033a2d58KeyDelimStrAddr = 0x102b9b24u;
constexpr u32 kUnit033a2d58KeyPrefixStrAddr = 0x102b9b28u;
constexpr u32 kUnit033a2d58GlobalRandomAddr = 0x1046c948u;
constexpr u32 kUnit033a2d58EcosystemGlobalAddr = 0x1046d6acu;
constexpr u32 kUnit033a2d58MaxDistSqAddr = 0x1046e21cu;
constexpr u32 kUnit033a2d58BaseProcMgrGlobalAddr = 0x1047c244u;
constexpr u32 kUnit033a2d58ActorRttiGuardAddr = 0x10486a90u;
constexpr u32 kUnit033a2d58ActorRttiInfoAddr = 0x10486a94u;
constexpr u32 kUnit033a2d58EmptySafeStringAddr = 0x10549fecu;
constexpr u32 kUnit033a2d58TagTableBaseAddr = 0x1054ccf0u;

constexpr s32 kUnit033a2d58MaxStrScan = 0x80000;
constexpr u32 kUnit033a2d58VisitedBitCap = 256u;
constexpr u32 kUnit033a2d58EcoMaxItems = 32u;
constexpr u32 kUnit033a2d58EcoItemStride = 0xd4u;
constexpr u32 kUnit033a2d58EcoItemCountOffset = 0x1a80u;
constexpr u32 kUnit033a2d58EntryStride = 0x10u;
constexpr u32 kUnit033a2d58EcoAreaCategory = 13u;

struct Unit033a2d58TagFlagEntry {
    u32 tableOffset;
    u32 flagMask;
};

constexpr std::array<Unit033a2d58TagFlagEntry, 24> kUnit033a2d58TagFlagTable = {{
    {0x00u, 0x00000001u}, {0x08u, 0x00000002u}, {0x10u, 0x00000004u}, {0x18u, 0x00000008u},
    {0x20u, 0x00000010u}, {0x28u, 0x00000040u}, {0x30u, 0x00000080u}, {0x38u, 0x00000400u},
    {0x40u, 0x00000100u}, {0x48u, 0x00000020u}, {0x50u, 0x00040000u}, {0x88u, 0x00040000u},
    {0x58u, 0x00080000u}, {0x60u, 0x00080000u}, {0x68u, 0x00080000u}, {0x70u, 0x00080000u},
    {0x78u, 0x00080000u}, {0x80u, 0x00080000u}, {0x90u, 0x00001040u}, {0x98u, 0x00001040u},
    {0xa0u, 0x00001000u}, {0xb0u, 0x00001080u}, {0xb8u, 0x00040101u}, {0xa8u, 0x00000001u},
}};

struct Unit033a2d58SafeString {
    botw::gptr<u8> stringTop;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(Unit033a2d58SafeString, 0x08);
BOTW_CHECK_OFFSET(Unit033a2d58SafeString, vtblAddr, 0x04);

struct Unit033a2d58FixedSafeString32 {
    botw::gptr<u8> stringTop;
    botw::be<u32> vtblAddr;
    botw::be<s32> bufferSize;
    std::array<u8, 0x20> buffer;
};
BOTW_CHECK_SIZE(Unit033a2d58FixedSafeString32, 0x2c);
BOTW_CHECK_OFFSET(Unit033a2d58FixedSafeString32, vtblAddr, 0x04);
BOTW_CHECK_OFFSET(Unit033a2d58FixedSafeString32, bufferSize, 0x08);
BOTW_CHECK_OFFSET(Unit033a2d58FixedSafeString32, buffer, 0x0c);

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<const botw::be<f64>>(addr));
}

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* readGuestPtr(u32 addr) {
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) {
    const u32 raw = readU32(ptr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

inline u8* addGuestOffset(u8* base, u32 offset) {
    const u32 addr = botw::host_to_guest(base) + offset;
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
}

inline u8* getBufferElem(const u8* bufHeader, u32 index, u32 stride) {
    const u32 count = readU32(bufHeader);
    const u32 dataAddr = readU32(bufHeader + 0x04u);
    const u32 elemAddr = index < count ? (dataAddr + index * stride) : dataAddr;
    return elemAddr != 0u ? botw::guest_to_host<u8>(elemAddr) : nullptr;
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
    const u32 vtblAddr = readU32(obj + vptrOffset);
    const u32 fnAddr = readGuestU32(vtblAddr + slotOffset);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
}

inline s32 fctiwzToS32(f32 value) {
    if (std::isnan(value)) {
        return static_cast<s32>(0x80000000u);
    }
    const f64 wide = static_cast<f64>(value);
    if (wide >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (wide <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(wide);
}

inline f64 s32ToF64Sub(u32 value, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(value ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

inline f32 floorToF32(f32 value, f64 s32Bias, f32 zeroVal) {
    const s32 truncVal = fctiwzToS32(value);
    const f32 truncF = static_cast<f32>(s32ToF64Sub(static_cast<u32>(truncVal), s32Bias));
    s32 floored = truncVal;
    if (truncF != value && value < zeroVal) {
        floored = truncVal - 1;
    }
    return static_cast<f32>(s32ToF64Sub(static_cast<u32>(floored), s32Bias));
}

inline u32 floatToCellCoord(f32 value, f32 signBias) {
    if (value < signBias) {
        return static_cast<u32>(fctiwzToS32(value));
    }
    return static_cast<u32>(fctiwzToS32(value - signBias)) + 0x80000000u;
}

inline s32 calcSafeStrLen(const u8* str, u8 term) {
    s32 len = 0;
    const u8* cursor = str;
    while (*cursor != term) {
        ++len;
        if (len > kUnit033a2d58MaxStrScan) {
            return 0;
        }
        ++cursor;
    }
    return len;
}

inline bool safeStringEqual(u8* lhsObj, u8* rhsObj, u8 term) {
    vcallAt<void>(lhsObj, 0x04u, 0x1cu);
    vcallAt<void>(lhsObj, 0x04u, 0x1cu);
    const u32 lhsAddr = readU32(lhsObj);
    vcallAt<void>(rhsObj, 0x04u, 0x1cu);
    const u32 rhsAddr = readU32(rhsObj);
    if (lhsAddr == rhsAddr) {
        return true;
    }
    const u8* lhsPtr = botw::guest_to_host<const u8>(lhsAddr);
    const u8* rhsPtr = botw::guest_to_host<const u8>(rhsAddr);
    for (u32 rem = static_cast<u32>(kUnit033a2d58MaxStrScan) + 1u; rem != 0u; --rem) {
        const u8 chL = *lhsPtr;
        if (chL != *rhsPtr) {
            return false;
        }
        if (chL == term) {
            return true;
        }
        ++lhsPtr;
        ++rhsPtr;
    }
    return false;
}

inline bool safeStringEqualCachedTerm(u8* lhsObj, u8* rhsObj, u8& cachedTerm, bool& termLoaded) {
    vcallAt<void>(lhsObj, 0x04u, 0x1cu);
    vcallAt<void>(lhsObj, 0x04u, 0x1cu);
    const u32 lhsAddr = readU32(lhsObj);
    vcallAt<void>(rhsObj, 0x04u, 0x1cu);
    const u32 rhsAddr = readU32(rhsObj);
    if (lhsAddr == rhsAddr) {
        return true;
    }
    if (!termLoaded) {
        cachedTerm = readGuestU8(kUnit033a2d58NullCharAddr);
        termLoaded = true;
    }
    const u8* lhsPtr = botw::guest_to_host<const u8>(lhsAddr);
    const u8* rhsPtr = botw::guest_to_host<const u8>(rhsAddr);
    for (u32 rem = static_cast<u32>(kUnit033a2d58MaxStrScan) + 1u; rem != 0u; --rem) {
        const u8 chL = *lhsPtr;
        if (chL != *rhsPtr) {
            return false;
        }
        if (chL == cachedTerm) {
            return true;
        }
        ++lhsPtr;
        ++rhsPtr;
    }
    return false;
}

inline void initFixedSafeString32(Unit033a2d58FixedSafeString32* strObj) {
    strObj->stringTop = strObj->buffer.data();
    strObj->vtblAddr = kUnit033a2d58FixedSafeStringVtblAddr;
    strObj->bufferSize = 0x20;
    callVoid(kUnit033a2d58FnBufferedAssureTerm, strObj);
    strObj->vtblAddr = kUnit033a2d58KeyStrInitVtblAddr;
}

inline void assignCopyFixed32(u8* dstObj, u8* srcObj, u8 term) {
    const u32 dstAddr = readU32(dstObj);
    vcallAt<void>(srcObj, 0x04u, 0x1cu);
    const u32 srcAddr = readU32(srcObj);
    if (dstAddr == srcAddr) {
        return;
    }
    vcallAt<void>(srcObj, 0x04u, 0x1cu);
    const u8* const srcPtr = readPtr(srcObj);
    s32 copyLen = calcSafeStrLen(srcPtr, term);
    const s32 capacity = readS32(dstObj + 0x08u);
    if (copyLen >= capacity) {
        copyLen = capacity - 1;
    }
    u8* const dstPtr = botw::guest_to_host<u8>(dstAddr);
    callVoid(kUnit033a2d58FnOSBlockMove, dstPtr, srcPtr, static_cast<u32>(copyLen), 0u);
    dstPtr[copyLen] = term;
}

inline void appendCopyFixed32(u8* dstObj, u8* srcObj, u8 term) {
    u8* const dstPtr = readPtr(dstObj);
    const s32 curLen = calcSafeStrLen(dstPtr, term);
    const s32 writePos = curLen < 0 ? 0 : curLen;
    vcallAt<void>(srcObj, 0x04u, 0x1cu);
    const u8* const srcPtr = readPtr(srcObj);
    s32 copyLen = calcSafeStrLen(srcPtr, term);
    const s32 remaining = readS32(dstObj + 0x08u) - writePos;
    if (copyLen >= remaining) {
        copyLen = remaining - 1;
    }
    if (copyLen > 0) {
        vcallAt<void>(srcObj, 0x04u, 0x1cu);
        u8* const dstTail = addGuestOffset(dstPtr, static_cast<u32>(writePos));
        callVoid(kUnit033a2d58FnOSBlockMove, dstTail, readPtr(srcObj), static_cast<u32>(copyLen),
                 0u);
        if (curLen < writePos + copyLen) {
            dstPtr[writePos + copyLen] = term;
        }
    }
}

inline s32 findSubstrIndex(u8* hayObj, u8* needleObj, u8 term) {
    vcallAt<void>(hayObj, 0x04u, 0x1cu);
    const s32 hayLen = calcSafeStrLen(readPtr(hayObj), term);
    vcallAt<void>(needleObj, 0x04u, 0x1cu);
    const s32 needleLen = calcSafeStrLen(readPtr(needleObj), term);
    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0) {
        return -1;
    }
    for (s32 start = 0; start <= maxStart; ++start) {
        botw::GuestLocal<Unit033a2d58SafeString> subView;
        subView->stringTop = addGuestOffset(readPtr(hayObj), static_cast<u32>(start));
        subView->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
        u8* const subPtrObj = reinterpret_cast<u8*>(subView.ptr());
        vcallAt<void>(subPtrObj, 0x04u, 0x1cu);
        vcallAt<void>(subPtrObj, 0x04u, 0x1cu);
        const u32 subAddr = readU32(subPtrObj);
        vcallAt<void>(needleObj, 0x04u, 0x1cu);
        const u32 needleAddr = readU32(needleObj);
        if (subAddr == needleAddr || needleLen < 1) {
            return start;
        }
        const u8* subCursor = botw::guest_to_host<const u8>(subAddr);
        const u8* needleCursor = botw::guest_to_host<const u8>(needleAddr);
        s32 rem = needleLen;
        while (*subCursor == *needleCursor) {
            if (*subCursor == term || rem == 1) {
                return start;
            }
            ++subCursor;
            ++needleCursor;
            --rem;
        }
    }
    return -1;
}

inline void mulMtx34RotByMtx33(u8* workMtx, const u8* stepMtx) {
    const f32 b00 = readF32(stepMtx + 0x00u);
    const f32 b01 = readF32(stepMtx + 0x04u);
    const f32 b02 = readF32(stepMtx + 0x08u);
    const f32 b10 = readF32(stepMtx + 0x0cu);
    const f32 b11 = readF32(stepMtx + 0x10u);
    const f32 b12 = readF32(stepMtx + 0x14u);
    const f32 b20 = readF32(stepMtx + 0x18u);
    const f32 b21 = readF32(stepMtx + 0x1cu);
    const f32 b22 = readF32(stepMtx + 0x20u);

    for (u32 row = 0u; row < 3u; ++row) {
        u8* const rowPtr = workMtx + row * 0x10u;
        const f32 w0 = readF32(rowPtr + 0x00u);
        const f32 w1 = readF32(rowPtr + 0x04u);
        const f32 w2 = readF32(rowPtr + 0x08u);
        const f32 out0 = std::fmaf(b20, w2, std::fmaf(b10, w1, b00 * w0));
        const f32 out1 = std::fmaf(b21, w2, std::fmaf(b11, w1, b01 * w0));
        const f32 out2 = std::fmaf(w2, b22, std::fmaf(w0, b02, w1 * b12));
        writeF32(rowPtr + 0x00u, out0);
        writeF32(rowPtr + 0x04u, out1);
        writeF32(rowPtr + 0x08u, out2);
    }
}

template <std::size_t N>
inline void addRayCastLayers(u8* rayObj, const std::array<u32, N>& layers) {
    u8* const filterObj = readPtr(rayObj + 0x04u);
    for (const u32 layer : layers) {
        botw::GuestLocal<botw::be<u32>> maskArg(layer);
        const u32 bit = callU32(kUnit033a2d58FnLayerBitMask, maskArg.ptr());
        botw::GuestLocal<botw::be<u32>> idxArg(layer);
        const u32 wordIdx = callU32(kUnit033a2d58FnLayerBitIdx, idxArg.ptr());
        const u32 wordOff = wordIdx < 2u ? wordIdx * 4u : 0u;
        u8* const setPtr = filterObj + 0x0cu + wordOff;
        u8* const clrPtr = filterObj + 0x14u + wordOff;
        writeU32(setPtr, readU32(setPtr) | bit);
        writeU32(clrPtr, readU32(clrPtr) & ~bit);
    }
}

inline u32 pickRandomDropFromGroup(u8* outSafeStr, const std::array<u32, 3>& choiceAddrs) {
    const u32 randVal =
        callU32(kUnit033a2d58FnRandomGetU32, readGuestPtr(kUnit033a2d58GlobalRandomAddr));
    const u32 choice = static_cast<u32>((static_cast<u64>(randVal) * 3ull) >> 32u);
    if (choice < choiceAddrs.size()) {
        botw::GuestLocal<Unit033a2d58SafeString> chosenStr;
        chosenStr->stringTop = guestPtr(choiceAddrs[choice]);
        chosenStr->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
        vcallAt<void>(outSafeStr, 0x04u, 0x14u, chosenStr.ptr());
        return 1u;
    }
    vcallAt<void>(outSafeStr, 0x04u, 0x14u, guestPtr(kUnit033a2d58EmptySafeStringAddr));
    return 0u;
}

inline void writeRawVec3(u8* dst, u32 xBits, u32 yBits, u32 zBits) {
    writeU32(dst + 0x04u, yBits);
    writeU32(dst + 0x00u, xBits);
    writeU32(dst + 0x08u, zBits);
}

#endif

} // namespace

namespace ksys {

u32 updateMatchingEntries_0339ac84(u8* self, u8* actor, s32 checkDist, u8* outProcArray,
                                   u32 extraArg) {
#if BOTW_GUEST_LAYOUT
    u8* const procMgr = readGuestPtr(kUnit033a2d58BaseProcMgrGlobalAddr);
    if (procMgr == nullptr || callU32(kUnit033a2d58FnIsHighPriorityThread, procMgr) == 0u) {
        return 0u;
    }

    u8* const ownerSub = readPtr(self + 0x4fcu);
    if (ownerSub == nullptr) {
        return 1u;
    }
    u8* const container = readPtr(ownerSub + 0x28u);
    if (container == nullptr) {
        return 1u;
    }
    u8* const entryBuf = addGuestOffset(container, 0x20u);
    if (entryBuf == nullptr) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x20>> visitedBits;
    callVoid(kUnit033a2d58FnOSBlockSet, visitedBits.ptr()->data(), 0u, 0x20u);

    const s32 entryCount = readS32(entryBuf);
    const bool hasActor = readU32(actor + 0x04u) != 0u;
    f32 actorX = 0.0f;
    f32 actorZ = 0.0f;
    if (hasActor) {
        u8* const actorMtx = callPtr(kUnit033a2d58FnGetActorMtxPtr, actor);
        actorX = readF32(actorMtx + 0x0cu);
        actorZ = readF32(actorMtx + 0x2cu);
    } else {
        const f32 zeroVal = readGuestF32(kUnit033a2d58ZeroF32Addr);
        actorX = zeroVal;
        actorZ = zeroVal;
    }

    if (entryCount <= 0) {
        return 1u;
    }

    const u8 term = readGuestU8(kUnit033a2d58NullCharAddr);
    u8* const visitedBytes = visitedBits.ptr()->data();

    for (s32 idx = 0; idx < entryCount; ++idx) {
        const u32 uIdx = static_cast<u32>(idx);
        const u32 wordOff = static_cast<u32>(idx >> 5) * 4u;
        const u32 bitMask = 1u << (uIdx & 31u);
        if (uIdx < kUnit033a2d58VisitedBitCap &&
            (readU32(visitedBytes + wordOff) & bitMask) != 0u) {
            continue;
        }

        u8* const elemPtr = getBufferElem(entryBuf, uIdx, kUnit033a2d58EntryStride);
        u8* const entryObj = callPtr(kUnit033a2d58FnGetSlotEntry, elemPtr);
        if (entryObj == nullptr) {
            continue;
        }

        if (uIdx < kUnit033a2d58VisitedBitCap) {
            writeU32(visitedBytes + wordOff, readU32(visitedBytes + wordOff) | bitMask);
        }

        if (hasActor) {
            botw::GuestLocal<Unit033a2d58SafeString> entryNameSs;
            entryNameSs->stringTop = callPtr(kUnit033a2d58FnGetEntryName, entryObj);
            entryNameSs->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
            u8* const actorNameSs = callPtr(kUnit033a2d58FnGetActorNameSafeStr, actor);
            vcallAt<void>(actorNameSs, 0x04u, 0x1cu);
            if (!safeStringEqual(actorNameSs, reinterpret_cast<u8*>(entryNameSs.ptr()), term)) {
                continue;
            }
        }

        u32 bestMatch = callU32(kUnit033a2d58FnCheckSlotEntry, entryObj, actor, extraArg, uIdx);
        const f32 anchorX = readF32(entryObj + 0x38u);
        const f32 anchorZ = readF32(entryObj + 0x40u);
        f32 bestY = readF32(entryObj + 0x3cu);
        u8* bestProc = callPtr(kUnit033a2d58FnGetEntryProc, entryObj);

        botw::GuestLocal<Unit033a2d58SafeString> baseNameSs;
        baseNameSs->stringTop = callPtr(kUnit033a2d58FnGetEntryName, entryObj);
        baseNameSs->vtblAddr = kUnit033a2d58SafeStringVtblAddr;

        bool inRange = false;
        if (hasActor) {
            if (checkDist == 0) {
                inRange = true;
            } else {
                const f32 dz = anchorZ - actorZ;
                const f32 dx = anchorX - actorX;
                const f32 distSq = std::fmaf(dx, dx, dz * dz);
                if (distSq < readGuestF32(kUnit033a2d58MaxDistSqAddr)) {
                    inRange = true;
                }
            }
        }

        if (bestProc != nullptr) {
            if (bestMatch == 0u) {
                writeU8(bestProc + 0x431u, 0u);
                if (inRange && outProcArray != nullptr) {
                    callVoid(kUnit033a2d58FnInitActorHandle, outProcArray, bestProc);
                }
            } else {
                writeU8(bestProc + 0x431u, 1u);
            }
        }

        for (s32 otherIdx = idx + 1; otherIdx < entryCount; ++otherIdx) {
            const u32 uOtherIdx = static_cast<u32>(otherIdx);
            u8* const otherElem = getBufferElem(entryBuf, uOtherIdx, kUnit033a2d58EntryStride);
            u8* const otherEntry = callPtr(kUnit033a2d58FnGetSlotEntry, otherElem);
            if (otherEntry == nullptr) {
                continue;
            }

            botw::GuestLocal<Unit033a2d58SafeString> otherNameSs;
            otherNameSs->stringTop = callPtr(kUnit033a2d58FnGetEntryName, otherEntry);
            otherNameSs->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
            if (!safeStringEqual(reinterpret_cast<u8*>(baseNameSs.ptr()),
                                 reinterpret_cast<u8*>(otherNameSs.ptr()), term)) {
                continue;
            }

            const f32 otherX = readF32(otherEntry + 0x38u);
            const f32 otherY = readF32(otherEntry + 0x3cu);
            const f32 otherZ = readF32(otherEntry + 0x40u);
            const u32 otherMatch =
                callU32(kUnit033a2d58FnCheckSlotEntry, otherEntry, actor, extraArg, uOtherIdx);
            if (uOtherIdx < kUnit033a2d58VisitedBitCap) {
                const u32 otherWordOff = static_cast<u32>(otherIdx >> 5) * 4u;
                const u32 otherBitMask = 1u << (uOtherIdx & 31u);
                writeU32(visitedBytes + otherWordOff,
                         readU32(visitedBytes + otherWordOff) | otherBitMask);
            }

            if (checkDist != 0) {
                const f32 dz = anchorZ - otherZ;
                const f32 dx = anchorX - otherX;
                const f32 distSq = std::fmaf(dx, dx, dz * dz);
                if (!(distSq < readGuestF32(kUnit033a2d58MaxDistSqAddr))) {
                    continue;
                }
            }

            u8* const otherProc = callPtr(kUnit033a2d58FnGetEntryProc, otherEntry);
            if (otherMatch != 0u || (bestMatch == 0u && !(bestY < otherY))) {
                if (otherProc != nullptr) {
                    writeU8(otherProc + 0x431u, 1u);
                }
                continue;
            }

            if (bestProc != nullptr) {
                writeU8(bestProc + 0x431u, 1u);
            }
            if (otherProc != nullptr) {
                writeU8(otherProc + 0x431u, 0u);
            }
            if (inRange && outProcArray != nullptr) {
                callVoid(kUnit033a2d58FnInitActorHandle, outProcArray, otherProc);
            }
            bestMatch = 0u;
            bestY = otherY;
            bestProc = otherProc;
        }
    }

    return 1u;
#else
    (void)self;
    (void)actor;
    (void)checkDist;
    (void)outProcArray;
    (void)extraArg;
    return 0u;
#endif
}

u32 resolveItemDropName_033a0380(u8* outSafeStr, u8* itemNameStr, u8* worldPos) {
#if BOTW_GUEST_LAYOUT
    const u8 term = readGuestU8(kUnit033a2d58NullCharAddr);
    if (*readPtr(itemNameStr) == term) {
        vcallAt<void>(outSafeStr, 0x04u, 0x14u, guestPtr(kUnit033a2d58EmptySafeStringAddr));
        return 0u;
    }

    botw::GuestLocal<Unit033a2d58SafeString> specialTag;
    specialTag->stringTop = guestPtr(kUnit033a2d58DropSpecialTagAddr);
    specialTag->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
    if (safeStringEqual(itemNameStr, reinterpret_cast<u8*>(specialTag.ptr()), term)) {
        botw::GuestLocal<botw::be<u32>> modeFlag(1u);
        if (callU32(kUnit033a2d58FnResolveSpecialDrop, outSafeStr, modeFlag.ptr(), worldPos) ==
            0u) {
            return 0u;
        }
        callVoid(kUnit033a2d58FnResolveItemTypeName, outSafeStr, outSafeStr);
        return 1u;
    }

    botw::GuestLocal<Unit033a2d58SafeString> ecoTag;
    ecoTag->stringTop = guestPtr(kUnit033a2d58DropEcoTagAddr);
    ecoTag->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
    if (safeStringEqual(itemNameStr, reinterpret_cast<u8*>(ecoTag.ptr()), term)) {
        vcallAt<void>(outSafeStr, 0x04u, 0x14u, guestPtr(kUnit033a2d58EmptySafeStringAddr));
        u8* const ecoMgr = readGuestPtr(kUnit033a2d58EcosystemGlobalAddr);
        const s32 areaIdx = callS32(kUnit033a2d58FnEcoFindAreaIndex, ecoMgr, ecoMgr + 0x114u,
                                    readF32(worldPos + 0x00u), readF32(worldPos + 0x08u));
        if (areaIdx < 0) {
            return 0u;
        }

        botw::GuestLocal<std::array<u8, 0x1a88>> areaItemsBuf;
        callVoid(kUnit033a2d58FnEcoGetAreaItems, ecoMgr, static_cast<u32>(areaIdx),
                 kUnit033a2d58EcoAreaCategory, areaItemsBuf.ptr()->data());
        const u32 randVal =
            callU32(kUnit033a2d58FnRandomGetU32, readGuestPtr(kUnit033a2d58GlobalRandomAddr));
        const f32 unitSample = std::bit_cast<f32>((randVal >> 9u) | 0x3f800000u);
        f32 weightCursor = (unitSample - readGuestF32(kUnit033a2d58OneF32Addr)) *
                           readGuestF32(kUnit033a2d58DropScaleF32Addr);
        const s32 itemCount = readS32(areaItemsBuf.ptr()->data() + kUnit033a2d58EcoItemCountOffset);
        for (s32 idx = 0; idx < itemCount; ++idx) {
            const u32 elemIdx =
                static_cast<u32>(idx) < kUnit033a2d58EcoMaxItems ? static_cast<u32>(idx) : 0u;
            const u8* const elem =
                areaItemsBuf.ptr()->data() + elemIdx * kUnit033a2d58EcoItemStride;
            const f32 weight = readF32(elem + 0x04u);
            if (weightCursor < weight) {
                botw::GuestLocal<Unit033a2d58SafeString> chosenStr;
                copyRawU32(reinterpret_cast<u8*>(chosenStr.ptr()), elem);
                chosenStr->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
                vcallAt<void>(outSafeStr, 0x04u, 0x14u, chosenStr.ptr());
                return 1u;
            }
            weightCursor -= weight;
        }
        return 1u;
    }

    botw::GuestLocal<Unit033a2d58SafeString> groupATag;
    groupATag->stringTop = guestPtr(kUnit033a2d58DropGroupATagAddr);
    groupATag->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
    if (safeStringEqual(itemNameStr, reinterpret_cast<u8*>(groupATag.ptr()), term)) {
        static constexpr std::array<u32, 3> kGroupAChoices = {
            kUnit033a2d58DropGroupAChoice0Addr,
            kUnit033a2d58DropGroupAChoice1Addr,
            kUnit033a2d58DropGroupAChoice2Addr,
        };
        return pickRandomDropFromGroup(outSafeStr, kGroupAChoices);
    }

    botw::GuestLocal<Unit033a2d58SafeString> groupBTag;
    groupBTag->stringTop = guestPtr(kUnit033a2d58DropGroupBTagAddr);
    groupBTag->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
    if (safeStringEqual(itemNameStr, reinterpret_cast<u8*>(groupBTag.ptr()), term)) {
        static constexpr std::array<u32, 3> kGroupBChoices = {
            kUnit033a2d58DropGroupBChoice0Addr,
            kUnit033a2d58DropGroupBChoice1Addr,
            kUnit033a2d58DropGroupBChoice2Addr,
        };
        return pickRandomDropFromGroup(outSafeStr, kGroupBChoices);
    }

    vcallAt<void>(outSafeStr, 0x04u, 0x14u, itemNameStr);
    return 1u;
#else
    (void)outSafeStr;
    (void)itemNameStr;
    (void)worldPos;
    return 0u;
#endif
}

u32 lookupActorAnchorVecs_033a09bc(u8* outPos, u8* outRot, u8* actor, u8* nameStrObj,
                                   s32 appendSuffix) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(kUnit033a2d58ActorRttiGuardAddr) == 0u) {
        writeGuestU32(kUnit033a2d58ActorRttiGuardAddr, 1u);
        writeGuestU32(kUnit033a2d58ActorRttiInfoAddr, kUnit033a2d58ActorRttiBaseAddr);
    }
    if (actor == nullptr) {
        return 0u;
    }
    if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(kUnit033a2d58ActorRttiInfoAddr)) == 0u) {
        return 0u;
    }

    botw::GuestLocal<Unit033a2d58FixedSafeString32> baseKeyStr;
    initFixedSafeString32(baseKeyStr.ptr());
    vcallAt<void>(nameStrObj, 0x04u, 0x1cu);
    const u8 term = readGuestU8(kUnit033a2d58NullCharAddr);
    if (readU32(reinterpret_cast<u8*>(baseKeyStr.ptr())) != readU32(nameStrObj)) {
        vcallAt<void>(nameStrObj, 0x04u, 0x1cu);
        const u8* const srcPtr = readPtr(nameStrObj);
        s32 copyLen = calcSafeStrLen(srcPtr, term);
        const s32 capacity = static_cast<s32>(baseKeyStr->bufferSize);
        if (copyLen >= capacity) {
            copyLen = capacity - 1;
        }
        u8* const dstPtr = readPtr(reinterpret_cast<u8*>(baseKeyStr.ptr()));
        callVoid(kUnit033a2d58FnOSBlockMove, dstPtr, srcPtr, static_cast<u32>(copyLen), 0u);
        dstPtr[copyLen] = term;
    }
    baseKeyStr->vtblAddr = kUnit033a2d58KeyStrFinalVtblAddr;

    botw::GuestLocal<Unit033a2d58FixedSafeString32> lookupKeyStr;
    initFixedSafeString32(lookupKeyStr.ptr());
    botw::GuestLocal<Unit033a2d58SafeString> keyPrefix;
    keyPrefix->stringTop = guestPtr(kUnit033a2d58KeyPrefixStrAddr);
    keyPrefix->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
    assignCopyFixed32(reinterpret_cast<u8*>(lookupKeyStr.ptr()),
                      reinterpret_cast<u8*>(keyPrefix.ptr()), term);
    lookupKeyStr->vtblAddr = kUnit033a2d58KeyStrFinalVtblAddr;
    callVoid(kUnit033a2d58FnBufferedAssureTerm, lookupKeyStr.ptr());
    appendCopyFixed32(reinterpret_cast<u8*>(lookupKeyStr.ptr()), nameStrObj, term);

    if (appendSuffix != 0) {
        botw::GuestLocal<Unit033a2d58SafeString> keySuffix;
        keySuffix->stringTop = guestPtr(kUnit033a2d58KeySuffixStrAddr);
        keySuffix->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
        vcallAt<void>(reinterpret_cast<u8*>(baseKeyStr.ptr()), 0x04u, 0x1cu);
        appendCopyFixed32(reinterpret_cast<u8*>(baseKeyStr.ptr()),
                          reinterpret_cast<u8*>(keySuffix.ptr()), term);
        vcallAt<void>(reinterpret_cast<u8*>(lookupKeyStr.ptr()), 0x04u, 0x1cu);
        appendCopyFixed32(reinterpret_cast<u8*>(lookupKeyStr.ptr()),
                          reinterpret_cast<u8*>(keySuffix.ptr()), term);
    }

    u8* const emptyGlobal = guestPtr(kUnit033a2d58EmptySafeStringAddr);
    vcallAt<void>(emptyGlobal, 0x04u, 0x1cu);
    u8* const fallbackStrPtr = readPtr(emptyGlobal);
    botw::GuestLocal<Unit033a2d58SafeString> prefixOut;
    prefixOut->stringTop = fallbackStrPtr;
    prefixOut->vtblAddr = kUnit033a2d58SafeStringVtblAddr;

    const u8* const reqNamePtr = readPtr(nameStrObj);
    const u8* const actorNamePtr = readPtr(actor + 0x760u);
    bool startsWithReq = true;
    for (u32 idx = 0u; reqNamePtr[idx] != term; ++idx) {
        if (actorNamePtr[idx] != reqNamePtr[idx]) {
            startsWithReq = false;
            break;
        }
    }

    if (startsWithReq) {
        botw::GuestLocal<Unit033a2d58SafeString> delimStr;
        delimStr->stringTop = guestPtr(kUnit033a2d58KeyDelimStrAddr);
        delimStr->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
        const s32 delimIdx =
            findSubstrIndex(actor + 0x760u, reinterpret_cast<u8*>(delimStr.ptr()), term);
        if (delimIdx > 0) {
            vcallAt<void>(actor + 0x760u, 0x04u, 0x1cu);
            const s32 lenA = calcSafeStrLen(readPtr(actor + 0x760u), term);
            const s32 suffixStart = delimIdx + 1;
            if (suffixStart < lenA) {
                vcallAt<void>(actor + 0x760u, 0x04u, 0x1cu);
                u8* const actorStrBase = readPtr(actor + 0x760u);
                const s32 lenB = calcSafeStrLen(actorStrBase, term);
                u8* const chosenPtr =
                    (suffixStart >= 0 && suffixStart <= lenB)
                        ? addGuestOffset(actorStrBase, static_cast<u32>(suffixStart))
                        : fallbackStrPtr;
                botw::GuestLocal<Unit033a2d58SafeString> subAssign;
                subAssign->stringTop = chosenPtr;
                subAssign->vtblAddr = kUnit033a2d58SafeStringVtblAddr;
                callVoid(kUnit033a2d58FnSafeStringAssign, prefixOut.ptr(), subAssign.ptr());
            }
        }
    }

    u8* const entry = callPtr(kUnit033a2d58FnResolveResourceEntry, actor, lookupKeyStr.ptr(),
                              prefixOut.ptr(), 0u);
    if (entry == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> vecBuf;
    copyRawU32(vecBuf.ptr()->data() + 0x00u, entry + 0x38u);
    copyRawU32(vecBuf.ptr()->data() + 0x04u, entry + 0x3cu);
    copyRawU32(vecBuf.ptr()->data() + 0x08u, entry + 0x40u);
    writeRawVec3(outPos, readU32(vecBuf.ptr()->data() + 0x00u),
                 readU32(vecBuf.ptr()->data() + 0x04u), readU32(vecBuf.ptr()->data() + 0x08u));
    callVoid(kUnit033a2d58FnGetEntryRotVec, vecBuf.ptr()->data(), entry);
    copyRawU32(outRot + 0x00u, vecBuf.ptr()->data() + 0x00u);
    copyRawU32(outRot + 0x04u, vecBuf.ptr()->data() + 0x04u);
    copyRawU32(outRot + 0x08u, vecBuf.ptr()->data() + 0x08u);
    return 1u;
#else
    (void)outPos;
    (void)outRot;
    (void)actor;
    (void)nameStrObj;
    (void)appendSuffix;
    return 0u;
#endif
}

void applyTagFlags_033a18f0(u8* outFlags, u8* tagStrObj) {
#if BOTW_GUEST_LAYOUT
    u8 cachedTerm = 0u;
    bool termLoaded = false;
    for (const auto& entry : kUnit033a2d58TagFlagTable) {
        u8* const rhsStr = guestPtr(kUnit033a2d58TagTableBaseAddr + entry.tableOffset);
        if (safeStringEqualCachedTerm(tagStrObj, rhsStr, cachedTerm, termLoaded)) {
            writeU32(outFlags, readU32(outFlags) | entry.flagMask);
            return;
        }
    }
#else
    (void)outFlags;
    (void)tagStrObj;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0339ac84, &ksys::updateMatchingEntries_0339ac84);
BOTW_EXPORT(0x033a0380, &ksys::resolveItemDropName_033a0380);
BOTW_EXPORT(0x033a09bc, &ksys::lookupActorAnchorVecs_033a09bc);
BOTW_EXPORT(0x033a18f0, &ksys::applyTagFlags_033a18f0);
