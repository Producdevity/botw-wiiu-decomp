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

constexpr u32 kTlsGetAddr = 0x04005288u;
constexpr u32 kHkMemoryRouterPtrAddr = 0x105baf54u;
constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(addr);
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline void writeMemberFlags(u32 baseAddr, u8 flag0, u8 flag1, u8 flag2, u8 flag16,
                                              u8 flag17, u8 flag18) {
    writeGuestU8(baseAddr + 0x00u, flag0);
    writeGuestU8(baseAddr + 0x01u, flag1);
    writeGuestU8(baseAddr + 0x02u, flag2);
    writeGuestU8(baseAddr + 0x10u, flag16);
    writeGuestU8(baseAddr + 0x11u, flag17);
    writeGuestU8(baseAddr + 0x12u, flag18);
}

[[maybe_unused]] inline s32 toIntTruncPpc(f32 val) {
    const f64 d = static_cast<f64>(val);
    if (std::isnan(d)) {
        return static_cast<s32>(0x80000000u);
    }
    if (d >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (d <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(d);
}

struct MeshSplitAlloc {
    s16 baseEdge;
    s16 edge1;
    s16 edge2;
    s16 newFaceIdx;
    s16 newVertIdx;
};

[[maybe_unused]] inline MeshSplitAlloc allocateMeshSplitItems(u8* mesh) {
    const s32 edgeCap = static_cast<s32>(readU32(mesh + 0xdcu) & 0x3fffffffu);
    const s32 oldEdgeCount = readS32(mesh + 0xd8u);
    const s32 neededEdges = static_cast<s32>(static_cast<u32>(oldEdgeCount) + 3u);
    const s16 baseEdge = static_cast<s16>(oldEdgeCount);

    if (edgeCap < neededEdges) {
        const s32 doubledCap = static_cast<s32>(static_cast<u32>(edgeCap) << 1u);
        const s32 targetCap = (doubledCap > neededEdges) ? doubledCap : neededEdges;
        callVoid(0x03f7657cu, kHkMemoryRouterPtrAddr, mesh + 0xd4u, static_cast<u32>(targetCap),
                 8u);
    }

    const s16 edge1 = static_cast<s16>(baseEdge + 1);
    const s16 edge2 = static_cast<s16>(baseEdge + 2);
    writeU32(mesh + 0xd8u, readU32(mesh + 0xd8u) + 3u);

    const u32 faceCount = readU32(mesh + 0xccu);
    const s16 newFaceIdx = static_cast<s16>(faceCount);
    if (faceCount == (readU32(mesh + 0xd0u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, kHkMemoryRouterPtrAddr, mesh + 0xc8u, 8u);
    }
    writeU32(mesh + 0xccu, readU32(mesh + 0xccu) + 1u);

    return {baseEdge, edge1, edge2, newFaceIdx, 0};
}

[[maybe_unused]] inline s16 resolveOrInsertMeshVertex(u8* mesh, u32 newVertexVal) {
    const u32 vertexCount = readU32(mesh + 0xe4u);
    if (vertexCount != 0u &&
        readU32(readPtr(mesh + 0xe0u) + (vertexCount - 1u) * 4u) == newVertexVal) {
        return static_cast<s16>(vertexCount - 1u);
    }
    botw::GuestLocal<be<u32>> vertexValLocal;
    *vertexValLocal.ptr() = newVertexVal;
    return static_cast<s16>(callU32(0x0426cd80u, mesh, vertexValLocal.ptr()));
}

[[maybe_unused]] inline void writeCollisionDescHeader(u8* outDesc, u32 res, u32 tag, u8 flag24,
                                                      const u8* srcInfo) {
    writeU32(outDesc + 0x00u, res);
    writeU32(outDesc + 0x10u, readU32(srcInfo + 0x00u));
    writeU32(outDesc + 0x14u, readU32(srcInfo + 0x04u));
    writeU32(outDesc + 0x04u, tag);
    writeU32(outDesc + 0x0cu, static_cast<u32>(flag24));
    writeU32(outDesc + 0x18u, readU32(srcInfo + 0x14u));
    writeU32(outDesc + 0x1cu, readU32(srcInfo + 0x1cu));
    writeU32(outDesc + 0x28u, readU32(srcInfo + 0x20u));
    writeU32(outDesc + 0x2cu, readU32(srcInfo + 0x24u));
    writeU32(outDesc + 0x30u, 0u);
    writeU32(outDesc + 0x34u, readU32(srcInfo + 0x28u));
    writeU32(outDesc + 0x20u, 0u);
    writeU32(outDesc + 0x38u, readU32(srcInfo + 0x2cu));
    writeU32(outDesc + 0x3cu, readU32(srcInfo + 0x30u));
}

[[maybe_unused]] inline void initResolvedFieldDesc(u8* ctx, u8* key, u8* outDesc, u32 lookupFn,
                                                   u32 resolveFn) {
    u8* entry = callPtr(lookupFn, readPtr(ctx + 0x0cu));
    u8* owner = readPtr(ctx + 0x10u);
    const u32 ownerFn6c = readGuestU32(readU32(owner) + 0x6cu);
    u8* infoObj = callPtr(ownerFn6c, owner);

    writeU32(outDesc + 0x00u, readU32(entry + 0x00u));
    writePtr(outDesc + 0x04u, ctx);

    if (((readU16(entry + 0x10u) >> 10u) & 1u) != 0u && owner[0x2cu] == 0u) {
        writeU32(outDesc + 0x08u, readU32(infoObj + 0x10u));
        writeU32(outDesc + 0x0cu, callU32(resolveFn, readPtr(ctx + 0x0cu), key));
        return;
    }

    u32 resolvedType = callU32(0x03f7a03cu, entry);
    if (resolvedType != 0u) {
        const u32 attrVal = callU32(0x03f7a080u, entry, readGuestU32(0x10480994u));
        if (attrVal != 0u) {
            botw::GuestLocal<std::array<u8, 16>> splitBuf;
            callVoid(0x0428b72cu, splitBuf.ptr()->data(), guestPtr(attrVal), guestPtr(0x10415af4u));
            u8* subMgr = readPtr(owner + 0x08u);
            const u32 firstStr = readU32(callPtr(0x0428b81cu, splitBuf.ptr()->data(), 0u));
            resolvedType = callU32(readGuestU32(readU32(subMgr) + 0x34u), subMgr, firstStr);
        } else {
            const u32 typeName = callU32(0x03f787e0u, guestPtr(resolvedType));
            if (callU32(0x03f99f4cu, typeName, guestPtr(0x10415b00u)) == 0u) {
                u8* subMgr = readPtr(owner + 0x08u);
                resolvedType =
                    callU32(readGuestU32(readU32(subMgr) + 0x34u), subMgr, guestPtr(0x10415a94u));
            }
        }
    }

    const u32 ownerFnD4 = readGuestU32(readU32(owner) + 0xd4u);
    const u32 extraArg = callU32(0x03f79c34u, entry);
    const u32 fieldRes = callU32(ownerFnD4, owner, static_cast<u32>(entry[0x0cu]),
                                 static_cast<u32>(entry[0x0du]), resolvedType, extraArg);
    writeU32(outDesc + 0x08u, fieldRes);
    writeU32(outDesc + 0x0cu, callU32(resolveFn, readPtr(ctx + 0x0cu), key));
}

struct KeyValuePair {
    be<u32> value;
    gptr<u8> ptr;
};

} // namespace

namespace hk {

void initReflectedClassTypeInfo04263c64() {
    const u32 val0 = readGuestU32(0x104299a8u);
    const u32 val1 = readGuestU32(0x104299acu);
    const u32 val2 = readGuestU32(0x104299b0u);
    const u32 val3 = readGuestU32(0x104299b4u);
    const u32 val4 = readGuestU32(0x104299b8u);
    const u32 val5 = readGuestU32(0x104299bcu);
    const u32 val6 = readGuestU32(0x104299c0u);

    writeVec4U32(0x105ce6e0u, val0, val1, val0, val2);
    writeVec4U32(0x105ce6f0u, val0, val1, val0, val2);
    writeVec4U32(0x105ce700u, val3, val1, val3, val2);
    writeVec4U32(0x105ce710u, val3, val1, val3, val4);
    writeVec4U32(0x105ce720u, val5, val4, val5, val4);
    writeVec4U32(0x105ce730u, val5, val4, val5, val4);
    writeVec4U32(0x105ce740u, val3, val1, val3, val4);
    writeVec4U32(0x105ce750u, val3, val1, val3, val4);
    writeVec4U32(0x105ce760u, val3, val1, val3, val4);
    writeVec4U32(0x105ce770u, val5, val4, val5, val4);
    writeVec4U32(0x105ce780u, val5, val4, val5, val4);
    writeVec4U32(0x105ce790u, val3, val6, val3, val6);

    writeGuestU8(0x105ce7a0u, 1u);
    writeGuestU8(0x105ce7a1u, 1u);
    writeGuestU8(0x105ce7a2u, 1u);
    writeGuestU8(0x105ce7a3u, 1u);
    writeGuestU8(0x105ce7a4u, 5u);
    writeGuestU8(0x105ce7a5u, 5u);
    writeGuestU8(0x105ce7a6u, 5u);
    writeGuestU8(0x105ce7a7u, 5u);
    writeGuestU8(0x105ce7a8u, 2u);

    hk::registerHkClass(0x105ce698u, 0x104299c4u, 0u, 0x38u, 0u, 0u, 0u, 0u, 0x10429f08u, 0x0eu,
                        0x1042a058u, 0u, 0u, 9u);

    writeGuestU32(0x105ce6c8u, 0x104299c4u);
    writeGuestU32(0x105ce6ccu, 0x104299e8u);
    writeGuestU32(0x105ce6d0u, 0x04263c5cu);
    writeGuestU32(0x105ce6d4u, 0x04263c60u);
    writeGuestU32(0x105ce6d8u, 0u);
    writeGuestU32(0x105ce6dcu, 0x38u);
}

void initReflectedClassTypeInfo0428a8e8() {
    const u32 val0 = readGuestU32(0x1043580cu);
    const u32 val1 = readGuestU32(0x10435810u);
    const u32 val2 = readGuestU32(0x10435814u);
    const u32 val3 = readGuestU32(0x10435818u);

    writeVec4U32(0x105d1070u, val0, val1, val0, val1);
    writeVec4U32(0x105d1080u, val0, val1, val0, val1);
    writeVec4U32(0x105d1090u, val0, val1, val0, val1);
    writeVec4U32(0x105d10a0u, val0, val1, val0, val1);
    writeVec4U32(0x105d10b0u, val0, val1, val0, val1);
    writeVec4U32(0x105d10c0u, val0, val2, val0, val3);
    writeVec4U32(0x105d10d0u, val0, val2, val0, val3);
    writeVec4U32(0x105d10e0u, val0, val1, val0, val1);
    writeVec4U32(0x105d10f0u, val0, val2, val0, val3);
    writeVec4U32(0x105d1100u, val0, val2, val0, val3);
    writeVec4U32(0x105d1110u, val0, val3, val0, val1);
    writeVec4U32(0x105d1120u, val0, val3, val0, val1);

    hk::registerHkClass(0x105d0fe0u, 0x1043581cu, 0u, 0x30u, 0u, 0u, 0u, 0u, 0x10435b74u, 0x0cu,
                        0x10435c94u, 0u, 0u, 0u);

    writeGuestU32(0x105d1010u, 0x1043581cu);
    writeGuestU32(0x105d1014u, 0x10435844u);
    writeGuestU32(0x105d1018u, 0x0428a8dcu);
    writeGuestU32(0x105d101cu, 0x0428a8e0u);
    writeGuestU32(0x105d1020u, 0u);
    writeGuestU32(0x105d1024u, 0x30u);

    hk::registerHkClass(0x105d1028u, 0x10435870u, 0u, 1u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);

    writeGuestU32(0x105d1058u, 0x10435870u);
    writeGuestU32(0x105d105cu, 0x1043588cu);
    writeGuestU32(0x105d1060u, 0u);
    writeGuestU32(0x105d1064u, 0x0428a8e4u);
    writeGuestU32(0x105d1068u, 0u);
    writeGuestU32(0x105d106cu, 1u);
}

void initReflectedClassTypeInfo04326e44() {
    const u32 val0 = readGuestU32(0x104507c4u);
    const u32 val1 = readGuestU32(0x104507c8u);
    const u32 val2 = readGuestU32(0x104507ccu);
    const u32 val3 = readGuestU32(0x104507d0u);
    const u32 val4 = readGuestU32(0x104507d4u);
    const u32 val5 = readGuestU32(0x104507d8u);
    const u32 val6 = readGuestU32(0x104507dcu);
    const u32 val7 = readGuestU32(0x104507e0u);

    for (u32 i = 0u; i < 6u; ++i) {
        const u8 flag16 = (i == 3u) ? 1u : 0u;
        writeMemberFlags(0x10484b94u + i * 0x14u, 1u, 1u, 0u, flag16, 0u, 0u);
    }

    writeVec4U32(0x105d8ef0u, val0, val1, val0, val2);
    writeVec4U32(0x105d8f00u, val0, val3, val0, val1);
    writeVec4U32(0x105d8f10u, val0, val4, val0, val1);
    writeVec4U32(0x105d8f20u, val0, val3, val0, val5);
    writeVec4U32(0x105d8f30u, 0u, 100u, 0u, 100u);
    writeVec4U32(0x105d8f40u, val6, val7, val6, val7);
    writeGuestU8(0x105d8f50u, 1u);
    writeGuestU8(0x105d8f51u, 4u);

    hk::registerHkClass(0x105d8ea8u, 0x104507e4u, 0x105d932cu, 0x60u, 0u, 0u, 0u, 0u, 0x104509fcu,
                        7u, 0x104508b0u, 0u, 0u, 0u);
    const u32 classObj = callU32(0x0420ce94u, 0x10454e74u);

    writeGuestU32(0x105d8ed8u, 0x104507e4u);
    writeGuestU32(0x105d8edcu, 0x104507f0u);
    writeGuestU32(0x105d8ee0u, 0x04326ba0u);
    writeGuestU32(0x105d8ee4u, 0x04326e30u);
    writeGuestU32(0x105d8ee8u, classObj);
    writeGuestU32(0x105d8eecu, 0x60u);
}

void initAudioWorkBuffers(u8* ctx) {
    callVoid(0x03ccc6acu, callPtr(0x03cd5888u, ctx), 0u, 0xc00u);
    callVoid(0x03ccc6acu, callPtr(0x03cd5894u, ctx), 0u, 0x1800u);
    callVoid(0x03ccc6acu, callPtr(0x03cd7d0cu, ctx), 0u, 0xc00u);
    callVoid(0x03ccc6acu, callPtr(0x03cd7d18u, ctx), 0u, 0x30u);
    callVoid(0x03ccc688u, callPtr(0x03cd7d24u, ctx), 0u, 0xc0u);

    botw::GuestLocal<gptr<u8>> cursor;
    *cursor.ptr() = ctx + 0x195e4u;
    writePtr(ctx + 0x12464u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 200u));
    writePtr(ctx + 0x12468u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 200u));
    writePtr(ctx + 0x1246cu, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x13cu));
    writePtr(ctx + 0x12470u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x5cu));

    *cursor.ptr() = ctx + 0x195e4u;
    writePtr(ctx + 0x12474u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x200u));
    writePtr(ctx + 0x12478u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x50u));
    writePtr(ctx + 0x1247cu, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x100u));
    writePtr(ctx + 0x12480u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x28u));

    u8* splitBlock = callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x200u);
    u8* savedCursor = *cursor.ptr();
    writePtr(ctx + 0x12494u, splitBlock);
    writePtr(ctx + 0x12498u, splitBlock + 0x100u);
    writePtr(ctx + 0x12484u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x80u));

    *cursor.ptr() = savedCursor;
    writePtr(ctx + 0x12488u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x100u));
    writePtr(ctx + 0x1248cu, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x80u));
    writePtr(ctx + 0x12490u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x80u));

    *cursor.ptr() = savedCursor;
    writePtr(ctx + 0x1249cu, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0xc4u));
    writePtr(ctx + 0x124a0u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x170u));
    writePtr(ctx + 0x124a4u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x9cu));
    writePtr(ctx + 0x124a8u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x40u));
    writePtr(ctx + 0x124acu, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x188u));
    writePtr(ctx + 0x124b0u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0xb8u));
    writePtr(ctx + 0x124b4u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x40u));
    writePtr(ctx + 0x124b8u, callPtr(0x03ccc718u, ctx, cursor.ptr(), 0x40u));
}

