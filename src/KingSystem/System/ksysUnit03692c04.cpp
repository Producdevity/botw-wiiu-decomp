#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

namespace {

constexpr u32 kCriticalSectionLockAddr = 0x030bb668u;
constexpr u32 kCriticalSectionUnlockAddr = 0x030bb69cu;
constexpr u32 kLookupTileEntryAddr = 0x0367f288u;
constexpr u32 kQueryTileRangeAddr = 0x03680074u;
constexpr u32 kMergeTileRangeAddr = 0x03680140u;
constexpr u32 kSubmitTileResultAddr = 0x03682800u;
constexpr u32 kConstructFiveSlotHeaderAddr = 0x03688154u;
constexpr u32 kDestroyTrivialObjectAddr = 0x036882b8u;
[[maybe_unused]] constexpr u32 kBoxElementCtorAddr = 0x036882ccu;
constexpr u32 kCreateNameResolverAddr = 0x0368cdd8u;
constexpr u32 kCreatePairResolverAddr = 0x0368ce00u;
[[maybe_unused]] constexpr u32 kInsertQuadChildAddr = 0x03692cdcu;
constexpr u32 kReadFieldU32At14Addr = 0x03693c24u;
constexpr u32 kReadFieldU32At10Addr = 0x03693c94u;
[[maybe_unused]] constexpr u32 kFinalizeQuadEntryAddr = 0x036a6660u;
constexpr u32 kDispatchDefaultDrawAddr = 0x036f42bcu;
constexpr u32 kAcquireRenderLayerAddr = 0x036f4518u;
constexpr u32 kReadGlobalScaleAAddr = 0x036fb83cu;
constexpr u32 kReadGlobalScaleBAddr = 0x036fb848u;
constexpr u32 kBuildDrawRangeAddr = 0x03929aecu;
constexpr u32 kBuildUvTransformAddr = 0x03929b54u;
constexpr u32 kUpdateTextureDescAddr = 0x03a7e6f8u;
constexpr u32 kBindTextureLayerAddr = 0x03a82dc8u;
[[maybe_unused]] constexpr u32 kConstructArrayAddr = 0x0420cb94u;

constexpr u32 kResolverNamePrimaryAddr = 0x036bc298u;
constexpr u32 kResolverNameSecondaryAddr = 0x036bc690u;
constexpr u32 kResolverNameExtendedAddr = 0x036bbe88u;

constexpr u32 kSlotVtbl0Addr = 0x1030411cu;
constexpr u32 kSlotVtbl1Addr = 0x1030414cu;
constexpr u32 kSlotVtbl2Addr = 0x1030417cu;
constexpr u32 kSlotVtbl3Addr = 0x103041acu;
constexpr u32 kSlotVtbl4Addr = 0x103041dcu;

constexpr u32 kTableAFn0Addr = 0x036905acu;
constexpr u32 kTableAFn1Addr = 0x036908b8u;
constexpr u32 kTableAFn2Addr = 0x0369101cu;
constexpr u32 kTableAFn3Addr = 0x03691f48u;
constexpr u32 kTableAFn4Addr = 0x03692bc8u;

constexpr u32 kTableBFn0Addr = 0x036914b0u;
constexpr u32 kTableBFn1Addr = 0x036917acu;
constexpr u32 kTableBFn2Addr = 0x03691d18u;

constexpr u32 kTableCFn0Addr = 0x03692324u;
constexpr u32 kTableCFn1Addr = 0x03692584u;
constexpr u32 kTableCFn2Addr = 0x03692b3cu;
constexpr u32 kTableCFn3Addr = 0x03692b8cu;

constexpr u32 kZeroConstAddr = 0x10303e78u;
constexpr u32 kOneConstAddr = 0x10303e7cu;
constexpr u32 kAltConstAddr = 0x10303e80u;
constexpr u32 kHalfConstAddr = 0x10303e84u;
constexpr u32 kUnsignedBiasConstAddr = 0x10303e88u;
constexpr u32 kSignedBiasConstAddr = 0x10303e90u;
constexpr u32 kGridTopConstAddr = 0x10303e98u;
constexpr u32 kBaseMinConstAddr = 0x10304034u;
constexpr u32 kBaseMaxConstAddr = 0x10304038u;
constexpr u32 kDepthStepConstAddr = 0x1030403cu;
[[maybe_unused]] constexpr u32 kQuantScaleConstAddr = 0x10304048u;
[[maybe_unused]] constexpr u32 kCoordScaleConstAddr = 0x1030404cu;
[[maybe_unused]] constexpr u32 kCellThreshConstAddr = 0x10304054u;
[[maybe_unused]] constexpr u32 kClipEpsilonConstAddr = 0x10304058u;
constexpr u32 kPairKeyPrimaryAddr = 0x10304098u;
constexpr u32 kPairKeySecondaryAddr = 0x103040a0u;
constexpr u32 kMergeThresholdConstAddr = 0x10304240u;
constexpr u32 kQuadHalfScaleConstAddr = 0x103042c0u;
constexpr u32 kLayerScaleBDivAddr = 0x103043b8u;
constexpr u32 kKeyBaseAddr = 0x10305a08u;
constexpr u32 kKeyMidAddr = 0x10305a0cu;
constexpr u32 kKeyPrimaryAddr = 0x10305a10u;
constexpr u32 kKeyAuxAddr = 0x10305a14u;
constexpr u32 kSysMgrGlobalAddr = 0x1047bf14u;
constexpr u32 kRenderEnvGlobalAddr = 0x1047ebc8u;
[[maybe_unused]] constexpr u32 kVecCtorOffsetGlobalAddr = 0x104809b8u;
constexpr u32 kChildOffsetTableAddr = 0x10558c8cu;

struct KsysUnit03692c04SlotTable {
    u32 fn0;
    u32 fn1;
    u32 fn2;
    u32 fn3;
    u32 fn4;
};

constexpr KsysUnit03692c04SlotTable kSlotTableA{
    kTableAFn0Addr, kTableAFn1Addr, kTableAFn2Addr, kTableAFn3Addr, kTableAFn4Addr,
};

constexpr KsysUnit03692c04SlotTable kSlotTableB{
    kTableBFn0Addr, kTableBFn1Addr, kTableBFn2Addr, kTableAFn3Addr, kTableAFn4Addr,
};

constexpr KsysUnit03692c04SlotTable kSlotTableC{
    kTableCFn0Addr, kTableCFn1Addr, kTableCFn2Addr, kTableCFn3Addr, kTableAFn4Addr,
};

struct KsysUnit03692c04CallbackSlot {
    botw::be<u32> vtbl;
    botw::gptr<u8> owner;
    botw::be<u16> tag0;
    botw::be<u16> tag1;
    botw::be<u32> fnAddr;
};
BOTW_CHECK_SIZE(KsysUnit03692c04CallbackSlot, 0x10);

struct KsysUnit03692c04FiveSlotDesc {
    botw::be<u32> countA;
    botw::be<u32> countB;
    botw::be<u32> reserved;
    std::array<KsysUnit03692c04CallbackSlot, 5> slots;
    botw::gptr<u8> next;
};
BOTW_CHECK_SIZE(KsysUnit03692c04FiveSlotDesc, 0x60);
BOTW_CHECK_OFFSET(KsysUnit03692c04FiveSlotDesc, slots, 0x0c);
BOTW_CHECK_OFFSET(KsysUnit03692c04FiveSlotDesc, next, 0x5c);

struct KsysUnit03692c04FilterBuf {
    std::array<u8, 0x5c> head;
    botw::gptr<u8> next;
};
BOTW_CHECK_SIZE(KsysUnit03692c04FilterBuf, 0x60);
BOTW_CHECK_OFFSET(KsysUnit03692c04FilterBuf, next, 0x5c);

struct KsysUnit03692c04QueryHeader {
    botw::be<u32> key;
    botw::gptr<u8> targetObj;
    botw::be<u32> posX;
    botw::be<u32> posY;
    botw::be<f32> radius;
    botw::gptr<u8> layer;
    botw::gptr<u8> resolver;
    botw::gptr<u8> filterDesc;
    u8 flagA;
    u8 flagB;
    u8 flagC;
    u8 pad23;
};
BOTW_CHECK_SIZE(KsysUnit03692c04QueryHeader, 0x24);
BOTW_CHECK_OFFSET(KsysUnit03692c04QueryHeader, targetObj, 0x04);
BOTW_CHECK_OFFSET(KsysUnit03692c04QueryHeader, radius, 0x10);
BOTW_CHECK_OFFSET(KsysUnit03692c04QueryHeader, layer, 0x14);
BOTW_CHECK_OFFSET(KsysUnit03692c04QueryHeader, resolver, 0x18);
BOTW_CHECK_OFFSET(KsysUnit03692c04QueryHeader, filterDesc, 0x1c);
BOTW_CHECK_OFFSET(KsysUnit03692c04QueryHeader, flagA, 0x20);
BOTW_CHECK_OFFSET(KsysUnit03692c04QueryHeader, flagB, 0x21);
BOTW_CHECK_OFFSET(KsysUnit03692c04QueryHeader, flagC, 0x22);

struct KsysUnit03692c04WorkBuf {
    botw::be<u32> capacity;
    botw::be<u32> count;
    botw::gptr<u8> startPtr;
    botw::gptr<u8> alignedPtr;
    std::array<u8, 28832> storage;
};
BOTW_CHECK_SIZE(KsysUnit03692c04WorkBuf, 0x70b0);
BOTW_CHECK_OFFSET(KsysUnit03692c04WorkBuf, alignedPtr, 0x0c);
BOTW_CHECK_OFFSET(KsysUnit03692c04WorkBuf, storage, 0x10);

struct KsysUnit03692c04QuadCtx {
    botw::gptr<u8> queryCtx;
    botw::be<u32> flag;
    botw::gptr<u8> node;
    botw::gptr<u8> outList;
    botw::be<u32> count;
    botw::be<u32> mergeState;
};
BOTW_CHECK_SIZE(KsysUnit03692c04QuadCtx, 0x18);
BOTW_CHECK_OFFSET(KsysUnit03692c04QuadCtx, count, 0x10);
BOTW_CHECK_OFFSET(KsysUnit03692c04QuadCtx, mergeState, 0x14);

struct KsysUnit03692c04DrawDesc {
    botw::be<u32> val0;
    botw::be<u32> val1;
    botw::be<u32> val2;
    botw::be<u32> val3;
    botw::be<u32> val4;
    botw::be<u32> val5;
};
BOTW_CHECK_SIZE(KsysUnit03692c04DrawDesc, 0x18);

struct KsysUnit03692c04Box {
    f32 minX;
    f32 minY;
    f32 maxX;
    f32 maxY;
};

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8* addGuestOffset(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

[[maybe_unused]] inline const u8* addGuestOffset(const u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return *reinterpret_cast<const botw::gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = value;
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 value) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = value;
}

[[maybe_unused]] inline void writeS16(u8* ptr, s16 value) {
    *reinterpret_cast<botw::be<s16>*>(ptr) = value;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 value) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = value;
}

