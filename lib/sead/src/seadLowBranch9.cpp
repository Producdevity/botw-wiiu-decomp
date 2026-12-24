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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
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

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline bool isOffsetGuestNull(const u8* base, u32 offset) {
    return static_cast<u32>(toGuestAddr(base) + offset) == 0u;
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline u64 readU64(const u8* ptr) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS16(u8* ptr, s16 val) {
    *reinterpret_cast<botw::be<s16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    *reinterpret_cast<botw::be<u64>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, const void* target) {
    writeU32(ptr, toGuestAddr(target));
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

[[maybe_unused]] inline u8* placementOrAlloc(u8* base, u32 offset, u32 size) {
    return isOffsetGuestNull(base, offset) ? callPtr(0x0308e578u, size) : (base + offset);
}

[[maybe_unused]] inline void initSafeStringPair(u8* buf, u32 strGuestAddr) {
    writeU32(buf + 0x00u, strGuestAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initIntrusiveList(u8* listNode) {
    u8* const inner = listNode + 0x04u;
    writeU32(listNode + 0x00u, 0u);
    writePtr(listNode + 0x08u, inner);
    writePtr(inner, inner);
}

[[maybe_unused]] inline void initSentinelList(u8* listObj) {
    writePtr(listObj + 0x04u, listObj);
    writeU32(listObj + 0x08u, 0u);
    writePtr(listObj + 0x00u, listObj);
    writeS32(listObj + 0x0cu, -1);
}

[[maybe_unused]] inline void initBoundedSafeString(u8* obj, u32 capacity, u32 vtblA, u32 vtblB) {
    writePtr(obj + 0x00u, obj + 0x0cu);
    writeU32(obj + 0x04u, 0x10263950u);
    writeU32(obj + 0x08u, capacity);
    callVoid(0x030b0fbcu, obj);
    writeU32(obj + 0x04u, vtblA);
    writeU8(readPtr(obj), readGuestU8(0x10263a00u));
    writeU32(obj + 0x04u, vtblB);
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 masked = shift & 0x3fu;
    return masked < 32u ? (val << masked) : 0u;
}

[[maybe_unused]] inline u32 ppcSraw(u32 val, u32 shift) {
    const u32 masked = shift & 0x3fu;
    const s32 signedVal = static_cast<s32>(val);
    return masked < 32u ? static_cast<u32>(signedVal >> masked) : static_cast<u32>(signedVal >> 31);
}

[[maybe_unused]] inline void swapU16InPlace(u8* ptr) {
    writeU16(ptr, __builtin_bswap16(readU16(ptr)));
}

[[maybe_unused]] inline void swapU32InPlace(u8* ptr) {
    writeU32(ptr, __builtin_bswap32(readU32(ptr)));
}

[[maybe_unused]] inline void copyBlock64(const u8* src, u8* dst, u32 blockCount) {
    for (u32 i = 0u; i < blockCount; ++i) {
        const u32 base = i * 0x20u;
        writeU64(dst + base + 0x00u, readU64(src + base + 0x00u));
        writeU64(dst + base + 0x08u, readU64(src + base + 0x08u));
        writeU64(dst + base + 0x10u, readU64(src + base + 0x10u));
        writeU64(dst + base + 0x18u, readU64(src + base + 0x18u));
    }
}

[[maybe_unused]] inline void copyBlock16(const u8* src, u8* dst, u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        const u32 base = i * 0x10u;
        writeU32(dst + base + 0x00u, readU32(src + base + 0x00u));
        writeU32(dst + base + 0x04u, readU32(src + base + 0x04u));
        writeU32(dst + base + 0x08u, readU32(src + base + 0x08u));
        writeU32(dst + base + 0x0cu, readU32(src + base + 0x0cu));
    }
}

[[maybe_unused]] inline void updateHeapEntry(u8* entry, u32 a, u32 b, u8 c, u8 d) {
    writeU32(entry + 0x00u, a);
    writeU32(entry + 0x04u, b);
    writeU8(entry + 0x09u, d);
    writeU8(entry + 0x08u, c);
}

[[maybe_unused]] inline void copyHeapSlot(const u8* src, u8* dst) {
    writeU64(dst + 0x00u, readU64(src + 0x00u));
    writeU64(dst + 0x08u, readU64(src + 0x08u));
}

} // namespace

namespace sead {

void initShaderStageBindings03a15470(u8* self, u32 contextArg, const u8* srcInfo) {
    writeU32(self + 0x98u, readU32(self + 0x98u) | 1u);
    writeU32(self + 0x84u, readU32(srcInfo + 0x04u));
    callVoid(0x0308eaccu, self + 0x88u, readU32(self + 0x94u), contextArg, 4u);

    u8* const srcDesc = readPtr(srcInfo + 0x04u);
    callVoid(0x03999488u, self, 6u, readU32(srcDesc + 0x98u), contextArg);

    botw::GuestLocal<std::array<u8, 8>> namePair{};
    u8* const nameBuf = namePair.ptr()->data();

    initSafeStringPair(nameBuf, 0x10358424u);
    callVoid(0x039995b8u, self, 0u, nameBuf);
    callVoid(0x039995dcu, self, 0u, 2u);
    callVoid(0x039995e0u, self, 0u, 7u, 0x1fu);

    initSafeStringPair(nameBuf, 0x1035845cu);
    callVoid(0x039995b8u, self, 1u, nameBuf);
    callVoid(0x039995dcu, self, 1u, 2u);
    callVoid(0x039995e0u, self, 1u, 7u, 0x1eu);

    u8* const slotTableA = readPtr(self + 0x44u);
    writeU32(slotTableA + 0x0cu, readU32(slotTableA + 0x0cu) | 0x200u);
    writeU8(self, readU8(self) | 1u);
    u8* const slotTableB = readPtr(self + 0x44u);
    writeU16(slotTableB + 0x12u, static_cast<u16>(readU16(slotTableB + 0x12u) | 2u));

    initSafeStringPair(nameBuf, 0x10358408u);
    callVoid(0x039995b8u, self, 2u, nameBuf);
    callVoid(0x039995dcu, self, 2u, 2u);
    callVoid(0x039995e0u, self, 2u, 7u, 0x1fu);

    u8* const slotTableC = readPtr(self + 0x44u);
    writeU32(slotTableC + 0x18u, readU32(slotTableC + 0x18u) | 0x200u);
    writeU8(self, readU8(self) | 1u);
    u8* const slotTableD = readPtr(self + 0x44u);
    writeU16(slotTableD + 0x1eu, static_cast<u16>(readU16(slotTableD + 0x1eu) | 2u));

    initSafeStringPair(nameBuf, 0x10358440u);
    callVoid(0x039995b8u, self, 3u, nameBuf);
    callVoid(0x039995dcu, self, 3u, 2u);
    callVoid(0x039995e0u, self, 3u, 7u, 0x1fu);

    u8* const slotTableE = readPtr(self + 0x44u);
    writeU32(slotTableE + 0x24u, readU32(slotTableE + 0x24u) | 0x800u);
    writeU8(self, readU8(self) | 1u);
    u8* const slotTableF = readPtr(self + 0x44u);
    writeU16(slotTableF + 0x2au, static_cast<u16>(readU16(slotTableF + 0x2au) | 2u));

    initSafeStringPair(nameBuf, 0x10358478u);
    callVoid(0x039995b8u, self, 4u, nameBuf);
    callVoid(0x039995dcu, self, 4u, 1u);
    callVoid(0x039995e0u, self, 4u, 7u, 0x1fu);

    initSafeStringPair(nameBuf, 0x1035848cu);
    callVoid(0x039995b8u, self, 5u, nameBuf);
    callVoid(0x039995dcu, self, 5u, 1u);
    callVoid(0x039995e0u, self, 5u, 7u, 0x1fu);

    const s32 count = readS32(self + 0x94u);
    for (s32 i = 0; i < count; ++i) {
        callVoid(0x039e4934u, self, 5u, 1u, 1u, i);
    }
}

void applyViewportLayerParams03b2dd64(u8* self, u32 layerIdx, const u8* ctx) {
    u8* layer = nullptr;
    if (layerIdx < readU32(self + 0x9ccu)) {
        layer = readPtr(readPtr(self + 0x9d4u) + layerIdx * 4u);
    }

    u8* const beginPtr = readPtr(layer + 0x04u);
    u8* const endPtr = beginPtr + readS32(layer + 0x00u) * 0x2c;
    if (beginPtr == endPtr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18>> blockDesc{};
    botw::GuestLocal<std::array<u8, 0x08>> scalarScratch{};
    u8* const descBuf = blockDesc.ptr()->data();
    u8* const scratchBuf = scalarScratch.ptr()->data();

    for (u8* cur = beginPtr; cur != endPtr; cur += 0x2c) {
        u8* subObj = readPtr(self + 0xb8u);
        if (readGuestU32(0x10490bb0u) == 0u) {
            writeGuestU32(0x10490bb0u, 1u);
            writeGuestU32(0x104974dcu, 0x10372e84u);
        }
        if (subObj == nullptr ||
            callS32(readU32(readPtr(subObj + 0x18u) + 0x4cu), subObj, guestPtr(0x104974dcu)) == 0) {
            subObj = nullptr;
        }

        const u32 elemIdx = static_cast<u32>(cur - beginPtr) / 0x2cu;
        u8* elemCfg = nullptr;
        if (elemIdx < readU32(subObj + 0x1bcu)) {
            elemCfg = readPtr(readPtr(subObj + 0x1c4u) + elemIdx * 4u);
        }

        if (readU8(elemCfg + 0xacu) != 0u) {
            u8* params = readPtr(layer + 0x0cu);
            if (elemIdx < readU32(layer + 0x08u)) {
                params += elemIdx * 0x54u;
            }

            callVoid(0x03a83cbcu, cur, 0u);
            const u32 slotKey = readU32(cur + 0x04u);

            writeU32(scratchBuf + 0x00u, readU32(ctx + 0x1a4u));
            callVoid(0x03a83f6cu, cur, slotKey, 4u, scratchBuf + 0x00u, 0u, 1u);

            writeU32(scratchBuf + 0x04u, readU32(params + 0x00u));
            callVoid(0x03a83f6cu, cur, slotKey, 5u, scratchBuf + 0x04u, 0u, 1u);

            callVoid(0x03a83f6cu, cur, slotKey, 6u, params + 0x04u, 0u, 1u);
            callVoid(0x03a83f6cu, cur, slotKey, 7u, params + 0x0cu, 0u, 1u);
            callVoid(0x03a83f6cu, cur, slotKey, 0u, params + 0x14u, 0u, 1u);
            callVoid(0x03a83f6cu, cur, slotKey, 3u, params + 0x24u, 0u, 1u);
            callVoid(0x03a83f6cu, cur, slotKey, 1u, params + 0x2cu, 0u, 1u);
            callVoid(0x03a83f6cu, cur, slotKey, 2u, params + 0x34u, 0u, 1u);
            callVoid(0x03a83f6cu, cur, slotKey, 8u, params + 0x3cu, 0u, 1u);
            callVoid(0x03a83f6cu, cur, slotKey, 8u, params + 0x44u, 1u, 1u);
            callVoid(0x03a83f6cu, cur, slotKey, 9u, params + 0x4cu, 0u, 1u);

            const u32 valA = readU32(cur + 0x14u);
            const u32 valB = readU32(cur + 0x0cu) * static_cast<u32>(readU8(cur + 0x21u)) *
                                 static_cast<u32>(readU16(cur + 0x24u)) +
                             readU32(cur + 0x18u);
            const u32 valC = readU32(cur + 0x1cu);

            writeU32(descBuf + 0x00u, valA);
            writeU32(descBuf + 0x04u, valB);
            writeU32(descBuf + 0x08u, valC);
            writeU32(descBuf + 0x0cu, valA);
            writeU32(descBuf + 0x10u, valB);
            writeU32(descBuf + 0x14u, valC);
            callVoid(0x03a4d724u, descBuf, readU32(cur + 0x08u));
        }
    }
}

u8* constructRenderObj03a3e24c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xa0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x030a594cu, self);
    writeU32(self + 0x0cu, 0x1035db48u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x10u, 0x1035dd70u);

    if (u8* const listA = placementOrAlloc(self, 0x20u, 0x0cu); listA != nullptr) {
        initIntrusiveList(listA);
    }
    if (u8* const listB = placementOrAlloc(self, 0x2cu, 0x0cu); listB != nullptr) {
        initIntrusiveList(listB);
    }

    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x38u, 0u);

    if (u8* const listC = placementOrAlloc(self, 0x44u, 0x0cu); listC != nullptr) {
        initIntrusiveList(listC);
    }
    if (u8* const listD = placementOrAlloc(self, 0x50u, 0x10u); listD != nullptr) {
        initSentinelList(listD);
    }
    if (u8* const listE = placementOrAlloc(self, 0x60u, 0x10u); listE != nullptr) {
        initSentinelList(listE);
    }

    writeU32(self + 0x70u, 0u);
    writeS32(self + 0x74u, -1);

    if (u8* const strPair = placementOrAlloc(self, 0x78u, 0x08u); strPair != nullptr) {
        writeU32(strPair + 0x04u, 0x10263910u);
        writeU32(strPair + 0x00u, 0x10263a00u);
    }

    writeU8(self + 0x9bu, 0u);
    writeU8(self + 0x9au, 0u);
    const u32 defaultFloatBits = readGuestU32(0x1035dadcu);
    writeU32(self + 0x80u, 0u);
    writeU8(self + 0x9cu, 0u);
    writeU8(self + 0x9eu, 1u);
    writeU8(self + 0x9du, 0u);
    writeU8(self + 0x98u, 0u);
    writeU8(self + 0x95u, 0u);
    writeU8(self + 0x97u, 0u);
    writeU32(self + 0x84u, 0u);
    writeU8(self + 0x99u, 0u);
    writeU8(self + 0x94u, 0xffu);
    writeU32(self + 0x88u, 0u);
    writeU8(self + 0x96u, 0u);
    writeU32(self + 0x8cu, 0u);
    writeU32(self + 0x90u, defaultFloatBits);

    if (u8* const flagByte = placementOrAlloc(self, 0x9fu, 1u); flagByte != nullptr) {
        writeU8(flagByte, 0u);
    }

    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x5cu, 0u);
    writeU8(self + 0x9fu, readU8(self + 0x9fu) | 1u);
    return self;
}

