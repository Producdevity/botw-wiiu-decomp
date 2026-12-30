// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

namespace detail_ksysUnit038a4be8 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kFloatZeroAddr = 0x1032fbe8u;
constexpr u32 kMatPairZeroZeroAddr = 0x1032fbecu;
constexpr u32 kMatPairOneZeroAddr = 0x1032fbf4u;
constexpr u32 kMatPairZeroOneAddr = 0x1032fbfcu;
constexpr u32 kFloatFourAddr = 0x1032fcf4u;
constexpr u32 kFloatOneAddr = 0x1032fd00u;
constexpr u32 kFloatPosMaxAddr = 0x1032fd58u;
constexpr u32 kFloatNegMaxAddr = 0x1032fd5cu;
constexpr u32 kFloatNegOneAddr = 0x1032fd60u;
constexpr u32 kFloatPointOneAddr = 0x1032fd64u;
constexpr u32 kFloatThousandAddr = 0x1032fd68u;
constexpr u32 kFloatTwentyFiveKAddr = 0x1032fd6cu;
constexpr u32 kFloatFiftyAddr = 0x1032fd70u;
constexpr u32 kFloatHalfAddr = 0x1032fd94u;
constexpr u32 kFloatThreeAddr = 0x1032fd98u;
constexpr u32 kFloatRadToDegAddr = 0x1032fd9cu;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kStrDepthAnalyzerDebugAddr = 0x1032fd74u;
constexpr u32 kStrDepthAnalyzerShaderAddr = 0x1032fd84u;
constexpr u32 kStrOffAddr = 0x1032fda0u;
constexpr u32 kStrOnAddr = 0x1032fda4u;
constexpr u32 kFmtBoundsAddr = 0x1032fda8u;
constexpr u32 kFmtFlagsAddr = 0x1032fdd0u;
constexpr u32 kFmtCameraAddr = 0x1032fdecu;
constexpr u32 kFmtTileMaxZAddr = 0x1032fe3cu;
constexpr u32 kFmtTileAvgZAddr = 0x1032fe8cu;
constexpr u32 kFmtData0Addr = 0x1032fee8u;
constexpr u32 kFmtData1Addr = 0x1032fef0u;
constexpr u32 kStrData0NameAddr = 0x1032fef8u;
constexpr u32 kStrData1NameAddr = 0x1032ff14u;

constexpr u32 kHeapMgrInstanceAddr = 0x1046c8b0u;
constexpr u32 kNearClipMinAddr = 0x1047c930u;
constexpr u32 kHistoryCountAddr = 0x1047c938u;
constexpr u32 kTexturePoolMgrAddr = 0x1047eb9cu;
constexpr u32 kPrimitiveDrawMgrAddr = 0x1047ebc0u;
constexpr u32 kShaderEnvMgrAddr = 0x1047ec50u;
constexpr u32 kDefaultVecZeroAddr = 0x10549dd0u;
constexpr u32 kDefaultVecTargetAddr = 0x10549e00u;
constexpr u32 kRefFovAddr = 0x1058d190u;

constexpr u32 kReadbackSlotCtorAddr = 0x038a50fcu;

constexpr u32 kGx2DrawExAddr = 0x040045f0u;
constexpr u32 kGx2SetGeometryUniformBlockAddr = 0x04004818u;
constexpr u32 kGx2SetPixelUniformBlockAddr = 0x04004848u;
constexpr u32 kGx2SetVertexUniformBlockAddr = 0x04004918u;

u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

u8* toHostPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr)); }

s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

u16 readGuestU16(u32 addr) { return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr)); }

u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }

void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

void writeGuestF32(u32 addr, f32 value) { writeGuestU32(addr, std::bit_cast<u32>(value)); }

f32 ppcFsel(f32 cond, f32 geZero, f32 ltZero) { return (cond >= 0.0f) ? geZero : ltZero; }

f32 invSqrtNewton(f32 x) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(readGuestF32(kFloatHalfAddr)));
    const f32 corr = -std::fmaf(estSq, x, -readGuestF32(kFloatThreeAddr));
    return corr * halfEst;
}

u32 allocFromHeapOrCurrent(u32 heapAddr, u32 size, u32 align) {
    u32 targetHeap = heapAddr;
    if (targetHeap == 0u) {
        targetHeap =
            botw::abi::call<u32>(0x030aa1acu, toHostPtr(readGuestU32(kHeapMgrInstanceAddr)));
    }
    const u32 vtable = readGuestU32(targetHeap + 0x0cu);
    const u32 allocFn = readGuestU32(vtable + 0x34u);
    return botw::abi::call<u32>(allocFn, toHostPtr(targetHeap), size, align);
}

u32 lookupShaderProgram(u32 archiveAddr, s32 variantIdx) {
    const u32 tableAddr = readGuestU32(archiveAddr) + 8u;
    if (variantIdx <= 0) {
        return readGuestU32(tableAddr);
    }
    const u32 count = readGuestU32(tableAddr + 4u);
    const u32 base = readGuestU32(tableAddr + 8u);
    const u32 uIdx = static_cast<u32>(variantIdx - 1);
    if (uIdx < count) {
        return base + uIdx * 172u;
    }
    return base;
}

void writePairU32(u32 dstAddr, u32 srcAddr) {
    writeGuestU32(dstAddr + 0u, readGuestU32(srcAddr + 0u));
    writeGuestU32(dstAddr + 4u, readGuestU32(srcAddr + 4u));
}

#endif

} // namespace detail_ksysUnit038a4be8

void initDepthAnalyzer038a279c(u8* self, s32 viewCount, u8* shaderArchive, u8* heap) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)viewCount;
    (void)shaderArchive;
    (void)heap;