[[maybe_unused]] inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

[[maybe_unused]] inline void writePtr(u8* ptr, u8* value) {
    *reinterpret_cast<botw::gptr<u8>*>(ptr) = value;
}

[[maybe_unused]] inline void atomicOrU32(u8* ptr, u32 mask) { writeU32(ptr, readU32(ptr) | mask); }

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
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
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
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

inline u32 shlPowerPc32(u32 value, u32 shiftAmount) {
    const u32 masked = shiftAmount & 0x3fu;
    return (masked < 32u) ? (value << masked) : 0u;
}

inline s32 ppcFctiwz(f64 value) {
    if (std::isnan(value)) {
        return static_cast<s32>(0x80000000u);
    }
    if (value >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (value <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(value);
}

inline f32 signedWordToFloat(u32 word, f64 biasDouble) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(word ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
}

inline f32 unsignedWordToFloat(u32 word, f64 biasDouble) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(word);
    return static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
}

inline f32 ppcFsel(f32 cond, f32 nonNegVal, f32 negVal) {
    return (cond >= 0.0f) ? nonNegVal : negVal;
}

inline f32 snapDown(f32 value, f32 step, f32 zeroConst, f64 signedBias) {
    const f32 scaled = value / step;
    u32 quantized = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled)));
    if (signedWordToFloat(quantized, signedBias) != scaled && scaled < zeroConst) {
        quantized -= 1u;
    }
    return signedWordToFloat(quantized, signedBias) * step;
}

inline f32 snapUp(f32 value, f32 step, f32 zeroConst, f64 signedBias) {
    const f32 scaled = value / step;
    u32 quantized = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled)));
    if (signedWordToFloat(quantized, signedBias) != scaled && !(scaled < zeroConst)) {
        quantized += 1u;
    }
    return signedWordToFloat(quantized, signedBias) * step;
}

inline f32 clampRangePpc(f32 value, f32 low, f32 high) {
    if (value < low) {
        return low;
    }
    return ppcFsel(value - high, high, value);
}

inline s16 clampToS16(s32 value) {
    if (value < -32768) {
        return static_cast<s16>(-32768);
    }
    if (value > 32767) {
        return static_cast<s16>(32767);
    }
    return static_cast<s16>(value);
}

inline void zeroCacheLines(u32 startAddr, u32 endAddr) {
#if BOTW_GUEST_LAYOUT
    const u32 lineStart = (startAddr + 31u) & ~31u;
    const u32 lineEnd = endAddr & ~31u;
    for (u32 addr = lineStart; addr < lineEnd; addr += 32u) {
        std::memset(botw::guest_to_host<u8>(addr), 0, 32u);
    }
#else
    (void)startAddr;
    (void)endAddr;
#endif
}

inline void initWorkBuf(KsysUnit03692c04WorkBuf* work) {
    work->capacity = 0x960u;
    work->count = 0u;
    u8* const start = work->storage.data();
    work->startPtr = start;
#if BOTW_GUEST_LAYOUT
    const u32 alignedAddr = (botw::host_to_guest(start) + 31u) & ~31u;
    work->alignedPtr = botw::guest_to_host<u8>(alignedAddr);
#else
    const uintptr_t alignedAddr = (reinterpret_cast<uintptr_t>(start) + 31u) & ~uintptr_t{31u};
    work->alignedPtr = reinterpret_cast<u8*>(alignedAddr);
#endif
}

inline void populateSlotDesc(KsysUnit03692c04FiveSlotDesc* desc, u8* owner, u32 countA, u32 countB,
                             const KsysUnit03692c04SlotTable& table) {
    desc->countA = countA;
    desc->countB = countB;
    const std::array<u32, 5> vtbls{
        kSlotVtbl0Addr, kSlotVtbl1Addr, kSlotVtbl2Addr, kSlotVtbl3Addr, kSlotVtbl4Addr,
    };
    const std::array<u32, 5> fns{
        table.fn0, table.fn1, table.fn2, table.fn3, table.fn4,
    };
    for (size_t i = 0; i < desc->slots.size(); ++i) {
        desc->slots[i].vtbl = vtbls[i];
        desc->slots[i].owner = owner;
        desc->slots[i].tag0 = 0u;
        desc->slots[i].tag1 = 0xffffu;
        desc->slots[i].fnAddr = fns[i];
    }
}

