#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_033fda50 {

constexpr u32 kVtableTextureMem = 0x102bfbe8u;
constexpr u32 kVtableSafeString = 0x10263910u;

constexpr u32 kAddrMaxF32 = 0x102bfc44u;
constexpr u32 kAddrNegMaxF32 = 0x102bfc48u;
constexpr u32 kAddrZeroF32 = 0x102bfc4cu;
constexpr u32 kAddrOneF32 = 0x102bfc54u;
constexpr u32 kAddrHalfF32 = 0x102bfc60u;
constexpr u32 kAddrSnapEpsF32 = 0x102bfc90u;
constexpr u32 kAddrSortKeyScaleF32 = 0x102bfc94u;
constexpr u32 kAddrRadiusScaleF32 = 0x102bfc98u;
constexpr u32 kAddrStrGaussian = 0x102bfcc8u;

constexpr u32 kAddrDefaultSamplerParam = 0x1054a51cu;
constexpr u32 kAddrDefaultVec3 = 0x10549dd0u;
constexpr u32 kAddrBlurColorParam = 0x10549db0u;

constexpr u32 kAddrRenderSystemPtr = 0x1047eb9cu;

constexpr u32 kFnBindRenderTargetTex = 0x02f4c3c0u;
constexpr u32 kFnAllocHeapAligned = 0x0308e5a0u;
constexpr u32 kFnBindFrameBuffer = 0x030c078cu;
constexpr u32 kFnInitRenderState = 0x030c0928u;
constexpr u32 kFnApplyRenderState = 0x030c0a80u;
constexpr u32 kFnCopyViewport = 0x030c4190u;
constexpr u32 kFnApplyViewport = 0x030c44ccu;
constexpr u32 kFnIntersectsCircleBox = 0x030c4a20u;
constexpr u32 kFnUpdateShadowCenter = 0x033fa9d0u;
constexpr u32 kFnAddShadowRegion = 0x033fac64u;
constexpr u32 kFnUpdateDirtyRegions = 0x033fafacu;
constexpr u32 kFnFlushBlurTarget = 0x033fcf6cu;
constexpr u32 kFnClearShapeList = 0x0399cd38u;
constexpr u32 kFnCalcShapeSphere = 0x0399e130u;
constexpr u32 kFnFlushTexMemory = 0x03a4d724u;
constexpr u32 kFnInitTexHandle = 0x03a4d844u;
constexpr u32 kFnInitTexMemBase = 0x03a4d9f4u;
constexpr u32 kFnAllocTexSurface = 0x03a4db98u;
constexpr u32 kFnInitFrameBuffer = 0x03a75920u;
constexpr u32 kFnInitTextureData = 0x03a7e38cu;
constexpr u32 kFnInitTexture2D = 0x03a7e618u;
constexpr u32 kFnAttachTextureMem = 0x03a7e6f8u;
constexpr u32 kFnInitTextureSampler = 0x03a82dc8u;
constexpr u32 kFnAcquireTempTarget = 0x03ac47c0u;
constexpr u32 kFnReleaseTempTarget = 0x03ac4e2cu;
constexpr u32 kFnCopyBlurTarget = 0x03ac68d8u;
constexpr u32 kFnRunGaussianBlur = 0x03ac6afcu;

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestConstOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(const u8* base, u32 offset) { return *guestConstOffset(base, offset); }

inline u16 readGuestU16(const u8* base, u32 offset) {
    const u8* p = guestConstOffset(base, offset);
    return static_cast<u16>((static_cast<u16>(p[0]) << 8) | static_cast<u16>(p[1]));
}

inline u32 readGuestU32(const u8* base, u32 offset) {
    const u8* p = guestConstOffset(base, offset);
    return (static_cast<u32>(p[0]) << 24) | (static_cast<u32>(p[1]) << 16) |
           (static_cast<u32>(p[2]) << 8) | static_cast<u32>(p[3]);
}

inline f32 readGuestF32(const u8* base, u32 offset) {
    return std::bit_cast<f32>(readGuestU32(base, offset));
}

inline u8* readGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<u8>(readGuestU32(base, offset));
}

inline void writeGuestU8(u8* base, u32 offset, u8 val) { *guestOffset(base, offset) = val; }

inline void writeGuestU16(u8* base, u32 offset, u16 val) {
    u8* p = guestOffset(base, offset);
    p[0] = static_cast<u8>(val >> 8);
    p[1] = static_cast<u8>(val);
}

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    u8* p = guestOffset(base, offset);
    p[0] = static_cast<u8>(val >> 24);
    p[1] = static_cast<u8>(val >> 16);
    p[2] = static_cast<u8>(val >> 8);
    p[3] = static_cast<u8>(val);
}

inline void writeGuestF32(u8* base, u32 offset, f32 val) {
    writeGuestU32(base, offset, std::bit_cast<u32>(val));
}

inline f32 readGlobalF32(u32 addr) { return readGuestF32(botw::guest_to_host<const u8>(addr), 0u); }

inline u8* readGlobalPtr(u32 addr) { return readGuestPtr(botw::guest_to_host<const u8>(addr), 0u); }

