#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

constexpr u32 kUnit037c983cSafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit037c983cBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kUnit037c983cNullCharAddr = 0x10263a00u;

constexpr u32 kUnit037c983cMgrVtblAddr = 0x1031c594u;
constexpr u32 kUnit037c983cDelegateAVtblBaseAddr = 0x1031bf54u;
constexpr u32 kUnit037c983cDelegateAVtblDerivedAddr = 0x1031bf6cu;
constexpr u32 kUnit037c983cDelegateAFnAddr = 0x037c91dcu;
constexpr u32 kUnit037c983cDelegateBVtblBaseAddr = 0x1031bf84u;
constexpr u32 kUnit037c983cDelegateBVtblDerivedAddr = 0x1031bf9cu;
constexpr u32 kUnit037c983cDelegateBFnAddr = 0x037c96b0u;
constexpr u32 kUnit037c983cDelegateCVtblBaseAddr = 0x1031bf3cu;
constexpr u32 kUnit037c983cDelegateCVtblDerivedAddr = 0x1031bfb4u;
constexpr u32 kUnit037c983cDelegateCFnAddr = 0x037c9790u;

constexpr u32 kUnit037c983cFixedStr256VtblBaseAddr = 0x1031bd54u;
constexpr u32 kUnit037c983cFixedStr256VtblDerivedAddr = 0x1031bd84u;
constexpr u32 kUnit037c983cFixedStr128VtblAddr = 0x1031bdecu;
constexpr u32 kUnit037c983cFixedStr32VtblAddr = 0x1031be54u;

constexpr u32 kUnit037c983cArrayCtorAAddr = 0x037c9f74u;
constexpr u32 kUnit037c983cArrayCtorBAddr = 0x037caf20u;

constexpr u32 kUnit037c983cFloatZeroAddr = 0x1031c240u;
constexpr u32 kUnit037c983cFloatInitAAddr = 0x1031c244u;
constexpr u32 kUnit037c983cFloatInitBAddr = 0x1031c248u;
constexpr u32 kUnit037c983cFloatInitCAddr = 0x1031c24cu;
constexpr u32 kUnit037c983cDefaultVecAddr = 0x10549dd0u;
constexpr u32 kUnit037c983cColorConstAAddr = 0x1027b338u;
constexpr u32 kUnit037c983cColorConstBAddr = 0x1027b334u;
constexpr u32 kUnit037c983cDistBaseAddr = 0x1031c460u;
constexpr u32 kUnit037c983cParamScaleAddr = 0x1031c47cu;
constexpr u32 kUnit037c983cSecondModelThreshAddr = 0x1047c328u;

constexpr u32 kUnit037c983cTerrainMgrGlobalAddr = 0x1046cab0u;
constexpr u32 kUnit037c983cInfoDataGlobalAddr = 0x1046ca84u;
constexpr u32 kUnit037c983cSceneMgrGlobalAddr = 0x1046f37cu;
constexpr u32 kUnit037c983cRttiInitFlagAddr = 0x104867d4u;
constexpr u32 kUnit037c983cRttiTypePtrAddr = 0x1048b0d4u;
constexpr u32 kUnit037c983cRttiTypeNameAddr = 0x1031beecu;

constexpr u32 kUnit037c983cPathBaseAddr = 0x1031c540u;
constexpr u32 kUnit037c983cPathSepAddr = 0x1031c52cu;
constexpr u32 kUnit037c983cPathMidAddr = 0x1031c530u;
constexpr u32 kUnit037c983cPathExtAddr = 0x1031c538u;
constexpr u32 kUnit037c983cMatFormatAAddr = 0x1031c4b0u;
constexpr u32 kUnit037c983cMatFormatBAddr = 0x1031c488u;
constexpr u32 kUnit037c983cMatShaderTagAddr = 0x1031c4c4u;
constexpr u32 kUnit037c983cMatSuffixAddr = 0x1031c480u;
constexpr u32 kUnit037c983cMatErrorFmtAddr = 0x1031c4d8u;

constexpr u32 kUnit037c983cOperatorNewAddr = 0x0308e578u;
constexpr u32 kUnit037c983cOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kUnit037c983cPtrArraySetBufferAddr = 0x0308ea24u;
constexpr u32 kUnit037c983cSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kUnit037c983cBufferedAssureTermAddr = 0x030b0fbcu;
constexpr u32 kUnit037c983cCriticalSectionCtorAddr = 0x030bb49cu;
constexpr u32 kUnit037c983cInfoDataHasFlagAddr = 0x0310e844u;
constexpr u32 kUnit037c983cInfoDataGetModelInfoAddr = 0x0310f8e4u;
constexpr u32 kUnit037c983cInfoDataGetVarMatAnimAddr = 0x03110cb4u;
constexpr u32 kUnit037c983cGetEntryStemAddr = 0x0313aa58u;
constexpr u32 kUnit037c983cQueryModelScaleAddr = 0x03143a18u;
constexpr u32 kUnit037c983cRegisterGlobalObjAddr = 0x03395bd0u;
constexpr u32 kUnit037c983cHasActorTagAddr = 0x033949bcu;
constexpr u32 kUnit037c983cRegisterSecondModelAddr = 0x033ec728u;
constexpr u32 kUnit037c983cApplyModelParamsAddr = 0x033ecf6cu;
constexpr u32 kUnit037c983cValidateModelAddr = 0x033ee94cu;
constexpr u32 kUnit037c983cBindMatAnimEntriesAddr = 0x034eb92cu;
constexpr u32 kUnit037c983cFindMatAnimEntryAddr = 0x034eb9ecu;
constexpr u32 kUnit037c983cModelRegArgCtorAddr = 0x034ebb70u;
constexpr u32 kUnit037c983cModelRegArgDtorAddr = 0x034ebbfcu;
constexpr u32 kUnit037c983cRegisterModelListAddr = 0x034ebf94u;
constexpr u32 kUnit037c983cReadDefaultMatValAddr = 0x034f26f4u;
constexpr u32 kUnit037c983cMatStateCtorAddr = 0x034f2720u;
constexpr u32 kUnit037c983cMatStateDtorAddr = 0x034f2930u;
constexpr u32 kUnit037c983cMatStateQueryAddr = 0x034f2998u;
constexpr u32 kUnit037c983cSetupModelEntryAddr = 0x037c30f4u;
constexpr u32 kUnit037c983cFormatStr128Addr = 0x037ca664u;
constexpr u32 kUnit037c983cFormatStr256Addr = 0x037ca7fcu;
constexpr u32 kUnit037c983cGetResHandleObjAddr = 0x037ddb18u;
constexpr u32 kUnit037c983cLoadArgCtorAddr = 0x037e05d0u;
constexpr u32 kUnit037c983cAppendStemAddr = 0x037e3084u;
constexpr u32 kUnit037c983cGetResPayloadAddr = 0x037e61a8u;
constexpr u32 kUnit037c983cRequestResLoadAddr = 0x037e6bb0u;
constexpr u32 kUnit037c983cIsResLoadPendingAddr = 0x037e71a0u;
constexpr u32 kUnit037c983cAnimResLoadAddr = 0x03984674u;
constexpr u32 kUnit037c983cAnimObjCreateAddr = 0x03984d28u;
constexpr u32 kUnit037c983cAnimObjAttachAddr = 0x03984eb0u;
constexpr u32 kUnit037c983cAnimSlotInitAddr = 0x039852bcu;
constexpr u32 kUnit037c983cAnimObjReleaseAddr = 0x039854c4u;
constexpr u32 kUnit037c983cAnimObjCleanupAddr = 0x03985574u;
constexpr u32 kUnit037c983cAnimCtxCtorAddr = 0x03987f08u;
constexpr u32 kUnit037c983cAnimApplyFrameAddr = 0x03989f68u;
constexpr u32 kUnit037c983cAnimCollectTargetsAddr = 0x0398a69cu;
constexpr u32 kUnit037c983cAnimFindMatIdxAddr = 0x0398a7bcu;
constexpr u32 kUnit037c983cAnimSlotArgCtorAddr = 0x0398b61cu;
constexpr u32 kUnit037c983cModelNodeCtorAddr = 0x03995094u;
constexpr u32 kUnit037c983cGetModelSubEntryAddr = 0x0399f78cu;
constexpr u32 kUnit037c983cGetMatTargetArrayAddr = 0x02017840u;
constexpr u32 kUnit037c983cGetMatEntryNameAddr = 0x03a64854u;
constexpr u32 kUnit037c983cGetMatEntryCountAddr = 0x03a648a0u;
constexpr u32 kUnit037c983cSetMatEntryValAddr = 0x03a64ab4u;