inline void copyFilterBlock(KsysUnit03692c04FilterBuf* dst, const u8* src) {
    for (u32 offset = 0u; offset < 0x5cu; offset += 4u) {
        writeU32(dst->head.data() + offset, readU32(src + offset));
    }
#if BOTW_GUEST_LAYOUT
    writeU32(reinterpret_cast<u8*>(dst) + 0x5cu, readU32(src + 0x5cu));
#else
    dst->next = nullptr;
#endif
}

inline u8* prepareRenderLayer(u8* sysMgr, u8* layerMgr) {
    const f32 scaleA = callF32(kReadGlobalScaleAAddr, sysMgr) / readF32(sysMgr + 0x310u);
    const f32 scaleB = callF32(kReadGlobalScaleBAddr, sysMgr) / readGuestF32(kLayerScaleBDivAddr);
    u8* const layer = callPtr(kAcquireRenderLayerAddr, sysMgr, 2u, 1u);
    const u32 halfScaleBits = readGuestU32(kQuadHalfScaleConstAddr);
    writeF32(layer + 0x148u, scaleA);
    writeU32(layer + 0x14cu, halfScaleBits);
    writeU32(layer + 0x150u, halfScaleBits);
    writeF32(layer + 0x154u, scaleB);
    atomicOrU32(layer + 0x170u, 0x20u);
    writeU8(layer + 0x167u, 6u);
    writeU8(layer + 0x169u, 6u);
    writeU8(layer + 0x168u, 6u);
    atomicOrU32(layer + 0x170u, 0x2u);
    callVoid(kBindTextureLayerAddr, layer, layerMgr + 0xa8u);
    return layer;
}

inline u8* lookupNodeSlot(u8* node, const u8* query) {
    const u16 queryType = readU16(query + 0x00u);
    switch (queryType) {
    case 0u: {
        const u32 addr = toGuestAddr(node) + 0x2cu;
        return addr != 0u ? (node + 0x2cu) : nullptr;
    }
    case 1u: {
        const u32 addr = toGuestAddr(node) + 0x40u;
        return addr != 0u ? (node + 0x40u) : nullptr;
    }
    case 2u: {
        const u16 subId = readU16(query + 0x02u);
        u8* const head = node + 0x58u;
        for (u8* it = readPtr(node + 0x5cu); it != head; it = readPtr(it + 0x04u)) {
            u8* const item = readPtr(it + 0x08u);
            u8* const entry = callPtr(kReadFieldU32At14Addr, item);
            if (static_cast<u32>(readU16(readPtr(entry + 0x04u))) == static_cast<u32>(subId)) {
                return callPtr(kReadFieldU32At10Addr, item);
            }
        }
        return callPtr(kReadFieldU32At10Addr, static_cast<u8*>(nullptr));
    }
    case 3u: {
        const u16 subId = readU16(query + 0x02u);
        u8* const head = node + 0x64u;
        for (u8* it = readPtr(node + 0x68u); it != head; it = readPtr(it + 0x04u)) {
            u8* const item = readPtr(it + 0x08u);
            if (static_cast<u32>(readU8(item + 0x25u)) == static_cast<u32>(subId)) {
                return item;
            }
        }
        return nullptr;
    }
    default:
        return nullptr;
    }
}

[[maybe_unused]] inline KsysUnit03692c04Box computeQueryBox(const u8* params, u32 offsetBase,
                                                            u32 radiusOffset, f32 halfScale) {
    const f32 halfRadius = readF32(params + radiusOffset) * halfScale;
    const f32 centerX = readF32(params + offsetBase + 0x00u);
    const f32 centerY = readF32(params + offsetBase + 0x04u);
    return KsysUnit03692c04Box{
        centerX - halfRadius,
        centerY - halfRadius,
        centerX + halfRadius,
        centerY + halfRadius,
    };
}

[[maybe_unused]] inline bool boxContainsNode(const KsysUnit03692c04Box& outer, f32 nodeMinX,
                                             f32 nodeMinY, f32 nodeMaxX, f32 nodeMaxY) {
    return !(outer.minX > nodeMinX) && !(outer.minY > nodeMinY) && !(outer.maxX < nodeMaxX) &&
           !(outer.maxY < nodeMaxY);
}

[[maybe_unused]] inline bool boxOverlapsNode(const KsysUnit03692c04Box& outer, f32 nodeMinX,
                                             f32 nodeMinY, f32 nodeMaxX, f32 nodeMaxY) {
    return !(outer.minX > nodeMaxX) && !(nodeMinX > outer.maxX) && !(outer.minY > nodeMaxY) &&
           !(nodeMinY > outer.maxY);
}

[[maybe_unused]] inline u32 appendOrMergeQuadEntry(KsysUnit03692c04QuadCtx* ctx, u8* target,
                                                   u32 mergeTag) {
    u8* const outList = ctx->outList;
    const u32 count = ctx->count;
    if (count >= readU32(outList + 0x00u)) {
        return count;
    }
    const u32 minXBits = readU32(target + 0x08u);
    const u32 minYBits = readU32(target + 0x10u);
    const u32 maxXBits = readU32(target + 0x14u);
    const u32 maxYBits = readU32(target + 0x1cu);
    if (static_cast<u32>(ctx->mergeState) != mergeTag) {
        u8* const entry = readPtr(outList + 0x04u) + count * 0x64u;
        ctx->count = count + 1u;
        writePtr(entry + 0x00u, ctx->node);
        writePtr(entry + 0x04u, target);
        writePtr(entry + 0x08u, target);
        writeU32(entry + 0x10u, 0u);
        writeU32(entry + 0x24u, minXBits);
        writeU32(entry + 0x28u, minYBits);
        writeU32(entry + 0x2cu, maxXBits);
        writeU32(entry + 0x30u, maxYBits);
        ctx->mergeState = mergeTag;
        return ctx->count;
    }
    u8* const entry = readPtr(outList + 0x04u) + (count - 1u) * 0x64u;
    const f32 minX = std::bit_cast<f32>(minXBits);
    const f32 minY = std::bit_cast<f32>(minYBits);
    const f32 maxX = std::bit_cast<f32>(maxXBits);
    const f32 maxY = std::bit_cast<f32>(maxYBits);
    if (minX < readF32(entry + 0x24u)) {
        writeU32(entry + 0x24u, minXBits);
    }
    if (minY < readF32(entry + 0x28u)) {
        writeU32(entry + 0x28u, minYBits);
    }
    if (maxX > readF32(entry + 0x2cu)) {
        writeU32(entry + 0x2cu, maxXBits);
    }
    if (maxY > readF32(entry + 0x30u)) {
        writeU32(entry + 0x30u, maxYBits);
    }
    writePtr(entry + 0x08u, target);
    return ctx->count;
}

inline void updateTextureRegion(u8* self, u32 slotIndex,
                                botw::GuestLocal<KsysUnit03692c04DrawDesc>& drawDesc) {
    const u32 span = readU32(self + 0x24u) - readU32(self + 0x20u);
    const u32 divisor = static_cast<u32>(readU8(self + 0x04u));
    const u32 stride = (divisor != 0u) ? (span / divisor) : 0u;
    const u32 addr = readU32(self + 0x20u) + stride * slotIndex + readU32(self + 0x18u);
    const u32 field14 = readU32(self + 0x14u);
    const u32 field1c = readU32(self + 0x1cu);
    drawDesc->val0 = field14;
    drawDesc->val1 = addr;
    drawDesc->val2 = field1c;
    drawDesc->val3 = field14;
    drawDesc->val4 = addr;
    drawDesc->val5 = field1c;
    callVoid(kUpdateTextureDescAddr, readPtr(self + 0x10u), drawDesc.ptr(), 0u);
}