void initVoxelGridQuery(u8* query, u8* grid, const u8* aabb, u32 tag) {
    writeU32(query + 0x00u, tag);
    writePtr(query + 0x30u, grid);

    const f32 originX = readF32(grid + 0x10u);
    const f32 originY = readF32(grid + 0x14u);
    const f32 originZ = readF32(grid + 0x18u);
    const f32 scale = readF32(grid + 0x1cu);

    const s32 minX = static_cast<s32>(
        static_cast<u32>(toIntTruncPpc((readF32(aabb + 0x00u) - originX) * scale)) - 1u);
    const s32 maxX = static_cast<s32>(
        static_cast<u32>(toIntTruncPpc((readF32(aabb + 0x10u) - originX) * scale)) + 1u);
    const s32 minY = static_cast<s32>(
        static_cast<u32>(toIntTruncPpc((readF32(aabb + 0x04u) - originY) * scale)) - 1u);
    const s32 maxY = static_cast<s32>(
        static_cast<u32>(toIntTruncPpc((readF32(aabb + 0x14u) - originY) * scale)) + 1u);
    const s32 minZ = static_cast<s32>(
        static_cast<u32>(toIntTruncPpc((readF32(aabb + 0x08u) - originZ) * scale)) - 1u);
    const s32 maxZ = static_cast<s32>(
        static_cast<u32>(toIntTruncPpc((readF32(aabb + 0x18u) - originZ) * scale)) + 1u);

    writeU32(query + 0x20u, static_cast<u32>(minX));
    writeU32(query + 0x10u, static_cast<u32>(maxX));
    writeU32(query + 0x24u, static_cast<u32>(minY));
    writeU32(query + 0x14u, static_cast<u32>(maxY));
    writeU32(query + 0x28u, static_cast<u32>(minZ));
    writeU32(query + 0x18u, static_cast<u32>(maxZ));

    botw::GuestLocal<std::array<u8, 0x38>> gridBounds;
    u8* bounds = gridBounds.ptr()->data();
    writeU32(bounds + 0x00u, static_cast<u32>((maxX >> 16) + 1));
    writeU32(bounds + 0x04u, static_cast<u32>((maxY >> 16) + 1));
    writeU32(bounds + 0x08u, static_cast<u32>((maxZ >> 16) + 1));
    writeU32(bounds + 0x10u, static_cast<u32>(minX >> 16));
    writeU32(bounds + 0x14u, static_cast<u32>(minY >> 16));
    writeU32(bounds + 0x18u, static_cast<u32>(minZ >> 16));
    for (u32 off = 0x20u; off <= 0x34u; off += 4u) {
        writeU32(bounds + off, 0u);
    }

    u8* dataPtr = readPtr(grid + 0x20u);
    writeU32(query + 0x34u, (*dataPtr == 0x0du) ? 0xffffffffu : 0u);
    callVoid(0x0431d164u, query, bounds, dataPtr, 0u);
}

