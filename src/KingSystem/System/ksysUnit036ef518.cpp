#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit036ef518 {

constexpr u32 kShaderArrayTagAddr = 0x10306ca8u;
constexpr u32 kShaderCtor380Addr = 0x03a82f34u;
constexpr u32 kShaderCtor100Addr = 0x038ea9ecu;
constexpr u32 kShaderTexDataCtorAddr = 0x03a7e38cu;
constexpr u32 kCloudMgrGlobalAddr = 0x1047bf14u;
constexpr u32 kFloatSwapFnPtrAddr = 0x102630ecu;

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline u64 readU64(const u8* ptr) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(ptr));
}

inline void writeU64(u8* ptr, u64 value) { *reinterpret_cast<botw::be<u64>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline f64 readGlobalF64(u32 addr) {
    return std::bit_cast<f64>(readU64(botw::guest_to_host<const u8>(addr)));
}

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline void writeGuestPtr(u8* ptr, const u8* target) { writeU32(ptr, botw::host_to_guest(target)); }

inline f32 ppcFsel(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return (cond >= 0.0f) ? ifGeZero : ifLtOrNan;
}

inline f64 u32ToF64ViaBias(u32 val, f64 bias) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

inline f32 u32ToF32ViaBias(u32 val, f64 bias) {
    return static_cast<f32>(u32ToF64ViaBias(val, bias));
}

inline u8* resolveRelPtr(u8* base, s32 fieldOff) {
    const u32 rel = readU32(offsetPtr(base, fieldOff));
    if (rel == 0u)
        return nullptr;
    return offsetPtr(base, static_cast<s32>(static_cast<u32>(fieldOff) + rel));
}

inline void initShaderProgramBase(u8* base, u32 baseVtbl, u32 progCount, u32 arr1Count,
                                  u32 arr2Count, u32 arr3Count) {
    const u32 arr0Bytes = progCount * 8u;
    const u32 progOff = 8u + arr0Bytes;
    const u32 progBytes = progCount * 380u;
    const u32 arr1Off = progOff + progBytes;
    const u32 arr1Bytes = arr1Count * 4u;
    const u32 tagOff = arr1Off + arr1Bytes;
    const u32 subOff = tagOff + 16u;
    const u32 subBytes = progCount * 100u;
    const u32 arr2Off = subOff + subBytes;
    const u32 arr2Bytes = arr2Count * 4u;
    const u32 arr3Off = arr2Off + arr2Bytes;
    const u32 arr3Bytes = arr3Count * 4u;

    writeU32(base, 0u);
    writeU32(offsetPtr(base, 4), baseVtbl);
    botw::abi::call<void>(0x04211384u, offsetPtr(base, 8), arr0Bytes);
    botw::abi::call<void>(0x04211384u, offsetPtr(base, static_cast<s32>(progOff)), progBytes);
    botw::abi::call<void>(0x0420cbd8u, offsetPtr(base, static_cast<s32>(progOff)), progCount, 380u,
                          botw::guest_to_host<u8>(kShaderCtor380Addr));
    botw::abi::call<void>(0x04211384u, offsetPtr(base, static_cast<s32>(arr1Off)), arr1Bytes);
    writeU32(offsetPtr(base, static_cast<s32>(tagOff)), kShaderArrayTagAddr);
    writeU32(offsetPtr(base, static_cast<s32>(tagOff + 4u)), 1u);
    botw::abi::call<void>(0x04211384u, offsetPtr(base, static_cast<s32>(subOff)), subBytes);
    botw::abi::call<void>(0x0420cbd8u, offsetPtr(base, static_cast<s32>(subOff)), progCount, 100u,
                          botw::guest_to_host<u8>(kShaderCtor100Addr));
    botw::abi::call<void>(0x04211384u, offsetPtr(base, static_cast<s32>(arr2Off)), arr2Bytes);
    botw::abi::call<void>(0x04211384u, offsetPtr(base, static_cast<s32>(arr3Off)), arr3Bytes);

    const u64 defPair = botw::abi::call<u64>(0x036e62e8u);
    for (u32 i = 0u; i < progCount; ++i)
        writeU64(offsetPtr(base, static_cast<s32>(8u + i * 8u)), defPair);
    for (u32 i = 0u; i < arr1Count; ++i)
        writeU32(offsetPtr(base, static_cast<s32>(arr1Off + i * 4u)), 0xffffffffu);
    for (u32 i = 0u; i < arr2Count; ++i)
        writeU32(offsetPtr(base, static_cast<s32>(arr2Off + i * 4u)), 0xffffffffu);
    for (u32 i = 0u; i < arr3Count; ++i)
        writeU32(offsetPtr(base, static_cast<s32>(arr3Off + i * 4u)), 0xffffffffu);
}

inline u32 findShaderSlotIndex(u8* prog, u16 key) {
    for (u32 slot = 7u; slot < 14u; ++slot) {
        const u32 vtbl = readU32(offsetPtr(prog, 4));
        const u32 res = botw::abi::call<u32>(readGlobalU32(vtbl + 28u), prog, slot);
        if (static_cast<u32>(key) == res)
            return slot;
    }
    return 14u;
}

inline void lookupAndStoreLocation(u8* prog, s32 dstOff, u8* item, u32 nameAddr) {
    u8* table = resolveRelPtr(item, 48);
    const u32 loc =
        botw::abi::call<u32>(0x03c071b4u, table, botw::guest_to_host<const u8>(nameAddr));
    writeU32(offsetPtr(prog, dstOff), loc);
}

inline void bindShaderUniformSlot(u8* shaderProg, u8* drawCtx, u32 slotIdx, s32 slotByteOff,
                                  u8* vec4Buf) {
    u8* slot = readGuestPtr(offsetPtr(shaderProg, 52));
    if (readU32(offsetPtr(shaderProg, 48)) > slotIdx)
        slot = offsetPtr(slot, slotByteOff);
    if (readU32(slot) != 0xffffffffu)
        botw::abi::call<void>(0x03a788f8u, slot, drawCtx, 4u, vec4Buf);
}

inline bool finishBakeStepA(u8* self, u32 nextState, u32 limit) {
    writeU32(offsetPtr(self, 1588), nextState);
    if ((nextState >> 1) == limit) {
        writeU8(offsetPtr(self, 1760), 1u);
        return true;
    }
    return readU8(offsetPtr(self, 1760)) != 0u;
}

inline bool finishBakeStepB(u8* self, u32 nextState, u32 limit) {
    writeU32(offsetPtr(self, 1560), nextState);
    if ((nextState >> 1) == limit) {
        botw::abi::call<void>(0x036e979cu, self);
        writeU8(offsetPtr(self, 1776), 1u);
        return true;
    }
    return readU8(offsetPtr(self, 1776)) != 0u;
}

} // namespace detail_ksysUnit036ef518
#endif