inline f32 fsel(f32 cmp, f32 pos, f32 neg) { return cmp >= 0.0f ? pos : neg; }

inline f32 f32MulStrict(f32 a, f32 b) {
    volatile f32 prod = static_cast<f32>(a * b);
    return prod;
}

inline s32 ppcFctiwz(f32 val) {
    const f64 d = static_cast<f64>(val);
    if (std::isnan(d) || d <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    if (d >= 2147483647.0) {
        return 0x7fffffff;
    }
    return static_cast<s32>(d);
}

inline f32 snapCoordToGrid(f32 coord, f32 cellSize, f32 eps, f32 zero) {
    const f32 cleaned = fsel(static_cast<f32>(eps - std::fabs(coord)), zero, coord);
    const f32 quot = static_cast<f32>(cleaned / cellSize);
    s32 floored = ppcFctiwz(quot);
    const f32 truncF = static_cast<f32>(static_cast<f64>(floored));
    if (truncF != quot && quot < zero) {
        floored = static_cast<s32>(static_cast<u32>(floored) - 1u);
    }
    return f32MulStrict(static_cast<f32>(static_cast<f64>(floored)), cellSize);
}

inline void copyU32Words(u8* dst, u32 dstOff, const u8* src, u32 srcOff, u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        writeGuestU32(dst, dstOff + i * 4u, readGuestU32(src, srcOff + i * 4u));
    }
}

inline void allocateAndBindTexture(u8* texData, u8* heap, u32 surfaceFlag, u8* targetSampler,
                                   u8* handleBufA, u8* handleBufB, u8* headerBuf, bool isColorTex) {
    const u32 surfSize = readGuestU32(texData, 0x38u);
    const u32 surfAlign = readGuestU32(texData, 0x50u);
    u8* memObj = botw::abi::call<u8*>(kFnAllocHeapAligned, 28u, heap, 4u);
    if (memObj != nullptr) {
        botw::abi::call<void>(kFnInitTexMemBase, memObj);
        writeGuestU32(memObj, 0x18u, kVtableTextureMem);
        botw::abi::call<void>(kFnAllocTexSurface, memObj, surfSize, heap, surfAlign, surfaceFlag);
    } else {
        botw::abi::call<void>(kFnAllocTexSurface, static_cast<u8*>(nullptr), surfSize, heap,
                              surfAlign, surfaceFlag);
    }

    if (isColorTex) {
        botw::abi::call<void>(kFnInitTexHandle, handleBufB, memObj, 0u);
        copyU32Words(handleBufA, 0u, handleBufB, 0u, 3u);
        botw::abi::call<void>(kFnAttachTextureMem, texData, handleBufA, 0u);
    } else {
        botw::abi::call<void>(kFnInitTexHandle, handleBufA, memObj, 0u);
        copyU32Words(handleBufB, 0u, handleBufA, 0u, 3u);
        botw::abi::call<void>(kFnAttachTextureMem, texData, handleBufB, 0u);
    }

    copyU32Words(headerBuf, 0u, texData, 0u, 3u);
    botw::abi::call<void>(kFnFlushTexMemory, headerBuf, readGuestU32(texData, 0x38u));
    botw::abi::call<void>(kFnInitTextureSampler, targetSampler, texData);
}

inline void runBlurPass(u8* self, u8* drawCtx, u8* fb, u8* colorBuf, u8* targetTex, u8* sampler,
                        u8* vp, u32 blurParam, u32 isHorizontal, bool updateSampler) {
    botw::abi::call<void>(kFnBindRenderTargetTex, colorBuf, targetTex,
                          static_cast<u32>(readGuestU8(colorBuf, 0xa6u)),
                          static_cast<u32>(readGuestU16(colorBuf, 0xa4u)));
    writeGuestU32(fb, 0x1cu, botw::host_to_guest(colorBuf));
    botw::abi::call<void>(kFnBindFrameBuffer, fb, drawCtx);
    botw::abi::call<void>(kFnRunGaussianBlur, drawCtx, sampler, vp, blurParam, isHorizontal, 1u,
                          botw::guest_to_host<u8>(kAddrBlurColorParam));
    if (updateSampler) {
        botw::abi::call<void>(kFnInitTextureSampler, sampler, targetTex);
    }
    botw::abi::call<void>(kFnFlushBlurTarget, self, drawCtx);
}

} // namespace detail_033fda50
#endif