void computeWorldTransform(u8* node, u8* outTransform) {
    const u32 getParentFn = readGuestU32(readU32(node) + 0x54u);
    if (callPtr(getParentFn, node) == nullptr) {
        const u32 getLocalFn = readGuestU32(readU32(node) + 0x2cu);
        callVoid(getLocalFn, node, outTransform);
        return;
    }

    u8* parent = callPtr(readGuestU32(readU32(node) + 0x54u), node);
    const u32 getGrandparentFn = readGuestU32(readU32(parent) + 0x54u);
    if (callPtr(getGrandparentFn, parent) == nullptr) {
        botw::GuestLocal<std::array<u8, 64>> parentTransform;
        botw::GuestLocal<std::array<u8, 64>> localTransform;
        callVoid(readGuestU32(readU32(parent) + 0x2cu), parent, parentTransform.ptr()->data());
        callVoid(readGuestU32(readU32(node) + 0x2cu), node, localTransform.ptr()->data());
        callVoid(0x03f9f7a8u, outTransform, parentTransform.ptr()->data(),
                 localTransform.ptr()->data());
        return;
    }

    u8* grandparent = callPtr(readGuestU32(readU32(parent) + 0x54u), parent);
    botw::GuestLocal<std::array<u8, 64>> ancestorTransform;
    botw::GuestLocal<std::array<u8, 64>> parentLocalTransform;
    botw::GuestLocal<std::array<u8, 64>> combinedParentTransform;
    botw::GuestLocal<std::array<u8, 64>> localTransform;

    callVoid(0x03fa4f38u, grandparent, ancestorTransform.ptr()->data());
    callVoid(readGuestU32(readU32(parent) + 0x2cu), parent, parentLocalTransform.ptr()->data());
    callVoid(0x03f9f7a8u, combinedParentTransform.ptr()->data(), ancestorTransform.ptr()->data(),
             parentLocalTransform.ptr()->data());
    callVoid(readGuestU32(readU32(node) + 0x2cu), node, localTransform.ptr()->data());
    callVoid(0x03f9f7a8u, outTransform, combinedParentTransform.ptr()->data(),
             localTransform.ptr()->data());
}