[[maybe_unused]] inline void writeTileResult(u8* outTris, u32 tileIdx, u32 cellX, u32 cellY,
                                             const std::array<f32, 4>& bounds, f32 quantScale) {
    const u32 curCount = readU32(outTris + 0x04u);
    u8* const basePtr = readPtr(outTris + 0x08u);
    const u32 baseGuest = toGuestAddr(basePtr);
    const u32 dstGuest = baseGuest + curCount * 12u;
    u8* const dst = addGuestOffset(basePtr, curCount * 12u);
    const u32 curEnd = readU32(outTris + 0x0cu);
    const u32 newEnd = dstGuest + 12u;
    writeU32(outTris + 0x04u, curCount + 1u);
    if (curEnd < newEnd) {
        const u32 capEnd = baseGuest + readU32(outTris + 0x00u) * 12u;
        const u32 alignedEnd = (newEnd + 31u) & ~31u;
        const u32 targetEnd = (alignedEnd < capEnd) ? alignedEnd : capEnd;
        zeroCacheLines(curEnd, targetEnd);
        writeU32(outTris + 0x0cu, targetEnd);
    }
    writeS16(dst + 0x04u, clampToS16(ppcFctiwz(static_cast<f64>(bounds[0] * quantScale))));
    writeS16(dst + 0x06u, clampToS16(ppcFctiwz(static_cast<f64>(bounds[2] * quantScale))));
    writeS16(dst + 0x08u, clampToS16(ppcFctiwz(static_cast<f64>(bounds[1] * quantScale))));
    writeS16(dst + 0x0au, clampToS16(ppcFctiwz(static_cast<f64>(bounds[3] * quantScale))));
    writeU8(dst + 0x01u, static_cast<u8>(cellY));
    writeU8(dst + 0x02u, static_cast<u8>(tileIdx));
    writeU16(dst + 0x02u, static_cast<u16>(readU16(dst + 0x02u) | 0xc0u));
    writeU8(dst + 0x00u, static_cast<u8>(cellX));
}

inline void runTileLookupAndSubmit(u8* targetField, u8* outSink, u8* targetObj,
                                   KsysUnit03692c04WorkBuf* work,
                                   KsysUnit03692c04QueryHeader* header,
                                   std::array<u8, 0xc0>* resBuf) {
    if (callU32(kLookupTileEntryAddr, targetField, resBuf->data(), work, targetObj, header) != 0u) {
        callVoid(kSubmitTileResultAddr, targetField, outSink, header, resBuf->data());
    }
}

inline void runTileRangeAndSubmit(u8* targetField, u8* outSink, u8* targetObj, const u8* keyPtr,
                                  u32 extraA, u32 extraB, KsysUnit03692c04WorkBuf* work,
                                  KsysUnit03692c04QueryHeader* header,
                                  std::array<u8, 0xc0>* resBuf) {
    if (callU32(kQueryTileRangeAddr, targetField, resBuf->data(), work, targetObj, keyPtr, extraA,
                extraB) != 0u) {
        callVoid(kSubmitTileResultAddr, targetField, outSink, header, resBuf->data());
    }
}

} // namespace