void initShadowTextures(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033fda50;

    botw::GuestLocal<std::array<u8, 0xa0>> texDataBuf;
    botw::GuestLocal<std::array<u8, 12>> handleBufA;
    botw::GuestLocal<std::array<u8, 12>> handleBufB;
    botw::GuestLocal<std::array<u8, 12>> headerBuf;
    u8* texData = texDataBuf.ptr()->data();

    botw::abi::call<void>(kFnInitTextureData, texData);
    const u32 baseRes = readGuestU32(self, 0x778u);
    botw::abi::call<void>(kFnInitTexture2D, texData, 1u, 59u, baseRes, baseRes, 1u, 1u, 2u, 0u, 1u);
    allocateAndBindTexture(texData, heap, 4u, guestOffset(self, 0x0cu), handleBufA.ptr()->data(),
                           handleBufB.ptr()->data(), headerBuf.ptr()->data(), false);
    writeGuestU8(self, 0x173u, 0u);
    writeGuestU8(self, 0x175u, 0u);
    writeGuestU8(self, 0x174u, 0u);
    writeGuestU32(self, 0x17cu, readGuestU32(self, 0x17cu) | 0x00000002u);

    const u8* defaultSamplerParam = botw::guest_to_host<const u8>(kAddrDefaultSamplerParam);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 res = readGuestU32(self, 0x778u);
        botw::abi::call<void>(kFnInitTexture2D, texData, 1u, 5u, res, res, 1u, 1u, 1u, 0u, 1u);
        u8* mainTarget = guestOffset(self, 0x188u + i * 0x17cu);
        allocateAndBindTexture(texData, heap, 8u, mainTarget, handleBufA.ptr()->data(),
                               handleBufB.ptr()->data(), headerBuf.ptr()->data(), true);
        writeGuestU8(mainTarget, 0x169u, 6u);
        writeGuestU8(mainTarget, 0x167u, 6u);
        writeGuestU8(mainTarget, 0x168u, 6u);
        writeGuestU32(mainTarget, 0x170u, readGuestU32(mainTarget, 0x170u) | 0x00000002u);
        copyU32Words(mainTarget, 0x148u, defaultSamplerParam, 0u, 4u);
        writeGuestU32(mainTarget, 0x170u, readGuestU32(mainTarget, 0x170u) | 0x00000020u);

        if ((readGuestU32(self, 0xe0cu) & 0x00000004u) != 0u) {
            const u32 halfRes = readGuestU32(self, 0x778u) >> 1;
            botw::abi::call<void>(kFnInitTexture2D, texData, 1u, 5u, halfRes, halfRes, 1u, 1u, 0u,
                                  0u, 1u);
            u8* halfTarget = guestOffset(self, 0x480u + i * 0x17cu);
            allocateAndBindTexture(texData, heap, 0u, halfTarget, handleBufA.ptr()->data(),
                                   handleBufB.ptr()->data(), headerBuf.ptr()->data(), true);
            writeGuestU8(halfTarget, 0x169u, 6u);
            writeGuestU8(halfTarget, 0x167u, 6u);
            writeGuestU8(halfTarget, 0x168u, 6u);
            writeGuestU32(halfTarget, 0x170u, readGuestU32(halfTarget, 0x170u) | 0x00000002u);
            copyU32Words(halfTarget, 0x148u, defaultSamplerParam, 0u, 4u);
            writeGuestU32(halfTarget, 0x170u, readGuestU32(halfTarget, 0x170u) | 0x00000020u);
        }
    }

    writeGuestU32(self, 0xe0cu, readGuestU32(self, 0xe0cu) | 0x02000000u);
#else
    (void)self;
    (void)heap;
#endif
}
BOTW_EXPORT(0x033fa0c0, &initShadowTextures);