#else
    using namespace detail_ksysUnit038a4be8;

    const u32 selfAddr = toGuestAddr(self);
    const u32 archiveAddr = toGuestAddr(shaderArchive);
    const u32 heapAddr = toGuestAddr(heap);

    const u32 negMaxBits = readGuestU32(kFloatNegMaxAddr);
    const u32 posMaxBits = readGuestU32(kFloatPosMaxAddr);

    u32 viewArrayAddr = 0u;
    if (viewCount > 0) {
        viewArrayAddr = allocFromHeapOrCurrent(heapAddr, static_cast<u32>(viewCount) * 3948u, 4u);
        if (viewArrayAddr != 0u) {
            for (s32 i = 0; i < viewCount; ++i) {
                const u32 viewAddr = viewArrayAddr + static_cast<u32>(i) * 3948u;
                if (viewAddr == 0u) {
                    continue;
                }
                botw::abi::call<void>(0x03a83618u, toHostPtr(viewAddr));
                botw::abi::call<void>(0x03a75964u, toHostPtr(viewAddr + 0x2cu));
                botw::abi::call<void>(0x03a7732cu, toHostPtr(viewAddr + 0x6cu));
                botw::abi::call<void>(0x03a7732cu, toHostPtr(viewAddr + 0x1c4u));
                botw::abi::call<void>(0x03a82f34u, toHostPtr(viewAddr + 0x31cu));
                botw::abi::call<void>(0x03a82f34u, toHostPtr(viewAddr + 0x498u));
                botw::abi::call<void>(0x0420cbd8u, toHostPtr(viewAddr + 0x614u), 2u, 864u,
                                      kReadbackSlotCtorAddr);
                writeGuestU32(viewAddr + 0xcf0u, 0u);
                writeGuestU32(viewAddr + 0xcd4u, posMaxBits);
                writeGuestU32(viewAddr + 0xce8u, negMaxBits);
                writeGuestU32(viewAddr + 0xcd8u, posMaxBits);
                writeGuestU32(viewAddr + 0xce0u, negMaxBits);
                writeGuestU32(viewAddr + 0xcdcu, posMaxBits);
                writeGuestU32(viewAddr + 0xcecu, 0u);
                writeGuestU32(viewAddr + 0xce4u, negMaxBits);
                botw::abi::call<void>(0x03b26d6cu, toHostPtr(viewAddr + 0xcf4u));
                u32 flagPtr = viewAddr + 0xf3cu;
                if (flagPtr == 0u) {
                    flagPtr = botw::abi::call<u32>(0x0308e578u, 1u);
                }
                if (flagPtr != 0u) {
                    writeGuestU8(flagPtr, 0u);
                }
                writeGuestU32(viewAddr + 0xf68u, 0u);
            }
            writeGuestU32(selfAddr + 8u, static_cast<u32>(viewCount));
            writeGuestU32(selfAddr + 12u, viewArrayAddr);
        } else {
            viewArrayAddr = readGuestU32(selfAddr + 12u);
        }
    } else {
        viewArrayAddr = readGuestU32(selfAddr + 12u);
    }

    botw::GuestLocal<std::array<u8, 0x38>> stackBuf{};
    const u32 localBase = toGuestAddr(stackBuf.ptr()->data());
    const u32 texDataCopyAddr = localBase + 0x00u;
    const u32 texDataTmpAddr = localBase + 0x0cu;
    const u32 safeStrAddr = localBase + 0x18u;

    const u32 oneBits = readGuestU32(kFloatOneAddr);
    const u32 totalViews = readGuestU32(selfAddr + 8u);
    const u32 viewEndAddr = viewArrayAddr + totalViews * 3948u;

    if (viewArrayAddr != viewEndAddr) {
        const u32 pointOneBits = readGuestU32(kFloatPointOneAddr);
        const u32 zeroBits = readGuestU32(kFloatZeroAddr);
        const u32 thousandBits = readGuestU32(kFloatThousandAddr);
        const u32 twentyFiveKBits = readGuestU32(kFloatTwentyFiveKAddr);
        const u32 fiftyBits = readGuestU32(kFloatFiftyAddr);
        const u32 negOneBits = readGuestU32(kFloatNegOneAddr);

        const u32 defTargetX = readGuestU32(kDefaultVecTargetAddr + 0u);
        const u32 defTargetY = readGuestU32(kDefaultVecTargetAddr + 4u);
        const u32 defTargetZ = readGuestU32(kDefaultVecTargetAddr + 8u);
        const u32 defZeroX = readGuestU32(kDefaultVecZeroAddr + 0u);
        const u32 defZeroY = readGuestU32(kDefaultVecZeroAddr + 4u);
        const u32 defZeroZ = readGuestU32(kDefaultVecZeroAddr + 8u);

        for (u32 viewAddr = viewArrayAddr; viewAddr != viewEndAddr; viewAddr += 3948u) {
            const u32 byteDelta = viewAddr - viewArrayAddr;
            const u32 viewIdx =
                static_cast<u32>((static_cast<u64>(byteDelta) * 0x084cc629ull) >> 39u);
            if (viewIdx == 0u) {
                botw::abi::call<void>(0x03a837f4u, toHostPtr(viewAddr), 5u, toHostPtr(heapAddr));
                botw::abi::call<void>(0x03a83d34u, toHostPtr(viewAddr), 6u, 1u, 0u, 1u);
                botw::abi::call<void>(0x03a83d34u, toHostPtr(viewAddr), 6u, 1u, 0u, 1u);
                botw::abi::call<void>(0x03a83d34u, toHostPtr(viewAddr), 6u, 1u, 0u, 1u);
                botw::abi::call<void>(0x03a83d34u, toHostPtr(viewAddr), 6u, 1u, 0u, 1u);
                botw::abi::call<void>(0x03a83d34u, toHostPtr(viewAddr), 6u, 3u, 0u, 1u);
                botw::abi::call<void>(0x03a83958u, toHostPtr(viewAddr), toHostPtr(heapAddr), 2u,
                                      1u);
            } else {
                botw::abi::call<void>(0x03a83890u, toHostPtr(viewAddr),
                                      toHostPtr(readGuestU32(selfAddr + 12u)));
                botw::abi::call<void>(0x03a83958u, toHostPtr(viewAddr), toHostPtr(heapAddr), 2u,
                                      1u);
            }

            writeGuestU32(viewAddr + 0xf40u, defZeroX);
            writeGuestU32(viewAddr + 0xf44u, defZeroY);
            writeGuestU32(viewAddr + 0xf48u, defZeroZ);

            writeGuestU32(viewAddr + 0xf58u, oneBits);
            writeGuestU32(viewAddr + 0x48u, viewAddr + 0x6cu);
            writeGuestU8(viewAddr + 0xf3du, 0u);
            writeGuestU32(viewAddr + 0xf4cu, defTargetX);
            writeGuestU8(viewAddr + 0x482u, 0u);
            writeGuestU8(viewAddr + 0x480u, 0u);
            writeGuestU8(viewAddr + 0x481u, 0u);
            writeGuestU32(viewAddr + 0xf50u, defTargetY);
            writeGuestU32(viewAddr + 0xf54u, defTargetZ);
            writeGuestU32(viewAddr + 0x4cu, viewAddr + 0x1c4u);
            writeGuestU32(viewAddr + 0x48cu, readGuestU32(viewAddr + 0x48cu) | 4u);

            writeGuestU8(viewAddr + 0x5feu, 0u);
            writeGuestU8(viewAddr + 0x5fdu, 0u);
            writeGuestU8(viewAddr + 0x5fcu, 0u);
            writeGuestU32(viewAddr + 0x608u, readGuestU32(viewAddr + 0x608u) | 4u);

            writeGuestU32(viewAddr + 0xf5cu, pointOneBits);
            writeGuestU32(viewAddr + 0xce0u, oneBits);
            writeGuestU32(viewAddr + 0xf38u, zeroBits);
            writeGuestU8(viewAddr + 0xf3cu, static_cast<u8>(readGuestU8(viewAddr + 0xf3cu) | 4u));
            writeGuestU32(viewAddr + 0xf2cu, thousandBits);
            writeGuestU32(viewAddr + 0xcd8u, negOneBits);
            writeGuestU32(viewAddr + 0xce8u, oneBits);
            writeGuestU32(viewAddr + 0xcd4u, negOneBits);
            writeGuestU32(viewAddr + 0xf68u, 0u);
            writeGuestU32(viewAddr + 0xf60u, twentyFiveKBits);
            writeGuestU32(viewAddr + 0xce4u, oneBits);
            writeGuestU32(viewAddr + 0xcdcu, negOneBits);

            const u32 rbStart = viewAddr + 0x614u;
            const u32 rbEnd = viewAddr + 0xcd4u;
            for (u32 rbAddr = rbStart; rbAddr != rbEnd; rbAddr += 864u) {
                const u32 texEnd = rbAddr + 752u;
                for (u32 texAddr = rbAddr; texAddr != texEnd; texAddr += 188u) {
                    const u32 width = readGuestU32(selfAddr + 0x1fcu);
                    const u32 height = readGuestU32(selfAddr + 0x200u);
                    botw::abi::call<void>(0x03a7e618u, toHostPtr(texAddr), 1u, 43u, width, height,
                                          1u, 1u, 1u, 0u, 1u);
                    const u32 texMemAddr = texAddr + 0xa0u;
                    const u32 alignSize = (readGuestU32(texAddr + 0x50u) + 63u) & 0xffffffc0u;
                    botw::abi::call<void>(0x03a4db98u, toHostPtr(texMemAddr),
                                          readGuestU32(texAddr + 0x38u), toHostPtr(heapAddr),
                                          alignSize, 8u);
                    botw::abi::call<void>(0x03a4d844u, toHostPtr(texDataTmpAddr),
                                          toHostPtr(texMemAddr), 0u);

                    const u32 holderAddr = readGuestU32(texAddr + 0xa8u);
                    u32 clearBase = 0u;
                    if (holderAddr != 0u) {
                        const u32 baseAddr = readGuestU32(holderAddr);
                        const u32 offset = botw::abi::call<u32>(0x03a4d8f8u, toHostPtr(texMemAddr));
                        clearBase = baseAddr + offset;
                    } else {
                        clearBase = botw::abi::call<u32>(0x03a4d8f8u, toHostPtr(texMemAddr));
                    }
                    const s32 clearBytes = readGuestS32(texMemAddr + 4u);
                    for (s32 b = 0; b < clearBytes; ++b) {
                        writeGuestU8(clearBase + static_cast<u32>(b), 0u);
                    }

                    botw::abi::call<void>(0x03a4d724u, toHostPtr(texDataTmpAddr),
                                          readGuestU32(texAddr + 0x38u));
                    writeGuestU32(texDataCopyAddr + 0u, readGuestU32(texDataTmpAddr + 0u));
                    writeGuestU32(texDataCopyAddr + 4u, readGuestU32(texDataTmpAddr + 4u));
                    writeGuestU32(texDataCopyAddr + 8u, readGuestU32(texDataTmpAddr + 8u));
                    botw::abi::call<void>(0x03a7e6f8u, toHostPtr(texAddr),
                                          toHostPtr(texDataCopyAddr), 0u);
                }

                writePairU32(rbAddr + 0x2f0u, kMatPairOneZeroAddr);
                writePairU32(rbAddr + 0x2f8u, kMatPairZeroZeroAddr);
                writePairU32(rbAddr + 0x300u, kMatPairZeroOneAddr);
                writePairU32(rbAddr + 0x308u, kMatPairZeroZeroAddr);
                writePairU32(rbAddr + 0x310u, kMatPairZeroZeroAddr);
                writePairU32(rbAddr + 0x318u, kMatPairOneZeroAddr);
                writePairU32(rbAddr + 0x320u, kMatPairOneZeroAddr);
                writePairU32(rbAddr + 0x328u, kMatPairZeroZeroAddr);
                writePairU32(rbAddr + 0x330u, kMatPairZeroOneAddr);
                writePairU32(rbAddr + 0x338u, kMatPairZeroZeroAddr);
                writePairU32(rbAddr + 0x340u, kMatPairZeroZeroAddr);
                writePairU32(rbAddr + 0x348u, kMatPairOneZeroAddr);
                writeGuestU32(rbAddr + 0x350u, pointOneBits);
                writeGuestU32(rbAddr + 0x354u, thousandBits);
                writeGuestU32(rbAddr + 0x358u, fiftyBits);
            }

            const s32 tileCount = readGuestS32(selfAddr + 0x1fcu) * readGuestS32(selfAddr + 0x200u);
            const u32 tileListAddr = viewAddr + 0xcecu;
            if (tileCount > 0) {
                const u32 tileBufAddr =
                    allocFromHeapOrCurrent(heapAddr, static_cast<u32>(tileCount) << 5u, 4u);
                if (tileBufAddr != 0u) {
                    for (s32 t = 0; t < tileCount; ++t) {
                        const u32 tilePtr = tileBufAddr + (static_cast<u32>(t) << 5u);
                        if (tilePtr == 0u) {
                            continue;
                        }
                        writeGuestU32(tilePtr + 0u, posMaxBits);
                        writeGuestU32(tilePtr + 4u, posMaxBits);
                        writeGuestU32(tilePtr + 8u, posMaxBits);
                        writeGuestU32(tilePtr + 12u, negMaxBits);
                        writeGuestU32(tilePtr + 16u, negMaxBits);
                        writeGuestU32(tilePtr + 20u, negMaxBits);
                    }
                    writeGuestU32(tileListAddr + 4u, tileBufAddr);
                    writeGuestU32(tileListAddr + 0u, static_cast<u32>(tileCount));
                }
            }

            const u32 curTileCount = readGuestU32(tileListAddr + 0u);
            u32 tileIter = readGuestU32(tileListAddr + 4u);
            const u32 tileEnd = tileIter + (curTileCount << 5u);
            while (tileIter != tileEnd) {
                writeGuestU32(tileIter + 0u, zeroBits);
                writeGuestU32(tileIter + 4u, zeroBits);
                writeGuestU32(tileIter + 8u, zeroBits);
                writeGuestU32(tileIter + 12u, oneBits);
                writeGuestU32(tileIter + 16u, oneBits);
                writeGuestU32(tileIter + 20u, oneBits);
                writeGuestU32(tileIter + 24u, zeroBits);
                writeGuestU32(tileIter + 28u, zeroBits);
                tileIter += 32u;
            }
        }
    }

    writeGuestU32(safeStrAddr + 0u, kStrDepthAnalyzerShaderAddr);
    writeGuestU32(safeStrAddr + 4u, kSafeStringVtableAddr);
    const s32 shaderIdx =
        botw::abi::call<s32>(0x03a7dc28u, toHostPtr(archiveAddr), toHostPtr(safeStrAddr));
    if (shaderIdx >= 0 && static_cast<u32>(shaderIdx) < readGuestU32(archiveAddr + 0x1cu)) {
        writeGuestU32(selfAddr + 0x10u,
                      readGuestU32(archiveAddr + 0x20u) + static_cast<u32>(shaderIdx) * 172u);
    } else {
        writeGuestU32(selfAddr + 0x10u, 0u);
    }

    const s32 histCount = readGuestS32(kHistoryCountAddr);
    if (histCount > 0) {
        const u32 histBufAddr =
            allocFromHeapOrCurrent(heapAddr, static_cast<u32>(histCount) << 2u, 4u);
        if (histBufAddr != 0u) {
            writeGuestU32(selfAddr + 0x208u, histBufAddr);
            writeGuestU32(selfAddr + 0x204u, static_cast<u32>(histCount));
        }
    }

    const s32 curHistCount = readGuestS32(selfAddr + 0x204u);
    for (s32 i = 0; i < curHistCount; ++i) {
        writeGuestU32(readGuestU32(selfAddr + 0x208u) + (static_cast<u32>(i) << 2u), oneBits);
    }

    writeGuestU32(safeStrAddr + 0u, kStrDepthAnalyzerDebugAddr);
    writeGuestU32(safeStrAddr + 4u, kSafeStringVtableAddr);
    botw::abi::call<void>(0x03abd63cu, toHostPtr(selfAddr + 0x14u), static_cast<u32>(viewCount),
                          toHostPtr(safeStrAddr), toHostPtr(heapAddr));