bool initIntTrianglePlane(u8* vert0, u8* vert1, u8* vert2, u8* outTri) {
    writePtr(outTri + 0x10u, vert2);
    writePtr(outTri + 0x0cu, vert1);
    writeU32(outTri + 0x40u, 0u);
    writePtr(outTri + 0x08u, vert0);
    writeU32(outTri + 0x44u, 0xffffffffu);

    writeU32(vert0 + 0x30u, readU32(vert0 + 0x30u) + 1u);
    writeU32(vert1 + 0x30u, readU32(vert1 + 0x30u) + 1u);
    writeU32(vert2 + 0x30u, readU32(vert2 + 0x30u) + 1u);

    const u32 v0x = readU32(vert0 + 0x20u);
    const u32 v0y = readU32(vert0 + 0x24u);
    const u32 v0z = readU32(vert0 + 0x28u);

    const u32 e1x = readU32(vert1 + 0x20u) - v0x;
    const u32 e1y = readU32(vert1 + 0x24u) - v0y;
    const u32 e1z = readU32(vert1 + 0x28u) - v0z;

    const u32 e2x = readU32(vert2 + 0x20u) - v0x;
    const u32 e2y = readU32(vert2 + 0x24u) - v0y;
    const u32 e2z = readU32(vert2 + 0x28u) - v0z;

    const u32 nx = e1y * e2z - e1z * e2y;
    const u32 ny = e1z * e2x - e1x * e2z;
    const u32 nz = e1x * e2y - e1y * e2x;

    writeU32(outTri + 0x20u, nx);
    writeU32(outTri + 0x24u, ny);
    writeU32(outTri + 0x28u, nz);
    writeU32(outTri + 0x30u, 0u);
    writeU32(outTri + 0x34u, 0u);

    if ((nx | ny | nz) == 0u) {
        return false;
    }

    const u64 p0 = static_cast<u64>(static_cast<s64>(static_cast<s32>(v0x)) *
                                    static_cast<s64>(static_cast<s32>(nx)));
    const u64 p1 = static_cast<u64>(static_cast<s64>(static_cast<s32>(v0y)) *
                                    static_cast<s64>(static_cast<s32>(ny)));
    const u64 p2 = static_cast<u64>(static_cast<s64>(static_cast<s32>(v0z)) *
                                    static_cast<s64>(static_cast<s32>(nz)));
    writeU64(outTri + 0x30u, 0ull - (p0 + p1 + p2));
    return true;
}

u8* dispatchCollisionPairCommand(u8* ctx, u8* cmd, u8* outArg) {
    const u32 val8 = readU32(cmd + 8u);
    u8* mgr = readPtr(ctx + 0x10u);
    const u32 val4 = readU32(cmd + 4u);
    u8* filter = readPtr(mgr + 0x10u);

    const u32 checkFn = readGuestU32(readU32(filter) + 0x44u);
    const u32 checkRes = callU32(checkFn, filter, mgr, readPtr(ctx + 0x00u), readPtr(ctx + 0x04u),
                                 readPtr(ctx + 0x08u), readPtr(ctx + 0x0cu), val4, val8);
    if (((checkRes >> 24u) & 0xffu) == 0u) {
        const u32 failFn = readGuestU32(readU32(mgr) + static_cast<u32>(cmd[1]) * 0x40u + 0x19e4u);
        callVoid(failFn, cmd, outArg, readPtr(ctx + 0x14u), readPtr(ctx + 0x18u));
        return cmd;
    }

    const u32 handlerFn = readGuestU32(readU32(mgr) + static_cast<u32>(cmd[1]) * 0x40u + 0x19f8u);
    if (handlerFn != 0u) {
        botw::GuestLocal<std::array<u8, 512>> scratch3;
        botw::GuestLocal<std::array<u8, 512>> scratch2;
        u8* obj3 = readPtr(ctx + 0x0cu);
        const u32 res3 =
            callU32(readGuestU32(readU32(obj3) + 0x34u), obj3, val8, scratch3.ptr()->data());
        u8* obj2 = readPtr(ctx + 0x08u);
        const u32 res2 =
            callU32(readGuestU32(readU32(obj2) + 0x34u), obj2, val4, scratch2.ptr()->data());

        botw::GuestLocal<std::array<u8, 24>> argBufA;
        botw::GuestLocal<std::array<u8, 24>> argBufB;
        u8* ctx1 = readPtr(ctx + 0x04u);
        u8* ctx0 = readPtr(ctx + 0x00u);

        writeU32(argBufA.ptr()->data() + 0x00u, res3);
        writeU32(argBufA.ptr()->data() + 0x04u, val8);
        writeU32(argBufA.ptr()->data() + 0x08u, readU32(ctx1 + 8u));
        writePtr(argBufA.ptr()->data() + 0x0cu, ctx1);

        writeU32(argBufB.ptr()->data() + 0x00u, res2);
        writeU32(argBufB.ptr()->data() + 0x04u, val4);
        writeU32(argBufB.ptr()->data() + 0x08u, readU32(ctx0 + 8u));
        writePtr(argBufB.ptr()->data() + 0x0cu, ctx0);

        u8* ptrA = argBufA.ptr()->data();
        u8* ptrB = argBufB.ptr()->data();
        u8 flags = cmd[0];
        if ((flags & 8u) != 0u) {
            botw::GuestLocal<u8> flagByte(0u);
            botw::GuestLocal<std::array<u8, 64>> tmpA64;
            botw::GuestLocal<std::array<u8, 64>> tmpB64;
            botw::GuestLocal<std::array<u8, 704>> tmpA704;
            botw::GuestLocal<std::array<u8, 704>> tmpB704;
            ptrA = callPtr(0x03ff2c50u, ptrA, tmpA64.ptr()->data(), tmpA704.ptr()->data(), 4u,
                           flagByte.ptr());
            ptrB = callPtr(0x03ff2c50u, ptrB, tmpB64.ptr()->data(), tmpB704.ptr()->data(), 4u,
                           flagByte.ptr());
            flags = cmd[0];
        }

        const u8 mode = flags & 7u;
        if (mode != 3u && mode != 5u) {
            callVoid(handlerFn, cmd, outArg, ptrB, ptrA, mgr, readPtr(ctx + 0x14u),
                     readPtr(ctx + 0x18u));
        } else {
            callVoid(handlerFn, cmd, outArg, ptrA, ptrB, mgr, readPtr(ctx + 0x14u),
                     readPtr(ctx + 0x18u));
        }
    }
    return cmd + cmd[3];
}