void updateShadowBounds(u8* self, const u8* targetPos) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033fda50;

    u8* sub = guestOffset(self, 0x7fcu);
    writeGuestU32(sub, 0xa8u, 0u);
    botw::abi::call<void>(kFnClearShapeList, readGuestPtr(sub, 0x160u));
    writeGuestU32(sub, 0xa0u, 0u);

    u32 flags = readGuestU32(self, 0xe0cu);
    bool updatedRegions = false;
    if ((flags & 0x00000002u) != 0u && (flags & 0xf4000000u) != 0u) {
        const f32 eps = readGlobalF32(kAddrSnapEpsF32);
        const f32 zero = readGlobalF32(kAddrZeroF32);
        const f32 cellSize = readGuestF32(self, 0x780u);

        const f32 snapX = snapCoordToGrid(readGuestF32(targetPos, 0x00u), cellSize, eps, zero);
        const f32 snapY = snapCoordToGrid(readGuestF32(targetPos, 0x04u), cellSize, eps, zero);
        const f32 cellSizeAfter = readGuestF32(self, 0x780u);

        writeGuestF32(self, 0x7ecu, snapX);
        writeGuestF32(self, 0x7f0u, snapY);
        writeGuestF32(self, 0x7f4u, static_cast<f32>(snapX + cellSizeAfter));
        writeGuestF32(self, 0x7f8u, static_cast<f32>(snapY + cellSizeAfter));

        botw::abi::call<void>(kFnUpdateShadowCenter, self, guestOffset(self, 0x7e4u), targetPos);

        const f32 half = readGlobalF32(kAddrHalfF32);
        const f32 negMax = readGlobalF32(kAddrNegMaxF32);
        const f32 posMax = readGlobalF32(kAddrMaxF32);
        const f32 cs = readGuestF32(self, 0x780u);
        const f32 gx = readGuestF32(self, 0x7e4u);
        const f32 gy = readGuestF32(self, 0x7e8u);
        const f32 ox = readGuestF32(self, 0x7ecu);
        const f32 oy = readGuestF32(self, 0x7f0u);

        writeGuestF32(self, 0x7dcu, static_cast<f32>(f32MulStrict(gx, cs) + ox));
        writeGuestF32(self, 0x7e0u, static_cast<f32>(f32MulStrict(gy, cs) + oy));

        flags = readGuestU32(self, 0xe0cu);
        if ((flags & 0xc0000000u) != 0u) {
            botw::GuestLocal<std::array<u8, 16>> fullRectBuf;
            u8* fullRect = fullRectBuf.ptr()->data();
            const f32 curGx = readGuestF32(self, 0x7e4u);
            const f32 curGy = readGuestF32(self, 0x7e8u);
            writeGuestF32(fullRect, 0x00u, static_cast<f32>(curGx - half));
            writeGuestF32(fullRect, 0x04u, static_cast<f32>(curGy - half));
            writeGuestF32(fullRect, 0x08u, static_cast<f32>(curGx + half));
            writeGuestF32(fullRect, 0x0cu, static_cast<f32>(curGy + half));
            botw::abi::call<void>(kFnAddShadowRegion, self, fullRect, 1u);
            flags = readGuestU32(self, 0xe0cu) | 0x02000000u;
            writeGuestU32(self, 0xe0cu, flags);
        } else {
            botw::abi::call<void>(kFnUpdateDirtyRegions, self);
            flags = readGuestU32(self, 0xe0cu);
        }

        if ((flags & 0x08000000u) != 0u) {
            const f32 invCell =
                static_cast<f32>(readGlobalF32(kAddrOneF32) / readGuestF32(self, 0x780u));
            const f32 originX = readGuestF32(self, 0x7ecu);
            const f32 originY = readGuestF32(self, 0x7f0u);

            f32 minX =
                f32MulStrict(static_cast<f32>(readGuestF32(self, 0xdf0u) - originX), invCell);
            f32 minY =
                f32MulStrict(static_cast<f32>(readGuestF32(self, 0xdf4u) - originY), invCell);
            f32 maxX =
                f32MulStrict(static_cast<f32>(readGuestF32(self, 0xdf8u) - originX), invCell);
            f32 maxY =
                f32MulStrict(static_cast<f32>(readGuestF32(self, 0xdfcu) - originY), invCell);

            const f32 centerX = readGuestF32(self, 0x7e4u);
            const f32 loX = static_cast<f32>(centerX - half);
            if (minX < loX) {
                minX = loX;
            }
            const f32 centerY = readGuestF32(self, 0x7e8u);
            const f32 loY = static_cast<f32>(centerY - half);
            if (minY < loY) {
                minY = loY;
            }
            const f32 hiX = static_cast<f32>(centerX + half);
            if (maxX > hiX) {
                maxX = hiX;
            }
            const f32 hiY = static_cast<f32>(centerY + half);
            if (maxY > hiY) {
                maxY = hiY;
            }

            botw::GuestLocal<std::array<u8, 16>> clampRectBuf;
            u8* clampRect = clampRectBuf.ptr()->data();
            writeGuestF32(clampRect, 0x00u, minX);
            writeGuestF32(clampRect, 0x04u, minY);
            writeGuestF32(clampRect, 0x08u, maxX);
            writeGuestF32(clampRect, 0x0cu, maxY);
            botw::abi::call<void>(kFnAddShadowRegion, self, clampRect, 1u);
        }

        u32 mask = 0u;
        writeGuestU32(sub, 0x15cu, 0u);
        for (u32 i = 0u; i < readGuestU32(sub, 0xa0u); ++i) {
            if (i < 32u) {
                mask |= (1u << i);
            }
            writeGuestU32(sub, 0x15cu, mask);
        }

        const f32 halfExtent = f32MulStrict(readGuestF32(self, 0x780u), half);
        const f32 negHalfExtent = -halfExtent;
        const f32 bMin = (negHalfExtent < halfExtent) ? negHalfExtent : halfExtent;
        const f32 bMax = (negHalfExtent < halfExtent) ? halfExtent : negHalfExtent;
        const f32 worldCenterX = readGuestF32(self, 0x7dcu);
        const f32 worldCenterY = readGuestF32(self, 0x7e0u);
        writeGuestF32(sub, 0xacu, static_cast<f32>(bMin + worldCenterX));
        writeGuestF32(sub, 0xb0u, static_cast<f32>(bMin + worldCenterY));
        writeGuestF32(sub, 0xb4u, static_cast<f32>(bMax + worldCenterX));
        writeGuestF32(sub, 0xb8u, static_cast<f32>(bMax + worldCenterY));

        u32 regionCount = readGuestU32(sub, 0xa0u);
        for (u32 i = 0u; i < regionCount; ++i) {
            const u32 srcOff = i * 16u;
            const u32 dstOff = 0xbcu + i * 16u;
            const f32 scale1 = readGuestF32(self, 0x780u);
            const f32 offX1 = readGuestF32(self, 0x7ecu);
            const f32 offY1 = readGuestF32(self, 0x7f0u);
            writeGuestF32(
                sub, dstOff + 0x00u,
                static_cast<f32>(f32MulStrict(readGuestF32(sub, srcOff + 0x00u), scale1) + offX1));
            writeGuestF32(
                sub, dstOff + 0x04u,
                static_cast<f32>(f32MulStrict(readGuestF32(sub, srcOff + 0x04u), scale1) + offY1));

            const f32 scale2 = readGuestF32(self, 0x780u);
            const f32 offX2 = readGuestF32(self, 0x7ecu);
            const f32 offY2 = readGuestF32(self, 0x7f0u);
            writeGuestF32(
                sub, dstOff + 0x08u,
                static_cast<f32>(f32MulStrict(readGuestF32(sub, srcOff + 0x08u), scale2) + offX2));
            writeGuestF32(
                sub, dstOff + 0x0cu,
                static_cast<f32>(f32MulStrict(readGuestF32(sub, srcOff + 0x0cu), scale2) + offY2));
            regionCount = readGuestU32(sub, 0xa0u);
        }

        for (u32 i = regionCount; i < 10u; ++i) {
            const u32 dstOff = 0xbcu + i * 16u;
            writeGuestF32(sub, dstOff + 0x00u, posMax);
            writeGuestF32(sub, dstOff + 0x04u, posMax);
            writeGuestF32(sub, dstOff + 0x08u, negMax);
            writeGuestF32(sub, dstOff + 0x0cu, negMax);
        }

        flags = readGuestU32(self, 0xe0cu) & 0x53ffffffu;
        writeGuestU32(self, 0xe0cu, flags);
        updatedRegions = (readGuestU32(sub, 0xa0u) != 0u);
    }

    const bool centerMoved = updatedRegions ||
                             (readGuestF32(self, 0x7a4u) != readGuestF32(self, 0x7e4u)) ||
                             (readGuestF32(self, 0x7a8u) != readGuestF32(self, 0x7e8u));
    if (centerMoved) {
        flags |= 0x01000000u;
    } else {
        flags &= ~0x01000000u;
    }
    writeGuestU32(self, 0xe0cu, flags);

    if ((flags & 0x01000000u) != 0u) {
        const u32 curFlip = readGuestU32(sub, 0x5e4u);
        writeGuestU32(sub, 0x5e4u, (1u - curFlip) & 0xffu);
    }