u8* constructNamedCacheEntry039cb104(u8* self, u32 field0, u32 field1, u32 field2) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x184u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, field2);
    writeU32(self + 0x00u, field0);
    writeU32(self + 0x04u, field1);
    writeU32(self + 0x20u, 0x10351078u);

    if (u8* const list = placementOrAlloc(self, 0x0cu, 0x10u); list != nullptr) {
        initSentinelList(list);
    }

    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x20u, 0x10351128u);

    if (u8* const strA = placementOrAlloc(self, 0x24u, 0x4cu); strA != nullptr) {
        initBoundedSafeString(strA, 0x40u, 0x103506e4u, 0x10350714u);
    }
    if (u8* const strB = placementOrAlloc(self, 0x70u, 0x10cu); strB != nullptr) {
        initBoundedSafeString(strB, 0x100u, 0x103505e4u, 0x10350614u);
    }

    writeU32(self + 0x17cu, 8u);
    writeU32(self + 0x20u, 0x10352390u);
    writeU32(self + 0x180u, callU32(0x030c5d30u, guestPtr(0x10350494u)));
    return self;
}

void convertYuvRowPairToRgb03c7c34c(const u8* ctx, const u8* planes, s32 rowIdx,
                                    const u8* outRows) {
    u8* const tables = readPtr(ctx + 0x1e0u);
    u8* const lut = readPtr(ctx + 0x154u);
    u8* const yRow0Base = readPtr(readPtr(planes + 0x00u) + rowIdx * 8);
    u8* const yRow1Base = readPtr(readPtr(planes + 0x00u) + rowIdx * 8 + 4);
    u8* const uRowBase = readPtr(readPtr(planes + 0x04u) + rowIdx * 4);
    u8* const vRowBase = readPtr(readPtr(planes + 0x08u) + rowIdx * 4);

    u8* const rvTbl = readPtr(tables + 0x10u);
    u8* const guTbl = readPtr(tables + 0x14u);
    u8* const gvTbl = readPtr(tables + 0x18u);
    u8* const buTbl = readPtr(tables + 0x1cu);

    u8* dst0 = readPtr(outRows + 0x00u);
    u8* dst1 = readPtr(outRows + 0x04u);
    const u32 width = readU32(ctx + 0x78u);
    const u32 pairCount = width >> 1;

    for (u32 i = 0u; i < pairCount; ++i) {
        const u32 uVal = static_cast<u32>(readU8(uRowBase + i));
        const u32 vVal = static_cast<u32>(readU8(vRowBase + i));
        const s32 rOff = readS32(rvTbl + vVal * 4u);
        const s32 gOff = (readS32(buTbl + uVal * 4u) + readS32(gvTbl + vVal * 4u)) >> 16;
        const s32 bOff = readS32(guTbl + uVal * 4u);

        const u32 y0a = static_cast<u32>(readU8(yRow0Base + i * 2u));
        const u32 y0b = static_cast<u32>(readU8(yRow0Base + i * 2u + 1u));
        writeU8(dst0 + 0u, readU8(lut + static_cast<s32>(y0a) + rOff));
        writeU8(dst0 + 1u, readU8(lut + static_cast<s32>(y0a) + gOff));
        writeU8(dst0 + 2u, readU8(lut + static_cast<s32>(y0a) + bOff));
        writeU8(dst0 + 3u, readU8(lut + static_cast<s32>(y0b) + rOff));
        writeU8(dst0 + 4u, readU8(lut + static_cast<s32>(y0b) + gOff));
        writeU8(dst0 + 5u, readU8(lut + static_cast<s32>(y0b) + bOff));

        const u32 y1a = static_cast<u32>(readU8(yRow1Base + i * 2u));
        const u32 y1b = static_cast<u32>(readU8(yRow1Base + i * 2u + 1u));
        writeU8(dst1 + 0u, readU8(lut + static_cast<s32>(y1a) + rOff));
        writeU8(dst1 + 1u, readU8(lut + static_cast<s32>(y1a) + gOff));
        writeU8(dst1 + 2u, readU8(lut + static_cast<s32>(y1a) + bOff));
        writeU8(dst1 + 3u, readU8(lut + static_cast<s32>(y1b) + rOff));
        writeU8(dst1 + 4u, readU8(lut + static_cast<s32>(y1b) + gOff));
        writeU8(dst1 + 5u, readU8(lut + static_cast<s32>(y1b) + bOff));

        dst0 += 6;
        dst1 += 6;
    }

    if ((width & 1u) != 0u) {
        const u32 uVal = static_cast<u32>(readU8(uRowBase + pairCount));
        const u32 vVal = static_cast<u32>(readU8(vRowBase + pairCount));
        const s32 rOff = readS32(rvTbl + vVal * 4u);
        const s32 gOff = (readS32(buTbl + uVal * 4u) + readS32(gvTbl + vVal * 4u)) >> 16;
        const s32 bOff = readS32(guTbl + uVal * 4u);

        const u32 y0 = static_cast<u32>(readU8(yRow0Base + pairCount * 2u));
        writeU8(dst0 + 0u, readU8(lut + static_cast<s32>(y0) + rOff));
        writeU8(dst0 + 1u, readU8(lut + static_cast<s32>(y0) + gOff));
        writeU8(dst0 + 2u, readU8(lut + static_cast<s32>(y0) + bOff));

        const u32 y1 = static_cast<u32>(readU8(yRow1Base + pairCount * 2u));
        writeU8(dst1 + 0u, readU8(lut + static_cast<s32>(y1) + rOff));
        writeU8(dst1 + 1u, readU8(lut + static_cast<s32>(y1) + gOff));
        writeU8(dst1 + 2u, readU8(lut + static_cast<s32>(y1) + bOff));
    }
}

