#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>
#include <utility>

namespace {

namespace detail_actUnit02f048a4 {

constexpr u32 kGridCellCount = 120u;
constexpr u32 kGridCellStride = 0x20u;
constexpr u32 kGridArrayOffset = 0x14u;

constexpr u32 kZeroConstAddr = 0x10221664u;
constexpr u32 kOneConstAddr = 0x10221668u;
constexpr u32 kHalfConstAddr = 0x10221680u;
constexpr u32 kQuadExtraConstAddr = 0x1022169cu;
constexpr u32 kQuadDepthConstAddr = 0x102216a0u;

constexpr u32 kVec2DefaultCtorAddr = 0x02f04e20u;
constexpr u32 kVecNewAddr = 0x0420cbd8u;

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8 readU8(const u8* p) { return *p; }

inline u32 readU32(const u8* p) { return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p)); }

inline f32 readF32(const u8* p) { return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p)); }

inline u8* readPtr(const u8* p) { return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(p)); }

inline void writeU32(u8* p, u32 val) { *reinterpret_cast<be<u32>*>(p) = val; }

inline void writeF32(u8* p, f32 val) { *reinterpret_cast<be<f32>*>(p) = val; }

inline u32 negF32Bits(u32 bits) { return bits ^ 0x80000000u; }

inline f32 bitsToF32(u32 bits) { return std::bit_cast<f32>(bits); }

inline u32 f32ToBits(f32 val) { return std::bit_cast<u32>(val); }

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

inline void writeZeroVec3(u8* dst, u32 zeroBits) {
    writeU32(dst + 0x00u, zeroBits);
    writeU32(dst + 0x04u, zeroBits);
    writeU32(dst + 0x08u, zeroBits);
}

} // namespace detail_actUnit02f048a4

} // namespace