#else
    (void)self;
    (void)targetPos;
#endif
}
BOTW_EXPORT(0x033fb2b4, &updateShadowBounds);

u32 collectShadowModels(u8* self, u8* modelUnit, u32 layerIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033fda50;

    u8* sub = guestOffset(self, 0x7fcu);
    if (readGuestU32(self, 0x89cu) == 0u) {
        return 0u;
    }
    u8* pool = readGuestPtr(sub, 0xa4u);
    if (readGuestU32(sub, 0xa8u) >= readGuestU32(pool, 0x00u)) {
        return 0u;
    }

    const f32 half = readGlobalF32(kAddrHalfF32);
    const f32 gx = readGuestF32(self, 0x7e4u);
    const f32 gy = readGuestF32(self, 0x7e8u);
    const f32 cs = readGuestF32(self, 0x780u);
    const f32 ox = readGuestF32(self, 0x7ecu);
    const f32 oy = readGuestF32(self, 0x7f0u);

    const f32 boxMinX = static_cast<f32>(f32MulStrict(static_cast<f32>(gx - half), cs) + ox);
    const f32 boxMinY = static_cast<f32>(f32MulStrict(static_cast<f32>(gy - half), cs) + oy);
    const f32 boxMaxX = static_cast<f32>(f32MulStrict(static_cast<f32>(gx + half), cs) + ox);
    const f32 boxMaxY = static_cast<f32>(f32MulStrict(static_cast<f32>(gy + half), cs) + oy);

    botw::GuestLocal<std::array<u8, 16>> worldBoxBuf;
    u8* worldBox = worldBoxBuf.ptr()->data();
    writeGuestF32(worldBox, 0x00u, boxMinX);
    writeGuestF32(worldBox, 0x04u, boxMinY);
    writeGuestF32(worldBox, 0x08u, boxMaxX);
    writeGuestF32(worldBox, 0x0cu, boxMaxY);

    const u16 unitFlags = readGuestU16(modelUnit, 0x0au);
    const bool cullByRegion = (unitFlags & 0x0002u) != 0u;
    const bool cullByWorldBox = (unitFlags & 0x0008u) != 0u;
    const u32 selfFlags = readGuestU32(self, 0xe0cu);
    const bool checkBounds = (selfFlags & 0x0200u) != 0u;
    const bool useDistLod = (selfFlags & 0x0080u) != 0u;
    const u32 regionMask = readGuestU32(sub, 0x15cu);
    u8* boundsPtr = readGuestPtr(modelUnit, 0x1cu);
    const u32 lodMinus1 = static_cast<u32>(readGuestU8(modelUnit, 0x02u)) - 1u;
    const f32 radiusThresh = f32MulStrict(cs, readGlobalF32(kAddrRadiusScaleF32));
    const f32 keyScale = readGlobalF32(kAddrSortKeyScaleF32);
    const u32 layerBit = (layerIdx < 32u) ? ((1u << layerIdx) & 0xffffu) : 0u;
    u32 addedAny = 0u;

    if (boundsPtr != nullptr) {
        const f32 x0 = readGuestF32(boundsPtr, 0x54u);
        const f32 x1 = readGuestF32(boundsPtr, 0x60u);
        const f32 z0 = readGuestF32(boundsPtr, 0x5cu);
        const f32 z1 = readGuestF32(boundsPtr, 0x68u);
        const f32 minX = (x0 < x1) ? x0 : x1;
        const f32 maxX = (x0 < x1) ? x1 : x0;
        const f32 minZ = (z0 < z1) ? z0 : z1;
        const f32 maxZ = (z0 < z1) ? z1 : z0;

        if (checkBounds && cullByRegion) {
            if (minX > readGuestF32(sub, 0xb4u) || readGuestF32(sub, 0xacu) > maxX ||
                minZ > readGuestF32(sub, 0xb8u) || readGuestF32(sub, 0xb0u) > maxZ) {
                return 0u;
            }
        }
        if (cullByWorldBox && checkBounds) {
            if (minX > boxMaxX || boxMinX > maxX || minZ > boxMaxY || boxMinY > maxZ) {
                return 0u;
            }
        }
        if (regionMask == 0u) {
            return 0u;
        }

        const u32 lodShift = ((selfFlags & 0x0040u) != 0u) ? lodMinus1 : 0u;
        const u32 shapeCount = readGuestU16(modelUnit, 0x0eu);
        for (u32 i = 0u; i < shapeCount; ++i) {
            u8* shape = readGuestPtr(readGuestPtr(modelUnit, 0x18u), i * 4u);
            const u32 matIdx = readGuestU16(shape, 0x0au);
            u8* matEntry = guestOffset(readGuestPtr(modelUnit, 0x44u), matIdx * 12u);
            if ((readGuestU16(matEntry, 0x08u) & layerBit) == 0u) {
                continue;
            }

            const u32 slotIdx = readGuestU32(sub, 0xa8u);
            writeGuestU32(sub, 0xa8u, slotIdx + 1u);
            u8* curPool = readGuestPtr(sub, 0xa4u);
            if (slotIdx >= readGuestU32(curPool, 0x00u)) {
                return addedAny;
            }

            u8* entry = guestOffset(readGuestPtr(curPool, 0x04u), slotIdx * 20u);
            const u32 sortTag = readGuestU32(shape, 0x04u);
            writeGuestU32(entry, 0x00u, botw::host_to_guest(shape));
            writeGuestU16(entry, 0x0au, 0xffffu);
            writeGuestU32(entry, 0x04u, regionMask);
            writeGuestU8(entry, 0x08u, readGuestU8(shape, 0x0cu));
            const f32 sortKey = f32MulStrict(static_cast<f32>(static_cast<f64>(slotIdx)), keyScale);
            const u32 vfn = readGuestU32(readGuestPtr(shape, 0x10u), 0x1cu);
            const u32 shapeMode = botw::abi::call<u32>(vfn, shape);
            writeGuestU32(entry, 0x0cu, sortTag);
            writeGuestF32(entry, 0x10u, sortKey);
            writeGuestU8(entry, 0x09u, static_cast<u8>((shapeMode << 2) | (lodShift << 4)));

            u8* listObj = readGuestPtr(sub, 0x160u);
            const u32 listIdx = readGuestU32(listObj, 0x24u);
            writeGuestU32(listObj, 0x24u, listIdx + 1u);
            writeGuestU32(readGuestPtr(listObj, 0x1cu), listIdx * 4u, botw::host_to_guest(entry));
            addedAny = 1u;
        }
        return addedAny;
    }

    const f32 zero = readGlobalF32(kAddrZeroF32);
    botw::GuestLocal<std::array<u8, 16>> sphereBuf;
    u8* sphere = sphereBuf.ptr()->data();
    copyU32Words(sphere, 0u, botw::guest_to_host<const u8>(kAddrDefaultVec3), 0u, 3u);
    writeGuestF32(sphere, 0x0cu, zero);

    if (cullByRegion) {
        u8* unitSphere = readGuestPtr(modelUnit, 0x38u);
        copyU32Words(sphere, 0u, unitSphere, 0u, 4u);
        botw::GuestLocal<std::array<u8, 12>> circleBuf;
        u8* circle = circleBuf.ptr()->data();
        writeGuestU32(circle, 0x00u, readGuestU32(sphere, 0x00u));
        writeGuestU32(circle, 0x04u, readGuestU32(sphere, 0x08u));
        writeGuestU32(circle, 0x08u, readGuestU32(sphere, 0x0cu));
        if (botw::abi::call<u32>(kFnIntersectsCircleBox, circle, guestOffset(sub, 0xacu)) == 0u) {
            return 0u;
        }
    }

    const u32 shapeCount = readGuestU16(modelUnit, 0x0eu);
    for (u32 i = 0u; i < shapeCount; ++i) {
        u8* shape = readGuestPtr(readGuestPtr(modelUnit, 0x18u), i * 4u);
        const u32 matIdx = readGuestU16(shape, 0x0au);
        u8* matEntry = guestOffset(readGuestPtr(modelUnit, 0x44u), matIdx * 12u);
        if ((readGuestU16(matEntry, 0x08u) & layerBit) == 0u) {
            continue;
        }

        botw::abi::call<void>(kFnCalcShapeSphere, shape, sphere);
        const f32 sx = readGuestF32(sphere, 0x00u);
        const f32 sz = readGuestF32(sphere, 0x08u);

        if (cullByRegion && cullByWorldBox) {
            botw::GuestLocal<std::array<u8, 12>> circleBuf;
            u8* circle = circleBuf.ptr()->data();
            writeGuestF32(circle, 0x00u, sx);
            writeGuestF32(circle, 0x04u, sz);
            writeGuestF32(circle, 0x08u, readGuestF32(sphere, 0x0cu));
            if (botw::abi::call<u32>(kFnIntersectsCircleBox, circle, worldBox) == 0u) {
                continue;
            }
        }
        if (regionMask == 0u) {
            continue;
        }

        const u32 slotIdx = readGuestU32(sub, 0xa8u);
        writeGuestU32(sub, 0xa8u, slotIdx + 1u);
        u8* curPool = readGuestPtr(sub, 0xa4u);
        if (slotIdx >= readGuestU32(curPool, 0x00u)) {
            return addedAny;
        }

        u8* entry = guestOffset(readGuestPtr(curPool, 0x04u), slotIdx * 20u);
        const u32 curFlags = readGuestU32(self, 0xe0cu);
        u32 lodShift = 0u;
        if ((curFlags & 0x0040u) != 0u) {
            lodShift = lodMinus1;
        } else if (useDistLod) {
            const f32 dz = static_cast<f32>(readGuestF32(self, 0x7e0u) - sz);
            const f32 radSum = static_cast<f32>(radiusThresh + readGuestF32(sphere, 0x0cu));
            const f32 radClamped = fsel(radSum, radSum, zero);
            const f32 dx = static_cast<f32>(readGuestF32(self, 0x7dcu) - sx);
            const f32 radSq = static_cast<f32>(radClamped * radClamped);
            const f32 distSq =
                static_cast<f32>(std::fma(static_cast<f64>(dx), static_cast<f64>(dx),
                                          static_cast<f64>(static_cast<f32>(dz * dz))));
            if (!(distSq < radSq)) {
                lodShift = lodMinus1;
            }
        }

        const u32 sortTag = readGuestU32(shape, 0x04u);
        writeGuestU32(entry, 0x00u, botw::host_to_guest(shape));
        writeGuestU16(entry, 0x0au, 0xffffu);
        writeGuestU32(entry, 0x04u, regionMask);
        writeGuestU8(entry, 0x08u, readGuestU8(shape, 0x0cu));
        const f32 sortKey = f32MulStrict(static_cast<f32>(static_cast<f64>(slotIdx)), keyScale);
        const u32 vfn = readGuestU32(readGuestPtr(shape, 0x10u), 0x1cu);
        const u32 shapeMode = botw::abi::call<u32>(vfn, shape);
        writeGuestU32(entry, 0x0cu, sortTag);
        writeGuestF32(entry, 0x10u, sortKey);
        writeGuestU8(entry, 0x09u, static_cast<u8>((shapeMode << 2) | (lodShift << 4)));

        u8* listObj = readGuestPtr(sub, 0x160u);
        const u32 listIdx = readGuestU32(listObj, 0x24u);
        writeGuestU32(listObj, 0x24u, listIdx + 1u);
        writeGuestU32(readGuestPtr(listObj, 0x1cu), listIdx * 4u, botw::host_to_guest(entry));
        addedAny = 1u;
    }

    return addedAny;
#else
    (void)self;
    (void)modelUnit;
    (void)layerIdx;
    return 0u;
#endif
}
BOTW_EXPORT(0x033fba58, &collectShadowModels);