u8* lookupShaderSymbol03a33428(const u8* self, const u8* prefix, const u8* suffix, u8* outVal) {
    botw::GuestLocal<std::array<u8, 0x10cu>> fixedStr{};
    botw::GuestLocal<std::array<u8, 0x10u>> pairBuf{};
    u8* const strObj = fixedStr.ptr()->data();
    u8* const strBuf = strObj + 0x0cu;
    u8* const pairs = pairBuf.ptr()->data();

    writePtr(strObj + 0x00u, strBuf);
    writeU8(strBuf, readGuestU8(0x10263a00u));
    writeU32(strObj + 0x04u, 0u);
    writeU32(strObj + 0x08u, 0x100u);

    u8* targetDict = nullptr;
    if (readS32(self + 0x18u) == 1) {
        u8* const base = readPtr(self + 0x1cu);
        if (!isOffsetGuestNull(base, 0x08u)) {
            targetDict = base + 0x08u;
        }
    } else {
        callVoid(0x030b19b4u, strObj, guestPtr(0x1035c6b4u), 5u);
        callVoid(0x030b1ee0u, strObj, prefix, 0xffffffffu);
        callVoid(0x030b1ee0u, strObj, guestPtr(0x1035c6c8u), 6u);

        const u8* const sentinel = self + 0x1cu;
        for (u8* node = readPtr(self + 0x1cu); node != sentinel; node = readPtr(node)) {
            writeU32(pairs + 0x00u, 0u);
            writeU32(pairs + 0x04u, 0u);
            u8* const candidate = node + 0x08u;
            const s32 idx = callS32(0x03c473a4u, candidate, readPtr(strObj));
            if (idx >= 0 && callPtr(0x03c47324u, candidate, idx, pairs + 0x00u) != nullptr) {
                targetDict = candidate;
                break;
            }
        }
    }

    if (targetDict != nullptr) {
        callVoid(0x030b19b4u, strObj, guestPtr(0x1035c6bcu), 5u);
        callVoid(0x030b1ee0u, strObj, prefix, 0xffffffffu);
        callVoid(0x030b1ee0u, strObj, guestPtr(0x1035c6c4u), 1u);
        callVoid(0x030b1ee0u, strObj, suffix, 0xffffffffu);
        callVoid(0x030b1ee0u, strObj, guestPtr(0x1035c6d0u), 6u);

        writeU32(pairs + 0x08u, 0u);
        writeU32(pairs + 0x0cu, 0u);
        const s32 idx = callS32(0x03c473a4u, targetDict, readPtr(strObj));
        u8* result = nullptr;
        if (idx >= 0) {
            result = callPtr(0x03c47324u, targetDict, idx, pairs + 0x08u);
        }
        if (result != nullptr) {
            if (outVal != nullptr) {
                writeU32(outVal, readU32(pairs + 0x0cu));
            }
            return result;
        }
    }
    return nullptr;
}

