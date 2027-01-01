#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

#include "hkClass.h"

namespace {

[[maybe_unused]] constexpr u32 kMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kMemFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kOsGetTimeAddr = 0x040050c8u;
[[maybe_unused]] constexpr u32 kOsTicksToCalendarTimeAddr = 0x040051d8u;
[[maybe_unused]] constexpr u32 kTlsGetAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kMemcpyAddr = 0x04005298u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;
[[maybe_unused]] constexpr u32 kHkMemoryRouterPtrAddr = 0x105baf54u;
[[maybe_unused]] constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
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

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) { return static_cast<s16>(readU16(ptr)); }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    const be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u64 readU64(const u8* ptr) {
    const u64 hi = readU32(ptr);
    const u64 lo = readU32(ptr + 4u);
    return (hi << 32u) | lo;
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    writeU32(ptr, static_cast<u32>(val >> 32u));
    writeU32(ptr + 4u, static_cast<u32>(val));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    const be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    const u32 addr = readU32(ptr);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    u8* val = nullptr;
    std::memcpy(&val, ptr, sizeof(val));
    return val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(ptr, val != nullptr ? botw::host_to_guest(val) : 0u);
#else
    std::memcpy(ptr, &val, sizeof(val));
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
    return 0ull;
#endif
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void writeVec4U32(u32 baseAddr, u32 x, u32 y, u32 z, u32 w) {
    writeGuestU32(baseAddr + 0x0u, x);
    writeGuestU32(baseAddr + 0x4u, y);
    writeGuestU32(baseAddr + 0x8u, z);
    writeGuestU32(baseAddr + 0xcu, w);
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

[[maybe_unused]] inline s32 ppcSraw(s32 val, u32 shift) {
    const u32 sh = shift & 0x3fu;
    if (sh >= 32u) {
        return (val < 0) ? -1 : 0;
    }
    return val >> sh;
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 sh = shift & 0x3fu;
    return (sh >= 32u) ? 0u : (val << sh);
}

inline u8* meshRecord(u8* table, s32 index, u32 stride = 8) {
#if BOTW_GUEST_LAYOUT
    return guestPtr(botw::host_to_guest(table) + static_cast<u32>(index) * stride);
#else
    return table + static_cast<std::ptrdiff_t>(index) * stride;
#endif
}

[[maybe_unused]] inline u32 splitMeshFaceEdges(u8* mesh, u8* inOutFaceIdx, bool swapNewEdges) {
    const u32 edgeCap = readU32(mesh + 0xdcu) & 0x3fffffffu;
    const s32 oldEdgeCount = readS32(mesh + 0xd8u);
    s32 neededEdges = static_cast<s32>(static_cast<u32>(oldEdgeCount) + 2u);
    const s16 baseEdge = static_cast<s16>(oldEdgeCount);

    if (static_cast<s32>(edgeCap) < neededEdges) {
        const s32 doubledCap = static_cast<s32>(edgeCap << 1u);
        const s32 targetCap = (doubledCap < neededEdges) ? neededEdges : doubledCap;
        callVoid(0x03f7657cu, kHkMemoryRouterPtrAddr, mesh + 0xd4u, static_cast<u32>(targetCap),
                 8u);
        neededEdges = static_cast<s32>(readU32(mesh + 0xd8u) + 2u);
    }

    const s16 edge1 = static_cast<s16>(baseEdge + 1);
    writeU32(mesh + 0xd8u, static_cast<u32>(neededEdges));

    const u32 faceCount = readU32(mesh + 0xccu);
    const s16 newFaceIdx = static_cast<s16>(faceCount);
    if (faceCount == (readU32(mesh + 0xd0u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, kHkMemoryRouterPtrAddr, mesh + 0xc8u, 8u);
    }
    writeU32(mesh + 0xccu, readU32(mesh + 0xccu) + 1u);

    u8* faces = readPtr(mesh + 0xc8u);
    u8* edges = readPtr(mesh + 0xd4u);
    u8* targetFace = meshRecord(faces, readS16(inOutFaceIdx));
    const s16 oldEdge1 = readS16(targetFace + 2u);
    const s16 oldEdge0 = readS16(targetFace + 0u);

    const s16 firstNewEdge = swapNewEdges ? edge1 : baseEdge;
    const s16 secondNewEdge = swapNewEdges ? baseEdge : edge1;

    u8* oldEdge1Ptr = meshRecord(edges, oldEdge1);
    u8* firstEdgePtr = meshRecord(edges, firstNewEdge);
    u8* secondEdgePtr = meshRecord(edges, secondNewEdge);

    writeU16(oldEdge1Ptr + 4u,
             static_cast<u16>((static_cast<u16>(firstNewEdge) & 0x3fffu) | 0x8000u));
    writeU16(oldEdge1Ptr + 2u, static_cast<u16>(oldEdge0));

    writeU16(firstEdgePtr + 2u, static_cast<u16>(secondNewEdge));
    writeU16(firstEdgePtr + 0u, readU16(meshRecord(edges, oldEdge0)));
    writeU16(firstEdgePtr + 4u, static_cast<u16>((static_cast<u16>(oldEdge1) & 0x3fffu) | 0x8000u));

    writeU16(secondEdgePtr + 2u, 0xffffu);
    writeU16(secondEdgePtr + 0u, readU16(oldEdge1Ptr + 0u));
    writeU16(secondEdgePtr + 4u, 0xc000u);

    writeU16(targetFace + 2u, static_cast<u16>(oldEdge0));

    u8* newFacePtr = meshRecord(faces, newFaceIdx);
    writeU16(newFacePtr + 0u, static_cast<u16>(firstNewEdge));
    writeU16(newFacePtr + 2u, static_cast<u16>(secondNewEdge));
    newFacePtr[4] = targetFace[4];
    writeU16(inOutFaceIdx, static_cast<u16>(newFaceIdx));
    return 1u;
}

struct AgentDispatchEntry {
    u32 createFn;
    u32 fn1;
    u32 fn2;
    u32 fn3;
    u8 flag0;
    u8 flag1;
    u32 typeA;
    u32 typeB;
};

[[maybe_unused]] inline void writeAgentEntryAndRegister(u8* dispatchTbl,
                                                        const AgentDispatchEntry& desc) {
    botw::GuestLocal<std::array<u8, 20>> entry;
    u8* data = entry.ptr()->data();
    writeU32(data + 0x00u, desc.createFn);
    writeU32(data + 0x04u, desc.fn1);
    writeU32(data + 0x08u, desc.fn2);
    writeU32(data + 0x0cu, desc.fn3);
    data[0x10] = desc.flag0;
    data[0x11] = desc.flag1;
    callVoid(0x040190f0u, dispatchTbl, data, desc.typeA, desc.typeB);
}

[[maybe_unused]] inline void registerCollisionAgentTriplet(u8* dispatchTbl,
                                                           const AgentDispatchEntry& entryA,
                                                           const AgentDispatchEntry& entryB,
                                                           const AgentDispatchEntry& entryC) {
    writeAgentEntryAndRegister(dispatchTbl, entryA);
    writeAgentEntryAndRegister(dispatchTbl, entryB);
    writeAgentEntryAndRegister(dispatchTbl, entryC);
}

[[maybe_unused]] inline u32 readTypeInfoName(u8* typeObj) { return callU32(0x03f787e0u, typeObj); }

} // namespace

namespace hk {

u32 splitMeshFaceEdgesForward(u8* mesh, u8* inOutFaceIdx) {
    return splitMeshFaceEdges(mesh, inOutFaceIdx, false);
}

u32 splitMeshFaceEdgesReverse(u8* mesh, u8* inOutFaceIdx) {
    return splitMeshFaceEdges(mesh, inOutFaceIdx, true);
}

void queryAndApplyCollisionPair(u8* callParam0, u8* callParam1, u8* callParam2, u8* targetObj) {
    botw::GuestLocal<std::array<u8, 20>> queryCtx;
    botw::GuestLocal<std::array<u8, 20>> filterCtx;
    callVoid(0x03fb78e8u, queryCtx.ptr()->data());
    const u32 filter = callU32(0x03fb787cu, filterCtx.ptr()->data());
    const s32 hitCount = static_cast<s32>(
        callU32(0x03fba080u, queryCtx.ptr()->data(), callParam0, callParam1, filter));
    if (hitCount >= 2) {
        botw::GuestLocal<std::array<u8, 32>> pairResult;
        u8* pair = pairResult.ptr()->data();
        writeU32(pair + 0x00u, 0x1040cf0cu);
        writeU32(pair + 0x04u, 0xffff0001u);
        writeU32(pair + 0x08u, 0u);
        writeU32(pair + 0x0cu, 0u);
        writeU32(pair + 0x10u, 0x80000000u);
        writeU32(pair + 0x14u, 0u);
        writeU32(pair + 0x18u, 0u);
        writeU32(pair + 0x1cu, 0x80000000u);

        callVoid(0x03fbbabcu, queryCtx.ptr()->data(), 0u, pair, callParam2, 1u);
        callVoid(0x03f7e780u, targetObj, pair, 0u);

        const u32 capB = readU32(pair + 0x1cu);
        writeU32(pair + 0x18u, 0u);
        if ((capB & 0x80000000u) == 0u) {
            const u32 router = readGuestU32(kHkMemoryRouterPtrAddr);
            const u32 freeFn = readGuestU32(readGuestU32(router) + 0x2cu);
            callVoid(freeFn, kHkMemoryRouterPtrAddr, readU32(pair + 0x14u), capB << 4u);
        }
        writeU32(pair + 0x1cu, 0x80000000u);
        writeU32(pair + 0x14u, 0u);

        const u32 capA = readU32(pair + 0x10u);
        writeU32(pair + 0x0cu, 0u);
        if ((capA & 0x80000000u) == 0u) {
            const u32 router = readGuestU32(kHkMemoryRouterPtrAddr);
            const u32 freeFn = readGuestU32(readGuestU32(router) + 0x2cu);
            callVoid(freeFn, kHkMemoryRouterPtrAddr, readU32(pair + 0x08u), capA << 4u);
        }
        writeU32(pair + 0x10u, 0x80000000u);
        writeU32(pair + 0x08u, 0u);
    }
    callVoid(0x03fb7e70u, queryCtx.ptr()->data(), 2u);
}

u8* createFieldValueWrapper(u8* ctx, u32 a1) {
    u8* entry = callPtr(0x03f78a04u, readU32(ctx + 0x24u), a1);
    u8* owner = readPtr(ctx + 0x0cu);
    const u32 val18 = readU32(ctx + 0x18u);
    const u32 val14 = readU32(ctx + 0x14u);
    const u32 baseAddr = readU32(ctx + 0x10u) + static_cast<u32>(readU16(entry + 0x12u));
    const u32 fieldType = static_cast<u32>(entry[0x0cu]);
    const u32 fieldSubType = static_cast<u32>(entry[0x0du]);
    const u32 resolvedType = callU32(0x03f7a03cu, entry);
    const u32 extraArg = callU32(0x03f79c34u, entry);

    const u32 tls = callU32(kTlsGetAddr, kHkTlsKeyAddr);
    const u32 heap = readGuestU32(readGuestU32(tls) + 0x2cu);
    const u32 allocFn = readGuestU32(readGuestU32(heap) + 0x14u);
    u8* wrapper = callPtr(allocFn, guestPtr(heap), 0x34u);
    if (wrapper != nullptr) {
        writeU32(wrapper + 0x08u, 0u);
        writeU32(wrapper + 0x04u, 0xffff0000u);
        writeU32(wrapper + 0x00u, 0x10415d6cu);
        writeU32(wrapper + 0x14u, val14);
        writeU32(wrapper + 0x18u, val18);
        writeU32(wrapper + 0x10u, baseAddr);
        writeU32(wrapper + 0x2cu, extraArg);
        writeU32(wrapper + 0x1cu, fieldType);
        writeU32(wrapper + 0x20u, fieldSubType);
        writeU32(wrapper + 0x30u, 0u);
        writePtr(wrapper + 0x0cu, owner);
        writeU32(wrapper + 0x24u, resolvedType);

        const u32 ownerFnD4 = readGuestU32(readU32(owner) + 0xd4u);
        const u32 fieldRes =
            callU32(ownerFnD4, owner, fieldType, fieldSubType, resolvedType, extraArg);
        writeU32(wrapper + 0x28u, fieldRes);
    }
    return wrapper;
}

void initReflectedClassTypeInfo04329c50() {
    writeGuestU8(0x10484e24u, 0u);
    writeGuestU8(0x10484e25u, 0u);

    const u32 val0 = readGuestU32(0x10453a28u);
    const u32 val1 = readGuestU32(0x10453a2cu);
    writeVec4U32(0x105d9508u, val0, val1, val0, val1);

    writeGuestU8(0x10484e15u, 1u);
    writeGuestU8(0x10484e16u, 0u);
    writeGuestU8(0x10484e26u, 0u);
    writeGuestU8(0x105d9518u, 4u);
    writeGuestU8(0x10484e14u, 1u);

    hk::registerHkClass(0x105d94c0u, 0x10453a30u, 0x105d8ea8u, 0x70u, 0u, 0u, 0u, 0u, 0x10453a6cu,
                        1u, 0x10453aa8u, 0u, 0u, 0u);
    const u32 classObj = callU32(0x0420ce94u, 0x10455484u);

    writeGuestU32(0x105d94f0u, 0x10453a30u);
    writeGuestU32(0x105d94f4u, 0x10453a44u);
    writeGuestU32(0x105d94f8u, 0x04329960u);
    writeGuestU32(0x105d94fcu, 0x04329c3cu);
    writeGuestU32(0x105d9500u, classObj);
    writeGuestU32(0x105d9504u, 0x70u);
}

s32 decodeAacChannelElement(u8* ctx, u32 elemArg, u32 extraArg) {
    const u32 tag = callU32(0x03cca14cu, ctx, 4u);
    if (readS32(ctx + 0x10eacu) >= 6) {
        return 6;
    }

    const s32 chanIdx = static_cast<s32>(callU32(0x03ccd090u, ctx, 0u, tag, 0u, ctx + 0x118acu));
    if (chanIdx < 0) {
        return -1;
    }

    const s32 slotIdx = readS32(ctx + 0x1a1f0u);
    writeU32(ctx + slotIdx * 0x410 + 0x1a1f4, static_cast<u32>(chanIdx));

    const u64 res87fc = callU64(0x03cc87fcu, ctx, 0u);
    const u32 r3Val = static_cast<u32>(res87fc >> 32u);
    const u32 r4Val = static_cast<u32>(res87fc);
    const u32 byteOff = readU32(ctx + 0x11968u + chanIdx * 0x20);
    ctx[0x10224u + byteOff] = static_cast<u8>(r4Val);

    const s32 decodeRes = static_cast<s32>(
        callU32(0x03ccca44u, r3Val, byteOff, r4Val, readU32(ctx + 0x1244cu), chanIdx, extraArg));
    if (decodeRes != 0) {
        callVoid(0x03cc8d4cu, elemArg);
    }
    return decodeRes;
}

u32 isValidMatrix3x4(const u8* mat, f32 f1) {
    const u32 w0 = readU32(mat + 0x00u);
    const u32 w1 = readU32(mat + 0x04u);
    const u32 w2 = readU32(mat + 0x08u);
    const u32 w8 = readU32(mat + 0x20u);
    const u32 w9 = readU32(mat + 0x24u);
    const u32 w10 = readU32(mat + 0x28u);

    const u32 subRes = callU32(0x03f965b8u, mat + 0x10u, f1);
    if (((w0 >> 23u) & 0xffu) < 0xffu && ((w1 >> 23u) & 0xffu) < 0xffu &&
        ((w2 >> 23u) & 0xffu) < 0xffu && ((w8 >> 23u) & 0xffu) < 0xffu &&
        ((w9 >> 23u) & 0xffu) < 0xffu && ((w10 >> 23u) & 0xffu) < 0xffu && subRes != 0u) {
        return 1u;
    }
    return 0u;
}

void registerCollisionAgents04002b94(u8* dispatchTbl) {
    registerCollisionAgentTriplet(
        dispatchTbl,
        {0x0400281cu, 0x04002e6cu, 0x04002eb4u, 0x04002f00u, 1u, 1u, 0x11u, 0xffffffffu},
        {0x040029f4u, 0x040036e8u, 0x040039a0u, 0x04002898u, 0u, 1u, 0xffffffffu, 0x11u},
        {0x04002a70u, 0x040036e8u, 0x040039a0u, 0x04002898u, 0u, 1u, 0x11u, 0x11u});
}

void registerCollisionAgents040144cc(u8* dispatchTbl) {
    botw::GuestLocal<std::array<u8, 48>> entry;
    u8* data = entry.ptr()->data();
    writeU32(data + 0x00u, 0x04034b18u);
    writeU32(data + 0x04u, 0x04035048u);
    writeU32(data + 0x08u, 0u);
    writeU32(data + 0x0cu, 0u);
    writeU32(data + 0x10u, 0u);
    writeU32(data + 0x14u, 0u);
    writeU32(data + 0x18u, 0x04014430u);
    writeU32(data + 0x1cu, 0x040144b4u);
    writeU32(data + 0x20u, 0x040144c0u);
    writeU32(data + 0x24u, 0u);
    writeU32(data + 0x28u, 0x04012990u);
    data[0x2c] = 1u;
    data[0x2d] = 0u;
    data[0x2e] = 0u;
    callVoid(0x0401a800u, dispatchTbl, data, 0x16u, 0x16u);

    data[0x2d] = 1u;
    data[0x2e] = 1u;
    callVoid(0x0401a800u, dispatchTbl, data, 0x12u, 0x16u);
    callVoid(0x0401a800u, dispatchTbl, data, 0x16u, 0x12u);
    callVoid(0x0401a800u, dispatchTbl, data, 0x12u, 0x12u);
    dispatchTbl[0x20d2] = 1u;
    writeGuestU8(0x10480028u, 1u);
}

void registerCollisionAgents0401d2a8(u8* dispatchTbl) {
    registerCollisionAgentTriplet(
        dispatchTbl, {0x0401c454u, 0x0401e894u, 0x0401ea58u, 0x0401ee6cu, 1u, 1u, 0x1au, 0x17u},
        {0x0401ccf0u, 0x0401c634u, 0x0401c7a0u, 0x0401caa4u, 0u, 1u, 0x17u, 0x1au},
        {0x0401cf04u, 0x0401c634u, 0x0401c7a0u, 0x0401caa4u, 0u, 1u, 0x1au, 0x1au});
}

void registerCollisionAgents0403729c(u8* dispatchTbl) {
    registerCollisionAgentTriplet(
        dispatchTbl, {0x040095c4u, 0x04036c00u, 0x04036c48u, 0x04036c94u, 1u, 1u, 9u, 0x17u},
        {0x04009774u, 0x040036e8u, 0x040039a0u, 0x04036630u, 0u, 1u, 0x17u, 9u},
        {0x04036828u, 0x040036e8u, 0x040039a0u, 0x04036630u, 0u, 1u, 9u, 9u});
}

void registerCollisionAgents0404edd4(u8* dispatchTbl) {
    registerCollisionAgentTriplet(
        dispatchTbl,
        {0x0404eb38u, 0x0404efd0u, 0x0404f018u, 0x0404f064u, 1u, 1u, 0x10u, 0xffffffffu},
        {0x0404ecdcu, 0x040036e8u, 0x040039a0u, 0x0404ebb4u, 0u, 1u, 0xffffffffu, 0x10u},
        {0x0404ed58u, 0x040036e8u, 0x040039a0u, 0x0404ebb4u, 0u, 1u, 0x10u, 0x10u});
}

void registerCollisionAgents0403692c(u8* dispatchTbl) {
    registerCollisionAgentTriplet(
        dispatchTbl, {0x04003540u, 0x04036c00u, 0x04036c48u, 0x04036c94u, 1u, 0u, 9u, 0xffffffffu},
        {0x04004270u, 0x040036e8u, 0x040039a0u, 0x04036630u, 0u, 0u, 0xffffffffu, 9u},
        {0x04036828u, 0x040036e8u, 0x040039a0u, 0x04036630u, 0u, 1u, 9u, 9u});
}

u32 getCurrentUnixTimestamp(u8* outTime) {
    const u64 ticks = callU64(kOsGetTimeAddr);
    botw::GuestLocal<std::array<u8, 40>> calBuf;
    u8* cal = calBuf.ptr()->data();
    callVoid(kOsTicksToCalendarTimeAddr, ticks, cal);

    const s32 epochLeapDays = static_cast<s32>(callU32(0x043449fcu, 1970u));
    const s32 year = readS32(cal + 0x14u);
    const s32 curLeapDays = static_cast<s32>(callU32(0x043449fcu, static_cast<u32>(year)));
    const u32 month = readU32(cal + 0x10u);
    const s32 monthDays = static_cast<s32>(callU32(0x043449bcu, static_cast<u32>(year), month));
    const s32 day = readS32(cal + 0x0cu);
    const s32 hour = readS32(cal + 0x08u);
    const s32 minute = readS32(cal + 0x04u);
    const s32 second = readS32(cal + 0x00u);

    const s32 totalDaysRaw = year * 365 + curLeapDays + monthDays + day - 1;
    const s32 epochDaysRaw = epochLeapDays + 0xaf8ca;
    const s64 daysSinceEpoch = static_cast<s64>(totalDaysRaw) - static_cast<s64>(epochDaysRaw);
    const s64 unixSec = daysSinceEpoch * 86400LL + static_cast<s64>(hour) * 3600LL +
                        static_cast<s64>(minute) * 60LL + static_cast<s64>(second);
    const u32 result = static_cast<u32>(unixSec);
    if (outTime != nullptr) {
        writeU32(outTime, result);
    }
    return result;
}

u32 readStreamDataChunk(u8* ctx, u8* dstBuf, u32 reqBytes) {
    const u32 status = readU32(ctx + 0x14u);
    if (status != 0xcdu) {
        u8* vtbl = readPtr(ctx + 0x00u);
        writeU32(vtbl + 0x18u, status);
        writeU32(vtbl + 0x14u, 0x15u);
        callVoid(readU32(vtbl + 0x00u), ctx);
    }

    const u32 limit = readU32(ctx + 0x7cu);
    const u32 pos = readU32(ctx + 0x94u);
    if (limit <= pos) {
        u8* vtbl = readPtr(ctx + 0x00u);
        writeU32(vtbl + 0x14u, 0x7eu);
        callVoid(readU32(vtbl + 0x04u), ctx, 0xffffffffu);
        return 0u;
    }

    u8* cbObj = readPtr(ctx + 0x08u);
    if (cbObj != nullptr) {
        writeU32(cbObj + 0x04u, pos);
        writeU32(cbObj + 0x08u, limit);
        callVoid(readU32(cbObj + 0x00u), ctx);
    }

    botw::GuestLocal<be<u32>> bytesRead(0u);
    u8* ioObj = readPtr(ctx + 0x1c4u);
    callVoid(readU32(ioObj + 0x04u), ctx, dstBuf, bytesRead.ptr(), reqBytes);
    const u32 count = static_cast<u32>(*bytesRead.ptr());
    writeU32(ctx + 0x94u, readU32(ctx + 0x94u) + count);
    return count;
}

void mulUint256ByU32(u8* dst, const u8* src, u32 scalar) {
    std::array<u32, 8> srcLimbs{};
    for (u32 i = 0u; i < 8u; ++i) {
        srcLimbs[i] = readU32(src + i * 4u);
    }

    u64 carry = 0ull;
    for (s32 i = 7; i >= 0; --i) {
        const u64 prod = static_cast<u64>(srcLimbs[static_cast<u32>(i)]) * scalar + carry;
        writeU32(dst + i * 4, static_cast<u32>(prod));
        carry = prod >> 32u;
    }
}

void initStreamOutputState(u8* ctx, u32 useAltAlloc) {
    u8* ops = readPtr(ctx + 0x04u);
    u8* state = callPtr(readU32(ops + 0x00u), ctx, 1u, 0x1cu);
    writePtr(ctx + 0x1ccu, state);
    writeU32(state + 0x00u, 0x03c7c8f0u);
    writeU32(state + 0x08u, 0u);
    writeU32(state + 0x0cu, 0u);

    if (readU32(ctx + 0x5cu) != 0u) {
        const u32 alignVal = readU32(ctx + 0x144u);
        u8* allocOps = readPtr(ctx + 0x04u);
        writeU32(state + 0x10u, alignVal);
        const u32 byteSize = readU32(ctx + 0x78u) * readU32(ctx + 0x80u);
        if (useAltAlloc != 0u) {
            const u32 altFn = readU32(allocOps + 0x10u);
            const u32 strideArg = callU32(0x03c7308cu, readU32(ctx + 0x7cu), alignVal);
            const u32 buf =
                callU32(altFn, ctx, 1u, 0u, byteSize, strideArg, readU32(state + 0x10u));
            writeU32(state + 0x08u, buf);
        } else {
            const u32 mainFn = readU32(allocOps + 0x08u);
            const u32 buf = callU32(mainFn, ctx, 1u, byteSize, alignVal);
            writeU32(state + 0x0cu, buf);
        }
    }
}

u32 prependMediaBufferData(u8* bufState, u32 minCap, [[maybe_unused]] u32 unused2, u8* srcData,
                           u8* allocator) {
    if (srcData == nullptr) {
        return 0xff676984u;
    }

    const u32 curCap = readU32(bufState + 0x1cu);
    if (minCap < curCap) {
        const u32 needed = curCap - minCap;
        const u32 curSize = readU32(bufState + 0x14u);
        u8* newBuf = callPtr(kMemAllocFromAllocatorAddr, allocator, needed + curSize);
        if (newBuf == nullptr) {
            return 0xff676981u;
        }
        callVoid(kMemsetAddr, newBuf, 0u, needed + curSize);
        callVoid(kMemcpyAddr, newBuf, srcData, needed);
        callVoid(kMemcpyAddr, newBuf + needed, readPtr(bufState + 0x00u), curSize);
        callVoid(kMemFreeToAllocatorAddr, allocator, readPtr(bufState + 0x00u));

        writePtr(bufState + 0x00u, newBuf);
        writeU64(bufState + 0x10u, readU64(bufState + 0x10u) + static_cast<u64>(needed));
        writeU64(bufState + 0x18u, readU64(bufState + 0x18u) - static_cast<u64>(needed));
    }
    return 0u;
}

void registerCollisionAgents04020a1c(u8* dispatchTbl) {
    botw::GuestLocal<std::array<u8, 48>> entry;
    u8* data = entry.ptr()->data();
    writeU32(data + 0x00u, 0x0402005cu);
    writeU32(data + 0x04u, 0x040209f8u);
    writeU32(data + 0x08u, 0x04020910u);
    writeU32(data + 0x0cu, 0x04020914u);
    writeU32(data + 0x10u, 0x04020924u);
    writeU32(data + 0x14u, 0x04020934u);
    writeU32(data + 0x18u, 0x04020944u);
    writeU32(data + 0x1cu, 0x040209c4u);
    writeU32(data + 0x20u, 0x040209e0u);
    writeU32(data + 0x24u, 0x040208d4u);
    writeU32(data + 0x28u, 0x04020098u);
    data[0x2c] = 1u;
    data[0x2d] = 0u;
    data[0x2e] = 0u;

    callVoid(0x0401a800u, dispatchTbl, data, 0x17u, 0x1au);
    callVoid(0x0401a800u, dispatchTbl, data, 0x1au, 0x1au);
}

void processStreamOutputBlock(u8* ctx, u32 callParam1, u32 callParam2, u32 callParam3,
                              u32 callParam4, u8* outProcessed) {
    u8* state = readPtr(ctx + 0x1ccu);
    if (readU32(state + 0x18u) == 0u) {
        u8* ops = readPtr(ctx + 0x04u);
        const u32 buf = callU32(readU32(ops + 0x1cu), ctx, readU32(state + 0x08u),
                                readU32(state + 0x14u), readU32(state + 0x10u), 1u);
        writeU32(state + 0x0cu, buf);
    }

    const u32 oldUsed = readU32(state + 0x18u);
    u8* decObj = readPtr(ctx + 0x1e0u);
    callVoid(readU32(decObj + 0x04u), ctx, callParam1, callParam2, callParam3,
             readU32(state + 0x0cu), state + 0x18u, readU32(state + 0x10u));

    const u32 newUsed = readU32(state + 0x18u);
    if (oldUsed < newUsed) {
        const u32 delta = newUsed - oldUsed;
        u8* sinkObj = readPtr(ctx + 0x1e8u);
        callVoid(readU32(sinkObj + 0x04u), ctx, readU32(state + 0x0cu) + oldUsed * 4u, 0u, delta);
        writeU32(outProcessed, readU32(outProcessed) + delta);
    }

    const u32 cap = readU32(state + 0x10u);
    if (cap <= readU32(state + 0x18u)) {
        writeU32(state + 0x18u, 0u);
        writeU32(state + 0x14u, readU32(state + 0x14u) + cap);
    }
}

u8* initMediaStreamConfigNode(u8* node, const u8* config) {
    if (node == nullptr) {
        const u32 tls = callU32(kTlsGetAddr, kHkTlsKeyAddr);
        const u32 heap = readGuestU32(readGuestU32(tls) + 0x2cu);
        const u32 allocFn = readGuestU32(readGuestU32(heap) + 0x14u);
        node = callPtr(allocFn, guestPtr(heap), 0xf0u);
        if (node == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03cef8d8u, node);
    writeU32(node + 0x00u, 0x103ef178u);

    writeU32(node + 0x0cu, readU32(config + 0x3cu));
    node[0x10] = 0x10u;
    writeU32(node + 0x08u, readU32(config + 0x38u));
    writeU32(node + 0x14u, 1u);

    writeU32(node + 0x28u, readU32(config + 0x48u));
    node[0x2c] = 0x10u;
    writeU32(node + 0x24u, readU32(config + 0x44u));
    writeU32(node + 0x30u, 1u);

    writeU32(node + 0x38u, readU32(config + 0x54u));
    node[0x3c] = 0x10u;
    writeU32(node + 0x34u, readU32(config + 0x50u));
    writeU32(node + 0x40u, 1u);

    writeU32(node + 0x48u, readU32(config + 0x60u));
    node[0x4c] = 0x10u;
    writeU32(node + 0x44u, readU32(config + 0x5cu));
    writeU32(node + 0x50u, 1u);

    node[0x20] = 6u;
    writeU32(node + 0x18u, readU32(config + 0x68u));
    node[0x21] = 1u;
    writeU32(node + 0x1cu, readU32(config + 0x18u));
    return node;
}

void resolveReflectedFieldDesc(u8* ctx, u8* fieldEntry, u8* outDesc) {
    u8* owner = readPtr(ctx + 0x14u);
    const u32 ownerFn6c = readGuestU32(readU32(owner) + 0x6cu);
    u8* infoObj = callPtr(ownerFn6c, owner);

    writeU32(outDesc + 0x00u, readU32(fieldEntry + 0x00u));
    writeU32(outDesc + 0x04u, 0u);

    if (((readU16(fieldEntry + 0x10u) >> 10u) & 1u) != 0u && owner[0x2cu] == 0u) {
        writeU32(outDesc + 0x08u, readU32(infoObj + 0x10u));
        return;
    }

    u32 resolvedType = callU32(0x03f7a03cu, fieldEntry);
    if (resolvedType != 0u) {
        const u32 attrVal = callU32(0x03f7a080u, fieldEntry, readGuestU32(0x10480994u));
        if (attrVal != 0u) {
            botw::GuestLocal<std::array<u8, 8>> splitBuf;
            callVoid(0x0428b72cu, splitBuf.ptr()->data(), guestPtr(attrVal), guestPtr(0x10415af4u));
            u8* subMgr = readPtr(owner + 0x08u);
            const u32 firstStr = readU32(callPtr(0x0428b81cu, splitBuf.ptr()->data(), 0u));
            resolvedType = callU32(readGuestU32(readU32(subMgr) + 0x34u), subMgr, firstStr);
        } else {
            const u32 typeName = readTypeInfoName(guestPtr(resolvedType));
            if (callU32(0x03f99f4cu, typeName, guestPtr(0x10415b00u)) == 0u) {
                u8* subMgr = readPtr(owner + 0x08u);
                resolvedType =
                    callU32(readGuestU32(readU32(subMgr) + 0x34u), subMgr, guestPtr(0x10415a94u));
            }
        }
    }

    const u32 ownerFnD4 = readGuestU32(readU32(owner) + 0xd4u);
    const u32 extraArg = callU32(0x03f79c34u, fieldEntry);
    const u32 fieldRes = callU32(ownerFnD4, owner, static_cast<u32>(fieldEntry[0x0cu]),
                                 static_cast<u32>(fieldEntry[0x0du]), resolvedType, extraArg);
    writeU32(outDesc + 0x08u, fieldRes);
}

f64 approxSinScalar(f64 angle) {
    const f64 absAngle = std::fabs(angle);
    const f64 minThresh = static_cast<f64>(readGuestF32(0x10417d54u));
    if (!(absAngle > minThresh)) {
        return angle;
    }

    const f64 smallThresh = static_cast<f64>(readGuestF32(0x10417d58u));
    if (absAngle < smallThresh) {
        const f32 x2 = static_cast<f32>(angle * angle);
        const f32 c0 = readGuestF32(0x10417d5cu);
        const f32 c1 = readGuestF32(0x10417d60u);
        const f32 c2 = readGuestF32(0x10417d64u);
        const f32 c3 = readGuestF32(0x10417d68u);
        const f32 p1 = static_cast<f32>(std::fma(c0, x2, c1));
        const f32 p2 = static_cast<f32>(std::fma(p1, x2, c2));
        const f32 p3 = static_cast<f32>(std::fma(x2, p2, c3));
        return static_cast<f64>(static_cast<f32>(static_cast<f64>(p3) * angle));
    }

    const f32 invPiOver2 = readGuestF32(0x10417d6cu);
    const f32 zeroConst = readGuestF32(0x10417d70u);
    const f32 scaled = static_cast<f32>(angle * static_cast<f64>(invPiOver2));
    const f32 maxScale = readGuestF32(0x10417d74u);
    if (scaled > maxScale) {
        return static_cast<f64>(zeroConst);
    }

    const f32 half = readGuestF32(0x10417d78u);
    const f32 rounded =
        (scaled < zeroConst) ? static_cast<f32>(scaled - half) : static_cast<f32>(scaled + half);
    const s32 quadrant = ppcFctiwz(static_cast<f64>(rounded));
    const f64 remOffset = callF64(0x042120d4u, static_cast<u32>(quadrant));
    const f32 reduced = static_cast<f32>(static_cast<f64>(scaled) - remOffset);

    f32 result = 0.0f;
    if ((static_cast<u32>(quadrant) & 1u) != 0u) {
        const f32 t2 = static_cast<f32>(reduced * reduced);
        const f32 c0 = readGuestF32(0x10417d7cu);
        const f32 c1 = readGuestF32(0x10417d80u);
        const f32 c2 = readGuestF32(0x10417d84u);
        const f32 c3 = readGuestF32(0x10417d88u);
        const f32 p1 = static_cast<f32>(std::fma(c0, t2, c1));
        const f32 p2 = static_cast<f32>(std::fma(p1, t2, c2));
        result = static_cast<f32>(std::fma(t2, p2, c3));
    } else {
        const f32 t2 = static_cast<f32>(reduced * reduced);
        const f32 c0 = readGuestF32(0x10417d8cu);
        const f32 c1 = readGuestF32(0x10417d90u);
        const f32 c2 = readGuestF32(0x10417d94u);
        const f32 c3 = readGuestF32(0x10417d98u);
        const f32 p1 = static_cast<f32>(std::fma(c0, t2, c1));
        const f32 p2 = static_cast<f32>(std::fma(p1, t2, c2));
        const f32 p3 = static_cast<f32>(std::fma(t2, p2, c3));
        result = static_cast<f32>(p3 * reduced);
    }

    if ((static_cast<u32>(quadrant) & 2u) != 0u) {
        return -static_cast<f64>(result);
    }
    return static_cast<f64>(result);
}

void flushStreamOutputPair(u8* ctx, u32 modeArg, u8* outFrameCount, [[maybe_unused]] u32 unusedArg,
                           u8* srcSamples, u8* inOutSampleIdx, u32 totalSamples) {
    u8* decObj = readPtr(ctx + 0x1e0u);
    if (readU32(decObj + 0x24u) == 0u) {
        const u32 remainCap = readU32(decObj + 0x2cu);
        u32 batch = (remainCap < 2u) ? remainCap : 2u;
        const u32 avail = totalSamples - readU32(inOutSampleIdx);
        if (avail < batch) {
            batch = avail;
        }

        const u32 curIdx = readU32(inOutSampleIdx);
        botw::GuestLocal<std::array<u8, 8>> pairBuf;
        writeU32(pairBuf.ptr()->data() + 0x00u, readU32(srcSamples + curIdx * 4u));
        if (batch < 2u) {
            writeU32(decObj + 0x24u, 1u);
            writeU32(pairBuf.ptr()->data() + 0x04u, readU32(decObj + 0x20u));
            callVoid(readU32(decObj + 0x0cu), ctx, modeArg, readU32(outFrameCount),
                     pairBuf.ptr()->data());
        } else {
            writeU32(pairBuf.ptr()->data() + 0x04u, readU32(srcSamples + curIdx * 4u + 4u));
            callVoid(readU32(decObj + 0x0cu), ctx, modeArg, readU32(outFrameCount),
                     pairBuf.ptr()->data());
        }
        writeU32(inOutSampleIdx, readU32(inOutSampleIdx) + batch);
        writeU32(decObj + 0x2cu, readU32(decObj + 0x2cu) - batch);
    } else {
        const u32 curIdx = readU32(inOutSampleIdx);
        callVoid(0x03c730f8u, decObj + 0x20u, 0u, srcSamples + curIdx * 4u, 0u, 1u,
                 readU32(decObj + 0x28u));
        writeU32(decObj + 0x24u, 0u);
        writeU32(inOutSampleIdx, readU32(inOutSampleIdx) + 1u);
        writeU32(decObj + 0x2cu, readU32(decObj + 0x2cu) - 1u);
    }

    if (readU32(decObj + 0x24u) == 0u) {
        writeU32(outFrameCount, readU32(outFrameCount) + 1u);
    }
}

void resetAndFreeContainer(u8* container, u8* outAllocInfo) {
    if (readU32(container + 0x0cu) != 0u) {
        u8* alloc = readPtr(container + 0x24u);
        const u32 freeFn = readGuestU32(readU32(alloc) + 0x1cu);
        const u32 objVal = readU32(readPtr(readPtr(container + 0x04u) + 0x0cu));
        callVoid(freeFn, alloc, objVal, readU32(container + 0x08u));
    }
    if (readU32(container + 0x18u) != 0u) {
        u8* alloc = readPtr(container + 0x24u);
        const u32 freeFn = readGuestU32(readU32(alloc) + 0x1cu);
        callVoid(freeFn, alloc, readU32(container + 0x18u), readU32(container + 0x08u));
    }

    u8* inner = readPtr(container + 0x04u);
    u8* allocA = readPtr(container + 0x24u);
    const u32 capFlagsA = readU32(inner + 0x14u);
    writeU32(inner + 0x10u, 0u);
    if ((capFlagsA & 0x80000000u) == 0u) {
        callVoid(readGuestU32(readU32(allocA) + 0x2cu), allocA, readU32(inner + 0x0cu),
                 capFlagsA << 2u);
    }
    writeU32(inner + 0x0cu, 0u);
    writeU32(inner + 0x14u, 0x80000000u);

    inner = readPtr(container + 0x04u);
    u8* allocB = readPtr(container + 0x24u);
    const u32 capFlagsB = readU32(inner + 0x08u);
    writeU32(inner + 0x04u, 0u);
    if ((capFlagsB & 0x80000000u) == 0u) {
        callVoid(readGuestU32(readU32(allocB) + 0x2cu), allocB, readU32(inner + 0x00u),
                 (capFlagsB & 0x3fffffffu) * 0x0cu);
    }
    writeU32(inner + 0x00u, 0u);
    writeU32(inner + 0x08u, 0x80000000u);

    u8* allocC = readPtr(container + 0x24u);
    callVoid(readGuestU32(readU32(allocC) + 0x1cu), allocC, readU32(container + 0x04u), 0x1cu);
    writeU32(container + 0x04u, 0u);

    if (outAllocInfo != nullptr) {
        writeU32(outAllocInfo + 0x00u, readU32(container + 0x1cu));
        writeU32(outAllocInfo + 0x04u, readU32(container + 0x20u));
        writeU32(outAllocInfo + 0x08u, readU32(container + 0x24u));
    }
}

s32 readMediaFileTypeOffset(u8* reader, u8* header, u8* outVersion, u8* outOffset64) {
    botw::GuestLocal<be<u32>> chunkIndex(0u);
    if (header == nullptr || outVersion == nullptr || outOffset64 == nullptr) {
        return static_cast<s32>(0xff676984u);
    }

    const s32 findRes =
        static_cast<s32>(callU32(0x03cb616cu, reader, 0x66747970u, 0u, chunkIndex.ptr()));
    if (findRes < 0) {
        return static_cast<s32>(0xff676981u);
    }

    u8* chunkEntry = readPtr(reader + 0x30u) + static_cast<u32>(*chunkIndex.ptr()) * 0x0cu;
    u8* chunkObj = readPtr(chunkEntry + 0x08u);
    writeU32(chunkEntry + 0x04u, 0u);
    writePtr(reader + 0x54u, chunkObj);

    if (chunkObj[0x10] == 0u) {
        const u32 parseRes = callU32(0x03ca8ee8u, reader, chunkObj, header);
        if (parseRes == 0x001e8486u) {
            const u64 base = readU64(header + 0x08u);
            writeU64(outOffset64, base);
            const u64 delta = readU64(header + 0x20u);
            writeU64(outOffset64, base + delta);
            writeU32(outVersion, 8u);
            return 0x001e8486;
        }
        return static_cast<s32>(parseRes);
    }

    const u64 base = static_cast<u64>(readU32(reader + 0x80u));
    writeU64(outOffset64, base);
    const u64 delta = readU64(header + 0x20u);
    writeU64(outOffset64, base + delta);
    writeU32(outVersion, 8u);
    return 0x001e8486;
}

u8* createReflectedMemoryPool(u8* callParam0) {
    const u32 tls = callU32(kTlsGetAddr, kHkTlsKeyAddr);
    const u32 heap = readGuestU32(readGuestU32(tls) + 0x2cu);
    const u32 allocFn = readGuestU32(readGuestU32(heap) + 0x14u);
    u8* pool = callPtr(allocFn, guestPtr(heap), 0x48u);
    if (pool == nullptr) {
        return nullptr;
    }

    callVoid(0x0419d40cu, pool, callParam0);
    writeU32(pool + 0x00u, 0x10410978u);
    writeU32(pool + 0x20u, 0x10410a40u);
    writeU32(pool + 0x2cu, 0x10410a98u);
    writeU32(pool + 0x28u, 0x10410a60u);
    writeU32(pool + 0x1cu, 0x104109f8u);

    u8* arr = pool + 0x30u;
    writeU32(arr + 0x00u, 0u);
    writeU32(arr + 0x04u, 0u);
    writeU32(arr + 0x08u, 0x80000000u);

    botw::GuestLocal<std::array<u8, 4>> localBuf;
    const u32 tmp = callU32(0x041bc838u, localBuf.ptr()->data());
    const u32 val = callU32(0x041b2a90u, 0u, tmp);
    writeU32(pool + 0x44u, val);
    writeU32(pool + 0x3cu, readGuestU32(0x105c9bd8u));
    writeU32(pool + 0x40u, readGuestU32(0x105c9bd4u));
    return pool + 8u;
}

void deactivateWorldBody(u8* world, u8* entity) {
    u8* body = readPtr(entity + 0xc8u);
    writeU32(entity + 0x08u, 0u);
    callVoid(0x040cea5cu, body, entity);

    if (readS16(body + 0x20u) != -1 && readU32(body + 0x50u) == 0u && world[0xc4] != 0u) {
        const u16 idx = readU16(body + 0x20u);
        const u16 auxIdx = readU16(body + 0x22u);
        if ((readU32(body + 0x24u) & 0xc000u) == 0u) {
            u8* arr = readPtr(world + 0x34u);
            const u32 count = readU32(world + 0x38u);
            const u32 lastElem = readU32(arr + static_cast<s32>(count) * 4 - 4);
            writeU32(arr + idx * 4u, lastElem);
            writeU16(readPtr(arr + idx * 4u) + 0x20u, idx);
            writeU32(world + 0x38u, count - 1u);
        } else {
            u8* arr = readPtr(world + 0x28u);
            const u32 count = readU32(world + 0x2cu);
            const u32 lastElem = readU32(arr + static_cast<s32>(count) * 4 - 4);
            writeU32(arr + idx * 4u, lastElem);
            writeU16(readPtr(arr + idx * 4u) + 0x20u, idx);
            writeU32(world + 0x2cu, count - 1u);
        }

        if (auxIdx != 0xffffu) {
            writeU32(readPtr(world + 0x40u) + auxIdx * 4u, 0u);
            writeU16(body + 0x22u, 0xffffu);
        }
        callVoid(readGuestU32(readU32(body) + 0x0cu), body, 3u);
    }
}

s32 addDegenerateMeshFace(u8* mesh, const u8* vertexValPtr, u8 flagByte) {
    const u32 vertexCount = readU32(mesh + 0xe4u);
    s16 vertIdx = 0;
    if (vertexCount == 0u ||
        readU32(meshRecord(readPtr(mesh + 0xe0u), static_cast<s32>(vertexCount - 1u), 4)) !=
            readU32(vertexValPtr)) {
        botw::GuestLocal<be<u32>> localVert(readU32(vertexValPtr));
        vertIdx = static_cast<s16>(callU32(0x0426cd80u, mesh, localVert.ptr()));
    } else {
        vertIdx = static_cast<s16>(vertexCount - 1u);
    }

    const s32 edgeIdx = static_cast<s32>(static_cast<s16>(readU32(mesh + 0xd8u)));
    if (readU32(mesh + 0xd8u) == (readU32(mesh + 0xdcu) & 0x3fffffffu)) {
        callVoid(0x03f76650u, kHkMemoryRouterPtrAddr, mesh + 0xd4u, 8u);
    }
    writeU32(mesh + 0xd8u, readU32(mesh + 0xd8u) + 1u);
    u8* edgePtr = meshRecord(readPtr(mesh + 0xd4u), edgeIdx);
    writeU16(edgePtr + 0u, static_cast<u16>(vertIdx));
    writeU16(edgePtr + 2u, 0xffffu);
    writeU16(edgePtr + 4u, 0xc000u);

    const s32 faceIdx = static_cast<s32>(static_cast<s16>(readU32(mesh + 0xccu)));
    if (readU32(mesh + 0xccu) == (readU32(mesh + 0xd0u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, kHkMemoryRouterPtrAddr, mesh + 0xc8u, 8u);
    }
    writeU32(mesh + 0xccu, readU32(mesh + 0xccu) + 1u);
    u8* facePtr = meshRecord(readPtr(mesh + 0xc8u), faceIdx);
    writeU16(facePtr + 0u, static_cast<u16>(edgeIdx));
    writeU16(facePtr + 2u, static_cast<u16>(edgeIdx));
    facePtr[4] = flagByte;
    return faceIdx;
}

BOTW_EXPORT(0x04271ca8, &splitMeshFaceEdgesForward);
BOTW_EXPORT(0x04271dfc, &splitMeshFaceEdgesReverse);
BOTW_EXPORT(0x040ffbbc, &queryAndApplyCollisionPair);
BOTW_EXPORT(0x041f9320, &createFieldValueWrapper);
BOTW_EXPORT(0x04329c50, &initReflectedClassTypeInfo04329c50);
BOTW_EXPORT(0x03cc8f38, &decodeAacChannelElement);
BOTW_EXPORT(0x03f95d4c, &isValidMatrix3x4);
BOTW_EXPORT(0x04002b94, &registerCollisionAgents04002b94);
BOTW_EXPORT(0x040144cc, &registerCollisionAgents040144cc);
BOTW_EXPORT(0x0401d2a8, &registerCollisionAgents0401d2a8);
BOTW_EXPORT(0x0403729c, &registerCollisionAgents0403729c);
BOTW_EXPORT(0x0404edd4, &registerCollisionAgents0404edd4);
BOTW_EXPORT(0x0403692c, &registerCollisionAgents0403692c);
BOTW_EXPORT(0x04344a38, &getCurrentUnixTimestamp);
BOTW_EXPORT(0x03c77ca8, &readStreamDataChunk);
BOTW_EXPORT(0x04298d84, &mulUint256ByU32);
BOTW_EXPORT(0x03c7ca3c, &initStreamOutputState);
BOTW_EXPORT(0x03c93f50, &prependMediaBufferData);
BOTW_EXPORT(0x04020a1c, &registerCollisionAgents04020a1c);
BOTW_EXPORT(0x03c7c6e0, &processStreamOutputBlock);
BOTW_EXPORT(0x03cead80, &initMediaStreamConfigNode);
BOTW_EXPORT(0x041fa0a0, &resolveReflectedFieldDesc);
BOTW_EXPORT(0x04210514, &approxSinScalar);
BOTW_EXPORT(0x03c7c028, &flushStreamOutputPair);
BOTW_EXPORT(0x03f8ab40, &resetAndFreeContainer);
BOTW_EXPORT(0x03ca8f84, &readMediaFileTypeOffset);
BOTW_EXPORT(0x041a3134, &createReflectedMemoryPool);
BOTW_EXPORT(0x040aae40, &deactivateWorldBody);
BOTW_EXPORT(0x0427107c, &addDegenerateMeshFace);

} // namespace hk