u8* constructCloudShaderPrograms(u8* self, u8* parentObj) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036ef518;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(0x0308e578u, 15724u);
        if (self == nullptr)
            return nullptr;
    }

    writeU32(self, 0u);
    writeGuestPtr(offsetPtr(self, 4), parentObj);

    u8* slot0 = offsetPtr(self, 8);
    initShaderProgramBase(slot0, 0x1030942cu, 3u, 4u, 7u, 5u);
    writeU32(offsetPtr(slot0, 4), 0x103094a4u);
    for (s32 off = 1552; off <= 1588; off += 4)
        writeU32(offsetPtr(slot0, off), 0u);
    botw::abi::call<void>(kShaderTexDataCtorAddr, offsetPtr(slot0, 1592));
    writeU32(offsetPtr(slot0, 1752), 0u);
    writeU32(offsetPtr(slot0, 1756), 0u);
    writeU8(offsetPtr(slot0, 1760), 0u);

    u8* slot1 = offsetPtr(self, 1772);
    initShaderProgramBase(slot1, 0x1030951cu, 3u, 1u, 7u, 5u);
    writeU32(offsetPtr(slot1, 4), 0x10309594u);

    u8* slot2 = offsetPtr(self, 3312);
    initShaderProgramBase(slot2, 0x1030960cu, 3u, 2u, 3u, 6u);
    writeU32(offsetPtr(slot2, 4), 0x10309684u);
    for (s32 off = 1532; off <= 1556; off += 4)
        writeU32(offsetPtr(slot2, off), 0u);

    u8* slot3 = offsetPtr(self, 4872);
    botw::abi::call<void>(0x04211384u, slot3, 1716u);
    initShaderProgramBase(slot3, 0x103096fcu, 3u, 7u, 38u, 12u);
    writeU32(offsetPtr(slot3, 4), 0x10309774u);

    u8* slot4 = offsetPtr(self, 6588);
    botw::abi::call<void>(0x04211384u, slot4, 4360u);
    initShaderProgramBase(slot4, 0x103097ecu, 8u, 10u, 60u, 20u);
    writeU32(offsetPtr(slot4, 4), 0x10309864u);

    u8* slot5 = offsetPtr(self, 10948);
    initShaderProgramBase(slot5, 0x103098dcu, 3u, 1u, 2u, 6u);
    writeU32(offsetPtr(slot5, 4), 0x10309954u);
    for (s32 off = 1524; off <= 1560; off += 4)
        writeU32(offsetPtr(slot5, off), 0u);
    botw::abi::call<void>(kShaderTexDataCtorAddr, offsetPtr(slot5, 1564));
    writeU32(offsetPtr(slot5, 1724), 0u);
    writeU32(offsetPtr(slot5, 1728), 0u);
    botw::abi::call<void>(0x03a83618u, offsetPtr(slot5, 1732));
    writeU8(offsetPtr(slot5, 1776), 0u);

    u8* slot6 = offsetPtr(self, 12728);
    botw::abi::call<void>(0x04211384u, slot6, 2996u);
    initShaderProgramBase(slot6, 0x103099ccu, 6u, 3u, 6u, 2u);
    writeU32(offsetPtr(slot6, 4), 0x10309a44u);

    return self;