void linkGraphNodes03eb4b70(u8* self, u32 ctx, u32 srcId, u32 dstId, const u8* linkData) {
    u8* const table = readPtr(self + 0x10u);
    u8* const srcNode =
        callPtr(0x03eb917cu, readPtr(table + (srcId >> 22) * 0x18u), srcId & 0x3fffffu);

    u8* const dstBank = readPtr(table + (dstId >> 22) * 0x18u);
    const u32 dstLocal = dstId & 0x3fffffu;
    const s32 dstThreshold = readS32(dstBank + 0x14u);
    u8* dstEntry = nullptr;

    if (static_cast<s32>(dstLocal) < dstThreshold) {
        u32 mappedIdx = dstLocal;
        if (readS32(dstBank + 0xa4u) != 0) {
            mappedIdx = readU32(readPtr(dstBank + 0xa0u) + dstLocal * 4u);
        }
        if (mappedIdx == 0xffffffffu) {
            dstEntry = readPtr(dstBank + 0x10u) + dstLocal * 0x14u;
        } else {
            dstEntry = readPtr(dstBank + 0xc4u) + mappedIdx * 0x14u;
        }
    } else {
        dstEntry = readPtr(dstBank + 0xdcu) + (dstLocal - static_cast<u32>(dstThreshold)) * 0x14u;
    }

    callVoid(0x03ea7188u, ctx, srcId);
    u8* const linkPtr = readPtr(linkData);
    const u32 targetId = readU32(linkPtr + 0x00u);
    writeU32(srcNode + 0x08u, targetId);
    writeU32(srcNode + 0x0cu, readU32(linkPtr + 0x04u));

    u8* const tgtBank = readPtr(table + (targetId >> 22) * 0x18u);
    const u32 tgtLocal = targetId & 0x3fffffu;
    const s32 tgtThreshold = readS32(tgtBank + 0x14u);
    u8* tgtEntry = nullptr;

    if (static_cast<s32>(tgtLocal) < tgtThreshold) {
        u32 mappedIdx = tgtLocal;
        if (readS32(tgtBank + 0xa4u) != 0) {
            mappedIdx = readU32(readPtr(tgtBank + 0xa0u) + tgtLocal * 4u);
        }
        if (mappedIdx != 0xffffffffu) {
            tgtEntry = readPtr(tgtBank + 0xc4u) + mappedIdx * 0x14u;
        }
    } else {
        tgtEntry = readPtr(tgtBank + 0xdcu) + (tgtLocal - static_cast<u32>(tgtThreshold)) * 0x14u;
    }

    writeU32(tgtEntry + 0x08u, readU32(dstEntry + 0x08u));
    writeU32(tgtEntry + 0x0cu, readU32(dstEntry + 0x0cu));
    writeU8(tgtEntry + 0x10u, static_cast<u8>((readU8(srcNode + 0x10u) & 0x40u) |
                                              (readU8(tgtEntry + 0x10u) & 0xbfu)));
}

