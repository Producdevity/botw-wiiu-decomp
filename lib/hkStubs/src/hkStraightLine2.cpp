#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

#include "hkClass.h"

namespace {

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

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

struct Uint128 {
    u64 hi;
    u64 lo;
};

[[maybe_unused]] inline Uint128 readUint128(const u8* ptr) {
    return {readU64(ptr), readU64(ptr + 8u)};
}

[[maybe_unused]] inline void writeUint128(u8* ptr, const Uint128& val) {
    writeU64(ptr, val.hi);
    writeU64(ptr + 8u, val.lo);
}

[[maybe_unused]] inline Uint128 subUint128(const Uint128& lhs, const Uint128& rhs) {
    const u64 lo = lhs.lo - rhs.lo;
    const u64 borrow = (lhs.lo < rhs.lo) ? 1u : 0u;
    const u64 hi = lhs.hi - rhs.hi - borrow;
    return {hi, lo};
}

[[maybe_unused]] inline void addUint256Words(u8* out, const u8* lhs, const u8* rhs) {
    std::array<u64, 4> lhsLimbs{};
    std::array<u64, 4> rhsLimbs{};
    for (u32 i = 0u; i < 4u; ++i) {
        lhsLimbs[i] = readU64(lhs + i * 8u);
        rhsLimbs[i] = readU64(rhs + i * 8u);
    }

    u64 carry = 0u;
    std::array<u64, 4> sumLimbs{};
    for (s32 i = 3; i >= 0; --i) {
        const u32 idx = static_cast<u32>(i);
        const u64 partial = lhsLimbs[idx] + rhsLimbs[idx];
        const u64 partialCarry = (partial < lhsLimbs[idx]) ? 1u : 0u;
        const u64 total = partial + carry;
        const u64 carryInOverflow = (total < partial) ? 1u : 0u;
        sumLimbs[idx] = total;
        carry = partialCarry + carryInOverflow;
    }

    for (u32 i = 0u; i < 4u; ++i) {
        writeU64(out + i * 8u, sumLimbs[i]);
    }
}

[[maybe_unused]] inline Uint128 readSignExtended75Bit(const u8* vertex) {
    const u64 low64 = readU64(vertex + 0x10u);
    const u32 highWord = readU32(vertex + 0x1cu);
    const u64 top11 = static_cast<u64>(highWord & 0x7ffu);
    const u64 hi = ((highWord & 0x400u) != 0u) ? (top11 | 0xfffffffffffff800ull) : top11;
    return {hi, low64};
}

[[maybe_unused]] inline void computeWedgeProducts(u8* out, const std::array<u64, 4>& vertA,
                                                  const std::array<u64, 4>& vertB) {
    botw::GuestLocal<std::array<u8, 32>> lhsPrimary;
    botw::GuestLocal<std::array<u8, 32>> rhsPrimary;
    botw::GuestLocal<std::array<u8, 32>> lhsSecondary;
    botw::GuestLocal<std::array<u8, 32>> rhsSecondary;

    const std::array<u64, 4> permA0 = {vertA[3], vertA[0], vertA[2], vertA[1]};
    const std::array<u64, 4> permB0 = {vertB[1], vertB[3], vertB[2], vertB[0]};
    const std::array<u64, 4> permA1 = {vertA[1], vertA[3], vertA[2], vertA[0]};
    const std::array<u64, 4> permB1 = {vertB[3], vertB[0], vertB[2], vertB[1]};

    for (u32 i = 0u; i < 4u; ++i) {
        writeU64(lhsPrimary.ptr()->data() + i * 8u, permA0[i]);
        writeU64(rhsPrimary.ptr()->data() + i * 8u, permB0[i]);
        writeU64(lhsSecondary.ptr()->data() + i * 8u, permA1[i]);
        writeU64(rhsSecondary.ptr()->data() + i * 8u, permB1[i]);
    }

    botw::GuestLocal<std::array<u8, 48>> prodPrimary;
    botw::GuestLocal<std::array<u8, 48>> prodSecondary;
    callVoid(0x042a1d70u, prodPrimary.ptr()->data(), lhsPrimary.ptr()->data(),
             rhsPrimary.ptr()->data());
    callVoid(0x042a1d70u, prodSecondary.ptr()->data(), lhsSecondary.ptr()->data(),
             rhsSecondary.ptr()->data());

    for (u32 i = 0u; i < 3u; ++i) {
        const u32 offset = i * 16u;
        writeUint128(out + offset, subUint128(readUint128(prodPrimary.ptr()->data() + offset),
                                              readUint128(prodSecondary.ptr()->data() + offset)));
    }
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

} // namespace

namespace hk {

void computeExactTrianglePlane(const u8* vertices, u8* outTerm0, u8* outTerm1, u8* outTerm2,
                               u8* outCombined) {
    botw::GuestLocal<std::array<u8, 96>> shiftedVerts;
    std::array<std::array<u64, 4>, 3> verts{};
    for (u32 v = 0u; v < 3u; ++v) {
        for (u32 c = 0u; c < 4u; ++c) {
            const u64 shifted =
                static_cast<u64>(static_cast<s64>(readU64(vertices + v * 0x40u + c * 8u)) >> 14);
            verts[v][c] = shifted;
            writeU64(shiftedVerts.ptr()->data() + v * 32u + c * 8u, shifted);
        }
    }

    botw::GuestLocal<std::array<u8, 48>> wedge01;
    botw::GuestLocal<std::array<u8, 48>> wedge12;
    botw::GuestLocal<std::array<u8, 48>> wedge20;
    computeWedgeProducts(wedge01.ptr()->data(), verts[0], verts[1]);
    computeWedgeProducts(wedge12.ptr()->data(), verts[1], verts[2]);
    computeWedgeProducts(wedge20.ptr()->data(), verts[2], verts[0]);

    botw::GuestLocal<std::array<u8, 16>> z0;
    botw::GuestLocal<std::array<u8, 16>> z1;
    botw::GuestLocal<std::array<u8, 16>> z2;
    writeUint128(z0.ptr()->data(), readSignExtended75Bit(vertices + 0x00u));
    writeUint128(z1.ptr()->data(), readSignExtended75Bit(vertices + 0x40u));
    writeUint128(z2.ptr()->data(), readSignExtended75Bit(vertices + 0x80u));

    if (outTerm0 != nullptr) {
        botw::GuestLocal<std::array<u8, 32>> prod0;
        botw::GuestLocal<std::array<u8, 32>> prod1;
        botw::GuestLocal<std::array<u8, 32>> prod2;
        callVoid(0x042a4380u, prod0.ptr()->data(), z0.ptr()->data(), wedge12.ptr()->data());
        callVoid(0x042a4380u, prod1.ptr()->data(), z1.ptr()->data(), wedge20.ptr()->data());

        std::array<u8, 32> sum01{};
        addUint256Words(sum01.data(), prod0.ptr()->data(), prod1.ptr()->data());

        callVoid(0x042a4380u, prod2.ptr()->data(), z2.ptr()->data(), wedge01.ptr()->data());

        botw::GuestLocal<std::array<u8, 32>> total;
        addUint256Words(total.ptr()->data(), sum01.data(), prod2.ptr()->data());
        callVoid(0x042a4018u, outTerm0, total.ptr()->data());
    }

    if (outTerm1 != nullptr) {
        botw::GuestLocal<std::array<u8, 32>> acc1;
        callVoid(0x042a4380u, acc1.ptr()->data(), z0.ptr()->data(), wedge12.ptr()->data() + 0x10u);
        callVoid(0x042a58f8u, acc1.ptr()->data(), z1.ptr()->data(), wedge20.ptr()->data() + 0x10u);
        callVoid(0x042a58f8u, acc1.ptr()->data(), z2.ptr()->data(), wedge01.ptr()->data() + 0x10u);
        callVoid(0x042a4018u, outTerm1, acc1.ptr()->data());
    }

    if (outTerm2 != nullptr) {
        botw::GuestLocal<std::array<u8, 32>> acc2;
        callVoid(0x042a4380u, acc2.ptr()->data(), z0.ptr()->data(), wedge12.ptr()->data() + 0x20u);
        callVoid(0x042a58f8u, acc2.ptr()->data(), z1.ptr()->data(), wedge20.ptr()->data() + 0x20u);
        callVoid(0x042a58f8u, acc2.ptr()->data(), z2.ptr()->data(), wedge01.ptr()->data() + 0x20u);
        callVoid(0x042a4018u, outTerm2, acc2.ptr()->data());
    }

    if (outCombined != nullptr) {
        callVoid(0x042a365cu, outCombined, wedge12.ptr()->data(), shiftedVerts.ptr()->data());
    }
}

void initReflectedClassTypeInfo043292a8() {
    const u32 val0 = readGuestU32(0x104534a8u);
    const u32 val1 = readGuestU32(0x104534acu);
    const u32 val2 = readGuestU32(0x104534b0u);
    const u32 val3 = readGuestU32(0x104534b4u);
    const u32 val4 = readGuestU32(0x104534b8u);
    const u32 val5 = readGuestU32(0x104534bcu);
    const u32 val6 = readGuestU32(0x104534c0u);

    writeVec4U32(0x105d93bcu, 0u, 1000u, 0u, 1000u);
    writeVec4U32(0x105d93ccu, val0, val1, val0, val1);
    writeVec4U32(0x105d93dcu, val0, val2, val0, val2);
    writeVec4U32(0x105d93ecu, val0, val3, val0, val3);
    writeVec4U32(0x105d93fcu, val0, val3, val0, val4);
    writeVec4U32(0x105d940cu, val5, val6, val5, val6);
    writeVec4U32(0x105d941cu, val5, val6, val5, val6);
    writeGuestU8(0x105d942cu, 1u);
    writeGuestU8(0x105d942du, 4u);
    writeGuestU8(0x105d942eu, 4u);

    for (u32 i = 0u; i < 7u; ++i) {
        const u8 flag18 = (i >= 5u) ? 1u : 0u;
        writeMemberFlags(0x10484d88u + i * 0x14u, 1u, 1u, 0u, 0u, 0u, flag18);
    }

    hk::registerHkClass(0x105d9374u, 0x104534c4u, 0x105d932cu, 0x60u, 0u, 0u, 0u, 0u, 0x10453770u,
                        8u, 0x10453830u, 0u, 0u, 0u);
    const u32 classObj = callU32(0x0420ce94u, 0x1045528cu);

    writeGuestU32(0x105d93a4u, 0x104534c4u);
    writeGuestU32(0x105d93a8u, 0x104534d4u);
    writeGuestU32(0x105d93acu, 0x043290c8u);
    writeGuestU32(0x105d93b0u, 0x04329294u);
    writeGuestU32(0x105d93b4u, classObj);
    writeGuestU32(0x105d93b8u, 0x60u);
}

void initReflectedClassTypeInfo04327700() {
    const u32 val0 = readGuestU32(0x10452210u);
    const u32 val1 = readGuestU32(0x10452214u);
    const u32 val2 = readGuestU32(0x10452218u);
    const u32 val3 = readGuestU32(0x1045221cu);
    const u32 val4 = readGuestU32(0x10452220u);
    const u32 val5 = readGuestU32(0x10452224u);

    for (u32 i = 0u; i < 6u; ++i) {
        writeMemberFlags(0x10484c84u + i * 0x14u, 0u, 1u, 0u, 0u, 0u, 0u);
    }

    writeVec4U32(0x105d90ecu, val0, val1, val0, val1);
    writeVec4U32(0x105d90fcu, val0, val2, val0, val2);
    writeVec4U32(0x105d910cu, val0, val3, val0, val3);
    writeVec4U32(0x105d911cu, val0, val4, val0, val4);
    writeVec4U32(0x105d912cu, val0, val5, val0, val5);
    writeVec4U32(0x105d913cu, val0, val3, val0, val3);
    writeVec4U32(0x105d914cu, val0, val3, val0, val3);
    writeVec4U32(0x105d915cu, val0, val2, val0, val2);
    writeVec4U32(0x105d916cu, val0, val2, val0, val2);

    hk::registerHkClass(0x105d90a4u, 0x10452228u, 0x105d8f54u, 0x70u, 0u, 0u, 0u, 0u, 0x104526e8u,
                        0x10u, 0x10452868u, 0u, 0u, 0u);
    const u32 classObj = callU32(0x0420ce94u, 0x10452460u);

    writeGuestU32(0x105d90d4u, 0x10452228u);
    writeGuestU32(0x105d90d8u, 0x10452244u);
    writeGuestU32(0x105d90dcu, 0x04327690u);
    writeGuestU32(0x105d90e0u, 0x043276ecu);
    writeGuestU32(0x105d90e4u, classObj);
    writeGuestU32(0x105d90e8u, 0x70u);
}

u32 splitMeshFaceAtVertex(u8* mesh, s32 faceIdx, const u8* newVertexValPtr, u8* outFaceA,
                          u8* outFaceB) {
    const u32 newVertexVal = readU32(newVertexValPtr);
    const s32 edgeCap = static_cast<s32>(readU32(mesh + 0xdcu) & 0x3fffffffu);
    const s32 oldEdgeCount = static_cast<s32>(readU32(mesh + 0xd8u));
    const s32 neededEdges = static_cast<s32>(static_cast<u32>(oldEdgeCount) + 5u);
    const s16 baseEdge = static_cast<s16>(oldEdgeCount);

    if (edgeCap < neededEdges) {
        const s32 doubledCap = static_cast<s32>(static_cast<u32>(edgeCap) << 1u);
        const s32 targetCap = (doubledCap > neededEdges) ? doubledCap : neededEdges;
        callVoid(0x03f7657cu, 0x105baf54u, mesh + 0xd4u, static_cast<u32>(targetCap), 8u);
    }
    writeU32(mesh + 0xd8u, readU32(mesh + 0xd8u) + 5u);

    const s16 edge1 = static_cast<s16>(baseEdge + 1);
    const s16 edge2 = static_cast<s16>(baseEdge + 2);
    const s16 edge3 = static_cast<s16>(baseEdge + 3);
    const s16 edge4 = static_cast<s16>(baseEdge + 4);

    u32 faceCount = readU32(mesh + 0xccu);
    const s16 faceA = static_cast<s16>(faceCount);
    if (faceCount == (readU32(mesh + 0xd0u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, 0x105baf54u, mesh + 0xc8u, 8u);
    }

    faceCount = readU32(mesh + 0xccu) + 1u;
    writeU32(mesh + 0xccu, faceCount);
    const s16 faceB = static_cast<s16>(faceCount);
    if (faceCount == (readU32(mesh + 0xd0u) & 0x3fffffffu)) {
        callVoid(0x03f76650u, 0x105baf54u, mesh + 0xc8u, 8u);
    }
    writeU32(mesh + 0xccu, readU32(mesh + 0xccu) + 1u);

    u8* faces = readPtr(mesh + 0xc8u);
    u8* edges = readPtr(mesh + 0xd4u);
    u8* targetFace = faces + static_cast<s32>(faceIdx) * 8;
    const s16 oldEdge0 = readS16(targetFace + 0u);
    const s16 oldEdge1 = readS16(targetFace + 2u);

    u8* oldEdge0Ptr = edges + static_cast<s32>(oldEdge0) * 8;
    u8* oldEdge1Ptr = edges + static_cast<s32>(oldEdge1) * 8;
    u8* newEdge0Ptr = edges + static_cast<s32>(baseEdge) * 8;
    u8* newEdge1Ptr = edges + static_cast<s32>(edge1) * 8;
    u8* newEdge2Ptr = edges + static_cast<s32>(edge2) * 8;
    u8* newEdge3Ptr = edges + static_cast<s32>(edge3) * 8;
    u8* newEdge4Ptr = edges + static_cast<s32>(edge4) * 8;

    const u32 vertexCount = readU32(mesh + 0xe4u);
    s16 newVertIdx = 0;
    if (vertexCount != 0u &&
        readU32(readPtr(mesh + 0xe0u) + (vertexCount - 1u) * 4u) == newVertexVal) {
        newVertIdx = static_cast<s16>(vertexCount - 1u);
    } else {
        botw::GuestLocal<be<u32>> vertexValLocal;
        *vertexValLocal.ptr() = newVertexVal;
        newVertIdx = static_cast<s16>(callU32(0x0426cd80u, mesh, vertexValLocal.ptr()));
    }

    writeU16(oldEdge1Ptr + 2u, static_cast<u16>(baseEdge));
    writeU16(oldEdge1Ptr + 4u, static_cast<u16>((static_cast<u16>(edge2) & 0x3fffu) | 0x8000u));
    writeU16(newEdge0Ptr + 0u, static_cast<u16>(newVertIdx));
    writeU16(newEdge0Ptr + 4u, static_cast<u16>((static_cast<u16>(edge3) & 0x3fffu) | 0x8000u));
    writeU16(newEdge0Ptr + 2u, static_cast<u16>(oldEdge0));
    const u16 oldEdge1Vert = readU16(oldEdge1Ptr + 0u);
    writeU16(newEdge1Ptr + 2u, 0xffffu);
    writeU16(newEdge1Ptr + 0u, oldEdge1Vert);
    writeU16(newEdge1Ptr + 4u, 0xc000u);
    writeU16(newEdge2Ptr + 2u, static_cast<u16>(edge1));
    writeU16(newEdge2Ptr + 4u, static_cast<u16>((static_cast<u16>(oldEdge1) & 0x3fffu) | 0x8000u));
    writeU16(newEdge2Ptr + 0u, static_cast<u16>(newVertIdx));
    const u16 oldEdge0Vert = readU16(oldEdge0Ptr + 0u);
    writeU16(newEdge3Ptr + 2u, static_cast<u16>(edge4));
    writeU16(newEdge3Ptr + 0u, oldEdge0Vert);
    writeU16(newEdge3Ptr + 4u, static_cast<u16>((static_cast<u16>(baseEdge) & 0x3fffu) | 0x8000u));
    writeU16(newEdge4Ptr + 4u, 0xc000u);
    writeU16(newEdge4Ptr + 2u, 0xffffu);
    writeU16(newEdge4Ptr + 0u, static_cast<u16>(newVertIdx));

    writeU16(targetFace + 2u, static_cast<u16>(baseEdge));
    writeU16(targetFace + 0u, static_cast<u16>(baseEdge));

    u8* facesAfter = readPtr(mesh + 0xc8u);
    u8* faceAPtr = facesAfter + static_cast<s32>(faceA) * 8;
    writeU16(faceAPtr + 0u, static_cast<u16>(edge2));
    writeU16(faceAPtr + 2u, static_cast<u16>(edge1));
    faceAPtr[4] = targetFace[4];

    u8* faceBPtr = facesAfter + static_cast<s32>(faceB) * 8;
    writeU16(faceBPtr + 0u, static_cast<u16>(edge3));
    writeU16(faceBPtr + 2u, static_cast<u16>(edge4));
    faceBPtr[4] = targetFace[4];

    writeU16(outFaceA, static_cast<u16>(faceA));
    writeU16(outFaceB, static_cast<u16>(faceB));
    return 1u;
}

BOTW_EXPORT(0x0429f758, &computeExactTrianglePlane);
BOTW_EXPORT(0x043292a8, &initReflectedClassTypeInfo043292a8);
BOTW_EXPORT(0x04327700, &initReflectedClassTypeInfo04327700);
BOTW_EXPORT(0x042715e8, &splitMeshFaceAtVertex);

} // namespace hk