#else
    (void)self;
    (void)parentObj;
    return nullptr;
#endif
}

void bindCloudShaderLocations(u8* prog) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036ef518;

    static constexpr std::array<u32, 7> kBaseNames = {
        0x10308c5cu, 0x10308c2cu, 0x10308c34u, 0x10308c3cu, 0x10308c44u, 0x10308c4cu, 0x10308c54u,
    };

    for (u32 i = 0u; i < 7u; ++i) {
        u8* table = resolveRelPtr(readGuestPtr(prog), 24);
        const u32 loc =
            botw::abi::call<u32>(0x03c071b4u, table, botw::guest_to_host<const u8>(kBaseNames[i]));
        writeU32(offsetPtr(prog, static_cast<s32>(1172u + i * 4u)), loc);
    }

    const u16 pass1Count = readU16(offsetPtr(readGuestPtr(prog), 36));
    for (u32 idx = 0u; idx < static_cast<u32>(pass1Count); ++idx) {
        u8* table = resolveRelPtr(readGuestPtr(prog), 24);
        u8* entry = offsetPtr(table, static_cast<s32>(idx << 4));
        u8* item = resolveRelPtr(entry, 36);
        const u16 key = readU16(offsetPtr(item, 12));
        const u32 slot = findShaderSlotIndex(prog, key);
        if (slot >= 8u && slot <= 13u) {
            const s32 dstOff = static_cast<s32>(1668u + (slot - 8u) * 8u);
            writeU32(offsetPtr(prog, dstOff), 4u);
            writeU32(offsetPtr(prog, dstOff + 4), 5u);
        }
    }

    const u16 pass2Count = readU16(offsetPtr(readGuestPtr(prog), 36));
    for (u32 idx = 0u; idx < static_cast<u32>(pass2Count); ++idx) {
        u8* table = resolveRelPtr(readGuestPtr(prog), 24);
        u8* entry = offsetPtr(table, static_cast<s32>(idx << 4));
        u8* item = resolveRelPtr(entry, 36);
        const u16 key = readU16(offsetPtr(item, 12));
        const u32 slot = findShaderSlotIndex(prog, key);
        if (slot < 8u || slot > 13u)
            continue;

        if (slot <= 9u) {
            const s32 baseOff = static_cast<s32>(1516u + (slot - 8u) * 32u);
            static constexpr std::array<u32, 8> kNamesA = {
                0x10308c8cu, 0x10308c74u, 0x10308ca0u, 0x10308c80u,
                0x10308c68u, 0x10308cb0u, 0x10308cc0u, 0x10308c24u,
            };
            for (u32 j = 0u; j < 8u; ++j)
                lookupAndStoreLocation(prog, baseOff + static_cast<s32>(j * 4u), item, kNamesA[j]);
        } else if (slot <= 11u) {
            const s32 baseOff = static_cast<s32>(1580u + (slot - 10u) * 24u);
            static constexpr std::array<u32, 6> kNamesB = {
                0x10308c8cu, 0x10308ca0u, 0x10308c80u, 0x10308cb0u, 0x10308cc0u, 0x10308c28u,
            };
            for (u32 j = 0u; j < 6u; ++j)
                lookupAndStoreLocation(prog, baseOff + static_cast<s32>(j * 4u), item, kNamesB[j]);
        } else {
            const s32 baseOff = static_cast<s32>(1628u + (slot - 12u) * 20u);
            static constexpr std::array<u32, 5> kNamesC = {
                0x10308c8cu, 0x10308ca0u, 0x10308cb0u, 0x10308cc0u, 0x10308cd0u,
            };
            for (u32 j = 0u; j < 5u; ++j)
                lookupAndStoreLocation(prog, baseOff + static_cast<s32>(j * 4u), item, kNamesC[j]);
        }
    }