void initAudioResourcePool03b90778(u8* self, u32 tag, u8* heap, u32 param3, s32 count,
                                   u8* sharedObj) {
    writeU32(self + 0x4cu, 1u);
    callVoid(0x03b9bd6cu, self, heap, param3, count);
    writeU32(self + 0x6d4u, tag);

    const u32 headerSize = readGuestU32(0x104809b8u);
    u8* allocPtr = nullptr;

    if (sharedObj == nullptr) {
        u8* const obj = callPtr(0x0308e5a0u, 0x0cu, heap, 4u);
        if (obj != nullptr) {
            callVoid(0x04211384u, obj, 0x0cu);
            writeU32(obj + 0x00u, 0x103c600cu);
            callVoid(0x030bc5fcu, obj + 0x04u);
        }
        writeGuestU32(0x1047f02cu, toGuestAddr(obj));
        writeU8(self + 0x6d0u, 1u);
        allocPtr = callPtr(0x0308e5b4u, static_cast<u32>(count) * 0x9cu + headerSize, heap, 4u);
    } else {
        writeGuestU32(0x1047f02cu, toGuestAddr(sharedObj));
        allocPtr = callPtr(0x0308e5b4u, static_cast<u32>(count) * 0x9cu + headerSize, heap, 4u);
    }

    if (allocPtr == nullptr) {
        writeU32(self + 0x6e0u, 0u);
    } else {
        writeU32(self + 0x6e0u,
                 callU32(0x0420cb94u, allocPtr + headerSize, count, 0x9cu, 0x03b90eb8u, 0u));
    }

    botw::GuestLocal<std::array<u8, 8>> namePair{};
    u8* const nameBuf = namePair.ptr()->data();

    const u32 itemStride = readGuestU32(0x1047f038u);
    initSafeStringPair(nameBuf, 0x103c609cu);
    writeU32(self + 0x7cu, callU32(0x0421330cu, itemStride * static_cast<u32>(count) * 2u + 0xacu,
                                   nameBuf, itemStride, 4u, heap, 1u));

    initSafeStringPair(nameBuf, 0x103c60acu);
    writeU32(self + 0x80u, callU32(0x0421330cu, static_cast<u32>(count) * 0x68u + 0xacu, nameBuf,
                                   0x68u, 4u, heap, 1u));

    writeU32(self + 0x6e4u, 0u);
}