constexpr u32 kUnit037c983cOsBlockMoveAddr = 0x04004fd0u;
constexpr u32 kUnit037c983cOsGetTimeAddr = 0x040050a8u;
constexpr u32 kUnit037c983cGhsArrayConstructAddr = 0x0420cbd8u;

constexpr s32 kUnit037c983cMaxStrScan = 0x80000;
constexpr u32 kUnit037c983cEntryArrayOff = 0x2d0u;
constexpr u32 kUnit037c983cEntryStride = 0x124u;
constexpr u32 kUnit037c983cMaxEntries = 6000u;

struct Unit037c983cPtrArrayAlloc {
    u32 offset;
    u32 capacity;
};

constexpr std::array<Unit037c983cPtrArrayAlloc, 16> kUnit037c983cPtrArrays = {{
    {0x574u, 0x1000u},
    {0x5d4u, 0x1000u},
    {0x580u, 0x5dcu},
    {0x5e0u, 0x5dcu},
    {0x58cu, 0x800u},
    {0x5ecu, 0x800u},
    {0x598u, 0x400u},
    {0x5f8u, 0x400u},
    {0x5a4u, 0x400u},
    {0x604u, 0x400u},
    {0x5b0u, 0x400u},
    {0x610u, 0x400u},
    {0x5bcu, 0x23u},
    {0x61cu, 0x23u},
    {0x5c8u, 0x30u},
    {0x628u, 0x30u},
}};

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline u64 readU64(const u8* ptr) {
    botw::be<u64> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u64>(val);
}

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU64(u8* ptr, u64 val) {
    const botw::be<u64> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, u8* val) {
    const botw::gptr<u8> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u32 encodeBeU32(u32 val) {
    const botw::be<u32> encoded = val;
    u32 raw = 0u;
    std::memcpy(&raw, &encoded, sizeof(raw));
    return raw;
}

inline void atomicOrBeU32(u8* ptr, u32 mask) {
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(ptr))
        .fetch_or(encodeBeU32(mask), std::memory_order_acq_rel);
}