#else
    (void)prog;
#endif
}

bool bakeCloudLutStepA(u8* self, u8* drawCtx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036ef518;

    u32 count = readU32(offsetPtr(self, 1552));
    const u32 state = readU32(offsetPtr(self, 1588));
    const u32 limit = count + 1u;
    const u32 step = state >> 1;
    if (step >= limit)
        return readU8(offsetPtr(self, 1760)) != 0u;

    if ((state & 1u) != 0u)
        return finishBakeStepA(self, state + 1u, limit);

    if (readU32(offsetPtr(self, 1568)) == 0u)
        return finishBakeStepA(self, (limit << 1) + 1u, limit);

    const f32 cZero = readGlobalF32(0x103082f8u);
    const f32 cOne = readGlobalF32(0x10308300u);

    if (step != 0u) {
        u8* pixelSrc = botw::guest_to_host<u8>(readU32(offsetPtr(self, 1592)) +
                                               readU32(offsetPtr(self, 1596)));
        const u32 dstIdx = step - 1u;
        const u32 dstCap = readU32(offsetPtr(self, 1752));
        u8* dstVec = readGuestPtr(offsetPtr(self, 1756));
        if (dstIdx < dstCap)
            dstVec = offsetPtr(dstVec, static_cast<s32>(dstIdx << 4));

        const f64 bias = readGlobalF64(0x10308560u);
        const f32 addOffset = readGlobalF32(0x10308578u);
        const f32 invScale = readGlobalF32(0x103085a4u);

        f32 rgba[4];
        for (u32 c = 0u; c < 4u; ++c) {
            const f32 raw =
                (u32ToF32ViaBias(readU8(offsetPtr(pixelSrc, static_cast<s32>(c))), bias) +
                 addOffset) /
                invScale;
            rgba[c] = (raw < cZero) ? cZero : ppcFsel(raw - cOne, cOne, raw);
        }
        writeF32(offsetPtr(dstVec, 4), rgba[1]);
        writeF32(dstVec, rgba[0]);
        writeF32(offsetPtr(dstVec, 8), rgba[2]);
        writeF32(offsetPtr(dstVec, 12), rgba[3]);
        count = readU32(offsetPtr(self, 1552));
    }

    if (step == count)
        return finishBakeStepA(self, readU32(offsetPtr(self, 1588)) + 1u, limit);

    botw::abi::call<void>(0x036f3e44u, readGlobalPtr(kCloudMgrGlobalAddr), drawCtx,
                          offsetPtr(self, 1592), 0u, 0u, 0u, 3u);

    const u32 selfVtbl = readU32(offsetPtr(self, 4));
    u8* samplerObj = botw::abi::call<u8*>(readGlobalU32(selfVtbl + 20u), self, 0u);

    u8* mgr = readGlobalPtr(kCloudMgrGlobalAddr);
    u8* shaderHolder = readGuestPtr(offsetPtr(readGuestPtr(offsetPtr(mgr, 704)), 572));
    const u32 paramVal =
        readU32(offsetPtr(readGuestPtr(offsetPtr(self, 1568)), static_cast<s32>(8u + (step << 2))));

    u8* holderInner = readGuestPtr(shaderHolder);
    const u16 progIdx = readU16(offsetPtr(readGuestPtr(offsetPtr(holderInner, 24)), 24));
    u8* listBase = offsetPtr(holderInner, 8);
    u8* shaderProg = nullptr;
    if (progIdx == 0u) {
        shaderProg = readGuestPtr(listBase);
    } else {
        const u32 cap = readU32(offsetPtr(listBase, 4));
        u8* arr = readGuestPtr(offsetPtr(listBase, 8));
        if (static_cast<u32>(progIdx - 1u) < cap)
            shaderProg = offsetPtr(arr, static_cast<s32>((progIdx - 1u) * 172u));
        else
            shaderProg = arr;
    }

    u32 altMode = 0u;
    if ((readU32(offsetPtr(mgr, 2372)) & 0x8000u) != 0u &&
        botw::abi::call<u32>(0x036f3d10u, mgr) != 0u) {
        altMode = 1u;
    }
    botw::abi::call<void>(0x03a7ad10u, shaderProg, drawCtx, (altMode ^ 1u) & 0xffu);

    botw::GuestLocal<std::array<u8, 16>> vecABuf;
    botw::GuestLocal<std::array<u8, 16>> vecBBuf;
    botw::GuestLocal<std::array<u8, 16>> vecCBuf;
    u8* vecA = vecABuf.ptr()->data();
    u8* vecB = vecBBuf.ptr()->data();
    u8* vecC = vecCBuf.ptr()->data();

    writeF32(vecA, cZero);
    writeF32(offsetPtr(vecA, 4), cZero);
    writeF32(offsetPtr(vecA, 8), cZero);
    writeF32(offsetPtr(vecA, 12), cZero);
    bindShaderUniformSlot(shaderProg, drawCtx, 3u, 36, vecA);

    const f32 paramF = u32ToF32ViaBias(paramVal, readGlobalF64(0x10308560u));
    writeF32(vecA, paramF);
    writeF32(offsetPtr(vecA, 4), cZero);
    writeF32(offsetPtr(vecA, 8), cZero);
    writeF32(offsetPtr(vecA, 12), cZero);
    bindShaderUniformSlot(shaderProg, drawCtx, 4u, 48, vecA);

    writeF32(vecA, cOne);
    writeF32(offsetPtr(vecA, 4), cOne);
    writeF32(offsetPtr(vecA, 8), cZero);
    writeF32(offsetPtr(vecA, 12), cZero);
    writeF32(vecB, cOne);
    writeF32(offsetPtr(vecB, 4), cOne);
    writeF32(offsetPtr(vecB, 8), cZero);
    writeF32(offsetPtr(vecB, 12), cZero);
    writeF32(vecC, cZero);
    writeF32(offsetPtr(vecC, 4), cZero);
    writeF32(offsetPtr(vecC, 8), cZero);
    writeF32(offsetPtr(vecC, 12), cZero);

    botw::abi::call<void>(0x036f40e4u, readGlobalPtr(kCloudMgrGlobalAddr), drawCtx, shaderProg,
                          samplerObj, vecA, vecB, vecC);
    botw::abi::call<void>(0x036f4220u, readGlobalPtr(kCloudMgrGlobalAddr), drawCtx);

    botw::GuestLocal<std::array<u8, 12>> flushBuf;
    u8* flushHandle = flushBuf.ptr()->data();
    writeU32(flushHandle, readU32(offsetPtr(self, 1592)));
    writeU32(offsetPtr(flushHandle, 4), readU32(offsetPtr(self, 1596)));
    writeU32(offsetPtr(flushHandle, 8), readU32(offsetPtr(self, 1600)));
    botw::abi::call<void>(0x03a4d724u, flushHandle, readU32(offsetPtr(self, 1648)));

    return finishBakeStepA(self, readU32(offsetPtr(self, 1588)) + 1u, limit);
#else
    (void)self;
    (void)drawCtx;
    return false;
#endif
}