namespace ksys {

u32 dispatchTileDraw0367c0dc(u8* self, u8* callbackTarget, u8* query, u8* nodeRef, u32 tileIdx,
                             u8* boxMin, u8* boxMax, u8* outHandle, f32 wrapBound) {
    u8* const mgr = readPtr(query + 0x04u);
    u8* const tile = readPtr(mgr + 0x04u) + tileIdx * 0x460u;
    const u32 targetLevel = tileIdx + static_cast<u32>(readU8(self + 0x05u));

    const f32 zeroConst = readGuestF32(kZeroConstAddr);
    const f32 oneConst = readGuestF32(kOneConstAddr);
    const f32 altConst = readGuestF32(kAltConstAddr);
    const f32 halfConst = readGuestF32(kHalfConstAddr);
    const u32 baseMinBits = readGuestU32(kBaseMinConstAddr);
    const u32 baseMaxBits = readGuestU32(kBaseMaxConstAddr);

    botw::GuestLocal<std::array<u8, 0x5c>> requestLocal;
    u8* const req = requestLocal.ptr()->data();
    writeU32(req + 0x00u, 0u);
    writeU32(req + 0x04u, 0u);
    writeU32(req + 0x08u, 0u);
    writeU32(req + 0x0cu, 0u);
    writeF32(req + 0x10u, zeroConst);
    writeF32(req + 0x14u, oneConst);
    writeF32(req + 0x18u, oneConst);
    writeF32(req + 0x1cu, zeroConst);
    writeF32(req + 0x20u, zeroConst);
    writeU8(req + 0x24u, 1u);
    writeU8(req + 0x25u, 1u);
    writeU32(req + 0x28u, 0u);
    writeF32(req + 0x2cu, zeroConst);
    writeF32(req + 0x30u, altConst);
    writeF32(req + 0x34u, zeroConst);
    writeF32(req + 0x38u, zeroConst);
    writeF32(req + 0x3cu, zeroConst);
    writeF32(req + 0x40u, zeroConst);
    writeF32(req + 0x44u, oneConst);
    writeF32(req + 0x48u, oneConst);
    writeF32(req + 0x4cu, zeroConst);
    writeF32(req + 0x50u, zeroConst);
    writeU32(req + 0x54u, 0u);
    writeU32(req + 0x58u, 0xffffffffu);

    botw::GuestLocal<std::array<botw::be<f32>, 4>> snappedLocal;
    botw::GuestLocal<std::array<botw::be<f32>, 2>> uvStartLocal;
    botw::GuestLocal<std::array<botw::be<f32>, 2>> uvEndLocal;
    botw::GuestLocal<KsysUnit03692c04DrawDesc> drawDescLocal;

    f32 originX = 0.0f;
    f32 originY = 0.0f;
    f32 refScale = 0.0f;
    u32 resultFlag = 1u;

    u8* const node = readPtr(nodeRef + 0x00u);
    if (node != nullptr && static_cast<u32>(readU8(node + 0x00u)) == targetLevel) {
        refScale = readF32(nodeRef + 0x0cu);
        const f32 halfExtent = refScale * halfConst;
        originX = readF32(nodeRef + 0x04u) - halfExtent;
        originY = readF32(nodeRef + 0x08u) - halfExtent;
        u8* const slot = lookupNodeSlot(node, query);
        writeU32(req + 0x54u, 0u);
        writePtr(req + 0x28u, slot != nullptr ? readPtr(slot + 0x04u) : nullptr);
        writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x00u, baseMinBits);
        writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x04u, baseMinBits);
        writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x08u, baseMaxBits);
        writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x0cu, baseMaxBits);
    } else if (tileIdx != 0u) {
        originX = readF32(tile + 0x10u);
        originY = readF32(tile + 0x14u);
        refScale = readF32(tile + 0x18u);
        writeU32(req + 0x54u, 2u);
        u8* const subObj = self + 0x2d0u;
        if ((readU8(self + 0x00u) & 0x08u) != 0u) {
            const u32 prevIdx = tileIdx - 1u;
            updateTextureRegion(self, prevIdx, drawDescLocal);
            if (static_cast<u32>(readU16(self + 0x44cu)) != prevIdx ||
                readU16(subObj + 0x17eu) != 0u) {
                callVoid(kBindTextureLayerAddr, subObj, readPtr(self + 0x10u));
                writeU16(subObj + 0x17cu, static_cast<u16>(prevIdx & 0xffu));
                writeU16(subObj + 0x17eu, 0u);
            }
        } else {
            if (readU16(self + 0x44cu) != 0u || readU16(subObj + 0x17eu) != 0u) {
                callVoid(kBindTextureLayerAddr, subObj, readPtr(self + 0x10u));
                writeU16(subObj + 0x17cu, 0u);
                writeU16(subObj + 0x17eu, 0u);
            }
        }
        writePtr(req + 0x28u, subObj);
        if ((readU8(self + 0x00u) & 0x08u) != 0u) {
            writeF32(req + 0x2cu, zeroConst);
        } else {
            const f64 unsignedBias = readGuestF64(kUnsignedBiasConstAddr);
            writeF32(req + 0x2cu, unsignedWordToFloat(tileIdx - 1u, unsignedBias));
        }
        writeF32(subObj + 0x158u, zeroConst);
        writeF32(subObj + 0x15cu, zeroConst);
        writeF32(subObj + 0x160u, zeroConst);
        atomicOrU32(subObj + 0x170u, 0x8u);
        writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x00u, baseMinBits);
        writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x04u, baseMinBits);
        writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x08u, baseMaxBits);
        writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x0cu, baseMaxBits);
        resultFlag = 0u;
    } else {
        bool resolved = false;
        if (node != nullptr) {
            u8* const slot = lookupNodeSlot(node, query);
            if (slot != nullptr && (readU32(slot + 0x00u) & 0x04u) != 0u) {
                f32 curX = readF32(query + 0x08u);
                f32 curY = readF32(query + 0x0cu);
                const f64 signedBias = readGuestF64(kSignedBiasConstAddr);
                const f32 querySize = readF32(query + 0x10u);
                const f32 nodeLevelPow =
                    signedWordToFloat(shlPowerPc32(1u, readU8(node + 0x00u)), signedBias);
                refScale = querySize / nodeLevelPow;
                f32 stepScale = querySize / signedWordToFloat(
                                                shlPowerPc32(1u, readU8(node + 0x00u)), signedBias);
                u8* cur = node;
                for (u8* parent = readPtr(cur + 0x18u); parent != nullptr;
                     parent = readPtr(parent + 0x18u)) {
                    const u32 childIdx = static_cast<u32>(readU8(cur + 0x01u));
                    const u32 offsetAddr = kChildOffsetTableAddr + childIdx * 8u;
                    curX += readGuestF32(offsetAddr + 0x00u) * stepScale;
                    curY += readGuestF32(offsetAddr + 0x04u) * stepScale;
                    stepScale += stepScale;
                    cur = parent;
                }
                const f32 halfExtent = refScale * halfConst;
                originX = curX - halfExtent;
                originY = curY - halfExtent;
                u8* const resolvedSlot = lookupNodeSlot(node, query);
                writeU32(req + 0x54u, 0u);
                writePtr(req + 0x28u,
                         resolvedSlot != nullptr ? readPtr(resolvedSlot + 0x04u) : nullptr);
                writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x00u, baseMinBits);
                writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x04u, baseMinBits);
                writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x08u, baseMaxBits);
                writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x0cu, baseMaxBits);
                resolved = true;
            }
        }
        if (!resolved) {
            refScale = readF32(tile + 0x18u);
            const f32 doubleScale = refScale + refScale;
            originX = readF32(tile + 0x10u) - doubleScale;
            originY = readF32(tile + 0x14u) - doubleScale;
            writeU32(req + 0x54u, 0u);
            writeU32(req + 0x28u, readU32(query + 0x14u));
            writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x00u, baseMinBits);
            writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x04u, baseMinBits);
            writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x08u, baseMaxBits);
            writeU32(reinterpret_cast<u8*>(snappedLocal.ptr()->data()) + 0x0cu, baseMaxBits);
        }
    }

    const f64 unsignedBias = readGuestF64(kUnsignedBiasConstAddr);
    const f64 signedBias = readGuestF64(kSignedBiasConstAddr);
    const f32 gridStep =
        readGuestF32(kGridTopConstAddr) / unsignedWordToFloat(readU16(self + 0x08u), unsignedBias);

    f32 snappedMinX = snapDown(readF32(boxMin + 0x00u), gridStep, zeroConst, signedBias);
    f32 snappedMinY = snapDown(readF32(boxMin + 0x04u), gridStep, zeroConst, signedBias);
    f32 snappedMaxX = snapUp(readF32(boxMax + 0x00u), gridStep, zeroConst, signedBias);
    f32 snappedMaxY = snapUp(readF32(boxMax + 0x04u), gridStep, zeroConst, signedBias);

    const f32 tileBaseX = readF32(tile + 0x08u);
    const f32 tileBaseY = readF32(tile + 0x0cu);
    const f32 clampLoX = tileBaseX - halfConst;
    const f32 clampLoY = tileBaseY - halfConst;
    const f32 clampHiX = tileBaseX + halfConst;
    const f32 clampHiY = tileBaseY + halfConst;

    snappedMinX = clampRangePpc(snappedMinX, clampLoX, clampHiX);
    snappedMinY = clampRangePpc(snappedMinY, clampLoY, clampHiY);
    snappedMaxX = clampRangePpc(snappedMaxX, clampLoX, clampHiX);
    snappedMaxY = clampRangePpc(snappedMaxY, clampLoY, clampHiY);

    const f32 tileScale = readF32(tile + 0x18u);
    const f32 invRefScale = oneConst / refScale;
    const f32 tileOffX = readF32(tile + 0x10u);
    const f32 tileOffY = readF32(tile + 0x14u);

    (*uvStartLocal.ptr())[0] = ((snappedMinX * tileScale + tileOffX) - originX) * invRefScale;
    (*uvStartLocal.ptr())[1] = ((snappedMinY * tileScale + tileOffY) - originY) * invRefScale;
    (*uvEndLocal.ptr())[0] = ((snappedMaxX * tileScale + tileOffX) - originX) * invRefScale;
    (*uvEndLocal.ptr())[1] = ((snappedMaxY * tileScale + tileOffY) - originY) * invRefScale;

    const f32 negWrap = -wrapBound;
    if (snappedMinX < negWrap) {
        snappedMinX += oneConst;
        snappedMaxX += oneConst;
    } else if (snappedMaxX > wrapBound + oneConst) {
        snappedMinX -= oneConst;
        snappedMaxX -= oneConst;
    }

    if (snappedMinY < negWrap) {
        snappedMinY += oneConst;
        snappedMaxY += oneConst;
    } else if (snappedMaxY > wrapBound + oneConst) {
        snappedMinY -= oneConst;
        snappedMaxY -= oneConst;
    }

    (*snappedLocal.ptr())[0] = snappedMinX;
    (*snappedLocal.ptr())[1] = snappedMinY;
    (*snappedLocal.ptr())[2] = snappedMaxX;
    (*snappedLocal.ptr())[3] = snappedMaxY;

    const f32 depthBias =
        -(unsignedWordToFloat(tileIdx, unsignedBias) * readGuestF32(kDepthStepConstAddr));
    writeF32(req + 0x10u, depthBias);

    u8* const builtRange =
        callPtr(kBuildDrawRangeAddr, req, &(*snappedLocal.ptr())[0], &(*snappedLocal.ptr())[2]);
    writeU8(builtRange + 0x24u, 0u);
    writeU8(builtRange + 0x25u, 0u);

    if ((readU8(self + 0x00u) & 0x08u) != 0u) {
        updateTextureRegion(self, tileIdx, drawDescLocal);
        writeU32(req + 0x00u, readU32(self + 0x10u));
        writeU32(req + 0x08u, 0u);
        writeU32(req + 0x0cu, tileIdx);
    } else {
        writeU32(req + 0x00u, readU32(self + 0x10u));
        writeU32(req + 0x08u, tileIdx);
        writeU32(req + 0x0cu, tileIdx);
    }

    writeF32(req + 0x30u, zeroConst);
    callVoid(kBuildUvTransformAddr, req + 0x28u, uvStartLocal.ptr()->data(),
             uvEndLocal.ptr()->data());
    writeU32(req + 0x58u, readU32(outHandle + 0x00u));

    u8* const handler = readPtr(query + 0x18u);
    u32 newHandle = 0u;
    if (handler == nullptr) {
        newHandle =
            callU32(kDispatchDefaultDrawAddr, readGuestPtr(kSysMgrGlobalAddr), callbackTarget, req);
    } else {
        newHandle = vcallAt<u32>(handler, 0x00u, 0x0cu, callbackTarget, req);
    }
    writeU32(outHandle + 0x00u, newHandle);
    return resultFlag;
}