void blurShadowMap(u8* self, u8* drawCtx, u32 bufferIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033fda50;

    const u32 halfRes = readGuestU32(self, 0x778u) >> 1;
    const f32 halfResF = static_cast<f32>(static_cast<f64>(halfRes));

    botw::GuestLocal<std::array<u8, 0x98>> renderStateBuf;
    u8* rs = renderStateBuf.ptr()->data();
    botw::abi::call<void>(kFnInitRenderState, rs);
    writeGuestU32(rs, 0x04u, readGuestU32(rs, 0x04u) & ~0x00000006u);
    writeGuestU32(rs, 0x18u, readGuestU32(rs, 0x18u) & ~0x00000100u);
    botw::abi::call<void>(kFnApplyRenderState, rs, drawCtx);

    u8* sub = guestOffset(self, 0x7fcu);
    writeGuestU8(self, 0xdcbu, 2u);
    writeGuestU8(self, 0xdccu, 2u);
    writeGuestU8(self, 0xdcdu, 2u);
    writeGuestU32(sub, 0x5d8u, readGuestU32(sub, 0x5d8u) | 0x00000002u);

    const u32 bufOffset = bufferIdx * 0x17cu;
    u8* srcTex = guestOffset(self, 0x188u + bufOffset + 0xa8u);
    u8* sampler = guestOffset(sub, 0x468u);
    botw::abi::call<void>(kFnInitTextureSampler, sampler, srcTex);

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 loRes = (zero < halfResF) ? zero : halfResF;
    const f32 hiRes = (zero < halfResF) ? halfResF : zero;
    writeGuestF32(sub, 0x170u, loRes);
    writeGuestF32(sub, 0x174u, loRes);
    writeGuestF32(sub, 0x178u, hiRes);
    writeGuestF32(sub, 0x17cu, hiRes);
    writeGuestF32(sub, 0x168u, halfResF);
    writeGuestF32(sub, 0x16cu, halfResF);

    u8* fb = guestOffset(sub, 0x168u);
    botw::abi::call<void>(kFnInitFrameBuffer, fb);
    writeGuestU32(sub, 0x1a4u, 0u);

    botw::GuestLocal<std::array<u8, 24>> vpBuf;
    u8* vp = vpBuf.ptr()->data();
    botw::abi::call<void>(kFnCopyViewport, vp, fb);
    botw::abi::call<void>(kFnApplyViewport, vp, drawCtx, fb);

    const f32 one = readGlobalF32(kAddrOneF32);
    u8* colorBuf = guestOffset(sub, 0x1a8u);
    u8* dstTex = guestOffset(self, 0x480u + bufOffset + 0xa8u);

    if (readGuestU32(self, 0x798u) != 0u) {
        botw::GuestLocal<std::array<u8, 8>> nameStrBuf;
        u8* nameStr = nameStrBuf.ptr()->data();
        writeGuestU32(nameStr, 0x00u, kAddrStrGaussian);
        writeGuestU32(nameStr, 0x04u, kVtableSafeString);
        u8* tmpTexA =
            botw::abi::call<u8*>(kFnAcquireTempTarget, readGlobalPtr(kAddrRenderSystemPtr), drawCtx,
                                 nameStr, 5u, halfRes, halfRes, 1u, 0u, 0u, 1u, 0u);

        writeGuestU32(nameStr, 0x00u, kAddrStrGaussian);
        writeGuestU32(nameStr, 0x04u, kVtableSafeString);
        u8* tmpTexB =
            botw::abi::call<u8*>(kFnAcquireTempTarget, readGlobalPtr(kAddrRenderSystemPtr), drawCtx,
                                 nameStr, 5u, halfRes, halfRes, 1u, 0u, 0u, 1u, 0u);

        const u32 blurParam = readGuestU32(self, 0x794u);
        botw::abi::call<void>(kFnBindRenderTargetTex, colorBuf, tmpTexB,
                              static_cast<u32>(readGuestU8(colorBuf, 0xa6u)),
                              static_cast<u32>(readGuestU16(colorBuf, 0xa4u)));
        writeGuestU32(sub, 0x184u, botw::host_to_guest(colorBuf));
        botw::abi::call<void>(kFnBindFrameBuffer, fb, drawCtx);
        botw::abi::call<void>(kFnCopyBlurTarget, drawCtx, sampler, vp, 1u,
                              botw::guest_to_host<u8>(kAddrBlurColorParam), one);
        botw::abi::call<void>(kFnInitTextureSampler, sampler, tmpTexB);
        botw::abi::call<void>(kFnFlushBlurTarget, self, drawCtx);

        u32 iters = readGuestU32(self, 0x798u);
        if (iters > 16u) {
            iters = 16u;
        }
        for (u32 i = 1u; i < iters; ++i) {
            runBlurPass(self, drawCtx, fb, colorBuf, tmpTexA, sampler, vp, blurParam, 1u, true);
            runBlurPass(self, drawCtx, fb, colorBuf, tmpTexB, sampler, vp, blurParam, 0u, true);
        }

        runBlurPass(self, drawCtx, fb, colorBuf, tmpTexA, sampler, vp, blurParam, 1u, true);
        runBlurPass(self, drawCtx, fb, colorBuf, dstTex, sampler, vp, blurParam, 0u, false);

        botw::abi::call<void>(kFnReleaseTempTarget, readGlobalPtr(kAddrRenderSystemPtr), tmpTexA);
        botw::abi::call<void>(kFnReleaseTempTarget, readGlobalPtr(kAddrRenderSystemPtr), tmpTexB);
    } else {
        botw::abi::call<void>(kFnBindRenderTargetTex, colorBuf, dstTex,
                              static_cast<u32>(readGuestU8(colorBuf, 0xa6u)),
                              static_cast<u32>(readGuestU16(colorBuf, 0xa4u)));
        writeGuestU32(sub, 0x184u, botw::host_to_guest(colorBuf));
        botw::abi::call<void>(kFnBindFrameBuffer, fb, drawCtx);
        botw::abi::call<void>(kFnCopyBlurTarget, drawCtx, sampler, vp, 1u,
                              botw::guest_to_host<u8>(kAddrBlurColorParam), one);
        botw::abi::call<void>(kFnFlushBlurTarget, self, drawCtx);
    }

    if (readGuestU8(colorBuf, 0xa6u) != 0u) {
        writeGuestU32(colorBuf, 0xa0u, readGuestU32(colorBuf, 0xa0u) | 0x00000001u);
        writeGuestU8(colorBuf, 0xa6u, 0u);
    }
#else
    (void)self;
    (void)drawCtx;
    (void)bufferIdx;
#endif
}
BOTW_EXPORT(0x033fd248, &blurShadowMap);

} // namespace ksys