u8* allocPoolListNode04255fb8(u8* pool, u32 valA, u32 valB, u32 flag) {
    u8* block = readPtr(pool + 0x10u);
    u8* node = nullptr;

    if (block == nullptr || readPtr(block + 0x600u) == nullptr) {
        u8* const heapObj = guestPtr(0x105baf54u);
        block = callPtr(readU32(readPtr(heapObj) + 0x14u), heapObj, 0x610u);
        if (block == nullptr) {
            return nullptr;
        }

        u8* prevChain = nullptr;
        u8* cur = block + 0x480u;
        for (s32 i = 4; i != 0; --i) {
            writePtr(cur + 0x150u, prevChain);
            writePtr(cur + 0x0c0u, cur + 0x0f0u);
            writePtr(cur + 0x090u, cur + 0x0c0u);
            writePtr(cur + 0x060u, cur + 0x090u);
            writePtr(cur + 0x0f0u, cur + 0x120u);
            writePtr(cur + 0x120u, cur + 0x150u);
            writePtr(cur + 0x000u, cur + 0x030u);
            writePtr(cur + 0x030u, cur + 0x060u);
            prevChain = cur;
            cur -= 0x180u;
        }

        writeU32(block + 0x60cu, 0u);
        writePtr(block + 0x600u, prevChain);
        writeU32(block + 0x604u, 0u);
        u8* const oldHead = readPtr(pool + 0x10u);
        writePtr(block + 0x608u, oldHead);
        writePtr(pool + 0x10u, block);
        if (oldHead != nullptr) {
            writePtr(oldHead + 0x604u, block);
        }

        node = readPtr(block + 0x600u);
        writePtr(block + 0x600u, readPtr(node));
        writePtr(node + 0x20u, block);
        writeS32(block + 0x60cu, readS32(block + 0x60cu) + 1);
    } else {
        node = readPtr(block + 0x600u);
        writePtr(block + 0x600u, readPtr(node));
        writePtr(node + 0x20u, block);
        writeS32(block + 0x60cu, readS32(block + 0x60cu) + 1);
    }

    if (node == nullptr) {
        return nullptr;
    }

    callVoid(0x04211384u, node, 8u);
    writeU32(node + 0x04u, 0u);
    u8* const activeHead = readPtr(pool + 0x14u);
    writePtr(node + 0x00u, activeHead);
    if (activeHead != nullptr) {
        writePtr(activeHead + 0x04u, node);
    }
    writePtr(pool + 0x14u, node);
    writeS32(pool + 0x18u, readS32(pool + 0x18u) + 1);
    writeU32(node + 0x10u, (flag << 31) | 0x3fffffffu);
    writeU32(node + 0x0cu, valB);
    writeU32(node + 0x08u, valA);
    return node;
}