void collectTileOverlays0368ce90(u8* self, u8* outSink, u8* pos, u8* filterSrc, u32 includeBase,
                                 u8 includeDetail, f32 radius) {
    if ((readU32(self + 0x29e0u) & 0x02u) == 0u) {
        return;
    }
    u8* const sysMgr = readGuestPtr(kSysMgrGlobalAddr);
    if ((readU32(readPtr(sysMgr + 0x940u) + 0x0cu) & (1u << 19u)) != 0u) {
        return;
    }

    u8* const lockPtr = self + 0x2998u;
    callVoid(kCriticalSectionLockAddr, lockPtr);

    botw::GuestLocal<KsysUnit03692c04FilterBuf> filterLocal;
    botw::GuestLocal<std::array<u8, 0x20>> resolverBufLocal;
    botw::GuestLocal<std::array<u8, 0x08>> pairKeyLocal;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> rangePairLocal;
    botw::GuestLocal<KsysUnit03692c04QueryHeader> headerLocal;
    botw::GuestLocal<KsysUnit03692c04FiveSlotDesc> descLocal;
    botw::GuestLocal<std::array<u8, 0xc0>> resALocal;
    botw::GuestLocal<std::array<u8, 0xc0>> resBLocal;
    botw::GuestLocal<std::array<u8, 0xc0>> resCLocal;
    botw::GuestLocal<std::array<u8, 0xc0>> resScratchLocal;
    botw::GuestLocal<KsysUnit03692c04WorkBuf> workLocal;

    KsysUnit03692c04FilterBuf* const filterBuf = filterLocal.ptr();
    u8* const filterRaw = reinterpret_cast<u8*>(filterBuf);
    copyFilterBlock(filterBuf, filterSrc);

    u8* const layerMgr = readPtr(readGuestPtr(kRenderEnvGlobalAddr) + 0x38u);
    KsysUnit03692c04QueryHeader* const header = headerLocal.ptr();
    header->posX = readU32(pos + 0x00u);
    header->posY = readU32(pos + 0x04u);
    header->radius = radius;
    header->layer = layerMgr;
    header->flagA = 1u;
    header->flagB = 1u;
    header->flagC = 0u;

    u8* const secondaryLayer = prepareRenderLayer(sysMgr, layerMgr);
    KsysUnit03692c04WorkBuf* const work = workLocal.ptr();
    initWorkBuf(work);

    const f32 mergeThreshold = readGuestF32(kMergeThresholdConstAddr);
    u32 accumCount = 0u;

    if (includeBase != 0u) {
        (*rangePairLocal.ptr())[0] = 0xfffffff0u;
        (*rangePairLocal.ptr())[1] = 0xffffffffu;

        u8* cfg = readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
        if ((readU32(cfg + 0x0cu) & (1u << 21u)) == 0u) {
            u8* const subObj = self + 0x8d8u;
            header->key = readGuestU32(kKeyPrimaryAddr);
            header->targetObj = subObj;
            header->resolver = callPtr(kCreateNameResolverAddr, kResolverNamePrimaryAddr,
                                       resolverBufLocal.ptr()->data());
            header->filterDesc = filterRaw;
            filterBuf->next = nullptr;
            runTileLookupAndSubmit(self + 0x8f0u, outSink, subObj, work, header, resALocal.ptr());
            cfg = readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
        }

        if ((readU32(cfg + 0x0cu) & (1u << 20u)) == 0u) {
            const u32 shiftVal = readU32(self + 0x17cu);
            callVoid(kConstructFiveSlotHeaderAddr, descLocal.ptr());
            header->key = readGuestU32(kKeyBaseAddr);
            header->targetObj = self;
            writeU32(pairKeyLocal.ptr()->data() + 0x00u, readGuestU32(kPairKeyPrimaryAddr));
            writeU32(pairKeyLocal.ptr()->data() + 0x04u, readGuestU32(kPairKeyPrimaryAddr + 4u));
            header->resolver = callPtr(kCreatePairResolverAddr, self, pairKeyLocal.ptr()->data(),
                                       resolverBufLocal.ptr()->data());
            header->filterDesc = filterRaw;
            populateSlotDesc(descLocal.ptr(), self, shiftVal - 1u, shlPowerPc32(1u, shiftVal) + 1u,
                             kSlotTableA);
            filterBuf->next = reinterpret_cast<u8*>(descLocal.ptr());
            runTileLookupAndSubmit(self + 0x18u, outSink, self, work, header, resBLocal.ptr());
            callVoid(kDestroyTrivialObjectAddr, descLocal.ptr(), 2u);
        }

        header->flagA = 0u;
        callVoid(kConstructFiveSlotHeaderAddr, descLocal.ptr());
        header->key = readGuestU32(kKeyMidAddr);
        header->targetObj = self + 0x46cu;
        header->resolver = nullptr;
        header->filterDesc = filterRaw;
        populateSlotDesc(descLocal.ptr(), self, 1u, 4u, kSlotTableB);
        filterBuf->next = reinterpret_cast<u8*>(descLocal.ptr());
        if (callU32(kMergeTileRangeAddr, resCLocal.ptr()->data(), work, resALocal.ptr()->data(),
                    rangePairLocal.ptr()->data(), 2u, 0u, mergeThreshold) != 0u) {
            callVoid(kSubmitTileResultAddr, self + 0x484u, outSink, header,
                     resCLocal.ptr()->data());
        }
        header->flagA = 1u;
        callVoid(kDestroyTrivialObjectAddr, descLocal.ptr(), 2u);

        accumCount = work->count;
        work->count = 0u;

        if ((readU32(readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u) + 0x0cu) & (1u << 22u)) ==
            0u) {
            for (u32 idx = 0u; idx < 2u; ++idx) {
                u8* const subObj = self + 0xd44u + idx * 0x46cu;
                u8* const subField = subObj + 0x18u;
                header->key = (3u << 16u) | idx;
                header->targetObj = subObj;
                if (idx == 1u) {
                    header->resolver = callPtr(kCreateNameResolverAddr, kResolverNameSecondaryAddr,
                                               resolverBufLocal.ptr()->data());
                    header->layer = secondaryLayer;
                } else {
                    header->resolver = nullptr;
                    header->layer = layerMgr;
                }
                header->filterDesc = filterRaw;
                filterBuf->next = nullptr;
                if (callU32(kLookupTileEntryAddr, subField, resScratchLocal.ptr()->data(), work,
                            subObj, header) != 0u) {
                    callVoid(kSubmitTileResultAddr, subField, outSink, header,
                             resScratchLocal.ptr()->data());
                    accumCount += static_cast<u32>(work->count);
                }
                work->count = 0u;
            }
            header->layer = layerMgr;
        }
    }

    if (includeDetail != 0u) {
        u8* const sysNow = readGuestPtr(kSysMgrGlobalAddr);
        if ((readU32(sysNow + 0x944u) & (1u << 14u)) == 0u || accumCount < 0x19u) {
            const bool useCallbacks = ((readU32(self + 0x29e0u) & (1u << 5u)) != 0u) ||
                                      ((readU32(sysNow + 0x944u) & (1u << 4u)) != 0u);
            u8* cfg = readPtr(sysNow + 0x940u);
            if ((readU32(cfg + 0x0cu) & (1u << 21u)) == 0u) {
                u8* const subObj = self + 0x1a88u;
                header->key = readGuestU32(kKeyPrimaryAddr);
                header->targetObj = subObj;
                header->resolver = callPtr(kCreateNameResolverAddr, kResolverNamePrimaryAddr,
                                           resolverBufLocal.ptr()->data());
                header->filterDesc = filterRaw;
                filterBuf->next = nullptr;
                runTileLookupAndSubmit(self + 0x1aa0u, outSink, subObj, work, header,
                                       resScratchLocal.ptr());
                work->count = 0u;
                cfg = readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
            }

            if ((readU32(cfg + 0x0cu) & (1u << 22u)) == 0u) {
                u8* const subObj = self + 0x1ef4u;
                header->key = readGuestU32(kKeyAuxAddr);
                header->targetObj = subObj;
                header->resolver = nullptr;
                header->filterDesc = filterRaw;
                filterBuf->next = nullptr;
                runTileLookupAndSubmit(self + 0x1f0cu, outSink, subObj, work, header,
                                       resScratchLocal.ptr());
                work->count = 0u;
                cfg = readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
            }

            if ((readU32(cfg + 0x0cu) & (1u << 20u)) == 0u) {
                u8* const subObj = self + 0x161cu;
                u8* const subField = self + 0x1634u;
                callVoid(kConstructFiveSlotHeaderAddr, descLocal.ptr());
                header->key = readGuestU32(kKeyBaseAddr);
                header->targetObj = subObj;
                u8* const extCfg = readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
                header->resolver = ((readU32(extCfg + 0x0cu) & (1u << 25u)) != 0u)
                                       ? callPtr(kCreateNameResolverAddr, kResolverNameExtendedAddr,
                                                 resolverBufLocal.ptr()->data())
                                       : nullptr;
                header->filterDesc = filterRaw;
                if (useCallbacks) {
                    populateSlotDesc(descLocal.ptr(), self,
                                     static_cast<u32>(readU8(subField + 0x07u)) - 1u, 4u,
                                     kSlotTableC);
                    filterBuf->next = reinterpret_cast<u8*>(descLocal.ptr());
                } else {
                    filterBuf->next = nullptr;
                }
                runTileLookupAndSubmit(subField, outSink, subObj, work, header, resALocal.ptr());
                callVoid(kDestroyTrivialObjectAddr, descLocal.ptr(), 2u);
                cfg = readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
            }

            if ((readU32(cfg + 0x0cu) & (1u << 22u)) == 0u) {
                u8* const subObj = self + 0x2360u;
                u8* const subField = self + 0x2378u;
                callVoid(kConstructFiveSlotHeaderAddr, descLocal.ptr());
                header->key = 0x00030001u;
                header->targetObj = subObj;
                writeU32(pairKeyLocal.ptr()->data() + 0x00u, readGuestU32(kPairKeySecondaryAddr));
                writeU32(pairKeyLocal.ptr()->data() + 0x04u,
                         readGuestU32(kPairKeySecondaryAddr + 4u));
                header->resolver =
                    callPtr(kCreatePairResolverAddr, self, pairKeyLocal.ptr()->data(),
                            resolverBufLocal.ptr()->data());
                header->filterDesc = filterRaw;
                if (useCallbacks) {
                    populateSlotDesc(descLocal.ptr(), self,
                                     static_cast<u32>(readU8(subField + 0x07u)) - 1u, 4u,
                                     kSlotTableC);
                    filterBuf->next = reinterpret_cast<u8*>(descLocal.ptr());
                } else {
                    filterBuf->next = nullptr;
                }
                (*rangePairLocal.ptr())[0] = 0xfffffff0u;
                (*rangePairLocal.ptr())[1] = 0xffffffffu;
                callU32(kLookupTileEntryAddr, subField, resBLocal.ptr()->data(), work, subObj,
                        header);
                if (callU32(kMergeTileRangeAddr, resCLocal.ptr()->data(), work,
                            resALocal.ptr()->data(), rangePairLocal.ptr()->data(), 2u, subObj,
                            mergeThreshold) != 0u) {
                    callVoid(kSubmitTileResultAddr, subField, outSink, header,
                             resCLocal.ptr()->data());
                }
                callVoid(kDestroyTrivialObjectAddr, descLocal.ptr(), 2u);
            }
        }
    }

    work->count = 0u;
    callVoid(kDestroyTrivialObjectAddr, filterBuf, 2u);
    callVoid(kCriticalSectionUnlockAddr, lockPtr);
}