#endif
}

void updateDepthAnalyzerCamera038a305c(u8* self, u32 viewIdx, const u8* eyePos, const u8* atPos,
                                       f32 fovY, f32 dt) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)viewIdx;
    (void)eyePos;
    (void)atPos;
    (void)fovY;
    (void)dt;
#else
    using namespace detail_ksysUnit038a4be8;

    const u32 selfAddr = toGuestAddr(self);
    const u32 eyeAddr = toGuestAddr(eyePos);
    const u32 atAddr = toGuestAddr(atPos);

    u32 viewAddr = readGuestU32(selfAddr + 12u);
    if (viewIdx < readGuestU32(selfAddr + 8u)) {
        viewAddr += viewIdx * 3948u;
    }

    f32 prevDirX = readGuestF32(viewAddr + 0xf4cu) - readGuestF32(viewAddr + 0xf40u);
    f32 prevDirY = readGuestF32(viewAddr + 0xf50u) - readGuestF32(viewAddr + 0xf44u);
    f32 prevDirZ = readGuestF32(viewAddr + 0xf54u) - readGuestF32(viewAddr + 0xf48u);

    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 prevLenSq =
        std::fmaf(prevDirZ, prevDirZ, std::fmaf(prevDirX, prevDirX, prevDirY * prevDirY));
    if (prevLenSq > zeroF) {
        const f32 invLen = invSqrtNewton(prevLenSq);
        prevDirX *= invLen;
        prevDirY *= invLen;
        prevDirZ *= invLen;
    }

    f32 curDirX = readGuestF32(atAddr + 0u) - readGuestF32(eyeAddr + 0u);
    f32 curDirY = readGuestF32(atAddr + 4u) - readGuestF32(eyeAddr + 4u);
    f32 curDirZ = readGuestF32(atAddr + 8u) - readGuestF32(eyeAddr + 8u);
    const f32 curLenSq =
        std::fmaf(curDirZ, curDirZ, std::fmaf(curDirX, curDirX, curDirY * curDirY));
    if (curLenSq > zeroF) {
        const f32 invLen = invSqrtNewton(curLenSq);
        curDirX *= invLen;
        curDirY *= invLen;
        curDirZ *= invLen;
    }

    const f32 posDeltaX = readGuestF32(eyeAddr + 0u) - readGuestF32(viewAddr + 0xf40u);
    const f32 posDeltaZ = readGuestF32(eyeAddr + 8u) - readGuestF32(viewAddr + 0xf48u);

    botw::GuestLocal<std::array<u8, 12>> dirDeltaBuf{};
    const u32 dirDeltaAddr = toGuestAddr(dirDeltaBuf.ptr()->data());
    writeGuestF32(dirDeltaAddr + 0u, curDirX - prevDirX);
    writeGuestF32(dirDeltaAddr + 4u, curDirY - prevDirY);
    writeGuestF32(dirDeltaAddr + 8u, curDirZ - prevDirZ);

    u8 viewFlags = static_cast<u8>(readGuestU8(viewAddr + 0xf3cu) & ~4u);
    writeGuestU8(viewAddr + 0xf3cu, viewFlags);
    if (((viewFlags >> 3u) & 1u) != 0u) {
        writeGuestU8(viewAddr + 0xf3cu, static_cast<u8>((viewFlags | 4u) & ~8u));
    } else {
        const f32 fovDeltaDeg =
            std::fabs(fovY - readGuestF32(viewAddr + 0xf58u)) * readGuestF32(kFloatRadToDegAddr);
        if (dt * readGuestF32(selfAddr + 0x214u) < fovDeltaDeg) {
            writeGuestU8(viewAddr + 0xf3cu, static_cast<u8>(viewFlags | 4u));
        } else {
            const f32 horizDistSq = std::fmaf(posDeltaX, posDeltaX, posDeltaZ * posDeltaZ);
            const f32 horizDist = (horizDistSq > zeroF) ? (invSqrtNewton(horizDistSq) * horizDistSq)
                                                        : (zeroF * horizDistSq);
            if (dt * readGuestF32(selfAddr + 0x218u) < horizDist) {
                writeGuestU8(viewAddr + 0xf3cu,
                             static_cast<u8>(readGuestU8(viewAddr + 0xf3cu) | 4u));
            } else {
                const f32 dirLimit = dt * readGuestF32(selfAddr + 0x220u);
                const f32 dirLen = botw::abi::call<f32>(0x03c6fcf0u, toHostPtr(dirDeltaAddr));
                if (dirLimit < dirLen) {
                    writeGuestU8(viewAddr + 0xf3cu,
                                 static_cast<u8>(readGuestU8(viewAddr + 0xf3cu) | 4u));
                }
            }
        }
    }

    writeGuestU32(viewAddr + 0xf40u, readGuestU32(eyeAddr + 0u));
    writeGuestU32(viewAddr + 0xf44u, readGuestU32(eyeAddr + 4u));
    writeGuestU32(viewAddr + 0xf48u, readGuestU32(eyeAddr + 8u));
    writeGuestU32(viewAddr + 0xf4cu, readGuestU32(atAddr + 0u));
    writeGuestU32(viewAddr + 0xf50u, readGuestU32(atAddr + 4u));
    writeGuestU32(viewAddr + 0xf54u, readGuestU32(atAddr + 8u));
    writeGuestF32(viewAddr + 0xf58u, fovY);

    u32 checkViewAddr = readGuestU32(selfAddr + 12u);
    if (viewIdx < readGuestU32(selfAddr + 8u)) {
        checkViewAddr += viewIdx * 3948u;
    }
    const u8 updatedFlags = readGuestU8(checkViewAddr + 0xf3cu);
    f32 curFov = fovY;
    if (((updatedFlags >> 2u) & 1u) != 0u || ((updatedFlags >> 4u) & 1u) != 0u) {
        curFov = readGuestF32(viewAddr + 0xf58u);
        writeGuestU32(viewAddr + 0xf5cu, readGuestU32(kNearClipMinAddr));
    }

    const f32 zoomFactor = readGuestF32(kRefFovAddr) / curFov - readGuestF32(kFloatOneAddr);
    writeGuestF32(viewAddr + 0xf64u, ppcFsel(zoomFactor, zoomFactor, zeroF));