u8* constructFileSystemMgr03f7ac38(u8* self, const u8* config, s32 skipMount) {
    if (self == nullptr) {
        u8* const sysPtr = callPtr(0x0434d168u, guestPtr(0x1045cc14u));
        u8* const heap = readPtr(readPtr(sysPtr) + 0x2cu);
        self = callPtr(readU32(readPtr(heap) + 0x14u), heap, 0x678u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x103fe8a4u);
    writeU32(self + 0x04u, 0xffff0001u);
    writeU32(self + 0x00u, 0x103fcce8u);

    callVoid(0x0420cbd8u, self + 0x08u, 0x0cu, 0x80u, 0x03f7ab5cu);
    callVoid(0x03fa3720u, self + 0x610u, 0u, 0x0cu, 0u);

    writeU32(self + 0x660u, 0u);
    writeU8(self + 0x668u, 0u);
    writeU32(self + 0x664u, readU32(config + 0x14u));
    writeU8(self + 0x669u, 0u);
    writeU32(self + 0x66cu, readU32(config + 0x18u));
    writeU32(self + 0x670u, readU32(config + 0x10u));

    callVoid(0x03f984e8u, 1u);

    if (skipMount == 0 && readS32(self + 0x660u) == 0) {
        s32 count = readS32(config + 0x00u);
        if (count > 0x0b) {
            count = 0x0b;
        }
        writeS32(self + 0x660u, count);

        for (s32 i = 0; i < count; ++i) {
            u8* const slot = self + 0x08u + static_cast<u32>(i) * 0x80u;
            writeU8(slot + 0x21u, 0u);
            writeS32(slot + 0x18u, i + 1);
            writePtr(slot + 0x00u, self);
            writeU8(slot + 0x20u, 0u);

            s32 slotId = i + 1;
            if (readS32(config + 0x08u) > 0) {
                slotId = readS32(readPtr(config + 0x04u) + static_cast<u32>(i) * 4u);
            }
            writeS32(slot + 0x1cu, slotId);
            callVoid(0x03fa3c14u, slot + 0x08u, 0x03f7abf8u, slot, readU32(self + 0x66cu),
                     readU32(self + 0x670u));
        }
    }

    return self;
}

void destroyRenderStage03aad3f4(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x20u, 0x10368b74u);
    writeU32(self + 0x18cu, 0x10368bdcu);
    callVoid(0x03aad2f0u, self);
    callVoid(0x03aad334u, self);

    u8* stages = readPtr(self + 0x61cu);
    if (stages != nullptr) {
        s32 stageCount = readS32(self + 0x618u);
        for (s32 i = 0; i < stageCount; ++i) {
            u8* const stage = stages + static_cast<u32>(i) * 0xd28u;
            if (stage != nullptr) {
                callVoid(0x03b4a074u, stage + 0xcf4u, 2u);
                callVoid(0x03a83798u, stage + 0xcc8u, 2u);
                callVoid(0x03a4da8cu, stage + 0xcacu, 0u);
                callVoid(0x0420cd64u, stage + 0x5fcu, 2u, 0x23cu, 0x03ab42e4u, 0u, 0u);
                callVoid(0x03a77990u, stage + 0x19cu, 2u);
                callVoid(0x03a774c4u, stage + 0x44u, 2u);
                callVoid(0x03a75b14u, stage + 0x04u, 2u);
                stageCount = readS32(self + 0x618u);
                stages = readPtr(self + 0x61cu);
            }
        }
        u8* const allocator = callPtr(0x030a9eb8u, readGuestU32(0x1046c8b0u));
        callVoid(readU32(readPtr(allocator + 0x0cu) + 0x3cu), allocator, readPtr(self + 0x61cu));
        writeU32(self + 0x618u, 0u);
        writeU32(self + 0x61cu, 0u);
    }

    u8* const subObj = self + 0xa90u;
    callVoid(0x03abdcd4u, subObj);
    if (!isOffsetGuestNull(self, 0xa90u)) {
        writeU32(self + 0xa9cu, 0x1036814cu);
        writeU32(self + 0xaa0u, 0x1036815cu);
        callVoid(0x03abdcd4u, subObj);
        callVoid(0x030a5ab4u, subObj, 0u);
    }

    if (!isOffsetGuestNull(self, 0xa74u)) {
        callVoid(0x03a4da8cu, self + 0xa74u, 0u);
    }
    if (!isOffsetGuestNull(self, 0xa58u)) {
        callVoid(0x03a4da8cu, self + 0xa58u, 0u);
    }
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void registerIoCommandHandlers040baa28(u8* self) {
    for (u32 i = 0u; i < 17u; ++i) {
        writeGuestU32(0x105bd544u + i * 4u, 0x040c453cu);
    }

    if (readS32(self + 0x78u) < 2) {
        writeS32(self + 0x78u, 2);
    }

    callVoid(0x03f80094u, self, 0u, 0x0cu, 1u);

    botw::GuestLocal<std::array<u8, 0x10>> handlerDesc{};
    u8* const desc = handlerDesc.ptr()->data();

    writeU32(desc + 0x00u, 0x105bd544u);
    writeU32(desc + 0x04u, 0x11u);
    writeU32(desc + 0x08u, 0x040bf7c0u);
    writeU32(desc + 0x0cu, 0x040bfadcu);
    callVoid(0x03f853b0u, self, 0u, desc);

    writeU32(desc + 0x00u, 0x105bd544u);
    writeU32(desc + 0x04u, 0x11u);
    writeU32(desc + 0x08u, 0x040c0ad0u);
    writeU32(desc + 0x0cu, 0x040c0ce4u);
    callVoid(0x03f853b0u, self, 1u, desc);

    writeU32(desc + 0x00u, 0x105bd544u);
    writeU32(desc + 0x04u, 0x11u);
    writeU32(desc + 0x08u, 0x040c0ad0u);
    writeU32(desc + 0x0cu, 0x040c0ce4u);
    callVoid(0x03f853b0u, self, 0x0du, desc);

    callVoid(0x042e83d4u, self);
    callVoid(0x042e8490u, self);
}

u8* constructXlinkTrigger03badf50(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x180u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x17cu, 0x103c89d0u);
    writeU8(self + 0x00u, 0u);

    if (u8* const field0c = placementOrAlloc(self, 0x0cu, 2u); field0c != nullptr) {
        writeU16(field0c, 0u);
    }
    if (u8* const field0e = placementOrAlloc(self, 0x0eu, 1u); field0e != nullptr) {
        writeU8(field0e, 0u);
    }
    if (u8* const field0f = placementOrAlloc(self, 0x0fu, 1u); field0f != nullptr) {
        writeU8(field0f, 0u);
    }

    const u32 defaultFloatA = readGuestU32(0x103c8978u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x28u, 0u);
    writeS32(self + 0x14u, -1);
    writeU32(self + 0x10u, defaultFloatA);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x24u, defaultFloatA);
    writeU32(self + 0x20u, defaultFloatA);

    callVoid(0x03bab888u, self + 0x2cu);
    callVoid(0x03bab888u, self + 0x68u);

    const u32 defaultFloatB = readGuestU32(0x103c8980u);
    writeU32(self + 0xd4u, 0u);
    writeU32(self + 0xd0u, 0u);
    writeU32(self + 0xccu, 0u);
    writeU32(self + 0xbcu, defaultFloatB);
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0xc0u, defaultFloatB);
    writeU32(self + 0xdcu, 0u);
    writeU32(self + 0xb8u, defaultFloatB);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xd8u, 0u);
    writeU16(self + 0xacu, 0u);
    writeU16(self + 0xaeu, 0u);

    callVoid(0x03bd6dd8u, self + 0xf0u);

    writeU32(self + 0x15cu, 0u);
    writeU32(self + 0x160u, 0u);
    writeU32(self + 0x170u, 0u);
    writeU32(self + 0x164u, 0u);
    writeU32(self + 0x154u, 0u);
    writeU32(self + 0x168u, 0u);
    writeU32(self + 0x158u, 0u);
    writeU32(self + 0x178u, 0u);
    writeU32(self + 0x16cu, 0u);
    writeU32(self + 0x174u, 0u);

    for (u32 i = 0u; i < 8u; ++i) {
        writeU8(self + 0xb0u + i, 0u);
    }

    return self;
}

} // namespace sead