s32 insertMeshFaceVertexSecondEdge(u8* mesh, s32 faceIdx, const u8* newVertexValPtr) {
    const u32 newVertexVal = readU32(newVertexValPtr);
    const MeshSplitAlloc alloc = allocateMeshSplitItems(mesh);

    u8* faces = readPtr(mesh + 0xc8u);
    u8* edges = readPtr(mesh + 0xd4u);
    u8* targetFace = faces + faceIdx * 8;
    const s16 oldEdge1 = readS16(targetFace + 2u);
    const s16 newVertIdx = resolveOrInsertMeshVertex(mesh, newVertexVal);

    u8* oldEdge1Ptr = edges + static_cast<s32>(oldEdge1) * 8;
    u8* newEdge0Ptr = edges + static_cast<s32>(alloc.baseEdge) * 8;
    u8* newEdge1Ptr = edges + static_cast<s32>(alloc.edge1) * 8;
    u8* newEdge2Ptr = edges + static_cast<s32>(alloc.edge2) * 8;

    writeU16(oldEdge1Ptr + 2u, static_cast<u16>(alloc.baseEdge));
    writeU16(oldEdge1Ptr + 4u,
             static_cast<u16>((static_cast<u16>(alloc.edge2) & 0x3fffu) | 0x8000u));
    writeU16(newEdge0Ptr + 0u, static_cast<u16>(newVertIdx));
    writeU16(newEdge0Ptr + 4u, 0xc000u);
    writeU16(newEdge0Ptr + 2u, 0xffffu);

    const u16 oldEdge1Vert = readU16(oldEdge1Ptr + 0u);
    writeU16(newEdge1Ptr + 4u, 0xc000u);
    writeU16(newEdge1Ptr + 0u, oldEdge1Vert);
    writeU16(newEdge1Ptr + 2u, 0xffffu);
    writeU16(newEdge2Ptr + 0u, static_cast<u16>(newVertIdx));
    writeU16(newEdge2Ptr + 4u, static_cast<u16>((static_cast<u16>(oldEdge1) & 0x3fffu) | 0x8000u));
    writeU16(newEdge2Ptr + 2u, static_cast<u16>(alloc.edge1));

    writeU16(targetFace + 2u, static_cast<u16>(alloc.baseEdge));

    u8* newFacePtr = readPtr(mesh + 0xc8u) + static_cast<s32>(alloc.newFaceIdx) * 8;
    writeU16(newFacePtr + 0u, static_cast<u16>(alloc.edge2));
    writeU16(newFacePtr + 2u, static_cast<u16>(alloc.edge1));
    newFacePtr[4] = targetFace[4];
    return static_cast<s32>(alloc.newFaceIdx);
}

s32 insertMeshFaceVertexFirstEdge(u8* mesh, s32 faceIdx, const u8* newVertexValPtr) {
    const u32 newVertexVal = readU32(newVertexValPtr);
    const MeshSplitAlloc alloc = allocateMeshSplitItems(mesh);

    u8* faces = readPtr(mesh + 0xc8u);
    u8* edges = readPtr(mesh + 0xd4u);
    u8* targetFace = faces + faceIdx * 8;
    const s16 oldEdge0 = readS16(targetFace + 0u);
    const s16 newVertIdx = resolveOrInsertMeshVertex(mesh, newVertexVal);

    u8* oldEdge0Ptr = edges + static_cast<s32>(oldEdge0) * 8;
    u8* newEdge0Ptr = edges + static_cast<s32>(alloc.baseEdge) * 8;
    u8* newEdge1Ptr = edges + static_cast<s32>(alloc.edge1) * 8;
    u8* newEdge2Ptr = edges + static_cast<s32>(alloc.edge2) * 8;

    writeU16(newEdge0Ptr + 0u, static_cast<u16>(newVertIdx));
    writeU16(newEdge0Ptr + 2u, static_cast<u16>(oldEdge0));
    writeU16(newEdge0Ptr + 4u,
             static_cast<u16>((static_cast<u16>(alloc.edge1) & 0x3fffu) | 0x8000u));

    const u16 oldEdge0Vert = readU16(oldEdge0Ptr + 0u);
    writeU16(newEdge1Ptr + 2u, static_cast<u16>(alloc.edge2));
    writeU16(newEdge1Ptr + 4u,
             static_cast<u16>((static_cast<u16>(alloc.baseEdge) & 0x3fffu) | 0x8000u));
    writeU16(newEdge1Ptr + 0u, oldEdge0Vert);
    writeU16(newEdge2Ptr + 4u, 0xc000u);
    writeU16(newEdge2Ptr + 2u, 0xffffu);
    writeU16(newEdge2Ptr + 0u, static_cast<u16>(newVertIdx));

    writeU16(targetFace + 0u, static_cast<u16>(alloc.baseEdge));

    u8* newFacePtr = readPtr(mesh + 0xc8u) + static_cast<s32>(alloc.newFaceIdx) * 8;
    writeU16(newFacePtr + 0u, static_cast<u16>(alloc.edge1));
    writeU16(newFacePtr + 2u, static_cast<u16>(alloc.edge2));
    newFacePtr[4] = targetFace[4];
    return static_cast<s32>(alloc.newFaceIdx);
}

u8* dispatchCollisionSingleCommand(u8* ctx, u8* cmd, u8* outArg) {
    u8* mgr = readPtr(ctx + 0x10u);
    u8* filter = readPtr(mgr + 0x10u);
    const u32 val8 = readU32(cmd + 8u);

    const u32 checkFn = readGuestU32(readU32(filter) + 0x3cu);
    const u32 checkRes = callU32(checkFn, filter, mgr, readPtr(ctx + 0x00u), readPtr(ctx + 0x04u),
                                 readPtr(ctx + 0x0cu), val8);
    if (((checkRes >> 24u) & 0xffu) == 0u) {
        const u32 failFn = readGuestU32(readU32(mgr) + static_cast<u32>(cmd[1]) * 0x40u + 0x19e4u);
        callVoid(failFn, cmd, outArg, readPtr(ctx + 0x14u), readPtr(ctx + 0x18u));
        return cmd;
    }

    const u32 handlerFn = readGuestU32(readU32(mgr) + static_cast<u32>(cmd[1]) * 0x40u + 0x19f8u);
    if (handlerFn != 0u) {
        botw::GuestLocal<std::array<u8, 512>> scratch3;
        u8* obj3 = readPtr(ctx + 0x0cu);
        const u32 res3 =
            callU32(readGuestU32(readU32(obj3) + 0x34u), obj3, val8, scratch3.ptr()->data());

        botw::GuestLocal<std::array<u8, 24>> argBufA;
        u8* ctx1 = readPtr(ctx + 0x04u);
        writeU32(argBufA.ptr()->data() + 0x00u, res3);
        writeU32(argBufA.ptr()->data() + 0x04u, val8);
        writeU32(argBufA.ptr()->data() + 0x08u, readU32(ctx1 + 8u));
        writePtr(argBufA.ptr()->data() + 0x0cu, ctx1);

        u8* ptrA = argBufA.ptr()->data();
        u8* ctx0 = readPtr(ctx + 0x00u);
        u8 flags = cmd[0];
        if ((flags & 8u) != 0u) {
            botw::GuestLocal<u8> flagByte(0u);
            botw::GuestLocal<std::array<u8, 64>> tmp64;
            botw::GuestLocal<std::array<u8, 704>> tmp704;
            ptrA = callPtr(0x03ff2c50u, ptrA, tmp64.ptr()->data(), tmp704.ptr()->data(), 4u,
                           flagByte.ptr());
            flags = cmd[0];
        }

        const u8 mode = flags & 7u;
        if (mode != 3u && mode != 5u) {
            callVoid(handlerFn, cmd, outArg, ctx0, ptrA, mgr, readPtr(ctx + 0x14u),
                     readPtr(ctx + 0x18u));
        } else {
            callVoid(handlerFn, cmd, outArg, ptrA, ctx0, mgr, readPtr(ctx + 0x14u),
                     readPtr(ctx + 0x18u));
        }
    }
    return cmd + cmd[3];
}