inline void atomicAndBeU32(u8* ptr, u32 mask) {
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(ptr))
        .fetch_and(encodeBeU32(mask), std::memory_order_acq_rel);
}

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return readU16(botw::guest_to_host<u8>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return readU32(botw::guest_to_host<u8>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return readU64(botw::guest_to_host<u8>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return readF32(botw::guest_to_host<u8>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    writeU32(botw::guest_to_host<u8>(addr), val);
#else
    (void)addr;
    (void)val;
#endif
}

inline void writeGuestPtr(u32 addr, u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(botw::guest_to_host<u8>(addr), botw::host_to_guest(val));
#else
    (void)addr;
    (void)val;
#endif
}

inline u32 hostToGuest(u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(ptr));
#endif
}

inline u8* addGuestOffset(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 addr = botw::host_to_guest(base) + offset;
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    return base != nullptr ? base + offset : nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void vcallVoid(const u8* vtbl, u32 offset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(readU32(vtbl + offset), std::forward<Args>(args)...);
#else
    (void)vtbl;
    (void)offset;
    ((void)args, ...);
#endif
}

template <typename... Args> inline u32 vcallU32(const u8* vtbl, u32 offset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(readU32(vtbl + offset), std::forward<Args>(args)...);
#else
    (void)vtbl;
    (void)offset;
    ((void)args, ...);
    return 0u;
#endif
}

inline s32 fctiwzS32(f32 value) {
    if (std::isnan(value)) {
        return static_cast<s32>(0x80000000u);
    }
    if (value >= 2147483648.0f) {
        return 0x7fffffff;
    }
    if (value <= -2147483648.0f) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(value);
}

inline void assureSafeString(u8* strObj) { vcallVoid(readPtr(strObj + 0x04u), 0x1cu, strObj); }

inline void initSafeStringView(u8* strObj, u8* textPtr) {
    writePtr(strObj + 0x00u, textPtr);
    writeU32(strObj + 0x04u, kUnit037c983cSafeStringVtblAddr);
}

inline void initSafeStringFromGuestAddr(u8* strObj, u32 textAddr) {
    writeU32(strObj + 0x00u, textAddr);
    writeU32(strObj + 0x04u, kUnit037c983cSafeStringVtblAddr);
}

inline void initFixedSafeString(u8* strObj, u32 capacity, u32 finalVtblAddr) {
    writePtr(strObj + 0x00u, addGuestOffset(strObj, 0x0cu));
    writeU32(strObj + 0x04u, kUnit037c983cBufferedSafeStringVtblAddr);
    writeU32(strObj + 0x08u, capacity);
    callVoid(kUnit037c983cBufferedAssureTermAddr, strObj);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kUnit037c983cNullCharAddr));
    writeU32(strObj + 0x04u, finalVtblAddr);
}

inline void initFixedSafeString256(u8* owner, u32 offset) {
    u8* slot = addGuestOffset(owner, offset);
    if (slot == nullptr) {
        slot = callPtr(kUnit037c983cOperatorNewAddr, 0x10cu);
    }
    if (slot == nullptr) {
        return;
    }
    writePtr(slot + 0x00u, addGuestOffset(slot, 0x0cu));
    writeU32(slot + 0x04u, kUnit037c983cSafeStringVtblAddr);
    writeU32(slot + 0x04u, kUnit037c983cBufferedSafeStringVtblAddr);
    writeU32(slot + 0x08u, 0x100u);
    callVoid(kUnit037c983cBufferedAssureTermAddr, slot);
    writeU32(slot + 0x04u, kUnit037c983cFixedStr256VtblBaseAddr);
    writeU8(readPtr(slot + 0x00u), readGuestU8(kUnit037c983cNullCharAddr));
    writeU32(slot + 0x04u, kUnit037c983cFixedStr256VtblDerivedAddr);
}

inline void initDelegateSlot(u8* owner, u32 offset, u32 vtblBase, u32 vtblDerived, u32 fnAddr) {
    u8* slot = addGuestOffset(owner, offset);
    if (slot == nullptr) {
        slot = callPtr(kUnit037c983cOperatorNewAddr, 0x10u);
    }
    if (slot == nullptr) {
        return;
    }
    writeU32(slot + 0x00u, vtblBase);
    writePtr(slot + 0x04u, owner);
    writeU16(slot + 0x08u, 0u);
    writeU16(slot + 0x0au, 0xffffu);
    writeU32(slot + 0x0cu, fnAddr);
    writeU32(slot + 0x00u, vtblDerived);
}

inline void checkPlacementNewNoop(u8* owner, u32 offset, u32 size) {
    if (addGuestOffset(owner, offset) == nullptr) {
        (void)callPtr(kUnit037c983cOperatorNewAddr, size);
    }
}

inline void placementNewZeroU32(u8* owner, u32 offset) {
    u8* slot = addGuestOffset(owner, offset);
    if (slot == nullptr) {
        slot = callPtr(kUnit037c983cOperatorNewAddr, 4u);
    }
    if (slot != nullptr) {
        writeU32(slot, 0u);
    }
}

inline s32 boundedCStrLen(const u8* str, u8 nul) {
    s32 length = 0;
    const u8* scan = str;
    while (*scan != nul) {
        ++length;
        if (length > kUnit037c983cMaxStrScan) {
            return 0;
        }
        ++scan;
    }
    return length;
}

inline bool cStrEquals(const u8* lhs, const u8* rhs, u8 nul) {
    s32 idx = 0;
    while (true) {
        const u8 b = rhs[idx];
        if (b == nul) {
            return true;
        }
        if (lhs[idx] != b) {
            return false;
        }
        ++idx;
    }
}

inline bool safeStringsEqual(u8* lhsObj, u8* rhsObj, u8 nul) {
    assureSafeString(lhsObj);
    assureSafeString(lhsObj);
    const u32 lhsRaw = readU32(lhsObj + 0x00u);
    assureSafeString(rhsObj);
    const u32 rhsRaw = readU32(rhsObj + 0x00u);
    if (lhsRaw == rhsRaw) {
        return true;
    }
    const u8* lhs = guestPtr(lhsRaw);
    const u8* rhs = guestPtr(rhsRaw);
    for (s32 i = 0; i <= kUnit037c983cMaxStrScan; ++i) {
        const u8 a = lhs[i];
        const u8 b = rhs[i];
        if (a != b) {
            return false;
        }
        if (a == nul) {
            return true;
        }
    }
    return false;
}

inline void assignSafeString(u8* dstBufStr, u8* srcStr, u8 nul) {
    u8* dstTop = readPtr(dstBufStr + 0x00u);
    const u32 dstRaw = readU32(dstBufStr + 0x00u);
    assureSafeString(srcStr);
    const u32 srcRaw = readU32(srcStr + 0x00u);
    if (dstRaw == srcRaw) {
        return;
    }
    assureSafeString(srcStr);
    u8* srcTop = readPtr(srcStr + 0x00u);
    s32 copyLen = boundedCStrLen(srcTop, nul);
    const s32 capacity = readS32(dstBufStr + 0x08u);
    if (copyLen >= capacity) {
        copyLen = capacity - 1;
    }
    callVoid(kUnit037c983cOsBlockMoveAddr, dstTop, srcTop, static_cast<u32>(copyLen), 0u);
    writeU8(addGuestOffset(dstTop, static_cast<u32>(copyLen)), nul);
}

inline void appendSafeString(u8* dstBufStr, u8* srcStr, s32 maxChars, u8 nul) {
    u8* dstTop = readPtr(dstBufStr + 0x00u);
    assureSafeString(dstBufStr);
    const s32 curLen = boundedCStrLen(readPtr(dstBufStr + 0x00u), nul);
    const s32 writePos = curLen < 0 ? 0 : curLen;
    s32 copyLen = maxChars;
    if (copyLen < 0) {
        assureSafeString(srcStr);
        copyLen = boundedCStrLen(readPtr(srcStr + 0x00u), nul);
    }
    const s32 remaining = readS32(dstBufStr + 0x08u) - writePos;
    if (copyLen >= remaining) {
        copyLen = remaining - 1;
    }
    if (copyLen > 0) {
        assureSafeString(srcStr);
        callVoid(kUnit037c983cOsBlockMoveAddr, addGuestOffset(dstTop, static_cast<u32>(writePos)),
                 readPtr(srcStr + 0x00u), static_cast<u32>(copyLen), 0u);
        if (curLen < writePos + copyLen) {
            writeU8(addGuestOffset(dstTop, static_cast<u32>(writePos + copyLen)), nul);
        }
    }
}

inline s32 findSubSafeString(u8* haystackObj, u8* needleObj, u8 nul) {
    assureSafeString(haystackObj);
    const s32 hayLen = boundedCStrLen(readPtr(haystackObj + 0x00u), nul);
    assureSafeString(needleObj);
    const s32 needleLen = boundedCStrLen(readPtr(needleObj + 0x00u), nul);
    const s32 maxPos = hayLen - needleLen;
    if (maxPos < 0) {
        return -1;
    }
    botw::GuestLocal<std::array<u8, 8>> subView;
    const u32 hayBase = readU32(haystackObj + 0x00u);
    for (s32 pos = 0; pos <= maxPos; ++pos) {
        initSafeStringFromGuestAddr(subView.ptr()->data(), hayBase + static_cast<u32>(pos));
        assureSafeString(subView.ptr()->data());
        assureSafeString(subView.ptr()->data());
        const u32 subRaw = readU32(subView.ptr()->data() + 0x00u);
        assureSafeString(needleObj);
        const u32 needleRaw = readU32(needleObj + 0x00u);
        if (subRaw == needleRaw || needleLen <= 0) {
            return pos;
        }
        const u8* scanA = guestPtr(subRaw);
        const u8* scanB = guestPtr(needleRaw);
        s32 remaining = needleLen;
        bool matched = false;
        while (true) {
            const u8 ca = *scanA;
            if (ca != *scanB) {
                break;
            }
            if (ca == nul || remaining == 1) {
                matched = true;
                break;
            }
            ++scanA;
            ++scanB;
            --remaining;
        }
        if (matched) {
            return pos;
        }
    }
    return -1;
}

inline u8* entryAt(u8* world, s32 index) {
    const u32 offset =
        kUnit037c983cEntryArrayOff + (static_cast<u32>(index) < kUnit037c983cMaxEntries
                                          ? static_cast<u32>(index) * kUnit037c983cEntryStride
                                          : 0u);
    return addGuestOffset(world, offset);
}

inline void registerModelList(u8* mgr, u8* entry, u8* nameStr, u8* modelList) {
    botw::GuestLocal<std::array<u8, 0x20>> regArg;
    u8* arg = regArg.ptr()->data();
    callVoid(kUnit037c983cModelRegArgCtorAddr, arg);
    writePtr(arg + 0x00u, readPtr(mgr + 0xe4u));
    writePtr(arg + 0x04u, callPtr(kUnit037c983cGetResHandleObjAddr, addGuestOffset(entry, 0x4cu)));
    writePtr(arg + 0x14u, modelList);
    callVoid(kUnit037c983cSafeStringAssignAddr, arg + 0x18u, nameStr);
    callVoid(kUnit037c983cRegisterModelListAddr, addGuestOffset(entry, 0x14u), arg);
    callVoid(kUnit037c983cModelRegArgDtorAddr, arg, 2u);
}

inline void appendPtrArray(u8* list, u8* item) {
    const s32 count = readS32(list + 0x00u);
    const s32 capacity = readS32(list + 0x04u);
    if (count < capacity) {
        u8* buffer = readPtr(list + 0x08u);
        writePtr(addGuestOffset(buffer, static_cast<u32>(count) * 4u), item);
        writeU32(list + 0x00u, static_cast<u32>(count + 1));
    }
}

} // namespace