bool bakeCloudLutStepB(u8* self, u8* drawCtx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036ef518;

    u8* vObj = botw::abi::call<u8*>(readGlobalU32(readU32(offsetPtr(self, 4)) + 20u), self, 23u);
    s32 sliceDepth = static_cast<s32>(readU32(offsetPtr(vObj, 196)));
    if (sliceDepth < 1)
        sliceDepth = 1;

    const u32 count = readU32(offsetPtr(self, 1524));
    const u32 state = readU32(offsetPtr(self, 1560));
    const u32 limit = count * static_cast<u32>(sliceDepth) + 1u;
    const u32 step = state >> 1;
    if (step >= limit)
        return readU8(offsetPtr(self, 1776)) != 0u;

    if ((state & 1u) != 0u)
        return finishBakeStepB(self, state + 1u, limit);

    if (readU32(offsetPtr(self, 1540)) == 0u)
        return finishBakeStepB(self, (limit << 1) + 1u, limit);

    if (step != 0u) {
        const u32 swapFn = readGlobalU32(kFloatSwapFnPtrAddr);
        u8* src = botw::guest_to_host<u8>(readU32(offsetPtr(self, 1564)) +
                                          readU32(offsetPtr(self, 1568)));
        const u32 w0 = botw::abi::call<u32>(swapFn, readU32(src));
        const u32 w1 = botw::abi::call<u32>(swapFn, readU32(offsetPtr(src, 4)));
        const u32 w2 = botw::abi::call<u32>(swapFn, readU32(offsetPtr(src, 8)));
        const u32 w3 = botw::abi::call<u32>(swapFn, readU32(offsetPtr(src, 12)));

        const u32 dstIdx = step - 1u;
        const u32 dstCap = readU32(offsetPtr(self, 1724));
        u8* dstVec = readGuestPtr(offsetPtr(self, 1728));
        if (dstIdx < dstCap)
            dstVec = offsetPtr(dstVec, static_cast<s32>(dstIdx << 4));
        writeU32(offsetPtr(dstVec, 4), w1);
        writeU32(offsetPtr(dstVec, 8), w2);
        writeU32(offsetPtr(dstVec, 12), w3);
        writeU32(dstVec, w0);
    }

    botw::abi::call<void>(0x036f3e44u, readGlobalPtr(kCloudMgrGlobalAddr), drawCtx,
                          offsetPtr(self, 1564), 0u, 0u, 0u, 3u);
    u8* samplerObj = botw::abi::call<u8*>(0x036f4518u, readGlobalPtr(kCloudMgrGlobalAddr), 0u, 1u);

    const u32 outerIdx = step / static_cast<u32>(sliceDepth);
    const u32 sliceIdx = step - outerIdx * static_cast<u32>(sliceDepth);

    u8* mgr = readGlobalPtr(kCloudMgrGlobalAddr);
    u8* shaderHolder = readGuestPtr(offsetPtr(readGuestPtr(offsetPtr(mgr, 704)), 572));
    const u32 paramVal = readU32(
        offsetPtr(readGuestPtr(offsetPtr(self, 1540)), static_cast<s32>(8u + (outerIdx << 2))));
    const u16 progIdx =
        readU16(offsetPtr(readGuestPtr(offsetPtr(readGuestPtr(shaderHolder), 24)), 24));

    u8* vObj2 = botw::abi::call<u8*>(readGlobalU32(readU32(offsetPtr(self, 4)) + 20u), self, 23u);
    botw::abi::call<void>(0x03a82dc8u, samplerObj, offsetPtr(vObj2, 168));
    writeU8(offsetPtr(samplerObj, 356), 0u);
    writeU8(offsetPtr(samplerObj, 357), 0u);
    writeU8(offsetPtr(samplerObj, 358), 0u);
    writeU32(offsetPtr(samplerObj, 368), readU32(offsetPtr(samplerObj, 368)) | 4u);

    const f32 cZero = readGlobalF32(0x103082f8u);
    writeF32(offsetPtr(samplerObj, 344), cZero);
    writeF32(offsetPtr(samplerObj, 348), cZero);
    writeF32(offsetPtr(samplerObj, 352), cZero);
    writeU32(offsetPtr(samplerObj, 368), readU32(offsetPtr(samplerObj, 368)) | 8u);

    u8* holderInner = readGuestPtr(shaderHolder);
    u8* listBase = offsetPtr(holderInner, 8);
    u8* shaderProg = nullptr;
    if (progIdx == 0u) {
        shaderProg = readGuestPtr(listBase);
    } else {
        const u32 cap = readU32(offsetPtr(listBase, 4));
        u8* arr = readGuestPtr(offsetPtr(listBase, 8));
        if (static_cast<u32>(progIdx - 1u) < cap)
            shaderProg = offsetPtr(arr, static_cast<s32>((progIdx - 1u) * 172u));
        else
            shaderProg = arr;
    }

    u8* mgrCheck = readGlobalPtr(kCloudMgrGlobalAddr);
    u32 altMode = 0u;
    if ((readU32(offsetPtr(mgrCheck, 2372)) & 0x8000u) != 0u &&
        botw::abi::call<u32>(0x036f3d10u, mgrCheck) != 0u) {
        altMode = 1u;
    }
    botw::abi::call<void>(0x03a7ad10u, shaderProg, drawCtx, (altMode ^ 1u) & 0xffu);

    botw::GuestLocal<std::array<u8, 16>> vecABuf;
    botw::GuestLocal<std::array<u8, 16>> vecBBuf;
    botw::GuestLocal<std::array<u8, 16>> vecCBuf;
    u8* vecA = vecABuf.ptr()->data();
    u8* vecB = vecBBuf.ptr()->data();
    u8* vecC = vecCBuf.ptr()->data();

    writeF32(vecA, cZero);
    writeF32(offsetPtr(vecA, 4), cZero);
    writeF32(offsetPtr(vecA, 8), cZero);
    writeF32(offsetPtr(vecA, 12), cZero);
    bindShaderUniformSlot(shaderProg, drawCtx, 3u, 36, vecA);

    const f32 paramF = u32ToF32ViaBias(paramVal, readGlobalF64(0x10308560u));
    writeF32(vecA, paramF);
    writeF32(offsetPtr(vecA, 4), cZero);
    writeF32(offsetPtr(vecA, 8), cZero);
    writeF32(offsetPtr(vecA, 12), cZero);
    bindShaderUniformSlot(shaderProg, drawCtx, 4u, 48, vecA);

    const f32 cOne = readGlobalF32(0x10308300u);
    const f64 bias = readGlobalF64(0x10308560u);
    const f64 halfD = readGlobalF64(0x103085a8u);
    const f32 sliceNum = static_cast<f32>(u32ToF64ViaBias(sliceIdx, bias) + halfD);
    const f32 sliceDen = static_cast<f32>(u32ToF64ViaBias(static_cast<u32>(sliceDepth), bias));
    const f32 sliceCoord = sliceNum / sliceDen;
    const f32 c578 = readGlobalF32(0x10308578u);

    writeF32(vecA, cOne);
    writeF32(offsetPtr(vecA, 4), cOne);
    writeF32(offsetPtr(vecA, 8), cZero);
    writeF32(offsetPtr(vecA, 12), cZero);
    writeF32(vecB, cZero);
    writeF32(offsetPtr(vecB, 4), cZero);
    writeF32(offsetPtr(vecB, 8), sliceCoord);
    writeF32(offsetPtr(vecB, 12), c578);
    writeF32(vecC, cZero);
    writeF32(offsetPtr(vecC, 4), cZero);
    writeF32(offsetPtr(vecC, 8), cZero);
    writeF32(offsetPtr(vecC, 12), cZero);

    botw::abi::call<void>(0x036f40e4u, readGlobalPtr(kCloudMgrGlobalAddr), drawCtx, shaderProg,
                          samplerObj, vecA, vecB, vecC);
    botw::abi::call<void>(0x036f4220u, readGlobalPtr(kCloudMgrGlobalAddr), drawCtx);

    botw::GuestLocal<std::array<u8, 12>> flushBuf;
    u8* flushHandle = flushBuf.ptr()->data();
    writeU32(flushHandle, readU32(offsetPtr(self, 1564)));
    writeU32(offsetPtr(flushHandle, 4), readU32(offsetPtr(self, 1568)));
    writeU32(offsetPtr(flushHandle, 8), readU32(offsetPtr(self, 1572)));
    botw::abi::call<void>(0x03a4d724u, flushHandle, readU32(offsetPtr(self, 1620)));

    return finishBakeStepB(self, readU32(offsetPtr(self, 1560)) + 1u, limit);
#else
    (void)self;
    (void)drawCtx;
    return false;
#endif
}

BOTW_EXPORT(0x036e62fc, &constructCloudShaderPrograms);
BOTW_EXPORT(0x036ec2e8, &bindCloudShaderLocations);
BOTW_EXPORT(0x036e9290, &bakeCloudLutStepA);
BOTW_EXPORT(0x036e9954, &bakeCloudLutStepB);

} // namespace ksys