u32 replaceNamedEntry(u8* table, u8* newEntry, u8* typeObj) {
    const u32 typeName = callU32(0x03f787e0u, typeObj);
    if (callU32(0x03f99f4cu, typeName, guestPtr(0x1041640cu)) != 0u) {
        return 1u;
    }

    const u32 entryKey = callU32(0x03f787e0u, newEntry);
    u8* existing = callPtr(0x03f9bf30u, table + 0x38u, entryKey, 0u);
    if (existing == nullptr) {
        const u32 insertKey = callU32(0x03f787e0u, newEntry);
        callVoid(0x03f9b7e8u, table + 0x38u, insertKey, newEntry);
        return 1u;
    }

    const u32 newSize = callU32(0x03f79340u, newEntry, 0u);
    const u32 existingSize = callU32(0x03f79340u, existing, 0u);
    if (newSize != existingSize) {
        botw::GuestLocal<std::array<u8, 24>> streamHdr;
        botw::GuestLocal<std::array<u8, 512>> streamBuf;
        callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
        const u32 errKey = callU32(0x03f787e0u, newEntry);
        u32 stream = callU32(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x10416414u));
        stream = callU32(0x03f94c18u, stream, errKey);
        callVoid(0x03f94c18u, stream, guestPtr(0x1041643cu));
        const s32 reportRes = static_cast<s32>(callU32(
            0x03f7bebcu, 0x2518721cu, streamBuf.ptr()->data(), guestPtr(0x104164a0u), 0xb7u));
        if (reportRes != 0) {
#if BOTW_GUEST_LAYOUT
            *botw::guest_to_host<volatile u8>(0u) = 0u;
#endif
        }
        callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
    }

    const u32 idx = callU32(0x03e5bdf0u, table + 0x14u, existing, 0xffffffffu);
    callVoid(0x03e5b960u, table + 0x14u, kHkMemoryRouterPtrAddr, newEntry, idx);
    callVoid(0x03e5b960u, table + 0x48u, kHkMemoryRouterPtrAddr, newEntry, existing);
    return 0u;
}

u8* createCollisionAgent(u8* bodyA, u8* bodyB, u8* dispatchTbl, u8* agentMgr) {
    const u32 tls = callU32(kTlsGetAddr, kHkTlsKeyAddr);
    const u32 tlsObj = readGuestU32(tls);
    const u32 heap = readGuestU32(tlsObj + 0x2cu);
    const u32 allocFn = readGuestU32(readGuestU32(heap) + 0x14u);
    u8* agent = callPtr(allocFn, guestPtr(heap), 0x14u);
    if (agent == nullptr) {
        return nullptr;
    }

    writeU32(agent + 0x04u, 0xffff0001u);
    writePtr(agent + 0x08u, agentMgr);
    writeU32(agent + 0x00u, 0x10400e30u);

    botw::GuestLocal<std::array<u8, 24>> agentInput;
    u8* inputData = agentInput.ptr()->data();
    u8* bodyAShape = readPtr(readPtr(bodyA + 0x00u) + 0x10u);
    writePtr(inputData + 0x00u, bodyAShape);
    writeU32(inputData + 0x04u, 0xffffffffu);
    writeU32(inputData + 0x08u, readU32(bodyA + 0x08u));
    writePtr(inputData + 0x0cu, bodyA);

    const u32 vtblAddr = readU32(dispatchTbl);
    const u32 typeA = bodyAShape[8];
    const u32 typeB = readPtr(bodyB + 0x00u)[8];
    const u32 tableOff = (readU32(dispatchTbl + 0x18u) == 0u) ? 0x1a0u : 0x669u;
    const u32 slotIdx = readGuestU8(vtblAddr + tableOff + typeA * 0x23u + typeB);
    const u32 createFn = readGuestU32(vtblAddr + slotIdx * 0x14u + 0xb34u);
    const u32 childAgent = callU32(createFn, inputData, bodyB, dispatchTbl, agentMgr);

    writeU32(agent + 0x0cu, childAgent);
    writeU32(agent + 0x10u, 0u);
    return agent;
}

u32 advanceBatchCursor(u8* unused0, u8* unused1, u8* src, u8* dst) {
    (void)unused0;
    (void)unused1;

    std::array<u8, 0x80> copyBuf{};
    std::memcpy(copyBuf.data(), src, copyBuf.size());
    std::memcpy(dst, copyBuf.data(), copyBuf.size());

    const u8 mode = src[0];
    if (mode == 0u) {
        const s32 step = readS32(src + 0x20u);
        if (step < readS32(src + 0x28u)) {
            writeU32(dst + 0x28u, static_cast<u32>(step));
            writeU32(src + 0x28u, static_cast<u32>(readS32(src + 0x28u) - step));
            writeU32(src + 0x24u, readU32(src + 0x24u) + static_cast<u32>(step) * 0x50u);
            return 1u;
        }
    } else if (mode == 1u) {
        const s32 step = readS32(src + 0x20u);
        if (step < readS32(src + 0x28u)) {
            writeU32(dst + 0x28u, static_cast<u32>(step));
            writeU32(src + 0x30u, 0u);
            writeU32(src + 0x28u, static_cast<u32>(readS32(src + 0x28u) - step));
            writeU32(src + 0x24u, readU32(src + 0x24u) + (static_cast<u32>(step) << 6u));
            return 1u;
        }
    }
    return 0u;
}

u8* createMemberAccessor(u8* owner, u32 keyVal, u8* targetObj) {
    botw::GuestLocal<KeyValuePair> pair;
    pair->value = keyVal;
    pair->ptr = targetObj;

    if (targetObj != nullptr) {
        const u32 lookupFn = readGuestU32(readU32(owner) + 0x5cu);
        const u32 keyName = callU32(0x03f787e0u, targetObj);
        u8* found = callPtr(lookupFn, owner, keyName);
        if (found != nullptr) {
            pair->ptr = readPtr(found + 0x0cu);
        } else {
            botw::GuestLocal<std::array<u8, 12>> streamHdr;
            botw::GuestLocal<std::array<u8, 512>> streamBuf;
            callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
            const u32 errName = callU32(0x03f787e0u, static_cast<u8*>(pair->ptr));
            u32 stream = callU32(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x10415924u));
            stream = callU32(0x03f94b94u, stream, static_cast<u32>(pair->value));
            stream = callU32(0x03f94c18u, stream, guestPtr(0x10415938u));
            stream = callU32(0x03f94c18u, stream, errName);
            callVoid(0x03f94c18u, stream, guestPtr(0x10415944u));
            callVoid(0x03f7be8cu, 0x1800473au, streamBuf.ptr()->data(), guestPtr(0x1041597cu),
                     0x326u);
            callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
            pair->value = 0u;
            pair->ptr = nullptr;
        }
    }

    const u32 tls = callU32(kTlsGetAddr, kHkTlsKeyAddr);
    const u32 heap = readGuestU32(readGuestU32(tls) + 0x2cu);
    const u32 allocFn = readGuestU32(readGuestU32(heap) + 0x14u);
    u8* accessor = callPtr(allocFn, guestPtr(heap), 0x1cu);
    if (accessor != nullptr) {
        writeU32(accessor + 0x08u, 0u);
        writeU32(accessor + 0x04u, 0xffff0000u);
        writeU32(accessor + 0x00u, 0x10415b8cu);
        callVoid(0x0428b8a0u, accessor + 0x0cu, pair.ptr());
        writePtr(accessor + 0x14u, owner);
        accessor[0x18] = 0u;
    }
    return accessor;
}