namespace ksys {

u8* constructTerrainEntryMgr_037c003c(u8* self) {
    if (self == nullptr) {
        self = callPtr(kUnit037c983cOperatorNewAddr, 0x678u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x00u, kUnit037c983cMgrVtblAddr);
    writeU32(self + 0x1cu, 0u);

    initDelegateSlot(self, 0xa4u, kUnit037c983cDelegateAVtblBaseAddr,
                     kUnit037c983cDelegateAVtblDerivedAddr, kUnit037c983cDelegateAFnAddr);

    u8* shortSlot = addGuestOffset(self, 0xbcu);
    if (shortSlot == nullptr) {
        shortSlot = callPtr(kUnit037c983cOperatorNewAddr, 2u);
    }
    if (shortSlot != nullptr) {
        writeU16(shortSlot, 0u);
    }

    checkPlacementNewNoop(self, 0xc0u, 0xcu);
    checkPlacementNewNoop(self, 0xccu, 0xcu);
    checkPlacementNewNoop(self, 0xd8u, 0xcu);
    checkPlacementNewNoop(self, 0x148u, 0xcu);
    checkPlacementNewNoop(self, 0x154u, 0xcu);
    checkPlacementNewNoop(self, 0x17cu, 0xcu);
    checkPlacementNewNoop(self, 0x194u, 0xcu);

    initFixedSafeString256(self, 0x1a4u);
    initFixedSafeString256(self, 0x2b0u);
    initFixedSafeString256(self, 0x3bcu);

    callVoid(kUnit037c983cCriticalSectionCtorAddr, addGuestOffset(self, 0x4c8u));
    checkPlacementNewNoop(self, 0x508u, 0xcu);
    callVoid(kUnit037c983cGhsArrayConstructAddr, addGuestOffset(self, 0x51cu), 2u, 0xcu,
             kUnit037c983cArrayCtorAAddr);
    writeU64(self + 0x540u, callU64(kUnit037c983cOsGetTimeAddr));
    checkPlacementNewNoop(self, 0x550u, 0xcu);

    placementNewZeroU32(self, 0x55cu);
    placementNewZeroU32(self, 0x564u);
    placementNewZeroU32(self, 0x568u);

    callVoid(kUnit037c983cGhsArrayConstructAddr, addGuestOffset(self, 0x574u), 0x10u, 0xcu,
             kUnit037c983cArrayCtorBAddr);

    initDelegateSlot(self, 0x650u, kUnit037c983cDelegateBVtblBaseAddr,
                     kUnit037c983cDelegateBVtblDerivedAddr, kUnit037c983cDelegateBFnAddr);
    initDelegateSlot(self, 0x664u, kUnit037c983cDelegateCVtblBaseAddr,
                     kUnit037c983cDelegateCVtblDerivedAddr, kUnit037c983cDelegateCFnAddr);

    const u32 floatZeroBits = readGuestU32(kUnit037c983cFloatZeroAddr);
    const u32 floatInitABits = readGuestU32(kUnit037c983cFloatInitAAddr);
    const u32 floatInitBBits = readGuestU32(kUnit037c983cFloatInitBAddr);
    const u32 floatInitCBits = readGuestU32(kUnit037c983cFloatInitCAddr);

    writeU32(self + 0x13cu, 0u);
    writeU32(self + 0x0a0u, 0u);
    writeU32(self + 0x1a0u, floatInitABits);
    writeU32(self + 0x0ecu, 0u);
    writeU32(self + 0x120u, 0u);
    writeU32(self + 0x644u, 0u);
    writeU32(self + 0x188u, 0u);
    writeU32(self + 0x55cu, 0u);
    writeU32(self + 0x138u, floatZeroBits);
    writeU32(self + 0x104u, floatZeroBits);
    writeU32(self + 0x0f0u, 0u);
    writeU32(self + 0x0b8u, 0u);
    writeU32(self + 0x144u, 0u);
    writeU32(self + 0x100u, 0u);
    writeU32(self + 0x140u, 0u);
    writeU32(self + 0x134u, 0xffffffffu);
    writeU32(self + 0x638u, 0xffffffffu);

    const u32 vecX = readGuestU32(kUnit037c983cDefaultVecAddr + 0x00u);
    writeU32(self + 0x194u, vecX);
    const u32 vecY = readGuestU32(kUnit037c983cDefaultVecAddr + 0x04u);
    writeU32(self + 0x198u, vecY);
    writeU32(self + 0x0d8u, floatInitBBits);
    const u32 vecZ = readGuestU32(kUnit037c983cDefaultVecAddr + 0x08u);
    writeU32(self + 0x19cu, vecZ);
    writeU32(self + 0x0dcu, floatInitBBits);
    writeU32(self + 0x0c8u, vecZ);
    writeU32(self + 0x0f4u, 0u);
    writeU32(self + 0x0c4u, vecY);
    writeU32(self + 0x12cu, 0u);
    writeU32(self + 0x164u, floatInitCBits);
    writeU32(self + 0x63cu, 0u);
    writeU32(self + 0x0f8u, 0u);
    writeU32(self + 0x0e0u, floatInitBBits);
    writeU32(self + 0x64cu, 0u);
    writeU32(self + 0x640u, 0u);
    writeU32(self + 0x124u, 0u);
    writeU32(self + 0x648u, 0u);
    writeU32(self + 0x130u, 0u);
    writeU16(self + 0x0bcu, 0u);
    writeU32(self + 0x160u, 0u);
    writeU32(self + 0x11cu, 0u);
    writeU32(self + 0x570u, 0u);
    writeU32(self + 0x128u, 0u);
    writeU32(self + 0x0e8u, 0u);
    writeU32(self + 0x56cu, 0u);
    writeU32(self + 0x0c0u, vecX);
    writeU32(self + 0x168u, 0u);
    writeU32(self + 0x16cu, 0u);
    writeU32(self + 0x174u, 0u);
    writeU32(self + 0x0e4u, 0u);
    writeU32(self + 0x170u, floatZeroBits);
    writeU8(self + 0x561u, 1u);
    writeU16(self + 0x116u, 0u);
    writeU32(self + 0x0fcu, 0u);
    writeU16(self + 0x114u, 1u);
    writeU8(self + 0x560u, 0u);
    writeU8(self + 0x562u, 0u);
    writeU32(self + 0x018u, 0u);
    writeU32(self + 0x01cu, 0u);
    writeU32(self + 0x014u, 0u);
    writeU32(self + 0x504u, 0u);
    writeU32(self + 0x548u, floatZeroBits);
    writeU8(self + 0x54cu, 0u);
    writeU32(self + 0x178u, 0u);
    writeU32(self + 0x18cu, 0u);
    writeU32(self + 0x190u, 0u);
    writeU32(self + 0x514u, floatZeroBits);
    writeU32(self + 0x660u, 0xffffffffu);
    writeU32(self + 0x518u, 0u);
    writeU32(self + 0x634u, 0u);

    callVoid(kUnit037c983cRegisterGlobalObjAddr);
    writeU64(self + 0x540u, callU64(kUnit037c983cOsGetTimeAddr));
    return self;
}

u32 loadTerrainModelEntry_037c3354(u8* self, u8* entry) {
    botw::GuestLocal<std::array<u8, 0x34>> modelInfoBuf;
    u8* modelInfo = modelInfoBuf.ptr()->data();
    const u32 colorA = readGuestU32(kUnit037c983cColorConstAAddr);
    const u32 colorB = readGuestU32(kUnit037c983cColorConstBAddr);
    writeU32(modelInfo + 0x0cu, colorA);
    writeU32(modelInfo + 0x10u, colorA);
    writeU32(modelInfo + 0x14u, colorA);
    writeU32(modelInfo + 0x18u, colorB);
    writeU32(modelInfo + 0x1cu, colorA);
    writeU32(modelInfo + 0x20u, colorA);
    writeU32(modelInfo + 0x24u, colorA);
    writeU32(modelInfo + 0x28u, colorB);

    u8* nameStr = addGuestOffset(entry, 0xd8u);
    assureSafeString(nameStr);
    callVoid(kUnit037c983cInfoDataGetModelInfoAddr, readGuestPtr(kUnit037c983cInfoDataGlobalAddr),
             readPtr(nameStr + 0x00u), modelInfo);

    botw::GuestLocal<botw::be<u32>> matAnimName(0u);
    botw::GuestLocal<botw::be<u32>> matAnimFrameBits(readGuestU32(kUnit037c983cFloatZeroAddr));
    u32 hasMatAnim = 0u;
    if (callU32(kUnit037c983cHasActorTagAddr, nameStr, 0x57fd54ceu) == 0u) {
        assureSafeString(nameStr);
        hasMatAnim = callU32(kUnit037c983cInfoDataGetVarMatAnimAddr,
                             readGuestPtr(kUnit037c983cInfoDataGlobalAddr),
                             readPtr(nameStr + 0x00u), matAnimName.ptr(), matAnimFrameBits.ptr());
    }

    botw::GuestLocal<std::array<u8, 0x10>> loadArgBuf;
    u8* loadArg = loadArgBuf.ptr()->data();
    callVoid(kUnit037c983cLoadArgCtorAddr, loadArg);
    writeU8(loadArg + 0x05u, static_cast<u8>((hasMatAnim ^ 1u) & 0xffu));
    u8* resSlot = addGuestOffset(entry, 0x4cu);
    callVoid(kUnit037c983cRequestResLoadAddr, resSlot, loadArg);

    if (callU32(kUnit037c983cIsResLoadPendingAddr, resSlot) != 0u) {
        writeU8(entry + 0x0bu, 3u);
        return 1u;
    }

    u8* resObj = callPtr(kUnit037c983cGetResPayloadAddr, resSlot);
    if (readGuestU32(kUnit037c983cRttiInitFlagAddr) == 0u) {
        writeGuestU32(kUnit037c983cRttiInitFlagAddr, 1u);
        writeGuestU32(kUnit037c983cRttiTypePtrAddr, kUnit037c983cRttiTypeNameAddr);
    }
    if (resObj != nullptr && vcallU32(readPtr(resObj + 0x00u), 0x0cu, resObj,
                                      guestPtr(kUnit037c983cRttiTypePtrAddr)) == 0u) {
        resObj = nullptr;
    }

    u8* modelRes = readPtr(resObj + 0x2cu);
    u8* targetSubName = readPtr(modelInfo + 0x30u);
    s32 modelIdx = 0;
    if (targetSubName != nullptr) {
        const u32 subCount = readU16(readPtr(modelRes + 0x1cu) + 0x50u);
        bool found = false;
        for (u32 rem = subCount; rem != 0u; --rem) {
            u8* subEntry =
                callPtr(kUnit037c983cGetModelSubEntryAddr, modelRes, static_cast<u32>(modelIdx));
            u8* subHeader = readPtr(subEntry + 0x08u);
            const s32 nameOff = readS32(subHeader + 0x04u);
            const u8* subName =
                nameOff != 0 ? addGuestOffset(subHeader, 4u + static_cast<u32>(nameOff)) : nullptr;
            s32 k = 0;
            bool eq = true;
            while (true) {
                const u8 a = subName[k];
                const u8 b = targetSubName[k];
                if (a != b) {
                    eq = false;
                    break;
                }
                if (a == 0u) {
                    break;
                }
                ++k;
            }
            if (eq) {
                found = true;
                break;
            }
            ++modelIdx;
        }
        if (!found) {
            writeU8(entry + 0x0bu, 3u);
            return 1u;
        }
    }

    const u32 arrayBase = hostToGuest(readPtr(self + 0x11cu)) + kUnit037c983cEntryArrayOff;
    const u32 entryIdx = (hostToGuest(entry) - arrayBase) / kUnit037c983cEntryStride;

    botw::GuestLocal<std::array<u8, 0x0c>> modelListBuf;
    botw::GuestLocal<std::array<u8, 0x08>> modelPtrsBuf;
    u8* modelList = modelListBuf.ptr()->data();
    writeU32(modelList + 0x00u, 0u);
    writeU32(modelList + 0x04u, 0u);
    writeU32(modelList + 0x08u, 0u);
    callVoid(kUnit037c983cPtrArraySetBufferAddr, modelList, 2u, modelPtrsBuf.ptr()->data());

    u8* nodeMem1 = callPtr(kUnit037c983cOperatorNewHeapAddr, 0x104u, readPtr(self + 0xe4u), 4u);
    u8* modelNode1 =
        nodeMem1 != nullptr ? callPtr(kUnit037c983cModelNodeCtorAddr, nodeMem1) : nullptr;
    writePtr(entry + 0x0cu, modelNode1);

    assureSafeString(nameStr);
    u8* resHandle1 = callPtr(kUnit037c983cGetResHandleObjAddr, resSlot);
    callVoid(kUnit037c983cSetupModelEntryAddr, self, readPtr(entry + 0x0cu),
             readPtr(nameStr + 0x00u), resHandle1, static_cast<u32>(modelIdx), modelInfo, entryIdx,
             entry);
    appendPtrArray(modelList, readPtr(entry + 0x0cu));

    assureSafeString(nameStr);
    botw::GuestLocal<std::array<u8, 8>> distKeyBuf;
    initSafeStringFromGuestAddr(distKeyBuf.ptr()->data(), readU32(nameStr + 0x00u));
    const f32 modelScale =
        callF32(kUnit037c983cQueryModelScaleAddr, readGuestF32(kUnit037c983cDistBaseAddr),
                distKeyBuf.ptr()->data());
    const f32 paramVal = readF32(entry + 0xa8u) * readGuestF32(kUnit037c983cParamScaleAddr);
    callVoid(kUnit037c983cApplyModelParamsAddr, readGuestPtr(kUnit037c983cSceneMgrGlobalAddr),
             readPtr(entry + 0x0cu), modelScale, paramVal);

    bool buildSecondModel = false;
    if (!(modelScale < readGuestF32(kUnit037c983cSecondModelThreshAddr))) {
        assureSafeString(nameStr);
        buildSecondModel =
            callU32(kUnit037c983cInfoDataHasFlagAddr, readGuestPtr(kUnit037c983cInfoDataGlobalAddr),
                    readPtr(nameStr + 0x00u), 0x8e7961b7u) == 0u;
    }

    if (buildSecondModel) {
        u8* nodeMem2 = callPtr(kUnit037c983cOperatorNewHeapAddr, 0x104u, readPtr(self + 0xe4u), 4u);
        u8* modelNode2 =
            nodeMem2 != nullptr ? callPtr(kUnit037c983cModelNodeCtorAddr, nodeMem2) : nullptr;
        writePtr(entry + 0x10u, modelNode2);

        assureSafeString(nameStr);
        u8* resHandle2 = callPtr(kUnit037c983cGetResHandleObjAddr, resSlot);
        callVoid(kUnit037c983cSetupModelEntryAddr, self, readPtr(entry + 0x10u),
                 readPtr(nameStr + 0x00u), resHandle2, static_cast<u32>(modelIdx), modelInfo,
                 entryIdx | 0x80000000u, entry);
        appendPtrArray(modelList, readPtr(entry + 0x10u));

        u8* sceneMgr = readGuestPtr(kUnit037c983cSceneMgrGlobalAddr);
        callVoid(kUnit037c983cRegisterSecondModelAddr, sceneMgr, readPtr(entry + 0x10u));
        callVoid(kUnit037c983cApplyModelParamsAddr, readGuestPtr(kUnit037c983cSceneMgrGlobalAddr),
                 readPtr(entry + 0x10u), modelScale, paramVal);
    } else {
        writePtr(entry + 0x10u, nullptr);
    }
    registerModelList(self, entry, nameStr, modelList);

    botw::GuestLocal<std::array<u8, 0x8c>> baseStrBuf;
    if (hasMatAnim != 0u) {
        botw::GuestLocal<std::array<u8, 0xe8>> matStateBuf;
        u8* matState = matStateBuf.ptr()->data();
        callVoid(kUnit037c983cMatStateCtorAddr, matState);

        u8* baseStr = baseStrBuf.ptr()->data();
        initFixedSafeString(baseStr, 0x80u, kUnit037c983cFixedStr128VtblAddr);
        const u8 nul = readGuestU8(kUnit037c983cNullCharAddr);

        botw::GuestLocal<std::array<u8, 8>> tempStrBuf;
        initSafeStringFromGuestAddr(tempStrBuf.ptr()->data(), readU32(modelInfo + 0x2cu));
        callVoid(kUnit037c983cAppendStemAddr, baseStr, tempStrBuf.ptr()->data());
        assureSafeString(baseStr);

        botw::GuestLocal<std::array<u8, 0x8c>> fmtStrBuf;
        u8* fmtStr = fmtStrBuf.ptr()->data();
        callVoid(kUnit037c983cFormatStr128Addr, fmtStr, guestPtr(kUnit037c983cMatFormatAAddr),
                 readPtr(baseStr + 0x00u));

        botw::GuestLocal<std::array<u8, 0x10>> keyWrapBuf;
        u8* keyWrap = keyWrapBuf.ptr()->data();
        writeU8(keyWrap + 0x00u, 1u);
        initSafeStringFromGuestAddr(keyWrap + 0x04u, kUnit037c983cNullCharAddr);
        writeU32(keyWrap + 0x0cu, 0u);
        callVoid(kUnit037c983cSafeStringAssignAddr, keyWrap + 0x04u, fmtStr);
        writeU8(keyWrap + 0x00u, 1u);
        writeU32(keyWrap + 0x0cu, 0u);

        botw::GuestLocal<std::array<u8, 0x200>> targetNamesBuf;
        u8* targetNames = targetNamesBuf.ptr()->data();
        if (callU32(kUnit037c983cMatStateQueryAddr, matState, keyWrap) == 0u) {
            assureSafeString(fmtStr);
            callVoid(kUnit037c983cFormatStr256Addr, targetNames,
                     guestPtr(kUnit037c983cMatFormatBAddr), readPtr(fmtStr + 0x00u));
        }

        botw::GuestLocal<std::array<u8, 0x10>> animCtxBuf;
        u8* animCtx = animCtxBuf.ptr()->data();
        callVoid(kUnit037c983cAnimCtxCtorAddr, animCtx);
        writeU32(animCtx + 0x00u, 1u);
        writeU32(animCtx + 0x04u, 1u);
        writeU8(animCtx + 0x08u, 0u);
        writeU8(animCtx + 0x0au, 0u);

        initSafeStringFromGuestAddr(tempStrBuf.ptr()->data(), kUnit037c983cMatShaderTagAddr);
        u8* animHeap = readPtr(self + 0xe4u);
        u8* animRes =
            callPtr(kUnit037c983cAnimResLoadAddr, tempStrBuf.ptr()->data(), animCtx, animHeap);
        u8* animObj = callPtr(kUnit037c983cAnimObjCreateAddr, animRes, 0u, animHeap, 1u);
        callVoid(kUnit037c983cAnimObjAttachAddr, animObj, readPtr(entry + 0x0cu), 0u,
                 readPtr(self + 0xe4u));

        botw::GuestLocal<std::array<u8, 8>> slotArgBuf;
        u8* slotArg = slotArgBuf.ptr()->data();
        callVoid(kUnit037c983cAnimSlotArgCtorAddr, slotArg);
        writeU32(slotArg + 0x00u, 0u);
        writeU32(slotArg + 0x04u, 1u);

        botw::GuestLocal<botw::gptr<u8>> modelResArg(modelRes);
        callVoid(kUnit037c983cAnimSlotInitAddr, animObj, modelResArg.ptr(), 1u, slotArg,
                 readPtr(self + 0xe4u));

        initSafeStringFromGuestAddr(tempStrBuf.ptr()->data(), static_cast<u32>(*matAnimName.ptr()));
        const u32 matIdx = callU32(kUnit037c983cAnimFindMatIdxAddr, readPtr(animObj + 0xa4u), 3u,
                                   tempStrBuf.ptr()->data());
        const s32 matHi = static_cast<s32>(matIdx) >> 16;
        const s16 matLo = static_cast<s16>(matIdx & 0xffffu);

        if (matHi == -1 || matLo == -1) {
            botw::GuestLocal<std::array<u8, 8>> suffixStrBuf;
            u8* suffixStr = suffixStrBuf.ptr()->data();
            initSafeStringFromGuestAddr(suffixStr, kUnit037c983cMatSuffixAddr);
            assureSafeString(suffixStr);
            const u8* suffix = readPtr(suffixStr + 0x00u);
            const s32 suffixLen = boundedCStrLen(suffix, nul);
            if (suffixLen > 0) {
                const u8* origName = readPtr(nameStr + 0x00u);
                assureSafeString(nameStr);
                const s32 nameLen = boundedCStrLen(readPtr(nameStr + 0x00u), nul);
                bool endsWithSuffix = false;
                if (nameLen >= suffixLen) {
                    endsWithSuffix = true;
                    const u8* tail = addGuestOffset(const_cast<u8*>(origName),
                                                    static_cast<u32>(nameLen - suffixLen));
                    for (s32 k = 0; k < suffixLen; ++k) {
                        if (tail[k] != suffix[k]) {
                            endsWithSuffix = false;
                            break;
                        }
                    }
                }
                if (!endsWithSuffix) {
                    callVoid(kUnit037c983cFormatStr128Addr, baseStr,
                             guestPtr(kUnit037c983cMatErrorFmtAddr), readPtr(modelInfo + 0x2cu));
                }
            }
            callVoid(kUnit037c983cAnimObjReleaseAddr, animObj);
            callVoid(kUnit037c983cMatStateDtorAddr, matState, 2u);
        } else {
            u8* matCtrl = readPtr(animObj + 0xa4u);
            const f32 animFrame = std::bit_cast<f32>(static_cast<u32>(*matAnimFrameBits.ptr()));
            botw::GuestLocal<botw::be<u32>> matIdxArgA(matIdx);
            callVoid(kUnit037c983cAnimApplyFrameAddr, matCtrl, 0u, matIdxArgA.ptr(), animFrame);

            botw::GuestLocal<botw::be<u32>> matIdxArgB(matIdx);
            const s32 targetCount =
                static_cast<s32>(callU32(kUnit037c983cAnimCollectTargetsAddr, matCtrl, animObj,
                                         matIdxArgB.ptr(), targetNames, 0x80u, animFrame));

            botw::GuestLocal<std::array<botw::be<u32>, 3>> bindArgs;
            (*bindArgs.ptr())[0] = static_cast<u32>(targetCount);
            (*bindArgs.ptr())[1] = hostToGuest(readPtr(self + 0xe4u));
            (*bindArgs.ptr())[2] = hostToGuest(resObj);
            callVoid(kUnit037c983cBindMatAnimEntriesAddr, addGuestOffset(entry, 0x30u),
                     bindArgs.ptr());

            botw::GuestLocal<std::array<u8, 8>> boundNameBuf;
            botw::GuestLocal<std::array<u8, 8>> entryNameBuf;
            for (s32 i = 0; i < targetCount; ++i) {
                const u32 slotIdx = static_cast<u32>(i) < 0x80u ? static_cast<u32>(i) : 0u;
                const u32 boundNameRaw = readU32(targetNames + slotIdx * 4u);
                initSafeStringFromGuestAddr(boundNameBuf.ptr()->data(), boundNameRaw);
                u8* matVal =
                    callPtr(kUnit037c983cFindMatAnimEntryAddr, addGuestOffset(entry, 0x30u),
                            boundNameBuf.ptr()->data(), matState);

                u8* matTable = nullptr;
                const u32 packed = readU32(readPtr(matCtrl + 0x34u));
                const s32 hi = static_cast<s32>(packed) >> 16;
                if (hi == 3) {
                    const s32 lo = static_cast<s16>(packed & 0xffffu);
                    const u32 baseIdx = readU16(matCtrl + 0x4cu);
                    const u32 entryIndex = static_cast<u32>(static_cast<s32>(baseIdx) + lo);
                    u8* entryArray = readPtr(matCtrl + 0x44u);
                    if (entryIndex < readU32(matCtrl + 0x40u)) {
                        entryArray = addGuestOffset(entryArray, entryIndex * 12u);
                    }
                    matTable = readPtr(readPtr(entryArray));
                }

                u8* targetMat = callPtr(kUnit037c983cGetMatTargetArrayAddr, matCtrl, 0u);
                s32 matCount =
                    static_cast<s32>(callU32(kUnit037c983cGetMatEntryCountAddr, matTable));
                for (s32 j = 0; j < matCount; ++j) {
                    u8* entryNamePtr =
                        callPtr(kUnit037c983cGetMatEntryNameAddr, matTable, static_cast<u32>(j));
                    initSafeStringView(entryNameBuf.ptr()->data(), entryNamePtr);
                    if (safeStringsEqual(boundNameBuf.ptr()->data(), entryNameBuf.ptr()->data(),
                                         nul)) {
                        const u32 valToSet = matVal != nullptr
                                                 ? hostToGuest(matVal)
                                                 : callU32(kUnit037c983cReadDefaultMatValAddr);
                        callVoid(kUnit037c983cSetMatEntryValAddr, targetMat, static_cast<u32>(j),
                                 valToSet);
                    }
                    matCount =
                        static_cast<s32>(callU32(kUnit037c983cGetMatEntryCountAddr, matTable));
                }
            }

            callVoid(kUnit037c983cAnimObjCleanupAddr, animObj, animObj, 2u);
            callVoid(kUnit037c983cAnimObjReleaseAddr, animObj);
            callVoid(kUnit037c983cMatStateDtorAddr, matState, 2u);
        }
    }

    if (callU32(kUnit037c983cValidateModelAddr, readGuestPtr(kUnit037c983cSceneMgrGlobalAddr),
                readPtr(entry + 0x0cu)) == 0u) {
        callVoid(kUnit037c983cFormatStr128Addr, baseStrBuf.ptr()->data(),
                 guestPtr(kUnit037c983cMatErrorFmtAddr), readPtr(modelInfo + 0x2cu));
    }

    writeU8(entry + 0x0bu, 2u);
    return 1u;
}

void formatTerrainEntryPath_037c6c1c(u8* outBufStr, u8* entry) {
    botw::GuestLocal<std::array<u8, 8>> baseStrBuf;
    initSafeStringFromGuestAddr(baseStrBuf.ptr()->data(), kUnit037c983cPathBaseAddr);
    const u8 nul = readGuestU8(kUnit037c983cNullCharAddr);
    assignSafeString(outBufStr, baseStrBuf.ptr()->data(), nul);

    u8* subMgr = readPtr(readGuestPtr(kUnit037c983cTerrainMgrGlobalAddr) + 0x08u);
    botw::GuestLocal<std::array<u8, 0x2c>> regionStrBuf;
    initFixedSafeString(regionStrBuf.ptr()->data(), 0x20u, kUnit037c983cFixedStr32VtblAddr);
    vcallVoid(readPtr(subMgr + 0x00u), 0x14u, subMgr, regionStrBuf.ptr()->data());
    appendSafeString(outBufStr, regionStrBuf.ptr()->data(), -1, nul);

    botw::GuestLocal<std::array<u8, 8>> sepStrBuf;
    initSafeStringFromGuestAddr(sepStrBuf.ptr()->data(), kUnit037c983cPathSepAddr);
    appendSafeString(outBufStr, sepStrBuf.ptr()->data(), -1, nul);

    botw::GuestLocal<std::array<u8, 8>> midStrBuf;
    initSafeStringFromGuestAddr(midStrBuf.ptr()->data(), kUnit037c983cPathMidAddr);
    appendSafeString(outBufStr, midStrBuf.ptr()->data(), -1, nul);

    botw::GuestLocal<std::array<u8, 8>> stemStrBuf;
    initSafeStringView(stemStrBuf.ptr()->data(), callPtr(kUnit037c983cGetEntryStemAddr, entry));
    initSafeStringFromGuestAddr(sepStrBuf.ptr()->data(), kUnit037c983cPathSepAddr);
    const s32 sepPos = findSubSafeString(stemStrBuf.ptr()->data(), sepStrBuf.ptr()->data(), nul);

    assureSafeString(stemStrBuf.ptr()->data());
    const u8* stemTop = readPtr(stemStrBuf.ptr()->data() + 0x00u);
    const s32 prefixLen = (*stemTop == static_cast<u8>('_')) ? sepPos : 3;

    appendSafeString(outBufStr, stemStrBuf.ptr()->data(), prefixLen, nul);

    initSafeStringFromGuestAddr(sepStrBuf.ptr()->data(), kUnit037c983cPathSepAddr);
    appendSafeString(outBufStr, sepStrBuf.ptr()->data(), -1, nul);

    appendSafeString(outBufStr, stemStrBuf.ptr()->data(), sepPos, nul);

    botw::GuestLocal<std::array<u8, 8>> extStrBuf;
    initSafeStringFromGuestAddr(extStrBuf.ptr()->data(), kUnit037c983cPathExtAddr);
    appendSafeString(outBufStr, extStrBuf.ptr()->data(), -1, nul);
}

} // namespace ksys

BOTW_EXPORT(0x037c003c, &ksys::constructTerrainEntryMgr_037c003c);
BOTW_EXPORT(0x037c3354, &ksys::loadTerrainModelEntry_037c3354);
BOTW_EXPORT(0x037c6c1c, &ksys::formatTerrainEntryPath_037c6c1c);