#endif
}

void prepareDepthAnalyzerUniforms038a3450(u8* self, u32 viewIdx, u8* cameraObj, u8* projObj) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)viewIdx;
    (void)cameraObj;
    (void)projObj;
#else
    using namespace detail_ksysUnit038a4be8;

    const u32 selfAddr = toGuestAddr(self);
    u32 viewAddr = readGuestU32(selfAddr + 12u);
    if (viewIdx < readGuestU32(selfAddr + 8u)) {
        viewAddr += viewIdx * 3948u;
    }

    botw::abi::call<void>(0x03b26d08u, toHostPtr(viewAddr + 0xcf4u), cameraObj, projObj);

    botw::GuestLocal<std::array<u8, 0x450>> stackBuf{};
    const u32 localBase = toGuestAddr(stackBuf.ptr()->data());
    const u32 vec4AAddr = localBase + 0x00u;
    const u32 vec4BAddr = localBase + 0x10u;
    const u32 flushBufAddr = localBase + 0x20u;
    const u32 fmtStrAddr = localBase + 0x38u;

    if ((readGuestU32(selfAddr + 4u) & 1u) != 0u) {
        botw::abi::call<void>(0x038a4dccu, toHostPtr(fmtStrAddr), toHostPtr(kFmtBoundsAddr),
                              readGuestF32(viewAddr + 0xcd4u), readGuestF32(viewAddr + 0xcd8u),
                              readGuestF32(viewAddr + 0xcdcu), readGuestF32(viewAddr + 0xce0u),
                              readGuestF32(viewAddr + 0xce4u), readGuestF32(viewAddr + 0xce8u));

        const f32 fovDeg = readGuestF32(viewAddr + 0xf58u) * readGuestF32(kFloatRadToDegAddr);
        botw::abi::call<void>(0x038a4dccu, toHostPtr(fmtStrAddr), toHostPtr(kFmtCameraAddr), fovDeg,
                              readGuestF32(viewAddr + 0xf64u), readGuestF32(viewAddr + 0xdd4u),
                              readGuestF32(viewAddr + 0xf5cu), readGuestF32(viewAddr + 0xdd8u),
                              readGuestF32(viewAddr + 0xf60u), readGuestF32(viewAddr + 0xf38u));

        const u8 flags = readGuestU8(viewAddr + 0xf3cu);
        const u32 warpStr = (((flags >> 2u) & 1u) != 0u) ? kStrOnAddr : kStrOffAddr;
        const u32 clipStr = (((flags >> 6u) & 1u) != 0u) ? kStrOnAddr : kStrOffAddr;
        const u32 touchStr = (((flags >> 4u) & 1u) != 0u) ? kStrOnAddr : kStrOffAddr;
        botw::abi::call<void>(0x038a4dccu, toHostPtr(fmtStrAddr), toHostPtr(kFmtFlagsAddr),
                              toHostPtr(warpStr), toHostPtr(clipStr), toHostPtr(touchStr));

        auto tileAddr = [](u32 base, u32 count, u32 idx) -> u32 {
            return (idx < count) ? (base + (idx << 5u)) : base;
        };

        {
            const u32 count = readGuestU32(viewAddr + 0xcecu);
            const u32 base = readGuestU32(viewAddr + 0xcf0u);
            const u32 stride = readGuestU32(selfAddr + 0x1fcu);
            const u32 t0 = base;
            const u32 t1 = tileAddr(base, count, 1u);
            const u32 t2 = tileAddr(base, count, 2u);
            const u32 t3 = tileAddr(base, count, stride);
            const u32 t4 = tileAddr(base, count, stride + 1u);
            const u32 t5 = tileAddr(base, count, stride + 2u);
            const u32 t6 = tileAddr(base, count, stride * 2u);
            const u32 t7 = tileAddr(base, count, stride * 2u + 1u);
            const u32 t8 = tileAddr(base, count, stride * 2u + 2u);
            const f32 vMaxZ = readGuestF32(viewAddr + 0xce8u);
            const f32 v0 = readGuestF32(t0 + 20u);
            const f32 v1 = readGuestF32(t1 + 20u);
            const f32 v2 = readGuestF32(t2 + 20u);
            const f32 v3 = readGuestF32(t3 + 20u);
            const f32 v4 = readGuestF32(t4 + 20u);
            const f32 v5 = readGuestF32(t5 + 20u);
            const f32 v6 = readGuestF32(t6 + 20u);
            (void)readGuestF32(t7 + 20u);
            (void)readGuestF32(t8 + 20u);
            botw::abi::call<void>(0x038a4dccu, toHostPtr(fmtStrAddr), toHostPtr(kFmtTileMaxZAddr),
                                  vMaxZ, v0, v1, v2, v3, v4, v5, v6);
        }

        {
            const u32 count = readGuestU32(viewAddr + 0xcecu);
            const u32 base = readGuestU32(viewAddr + 0xcf0u);
            const u32 stride = readGuestU32(selfAddr + 0x1fcu);
            const u32 t0 = base;
            const u32 t1 = tileAddr(base, count, 1u);
            const u32 t2 = tileAddr(base, count, 2u);
            const u32 t3 = tileAddr(base, count, stride);
            const u32 t4 = tileAddr(base, count, stride + 1u);
            const u32 t5 = tileAddr(base, count, stride + 2u);
            const u32 t6 = tileAddr(base, count, stride * 2u);
            const u32 t7 = tileAddr(base, count, stride * 2u + 1u);
            const u32 t8 = tileAddr(base, count, stride * 2u + 2u);
            const f32 avg0 = readGuestF32(viewAddr + 0xf30u);
            const f32 avg1 = readGuestF32(viewAddr + 0xf34u);
            const f32 v0 = readGuestF32(t0 + 24u);
            const f32 v1 = readGuestF32(t1 + 24u);
            const f32 v2 = readGuestF32(t2 + 24u);
            const f32 v3 = readGuestF32(t3 + 24u);
            const f32 v4 = readGuestF32(t4 + 24u);
            const f32 v5 = readGuestF32(t5 + 24u);
            (void)readGuestF32(t6 + 24u);
            (void)readGuestF32(t7 + 24u);
            (void)readGuestF32(t8 + 24u);
            botw::abi::call<void>(0x038a4dccu, toHostPtr(fmtStrAddr), toHostPtr(kFmtTileAvgZAddr),
                                  avg0, avg1, v0, v1, v2, v3, v4, v5);
        }
    }

    const u32 prevSlot = static_cast<u32>(readGuestU8(viewAddr + 0x21u));
    const u32 nextSlot = (prevSlot + 1u) & 1u;
    const u32 blockStride = static_cast<u32>(readGuestU16(viewAddr + 0x24u));
    const u32 uboAlign = readGuestU32(viewAddr + 0x0cu);
    writeGuestU8(viewAddr + 0x21u, static_cast<u8>(nextSlot));
    writeGuestU8(viewAddr + 0xf3du, static_cast<u8>(prevSlot));

    const u32 uboDataAddr = readGuestU32(viewAddr + 0x14u) + uboAlign * (nextSlot * blockStride) +
                            readGuestU32(viewAddr + 0x18u);
    writeGuestU32(viewAddr + 0x04u, uboDataAddr);

    const u32 rbAddr = viewAddr + 0x614u + nextSlot * 864u;
    botw::abi::call<void>(0x03c6fe5cu, toHostPtr(viewAddr + 0xcf4u), toHostPtr(rbAddr + 0x2f0u));
    botw::abi::call<void>(0x03c6fe5cu, toHostPtr(viewAddr + 0xd24u), toHostPtr(rbAddr + 0x320u));

    const f32 fovVal = readGuestF32(viewAddr + 0xddcu);
    const f32 nearVal = readGuestF32(viewAddr + 0xdd4u);
    const f32 farVal = readGuestF32(viewAddr + 0xdd8u);
    writeGuestF32(rbAddr + 0x358u, fovVal);
    writeGuestF32(rbAddr + 0x350u, nearVal);
    writeGuestF32(rbAddr + 0x354u, farVal);

    const f32 oneF = readGuestF32(kFloatOneAddr);
    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 maxFar = readGuestF32(viewAddr + 0xf2cu);
    const f32 oneMinusNearOverFar = oneF - nearVal / farVal;
    const f32 oneMinusNearOverMax = oneF - nearVal / maxFar;
    const f32 farMinusNear = farVal - nearVal;
    const f32 maxMinusNear = maxFar - nearVal;
    const f32 scaleZ = oneMinusNearOverMax / oneMinusNearOverFar;
    const f32 aspectParam = readGuestF32(viewAddr + 0xde8u);
    const f32 linearScale = maxMinusNear / farMinusNear;

    writeGuestF32(vec4AAddr + 0u, nearVal);
    writeGuestF32(vec4AAddr + 4u, oneMinusNearOverFar);
    writeGuestF32(vec4AAddr + 8u, farMinusNear);
    writeGuestF32(vec4AAddr + 12u, zeroF);
    botw::abi::call<void>(0x03a83f6cu, toHostPtr(viewAddr), toHostPtr(readGuestU32(viewAddr + 4u)),
                          0u, toHostPtr(vec4AAddr), 0u, 1u);

    writeGuestF32(vec4AAddr + 0u, scaleZ);
    writeGuestF32(vec4AAddr + 4u, scaleZ);
    writeGuestF32(vec4AAddr + 8u, linearScale);
    writeGuestF32(vec4AAddr + 12u, linearScale);
    botw::abi::call<void>(0x03a83f6cu, toHostPtr(viewAddr), toHostPtr(readGuestU32(viewAddr + 4u)),
                          1u, toHostPtr(vec4AAddr), 0u, 1u);

    const f32 scaledX = aspectParam * readGuestF32(viewAddr + 0xde0u);
    writeGuestF32(vec4AAddr + 0u, scaledX);
    writeGuestF32(vec4AAddr + 4u, aspectParam);
    writeGuestF32(vec4AAddr + 8u, oneF);
    writeGuestF32(vec4AAddr + 12u, oneF);
    botw::abi::call<void>(0x03a83f6cu, toHostPtr(viewAddr), toHostPtr(readGuestU32(viewAddr + 4u)),
                          2u, toHostPtr(vec4AAddr), 0u, 1u);

    writeGuestF32(vec4BAddr + 8u, oneF);
    writeGuestF32(vec4BAddr + 12u, oneF);
    if (((readGuestU32(selfAddr + 4u) >> 2u) & 1u) != 0u) {
        const f32 fourF = readGuestF32(kFloatFourAddr);
        writeGuestF32(vec4BAddr + 0u, fourF);
        writeGuestF32(vec4BAddr + 4u, fourF);
    } else {
        writeGuestF32(vec4BAddr + 0u, oneF);
        writeGuestF32(vec4BAddr + 4u, oneF);
    }
    botw::abi::call<void>(0x03a83f6cu, toHostPtr(viewAddr), toHostPtr(readGuestU32(viewAddr + 4u)),
                          3u, toHostPtr(vec4BAddr), 0u, 1u);

    botw::abi::call<void>(0x03a83f6cu, toHostPtr(viewAddr), toHostPtr(readGuestU32(viewAddr + 4u)),
                          4u, toHostPtr(rbAddr + 0x320u), 0u, 3u);

    const u32 flushSlot = static_cast<u32>(readGuestU8(viewAddr + 0x21u));
    const u32 flushOffset = readGuestU32(viewAddr + 0x0cu) *
                                (flushSlot * static_cast<u32>(readGuestU16(viewAddr + 0x24u))) +
                            readGuestU32(viewAddr + 0x18u);
    writeGuestU32(flushBufAddr + 0u, readGuestU32(viewAddr + 0x14u));
    writeGuestU32(flushBufAddr + 4u, flushOffset);
    writeGuestU32(flushBufAddr + 8u, readGuestU32(viewAddr + 0x1cu));
    botw::abi::call<void>(0x03a4d724u, toHostPtr(flushBufAddr), readGuestU32(viewAddr + 0x08u));