u32 initMediaPacketDesc(u8* ctx, u8* outDesc, u8* inOutBuf, u8* inOutOffset64, const u8* srcInfo) {
    if (outDesc == nullptr || inOutOffset64 == nullptr || srcInfo == nullptr ||
        inOutBuf == nullptr) {
        return 0xff676984u;
    }

    callVoid(0x04211a94u, outDesc, 0x22u);
    u8* inner = readPtr(ctx + 0x18u);
    if (inner[0x439] == 0u) {
        const u32 curPtr = readU32(inOutBuf);
        if (curPtr != 0u) {
            const u32 size = readU32(srcInfo + 0x08u);
            writeU32(inOutBuf, curPtr + size);
            writeCollisionDescHeader(outDesc, curPtr, size, srcInfo[0x18], srcInfo);
            return 0u;
        }
    }

    const u64 curOffset = readU64(inOutOffset64);
    const u32 size = readU32(srcInfo + 0x08u);
    writeU32(outDesc + 0x08u, static_cast<u32>(curOffset));
    writeU64(inOutOffset64, curOffset + static_cast<u64>(size));
    writeCollisionDescHeader(outDesc, 0u, size, srcInfo[0x18], srcInfo);
    return 0u;
}

s32 readMediaFrameOffset(u8* reader, u8* header, u8* outVersion, u8* outOffset64) {
    botw::GuestLocal<be<u32>> chunkIndex;
    *chunkIndex.ptr() = 0u;
    if (header == nullptr || outVersion == nullptr || outOffset64 == nullptr) {
        return static_cast<s32>(0xff676984u);
    }

    const s32 findRes =
        static_cast<s32>(callU32(0x03cb616cu, reader, 0x6d667261u, 3u, chunkIndex.ptr()));
    if (findRes < 0) {
        return static_cast<s32>(0xff676981u);
    }

    u8* chunkEntry = readPtr(reader + 0x30u) + static_cast<u32>(*chunkIndex.ptr()) * 0x0cu;
    u8* chunkObj = readPtr(chunkEntry + 0x08u);
    writeU32(chunkEntry + 0x04u, 3u);
    writePtr(reader + 0x5cu, chunkObj);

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

void resolveSecondaryFieldDesc(u8* ctx, u8* key, u8* outDesc) {
    initResolvedFieldDesc(ctx, key, outDesc, 0x03f7894cu, 0x03f78d94u);
}

s32 packAdtsFrameHeader(s16 profile, s16 freqIdx, s16 payloadLen, u8* headerOut, u8* bitOut) {
    writeU16(headerOut + 0x00u, 0x0fffu);
    writeU16(headerOut + 0x02u, 1u);
    writeU16(headerOut + 0x06u, 1u);
    writeU16(headerOut + 0x0au, static_cast<u16>(profile));
    writeU16(headerOut + 0x08u, 1u);
    writeU16(headerOut + 0x04u, 0u);
    if (profile < 0) {
        return -1;
    }

    writeU16(headerOut + 0x10u, 0u);
    writeU16(headerOut + 0x0cu, 0u);
    writeU16(headerOut + 0x12u, 0u);
    writeU16(headerOut + 0x1au, 0u);
    writeU16(headerOut + 0x0eu, static_cast<u16>(freqIdx));
    writeU16(headerOut + 0x16u, 0u);
    writeU16(headerOut + 0x18u, static_cast<u16>(payloadLen + 7));
    writeU16(headerOut + 0x1cu, 0u);
    writeU16(headerOut + 0x14u, 0u);

    bitOut[0] = 0xffu;

    u8 byte1 = static_cast<u8>((readS16(headerOut + 0x00u) & 0x0f) << 4);
    byte1 = static_cast<u8>(byte1 | ((readS16(headerOut + 0x02u) & 1) << 3));
    byte1 = static_cast<u8>(byte1 | ((readS16(headerOut + 0x04u) << 1) & 6));
    byte1 = static_cast<u8>(byte1 | (readS16(headerOut + 0x06u) & 1));
    bitOut[1] = byte1;

    u8 byte2 = static_cast<u8>((readS16(headerOut + 0x08u) & 3) << 6);
    byte2 = static_cast<u8>(byte2 | ((readS16(headerOut + 0x0au) & 0x0f) << 2));
    byte2 = static_cast<u8>(byte2 | ((readS16(headerOut + 0x0cu) << 1) & 2));
    byte2 = static_cast<u8>(
        byte2 | ((static_cast<u32>(static_cast<s32>(readS16(headerOut + 0x0eu))) >> 2u) & 1u));
    bitOut[2] = byte2;

    u8 byte3 = static_cast<u8>((readS16(headerOut + 0x0eu) & 3) << 6);
    byte3 = static_cast<u8>(byte3 | ((readS16(headerOut + 0x10u) & 1) << 5));
    byte3 = static_cast<u8>(byte3 | ((readS16(headerOut + 0x12u) & 1) << 4));
    byte3 = static_cast<u8>(byte3 | ((readS16(headerOut + 0x14u) & 1) << 3));
    byte3 = static_cast<u8>(byte3 | ((readS16(headerOut + 0x16u) << 2) & 4));
    byte3 = static_cast<u8>(
        byte3 | ((static_cast<u32>(static_cast<s32>(readS16(headerOut + 0x18u))) >> 11u) & 3u));
    bitOut[3] = byte3;

    bitOut[4] =
        static_cast<u8>(static_cast<u32>(static_cast<s32>(readS16(headerOut + 0x18u))) >> 3u);

    u8 byte5 = static_cast<u8>(readS16(headerOut + 0x18u) << 5);
    byte5 = static_cast<u8>(
        byte5 | ((static_cast<u32>(static_cast<s32>(readS16(headerOut + 0x1au))) >> 6u) & 0x1fu));
    bitOut[5] = byte5;

    u8 byte6 = static_cast<u8>(readS16(headerOut + 0x1au) << 2);
    byte6 = static_cast<u8>(byte6 | (readS16(headerOut + 0x1cu) & 3));
    bitOut[6] = byte6;

    if (readS16(headerOut + 0x06u) == 0) {
        const u16 crcVal = readU16(headerOut + 0x1eu);
        bitOut[7] = static_cast<u8>(crcVal >> 8u);
        bitOut[8] = static_cast<u8>(crcVal);
    }
    return 7;
}

void negateUint128Vec3BySignMask(u8* out, const u8* in, const u8* maskVec) {
    std::array<u8, 48> localIn{};
    std::memcpy(localIn.data(), in, localIn.size());
    std::memcpy(out, localIn.data(), localIn.size());

    const u32 m0 = readU32(maskVec + 0x00u);
    const u32 m1 = readU32(maskVec + 0x04u);
    const u32 m2 = readU32(maskVec + 0x08u);
    const u32 m3 = readU32(maskVec + 0x0cu);
    const u32 signBits = (m0 >> 31u) | ((m1 >> 30u) & 2u) | ((m2 >> 29u) & 4u) | ((m3 >> 28u) & 8u);
    const u32 negateMask = (~signBits) & 0x0fu;

    for (u32 i = 0u; i < 3u; ++i) {
        if (((negateMask >> i) & 1u) != 0u) {
            const u32 off = i * 16u;
            const u64 hi = readU64(localIn.data() + off + 0u);
            const u64 lo = readU64(localIn.data() + off + 8u);
            const u64 negLo = 0ull - lo;
            const u64 borrow = (lo != 0ull) ? 1ull : 0ull;
            const u64 negHi = (0ull - hi) - borrow;
            writeU64(out + off + 0u, negHi);
            writeU64(out + off + 8u, negLo);
        }
    }
}

void initMediaStreamState(u8* state) {
    state[0x41a] = 0u;
    state[0x41c] = 1u;
    writePtr(state + 0x428u, state + 0x41du);
    state[0x41d] = 1u;
    state[0x42f] = 1u;
    writeU32(state + 0x44cu, 0u);
    writeU32(state + 0x440u, 0u);
    writeU32(state + 0x414u, 0xffffffffu);
    writeU32(state + 0x454u, 0xffffffffu);
    writeU32(state + 0x470u, 0xffffffffu);
    writeU32(state + 0x448u, 0xffffffffu);
    writeU32(state + 0x474u, 0xffffffffu);
    state[0x47e] = 0xffu;
    writeU32(state + 0x478u, 0xffffffffu);
    state[0x47c] = 0xffu;
    state[0x430] = 1u;
    state[0x438] = 0u;
    writePtr(state + 0x424u, state + 0x41cu);
    state[0x484] = 0u;
    writePtr(state + 0x420u, state + 0x41bu);
    writeU32(state + 0x480u, 0u);
    state[0x42e] = 1u;
    state[0x43a] = 0u;
    state[0x42d] = 1u;
    writeU32(state + 0x444u, 0u);
    state[0x439] = 0u;
    state[0x419] = 0u;
    state[0x42c] = 1u;
    state[0x41b] = 1u;
    state[0x43b] = 0u;
    state[0x418] = 0u;
    state[0x431] = 1u;
    writeU32(state + 0x450u, 0xffffffffu);
    writeU32(state + 0x434u, 0u);
    writeU32(state + 0x458u, 0xffffffffu);
    state[0x47d] = 0xffu;
    writeU32(state + 0x460u, 0xffffffffu);
    writeU32(state + 0x408u, 0u);
    writeU32(state + 0x45cu, 0xffffffffu);
    state[0x485] = 1u;
    writeU32(state + 0x464u, 0xffffffffu);
    writeU32(state + 0x000u, 0u);
    writeU32(state + 0x468u, 0xffffffffu);
    writeU32(state + 0x46cu, 0xffffffffu);
    writeU32(state + 0x488u, 0u);
    writeU32(state + 0x40cu, 0u);

    callVoid(0x04211a94u, state + 0x008u, 0x100u);

    writeU32(state + 0x4b8u, 0u);
    writeU32(state + 0x4acu, 0u);
    writeU32(state + 0x490u, 0x8000u);
    writeU32(state + 0x494u, 0u);
    writeU32(state + 0x4c4u, 1000000u);
    writeU32(state + 0x4a8u, 0u);
    writeU32(state + 0x4c8u, 1000000u);
    writeU32(state + 0x410u, 0u);
    writeU32(state + 0x4c0u, 1000000u);
    writeU32(state + 0x4a0u, 1u);
    writeU32(state + 0x49cu, 0x8000u);
    writeU32(state + 0x4a4u, 1u);
    writeU32(state + 0x498u, 0u);
    writeU32(state + 0x4bcu, 0u);
    writeU32(state + 0x48cu, 0u);
}

void registerConvexMeshAgents(u8* dispatchTbl) {
    botw::GuestLocal<std::array<u8, 20>> entryA;
    writeU32(entryA.ptr()->data() + 0x00u, 0x04003540u);
    writeU32(entryA.ptr()->data() + 0x04u, 0x04006a0cu);
    writeU32(entryA.ptr()->data() + 0x08u, 0x04006cd4u);
    writeU32(entryA.ptr()->data() + 0x0cu, 0x0400725cu);
    (*entryA)[0x10] = 1u;
    (*entryA)[0x11] = 1u;
    callVoid(0x040190f0u, dispatchTbl, entryA.ptr()->data(), 0x16u, 0xffffffffu);
    callVoid(0x040190f0u, dispatchTbl, entryA.ptr()->data(), 0x07u, 0xffffffffu);

    botw::GuestLocal<std::array<u8, 20>> entryB;
    writeU32(entryB.ptr()->data() + 0x00u, 0x04004270u);
    writeU32(entryB.ptr()->data() + 0x04u, 0x040036e8u);
    writeU32(entryB.ptr()->data() + 0x08u, 0x040039a0u);
    writeU32(entryB.ptr()->data() + 0x0cu, 0x04003f0cu);
    (*entryB)[0x10] = 0u;
    (*entryB)[0x11] = 1u;
    callVoid(0x040190f0u, dispatchTbl, entryB.ptr()->data(), 0xffffffffu, 0x16u);
    callVoid(0x040190f0u, dispatchTbl, entryB.ptr()->data(), 0xffffffffu, 0x07u);

    botw::GuestLocal<std::array<u8, 20>> entryC;
    writeU32(entryC.ptr()->data() + 0x00u, 0x040043f8u);
    writeU32(entryC.ptr()->data() + 0x04u, 0x040036e8u);
    writeU32(entryC.ptr()->data() + 0x08u, 0x040039a0u);
    writeU32(entryC.ptr()->data() + 0x0cu, 0x04003f0cu);
    (*entryC)[0x10] = 0u;
    (*entryC)[0x11] = 1u;
    callVoid(0x040190f0u, dispatchTbl, entryC.ptr()->data(), 0x16u, 0x16u);
    callVoid(0x040190f0u, dispatchTbl, entryC.ptr()->data(), 0x07u, 0x07u);
}

void initBase36DecodeTable() {
    for (u32 i = 0u; i < 36u; ++i) {
        writeGuestU8(0x1047fd94u + i * 12u, static_cast<u8>(i));
    }
}

BOTW_EXPORT(0x04263c64, &initReflectedClassTypeInfo04263c64);
BOTW_EXPORT(0x0428a8e8, &initReflectedClassTypeInfo0428a8e8);
BOTW_EXPORT(0x04326e44, &initReflectedClassTypeInfo04326e44);
BOTW_EXPORT(0x03ccfb34, &initAudioWorkBuffers);
BOTW_EXPORT(0x0431dca4, &initVoxelGridQuery);
BOTW_EXPORT(0x03fa4f38, &computeWorldTransform);
BOTW_EXPORT(0x03fd2350, &initIntTrianglePlane);
BOTW_EXPORT(0x0405959c, &dispatchCollisionPairCommand);
BOTW_EXPORT(0x042713d0, &insertMeshFaceVertexSecondEdge);
BOTW_EXPORT(0x042711c8, &insertMeshFaceVertexFirstEdge);
BOTW_EXPORT(0x0405742c, &dispatchCollisionSingleCommand);
BOTW_EXPORT(0x041fbaa4, &replaceNamedEntry);
BOTW_EXPORT(0x04000e6c, &createCollisionAgent);
BOTW_EXPORT(0x042e851c, &advanceBatchCursor);
BOTW_EXPORT(0x041f8064, &createMemberAccessor);
BOTW_EXPORT(0x03c96bf4, &initMediaPacketDesc);
BOTW_EXPORT(0x03caa0d8, &readMediaFrameOffset);
BOTW_EXPORT(0x041f8570, &resolveSecondaryFieldDesc);
BOTW_EXPORT(0x03cc7ea8, &packAdtsFrameHeader);
BOTW_EXPORT(0x042a1c00, &negateUint128Vec3BySignMask);
BOTW_EXPORT(0x03ca1dd0, &initMediaStreamState);
BOTW_EXPORT(0x04004710, &registerConvexMeshAgents);
BOTW_EXPORT(0x03f7a150, &initBase36DecodeTable);

} // namespace hk