namespace uking::act {

void drawMapGridDebugOverlay_02efb5bc(u8* self) {
    using namespace detail_actUnit02f048a4;

    const u32 zeroBits = readGuestU32(kZeroConstAddr);
    const u32 halfBits = readGuestU32(kHalfConstAddr);
    const f32 half = bitsToF32(halfBits);

    if (readGuestU32(0x1052de28u) == 0u) {
        const u32 oneBits = readGuestU32(kOneConstAddr);
        writeGuestU32(0x1052de30u, halfBits);
        writeGuestU32(0x1052de34u, zeroBits);
        writeGuestU32(0x1052de2cu, oneBits);
        writeGuestU32(0x1052de28u, 1u);
        writeGuestU32(0x1052de38u, oneBits);
    }

    u8* gridBase = self + kGridArrayOffset;

    {
        botw::GuestLocal<std::array<u8, 24>> scratch;
        u8* ptBuf = scratch.ptr()->data();
        u8* colBuf = ptBuf + 8u;
        for (u32 i = 0u; i < kGridCellCount; ++i) {
            const u8* entry = gridBase + i * kGridCellStride;
            if (readU8(entry + 0x18u) != 0u) {
                const f32 cx = (readF32(entry + 0x08u) + readF32(entry + 0x10u)) * half;
                const f32 cy = (readF32(entry + 0x0cu) + readF32(entry + 0x14u)) * half;
                writeF32(ptBuf + 0x00u, cx);
                writeU32(ptBuf + 0x04u, negF32Bits(f32ToBits(cy)));
                writeZeroVec3(colBuf, zeroBits);
                callVoid(0x02efb1f8u, self, ptBuf, colBuf);
            }
        }
    }

    {
        botw::GuestLocal<std::array<u8, 24>> scratch;
        u8* colA = scratch.ptr()->data();
        u8* colB = colA + 12u;
        u8* p1 = callPtr(0x02ea9e00u, readGuestPtr(0x104698f8u));
        writeZeroVec3(colA, zeroBits);
        callVoid(0x02efb1f8u, self, p1, colA);

        writeZeroVec3(colB, zeroBits);
        u8* p2 = callPtr(0x02eaa168u, readGuestPtr(0x104698f8u));
        callVoid(0x02efb1f8u, self, p2, colB);
    }

    if (u8* sub = readPtr(self + 0x04u); sub != nullptr) {
        u8* q1 = callPtr(0x02e90d6cu, sub);
        callVoid(0x02efb3bcu, self, q1, guestPtr(0x1052de2cu), 3u, 0u, 0u, 0u);
        u8* q2 = callPtr(0x02e910b8u, readPtr(self + 0x04u));
        callVoid(0x02efb3bcu, self, q2, guestPtr(0x1054a55cu), 3u, 0u, 0u, 0u);
    }

    {
        botw::GuestLocal<std::array<u8, 64>> scratch;
        u8* centerPt = scratch.ptr()->data();
        u8* colBuf = centerPt + 8u;
        u8* ptA = centerPt + 20u;
        u8* ptB = centerPt + 28u;
        u8* ptC = centerPt + 36u;
        u8* ptD = centerPt + 44u;
        u8* extraVec = centerPt + 52u;

        writeU32(centerPt + 0x00u, readU32(self + 0x8134u));
        writeU32(centerPt + 0x04u, negF32Bits(readU32(self + 0x8138u)));
        writeZeroVec3(colBuf, zeroBits);
        u8* stream = callPtr(0x02efb1f8u, self, centerPt, colBuf);

        writeU32(ptA + 0x00u, readU32(self + 0x811cu));
        writeU32(ptA + 0x04u, negF32Bits(readU32(self + 0x8120u)));
        writeU32(ptB + 0x00u, readU32(self + 0x8114u));
        writeU32(ptB + 0x04u, negF32Bits(readU32(self + 0x8118u)));
        writeU32(ptC + 0x00u, readU32(self + 0x812cu));
        writeU32(ptC + 0x04u, negF32Bits(readU32(self + 0x8130u)));
        writeU32(ptD + 0x00u, readU32(self + 0x8124u));
        writeU32(ptD + 0x04u, negF32Bits(readU32(self + 0x8128u)));

        const u32 extraBits = readGuestU32(kQuadExtraConstAddr);
        writeU32(extraVec + 0x00u, extraBits);
        writeU32(extraVec + 0x04u, extraBits);
        const f32 depthVal = readGuestF32(kQuadDepthConstAddr);

        callVoid(0x02efb50cu, stream, ptA, ptB, ptC, ptD, guestPtr(0x1054a52cu), 1u, 0u, 0u, 0u,
                 extraVec, depthVal);

        for (u32 k = 0u; k < 4u; ++k) {
            writeU32(centerPt + 0x00u, readU32(self + 0x8114u + k * 8u));
            writeU32(centerPt + 0x04u, negF32Bits(readU32(self + 0x8114u + k * 8u + 4u)));
            writeZeroVec3(colBuf, zeroBits);
            callVoid(0x02efb1f8u, self, centerPt, colBuf);
        }
    }

    {
        botw::GuestLocal<std::array<u8, 48 * 8 + 40>> gridScratch;
        u8* linePts = gridScratch.ptr()->data();
        u8* ptA = linePts + 48u * 8u;
        u8* ptB = ptA + 8u;
        u8* colA = ptB + 8u;
        u8* colB = colA + 12u;

        callVoid(kVecNewAddr, linePts, 48u, 8u, kVec2DefaultCtorAddr);

        for (u32 col = 0u; col < 12u; ++col) {
            const u8* topCell = gridBase + col * kGridCellStride;
            const u8* botCell = gridBase + (col + 108u) * kGridCellStride;
            writeU32(linePts + (col * 2u) * 8u + 0x00u, readU32(topCell + 0x08u));
            writeU32(linePts + (col * 2u) * 8u + 0x04u, readU32(topCell + 0x0cu));
            writeU32(linePts + (col * 2u + 1u) * 8u + 0x00u, readU32(botCell + 0x08u));
            writeU32(linePts + (col * 2u + 1u) * 8u + 0x04u, readU32(botCell + 0x14u));
        }

        writeU32(linePts + 24u * 8u + 0x00u, readU32(gridBase + 0x170u));
        writeU32(linePts + 24u * 8u + 0x04u, readU32(gridBase + 0x16cu));
        writeU32(linePts + 25u * 8u + 0x00u, readU32(gridBase + 0xef0u));
        writeU32(linePts + 25u * 8u + 0x04u, readU32(gridBase + 0xef4u));

        for (u32 row = 0u; row < 10u; ++row) {
            const u32 startIdx = row * 12u;
            const u8* leftCell = gridBase + startIdx * kGridCellStride;
            const u8* rightCell = gridBase + (startIdx + 11u) * kGridCellStride;
            const u32 outBase = 26u + row * 2u;
            writeU32(linePts + outBase * 8u + 0x00u, readU32(leftCell + 0x08u));
            writeU32(linePts + outBase * 8u + 0x04u, readU32(leftCell + 0x0cu));
            writeU32(linePts + (outBase + 1u) * 8u + 0x00u, readU32(rightCell + 0x10u));
            writeU32(linePts + (outBase + 1u) * 8u + 0x04u, readU32(rightCell + 0x0cu));
        }

        writeU32(linePts + 46u * 8u + 0x00u, readU32(gridBase + 0xd88u));
        writeU32(linePts + 46u * 8u + 0x04u, readU32(gridBase + 0xd94u));
        writeU32(linePts + 47u * 8u + 0x00u, readU32(gridBase + 0xef0u));
        writeU32(linePts + 47u * 8u + 0x04u, readU32(gridBase + 0xef4u));

        for (u32 k = 0u; k < 24u; ++k) {
            const u8* seg = linePts + k * 16u;
            writeU32(ptA + 0x00u, readU32(seg + 0x00u));
            writeU32(ptA + 0x04u, negF32Bits(readU32(seg + 0x04u)));
            writeU32(ptB + 0x00u, readU32(seg + 0x08u));
            writeU32(ptB + 0x04u, negF32Bits(readU32(seg + 0x0cu)));
            writeZeroVec3(colA, zeroBits);
            u8* nextStream = callPtr(0x02efb1f8u, self, ptA, colA);
            writeZeroVec3(colB, zeroBits);
            callVoid(0x02efb1f8u, nextStream, ptB, colB);
        }
    }
}

} // namespace uking::act

BOTW_EXPORT(0x02efb5bc, &uking::act::drawMapGridDebugOverlay_02efb5bc);