void collectTileByKey0368db44(u8* self, u8* outSink, u8* pos, u8* keyPtr, u32 extraArgA,
                              u32 extraArgB, u8 flagA, u8* filterSrc, f32 radius) {
    if ((readU32(self + 0x29e0u) & 0x02u) == 0u) {
        return;
    }
    u8* const sysMgr = readGuestPtr(kSysMgrGlobalAddr);
    if ((readU32(readPtr(sysMgr + 0x940u) + 0x0cu) & (1u << 19u)) != 0u) {
        return;
    }

    u8* const lockPtr = self + 0x2998u;
    callVoid(kCriticalSectionLockAddr, lockPtr);

    botw::GuestLocal<KsysUnit03692c04FilterBuf> filterLocal;
    botw::GuestLocal<std::array<u8, 0x20>> resolverBufLocal;
    botw::GuestLocal<std::array<u8, 0x08>> pairKeyLocal;
    botw::GuestLocal<KsysUnit03692c04QueryHeader> headerLocal;
    botw::GuestLocal<KsysUnit03692c04FiveSlotDesc> descALocal;
    botw::GuestLocal<KsysUnit03692c04FiveSlotDesc> descBLocal;
    botw::GuestLocal<std::array<u8, 0xc0>> resLocal;
    botw::GuestLocal<KsysUnit03692c04WorkBuf> workLocal;

    KsysUnit03692c04FilterBuf* const filterBuf = filterLocal.ptr();
    u8* const filterRaw = reinterpret_cast<u8*>(filterBuf);
    copyFilterBlock(filterBuf, filterSrc);

    u8* const layerMgr = readPtr(readGuestPtr(kRenderEnvGlobalAddr) + 0x38u);
    KsysUnit03692c04QueryHeader* const header = headerLocal.ptr();
    header->key = readU32(keyPtr + 0x00u);
    header->posX = readU32(pos + 0x00u);
    header->posY = readU32(pos + 0x04u);
    header->radius = radius;
    header->layer = layerMgr;
    header->flagA = flagA;
    header->flagB = 0u;
    header->flagC = 1u;

    u8* const secondaryLayer = prepareRenderLayer(sysMgr, layerMgr);
    KsysUnit03692c04WorkBuf* const work = workLocal.ptr();
    initWorkBuf(work);

    u16 queryType = readU16(keyPtr + 0x00u);
    if (queryType == 0u) {
        const u32 shiftVal = readU32(self + 0x17cu);
        callVoid(kConstructFiveSlotHeaderAddr, descALocal.ptr());
        callVoid(kConstructFiveSlotHeaderAddr, descBLocal.ptr());
        header->targetObj = self;
        writeU32(pairKeyLocal.ptr()->data() + 0x00u, readGuestU32(kPairKeyPrimaryAddr));
        writeU32(pairKeyLocal.ptr()->data() + 0x04u, readGuestU32(kPairKeyPrimaryAddr + 4u));
        header->resolver = callPtr(kCreatePairResolverAddr, self, pairKeyLocal.ptr()->data(),
                                   resolverBufLocal.ptr()->data());
        header->filterDesc = filterRaw;
        populateSlotDesc(descALocal.ptr(), self, shiftVal - 1u, shlPowerPc32(1u, shiftVal) + 1u,
                         kSlotTableA);
        populateSlotDesc(descBLocal.ptr(), self, 1u, 2u, kSlotTableB);
        descALocal.ptr()->next = reinterpret_cast<u8*>(descBLocal.ptr());
        filterBuf->next = reinterpret_cast<u8*>(descALocal.ptr());
        runTileRangeAndSubmit(self + 0x18u, outSink, self, keyPtr, extraArgA, extraArgB, work,
                              header, resLocal.ptr());
        callVoid(kDestroyTrivialObjectAddr, descBLocal.ptr(), 2u);
        callVoid(kDestroyTrivialObjectAddr, descALocal.ptr(), 2u);
        queryType = readU16(keyPtr + 0x00u);
    } else if (queryType == 1u) {
        u8* const subObj = self + 0x8d8u;
        callVoid(kConstructFiveSlotHeaderAddr, descALocal.ptr());
        header->targetObj = subObj;
        header->resolver = callPtr(kCreateNameResolverAddr, kResolverNamePrimaryAddr,
                                   resolverBufLocal.ptr()->data());
        header->filterDesc = filterRaw;
        populateSlotDesc(descALocal.ptr(), self, 1u, 2u, kSlotTableB);
        filterBuf->next = reinterpret_cast<u8*>(descALocal.ptr());
        runTileRangeAndSubmit(self + 0x8f0u, outSink, subObj, keyPtr, extraArgA, extraArgB, work,
                              header, resLocal.ptr());
        callVoid(kDestroyTrivialObjectAddr, descALocal.ptr(), 2u);
        queryType = readU16(keyPtr + 0x00u);
    } else if (queryType == 3u) {
        const u16 subId = readU16(keyPtr + 0x02u);
        if (subId <= 1u) {
            u8* const subObj = self + 0xd44u + static_cast<u32>(subId) * 0x46cu;
            u8* const subField = subObj + 0x18u;
            header->targetObj = subObj;
            header->resolver = (subId == 1u)
                                   ? callPtr(kCreateNameResolverAddr, kResolverNameSecondaryAddr,
                                             resolverBufLocal.ptr()->data())
                                   : nullptr;
            header->layer = (subId == 1u) ? secondaryLayer : layerMgr;
            header->filterDesc = filterRaw;
            filterBuf->next = nullptr;
            runTileRangeAndSubmit(subField, outSink, subObj, keyPtr, extraArgA, extraArgB, work,
                                  header, resLocal.ptr());
            queryType = readU16(keyPtr + 0x00u);
        }
    }

    work->count = 0u;
    const bool useCallbacks =
        ((readU32(self + 0x29e0u) & (1u << 5u)) != 0u) ||
        ((readU32(readGuestPtr(kSysMgrGlobalAddr) + 0x944u) & (1u << 4u)) != 0u);
    header->flagC = 1u;

    if (queryType == 0u) {
        u8* const subObj = self + 0x161cu;
        u8* const subField = self + 0x1634u;
        callVoid(kConstructFiveSlotHeaderAddr, descALocal.ptr());
        header->targetObj = subObj;
        u8* const cfg = readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
        header->resolver = ((readU32(cfg + 0x0cu) & (1u << 25u)) != 0u)
                               ? callPtr(kCreateNameResolverAddr, kResolverNameExtendedAddr,
                                         resolverBufLocal.ptr()->data())
                               : nullptr;
        header->filterDesc = filterRaw;
        if (useCallbacks) {
            populateSlotDesc(descALocal.ptr(), self,
                             static_cast<u32>(readU8(subField + 0x07u)) - 1u, 4u, kSlotTableC);
            filterBuf->next = reinterpret_cast<u8*>(descALocal.ptr());
        } else {
            filterBuf->next = nullptr;
        }
        runTileRangeAndSubmit(subField, outSink, subObj, keyPtr, extraArgA, extraArgB, work, header,
                              resLocal.ptr());
        callVoid(kDestroyTrivialObjectAddr, descALocal.ptr(), 2u);
        work->count = 0u;
    } else if (queryType == 1u) {
        u8* const subObj = self + 0x1a88u;
        callVoid(kConstructFiveSlotHeaderAddr, descALocal.ptr());
        header->targetObj = subObj;
        header->resolver = nullptr;
        header->filterDesc = filterRaw;
        runTileRangeAndSubmit(self + 0x1aa0u, outSink, subObj, keyPtr, extraArgA, extraArgB, work,
                              header, resLocal.ptr());
        callVoid(kDestroyTrivialObjectAddr, descALocal.ptr(), 2u);
        work->count = 0u;
    } else if (queryType == 3u) {
        const u16 subId = readU16(keyPtr + 0x02u);
        if (subId == 0u) {
            u8* const subObj = self + 0x1ef4u;
            callVoid(kConstructFiveSlotHeaderAddr, descALocal.ptr());
            header->targetObj = subObj;
            header->resolver = nullptr;
            header->filterDesc = filterRaw;
            runTileRangeAndSubmit(self + 0x1f0cu, outSink, subObj, keyPtr, extraArgA, extraArgB,
                                  work, header, resLocal.ptr());
            callVoid(kDestroyTrivialObjectAddr, descALocal.ptr(), 2u);
            work->count = 0u;
        } else if (subId == 1u) {
            u8* const subObj = self + 0x2360u;
            u8* const subField = self + 0x2378u;
            callVoid(kConstructFiveSlotHeaderAddr, descALocal.ptr());
            header->targetObj = subObj;
            writeU32(pairKeyLocal.ptr()->data() + 0x00u, readGuestU32(kPairKeySecondaryAddr));
            writeU32(pairKeyLocal.ptr()->data() + 0x04u, readGuestU32(kPairKeySecondaryAddr + 4u));
            header->resolver = callPtr(kCreatePairResolverAddr, self, pairKeyLocal.ptr()->data(),
                                       resolverBufLocal.ptr()->data());
            header->filterDesc = filterRaw;
            if (useCallbacks) {
                populateSlotDesc(descALocal.ptr(), self,
                                 static_cast<u32>(readU8(subField + 0x07u)) - 1u, 4u, kSlotTableC);
                filterBuf->next = reinterpret_cast<u8*>(descALocal.ptr());
            } else {
                filterBuf->next = nullptr;
            }
            runTileRangeAndSubmit(subField, outSink, subObj, keyPtr, extraArgA, extraArgB, work,
                                  header, resLocal.ptr());
            callVoid(kDestroyTrivialObjectAddr, descALocal.ptr(), 2u);
            work->count = 0u;
        }
    }

    callVoid(kDestroyTrivialObjectAddr, filterBuf, 2u);
    callVoid(kCriticalSectionUnlockAddr, lockPtr);
}

} // namespace ksys

BOTW_EXPORT(0x0367c0dc, &ksys::dispatchTileDraw0367c0dc);
BOTW_EXPORT(0x0368ce90, &ksys::collectTileOverlays0368ce90);
BOTW_EXPORT(0x0368db44, &ksys::collectTileByKey0368db44);