BOTW_EXPORT(0x03a15470, &sead::initShaderStageBindings03a15470);
BOTW_EXPORT(0x03b2dd64, &sead::applyViewportLayerParams03b2dd64);
BOTW_EXPORT(0x03a3e24c, &sead::constructRenderObj03a3e24c);
BOTW_EXPORT(0x039cb104, &sead::constructNamedCacheEntry039cb104);
BOTW_EXPORT(0x03c7c34c, &sead::convertYuvRowPairToRgb03c7c34c);
BOTW_EXPORT(0x03a33428, &sead::lookupShaderSymbol03a33428);
BOTW_EXPORT(0x03eb4b70, &sead::linkGraphNodes03eb4b70);
BOTW_EXPORT(0x03b90778, &sead::initAudioResourcePool03b90778);
BOTW_EXPORT(0x04255fb8, &sead::allocPoolListNode04255fb8);
BOTW_EXPORT(0x03f7ac38, &sead::constructFileSystemMgr03f7ac38);
BOTW_EXPORT(0x03aad3f4, &sead::destroyRenderStage03aad3f4);
BOTW_EXPORT(0x040baa28, &sead::registerIoCommandHandlers040baa28);
BOTW_EXPORT(0x03badf50, &sead::constructXlinkTrigger03badf50);