#endif
}

void dispatchDepthAnalyzerDownsample038a3b24(u8* self, u8* drawCtx, u32 viewIdx, u8* targetMgr,
                                             u32 passFlag) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)drawCtx;
    (void)viewIdx;
    (void)targetMgr;
    (void)passFlag;
#else
    using namespace detail_ksysUnit038a4be8;

    const u32 selfAddr = toGuestAddr(self);
    const u32 targetMgrAddr = toGuestAddr(targetMgr);

    if (((readGuestU32(selfAddr + 4u) >> 1u) & 1u) == 0u) {
        return;
    }

    u32 viewAddr = readGuestU32(selfAddr + 12u);
    if (viewIdx < readGuestU32(selfAddr + 8u)) {
        viewAddr += viewIdx * 3948u;
    }

    const u32 slotIdx = static_cast<u32>(readGuestU8(viewAddr + 0x21u));
    const u32 rbAddr = viewAddr + 0x614u + slotIdx * 864u;
    const u32 isSecondPass = passFlag & 0xffu;

    const u32 tmCount = readGuestU32(targetMgrAddr + 4u);
    u32 tmElem = readGuestU32(targetMgrAddr + 8u);
    if (viewIdx < tmCount) {
        tmElem += viewIdx * 13380u;
    }

    u32 srcTexAddr = 0u;
    s32 srcW = 0;
    s32 srcH = 0;
    if (isSecondPass != 0u) {
        srcTexAddr = tmElem + 0xb18u;
        const s32 rawW = readGuestS32(tmElem + 0xbdcu);
        srcW = (rawW >= 1) ? rawW : 1;
        const s32 candH = botw::abi::call<s32>(0x03a7e470u, toHostPtr(tmElem + 0xbc0u));
        const s32 curH = readGuestS32(srcTexAddr + 0xc8u);
        srcH = (candH > curH) ? candH : curH;
    } else {
        srcTexAddr = tmElem + 0x19e0u;
        const s32 rawW = readGuestS32(tmElem + 0x1aa4u);
        srcW = (rawW >= 1) ? rawW : 1;
        const s32 candH = botw::abi::call<s32>(0x03a7e470u, toHostPtr(tmElem + 0x1a88u));
        const s32 curH = readGuestS32(srcTexAddr + 0xc8u);
        srcH = (candH > curH) ? candH : curH;
    }

    u32 curW = readGuestU32(selfAddr + 0x1fcu);
    u32 curH = readGuestU32(selfAddr + 0x200u);
    while (curW < static_cast<u32>(srcW) && curH < static_cast<u32>(srcH)) {
        curH <<= 1u;
        curW <<= 1u;
    }

    s32 baseVariant = 0;
    if (isSecondPass != 0u) {
        u32 tmElem2 = readGuestU32(targetMgrAddr + 8u);
        if (viewIdx < readGuestU32(targetMgrAddr + 4u)) {
            tmElem2 += viewIdx * 13380u;
        }
        botw::abi::call<void>(0x03a779a4u, toHostPtr(readGuestU32(tmElem2 + 0x41cu)), drawCtx);
        writeGuestU8(rbAddr + 0x35cu, static_cast<u8>(readGuestU8(rbAddr + 0x35cu) | 2u));
        if (readGuestU8(selfAddr + 0x210u) == 1u) {
            baseVariant = 3;
        }
    } else {
        writeGuestU8(rbAddr + 0x35cu, static_cast<u8>(readGuestU8(rbAddr + 0x35cu) | 1u));
        baseVariant = (readGuestU8(selfAddr + 0x210u) == 1u) ? 9 : 6;
    }

    if (((readGuestU32(selfAddr + 4u) >> 2u) & 1u) != 0u) {
        curH >>= 1u;
        curW >>= 1u;
    }

    const u32 shaderEnvMgr = readGuestU32(kShaderEnvMgrAddr);
    botw::abi::call<void>(0x03a84740u, toHostPtr(shaderEnvMgr + 0x5b0u), drawCtx);

    botw::GuestLocal<std::array<u8, 0x4d0>> stackBuf{};
    const u32 localBase = toGuestAddr(stackBuf.ptr()->data());
    const u32 safeStrAddr = localBase + 0x00u;
    const u32 viewportAddr = localBase + 0x08u;
    const u32 gfxCtxAddr = localBase + 0x20u;
    const u32 fmtStrAddr = localBase + 0xb8u;

    const u32 texPoolMgr = readGuestU32(kTexturePoolMgrAddr);
    botw::abi::call<void>(0x030c0928u, toHostPtr(gfxCtxAddr));
    writeGuestU32(gfxCtxAddr + 0x04u, readGuestU32(gfxCtxAddr + 0x04u) & 0xfffffff9u);
    writeGuestU32(gfxCtxAddr + 0x6cu, 0xffu);
    writeGuestU32(gfxCtxAddr + 0x18u, readGuestU32(gfxCtxAddr + 0x18u) & 0xffff008fu);
    botw::abi::call<void>(0x030c0a80u, toHostPtr(gfxCtxAddr), drawCtx);

    botw::abi::call<void>(0x03a82dc8u, toHostPtr(viewAddr + 0x31cu), toHostPtr(srcTexAddr + 0xa8u));

    u32 curProgram = lookupShaderProgram(readGuestU32(selfAddr + 0x10u), baseVariant);
    u32 prevTex0 = 0u;
    u32 prevTex1 = 0u;
    u32 passIdx = 0u;

    while (readGuestU32(selfAddr + 0x1fcu) < curW || readGuestU32(selfAddr + 0x200u) < curH) {
        curW >>= 1u;
        curH >>= 1u;
        const u32 oldTex0 = prevTex0;
        const u32 oldTex1 = prevTex1;

        if (curW == readGuestU32(selfAddr + 0x1fcu) && curH == readGuestU32(selfAddr + 0x200u)) {
            const u32 rbTexIdx = (isSecondPass != 0u) ? 2u : 0u;
            curProgram = lookupShaderProgram(readGuestU32(selfAddr + 0x10u), baseVariant + 2);
            const u32 rbTexBase = rbAddr + rbTexIdx * 188u;
            botw::abi::call<void>(0x02f4c3c0u, toHostPtr(viewAddr + 0x6cu), toHostPtr(rbTexBase),
                                  static_cast<u32>(readGuestU8(viewAddr + 0x112u)),
                                  static_cast<u32>(readGuestU16(viewAddr + 0x110u)));
            botw::abi::call<void>(0x02f4c3c0u, toHostPtr(viewAddr + 0x1c4u),
                                  toHostPtr(rbTexBase + 188u),
                                  static_cast<u32>(readGuestU8(viewAddr + 0x26au)),
                                  static_cast<u32>(readGuestU16(viewAddr + 0x268u)));
            botw::abi::call<void>(0x03a7ad10u, toHostPtr(curProgram), drawCtx, 1u);
        } else {
            writeGuestU32(safeStrAddr + 0u, kStrData0NameAddr);
            writeGuestU32(safeStrAddr + 4u, kSafeStringVtableAddr);
            prevTex0 =
                botw::abi::call<u32>(0x03ac47c0u, toHostPtr(texPoolMgr), drawCtx,
                                     toHostPtr(safeStrAddr), 43u, curW, curH, 1u, 0u, 0u, 1u, 0u);
            writeGuestU32(safeStrAddr + 0u, kStrData1NameAddr);
            writeGuestU32(safeStrAddr + 4u, kSafeStringVtableAddr);
            prevTex1 =
                botw::abi::call<u32>(0x03ac47c0u, toHostPtr(texPoolMgr), drawCtx,
                                     toHostPtr(safeStrAddr), 43u, curW, curH, 1u, 0u, 0u, 1u, 0u);
            botw::abi::call<void>(0x02f4c3c0u, toHostPtr(viewAddr + 0x6cu), toHostPtr(prevTex0),
                                  static_cast<u32>(readGuestU8(viewAddr + 0x112u)),
                                  static_cast<u32>(readGuestU16(viewAddr + 0x110u)));
            botw::abi::call<void>(0x02f4c3c0u, toHostPtr(viewAddr + 0x1c4u), toHostPtr(prevTex1),
                                  static_cast<u32>(readGuestU8(viewAddr + 0x26au)),
                                  static_cast<u32>(readGuestU16(viewAddr + 0x268u)));
            botw::abi::call<void>(0x03a7ad10u, toHostPtr(curProgram), drawCtx, 1u);
        }

        const u32 uboLocAddr = readGuestU32(curProgram + 0x3cu);
        const u32 uboPtr = readGuestU32(viewAddr + 4u);
        const u32 uboSize = readGuestU32(viewAddr + 8u);
        if (readGuestS32(uboLocAddr) != -1) {
            const s32 psLoc = static_cast<s32>(static_cast<s8>(readGuestU8(uboLocAddr + 1u)));
            if (psLoc != -1) {
                botw::abi::call<void>(kGx2SetPixelUniformBlockAddr, static_cast<u32>(psLoc),
                                      uboSize, toHostPtr(uboPtr));
            }
            const s32 vsLoc = static_cast<s32>(static_cast<s8>(readGuestU8(uboLocAddr + 0u)));
            if (vsLoc != -1) {
                botw::abi::call<void>(kGx2SetVertexUniformBlockAddr, static_cast<u32>(vsLoc),
                                      uboSize, toHostPtr(uboPtr));
            }
            const s32 gsLoc = static_cast<s32>(static_cast<s8>(readGuestU8(uboLocAddr + 2u)));
            if (gsLoc != -1) {
                botw::abi::call<void>(kGx2SetGeometryUniformBlockAddr, static_cast<u32>(gsLoc),
                                      uboSize, toHostPtr(uboPtr));
            }
        }

        botw::abi::call<void>(0x03a833ecu, toHostPtr(viewAddr + 0x31cu), drawCtx,
                              toHostPtr(readGuestU32(curProgram + 0x4cu)), 0xffffffffu, 0u);
        u32 samplerLoc1 = readGuestU32(curProgram + 0x4cu);
        if (readGuestU32(curProgram + 0x48u) > 1u) {
            samplerLoc1 += 12u;
        }
        botw::abi::call<void>(0x03a833ecu, toHostPtr(viewAddr + 0x498u), drawCtx,
                              toHostPtr(samplerLoc1), 0xffffffffu, 0u);

        botw::abi::call<void>(0x03a75b68u, toHostPtr(viewAddr + 0x2cu), 0u);
        botw::abi::call<void>(0x030c078cu, toHostPtr(viewAddr + 0x2cu), drawCtx);
        const u32 vpPtr =
            botw::abi::call<u32>(0x030c4190u, toHostPtr(viewportAddr), toHostPtr(viewAddr + 0x2cu));
        botw::abi::call<void>(0x030c44ccu, toHostPtr(vpPtr), drawCtx, toHostPtr(viewAddr + 0x2cu));

        const u32 primMgr = readGuestU32(kPrimitiveDrawMgrAddr);
        const u32 idxCount = readGuestU32(primMgr + 0x3c8u);
        const u32 primMode = readGuestU32(primMgr + 0x3b8u);
        if (idxCount != 0u) {
            const u32 primDesc = primMgr + 0x3b4u;
            const u32 idxType = readGuestU32(primDesc + 0u);
            const u32 idxAddr = readGuestU32(primDesc + 8u) + readGuestU32(primDesc + 12u);
            botw::abi::call<void>(kGx2DrawExAddr, primMode, idxCount, idxType, toHostPtr(idxAddr),
                                  0u, 1u, 0u);
        }

        if (oldTex0 != 0u) {
            botw::abi::call<void>(0x03ac4e2cu, toHostPtr(texPoolMgr), toHostPtr(oldTex0));
        }
        if (oldTex1 != 0u) {
            botw::abi::call<void>(0x03ac4e2cu, toHostPtr(texPoolMgr), toHostPtr(oldTex1));
        }

        botw::abi::call<void>(0x03a775ecu, toHostPtr(viewAddr + 0x6cu), drawCtx);
        botw::abi::call<void>(0x03a775ecu, toHostPtr(viewAddr + 0x1c4u), drawCtx);

        if (prevTex0 != 0u) {
            botw::abi::call<void>(0x03a82dc8u, toHostPtr(viewAddr + 0x31cu), toHostPtr(prevTex0));
        }
        if (prevTex1 != 0u) {
            botw::abi::call<void>(0x03a82dc8u, toHostPtr(viewAddr + 0x498u), toHostPtr(prevTex1));
        }

        curProgram = lookupShaderProgram(readGuestU32(selfAddr + 0x10u), baseVariant + 1);
        botw::abi::call<void>(0x038a4dccu, toHostPtr(fmtStrAddr), toHostPtr(kFmtData0Addr),
                              passIdx);
        botw::abi::call<void>(0x038a4dccu, toHostPtr(fmtStrAddr), toHostPtr(kFmtData1Addr),
                              passIdx);
        ++passIdx;
    }
#endif
}

} // namespace ksys

BOTW_EXPORT(0x038a279c, &ksys::initDepthAnalyzer038a279c);
BOTW_EXPORT(0x038a305c, &ksys::updateDepthAnalyzerCamera038a305c);
BOTW_EXPORT(0x038a3450, &ksys::prepareDepthAnalyzerUniforms038a3450);
BOTW_EXPORT(0x038a3b24, &ksys::dispatchDepthAnalyzerDownsample038a3b24);
