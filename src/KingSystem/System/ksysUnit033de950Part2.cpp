#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_033de950_part2 {

constexpr u32 kFnInitRenderState = 0x030c0928u;
constexpr u32 kFnApplyRenderState = 0x030c0a80u;
constexpr u32 kFnGetCameraProjMtx = 0x030c1008u;
constexpr u32 kFnDrawMeshPassA = 0x033dca68u;
constexpr u32 kFnDrawMeshPassB = 0x033dcd2cu;
constexpr u32 kFnSampleCubeFacePos = 0x038be388u;
constexpr u32 kFnInitChunkHeader = 0x03a4d844u;
constexpr u32 kFnAllocGpuBuffer = 0x03a4db98u;
constexpr u32 kFnInitIndexStream = 0x03a7588cu;
constexpr u32 kFnAllocVertexAttrSlots = 0x03a8431cu;
constexpr u32 kFnBindVertexAttrBuffer = 0x03a84518u;
constexpr u32 kFnFinalizeVertexAttr = 0x03a8458cu;
constexpr u32 kFnConfigureVertexStride = 0x03a84a34u;
constexpr u32 kFnSetVertexAttrFormat = 0x03a84ae4u;
constexpr u32 kFnGetViewCamera = 0x03ae4aecu;
constexpr u32 kFnCalcVec3Dist = 0x03c6fd44u;

constexpr u32 kConstHalfAddr = 0x102bd3bcu;
constexpr u32 kConstZeroAddr = 0x102bd3c8u;
constexpr u32 kConstThreeAddr = 0x102bd3d4u;
constexpr u32 kConstLowGridScaleAddr = 0x102bd3f0u;
constexpr u32 kConstHighGridScaleAddr = 0x102bd3f4u;

constexpr u32 kDebugMeshMaxDistAddr = 0x1046f30cu;
constexpr u32 kPrimitiveShapeMgrAddr = 0x1047ebc0u;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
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

inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeF32(u8* ptr, f32 val) {
    const botw::be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline f32 readGuestF32(u32 addr) { return readF32(guestPtr(addr)); }
inline u8* readGuestPtr(u32 addr) { return readPtr(guestPtr(addr)); }

inline f32 invSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refined = -std::fmaf(estSq, x, -three);
    return refined * halfEst;
}

inline void buildSphereWireframeMesh(u8* meshNode, u8* heap, u32 gridDim, u32 vtxBytes,
                                     u32 idxBytes, f32 stepScale, f32 half, f32 zero, f32 three) {
    botw::abi::call<void>(kFnAllocGpuBuffer, meshNode, vtxBytes, heap, 4u, 0u);

    botw::GuestLocal<std::array<botw::be<u32>, 3>> scratchHdr;
    botw::GuestLocal<std::array<botw::be<u32>, 3>> vtxHdr;
    botw::abi::call<void>(kFnInitChunkHeader, scratchHdr.ptr()->data(), meshNode, 0u);
    botw::abi::call<void>(kFnInitChunkHeader, vtxHdr.ptr()->data(), meshNode, 0u);

    const u32 vtxBaseAddr = static_cast<u32>((*vtxHdr)[0]) + static_cast<u32>((*vtxHdr)[1]);
    u8* vtxRowPtr = guestPtr(vtxBaseAddr);
    const u32 rowStrideBytes = gridDim * 12u;

    for (u32 face = 0u; face < 6u; ++face) {
        for (u32 row = 0u; row < gridDim; ++row) {
            const f32 vCoord = (static_cast<f32>(row) + half) * stepScale;
            u8* vtxPtr = vtxRowPtr;
            vtxRowPtr = offsetGuestPtr(vtxRowPtr, rowStrideBytes);
            for (u32 col = 0u; col < gridDim; ++col) {
                const f32 uCoord = (static_cast<f32>(col) + half) * stepScale;
                botw::abi::call<void>(kFnSampleCubeFacePos, vtxPtr, face, uCoord, vCoord);
                const f32 vx = readF32(vtxPtr);
                const f32 vy = readF32(offsetGuestPtr(vtxPtr, 4u));
                const f32 vz = readF32(offsetGuestPtr(vtxPtr, 8u));
                const f32 lenSq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
                if (lenSq > zero) {
                    const f32 invLen = invSqrt(lenSq, half, three);
                    writeF32(offsetGuestPtr(vtxPtr, 8u), vz * invLen);
                    writeF32(vtxPtr, vx * invLen);
                    writeF32(offsetGuestPtr(vtxPtr, 4u), vy * invLen);
                }
                vtxPtr = offsetGuestPtr(vtxPtr, 12u);
            }
        }
    }

    botw::GuestLocal<std::array<botw::be<u32>, 3>> vtxDescCopy;
    (*vtxDescCopy)[0] = (*vtxHdr)[0];
    (*vtxDescCopy)[1] = (*vtxHdr)[1];
    (*vtxDescCopy)[2] = (*vtxHdr)[2];
    botw::abi::call<void>(kFnConfigureVertexStride, offsetGuestPtr(meshNode, 0x38u),
                          vtxDescCopy.ptr()->data(), 12u, vtxBytes);
    botw::abi::call<void>(kFnSetVertexAttrFormat, offsetGuestPtr(meshNode, 0x38u), 0u, 0x811u, 0u,
                          0u);

    u8* idxBufObj = offsetGuestPtr(meshNode, 0x1cu);
    botw::abi::call<void>(kFnAllocGpuBuffer, idxBufObj, idxBytes, heap, 4u, 0u);

    botw::GuestLocal<std::array<botw::be<u32>, 3>> idxHdr;
    botw::abi::call<void>(kFnInitChunkHeader, idxHdr.ptr()->data(), idxBufObj, 0u);
    botw::abi::call<void>(kFnInitChunkHeader, idxHdr.ptr()->data(), idxBufObj, 0u);

    u8* idxData = guestPtr(static_cast<u32>((*idxHdr)[0]) + static_cast<u32>((*idxHdr)[1]));
    u32 outIndex = 0u;
    u32 baseVertex = 0u;
    const u32 vertsPerFace = gridDim * gridDim;
    const u32 segCount = gridDim - 1u;

    for (u32 face = 0u; face < 6u; ++face) {
        const u32 faceBase = baseVertex & 0xffffu;
        for (u32 row = 0u; row < gridDim; ++row) {
            u32 v = faceBase + row * gridDim;
            for (u32 seg = 0u; seg < segCount; ++seg) {
                writeU16(offsetGuestPtr(idxData, outIndex << 1), static_cast<u16>(v));
                ++outIndex;
                ++v;
                writeU16(offsetGuestPtr(idxData, outIndex << 1), static_cast<u16>(v));
                ++outIndex;
            }
        }
        for (u32 col = 0u; col < gridDim; ++col) {
            u32 v0 = faceBase + col;
            u32 v1 = v0 + gridDim;
            for (u32 seg = 0u; seg < segCount; ++seg) {
                writeU16(offsetGuestPtr(idxData, outIndex << 1), static_cast<u16>(v0));
                ++outIndex;
                v0 += gridDim;
                writeU16(offsetGuestPtr(idxData, outIndex << 1), static_cast<u16>(v1));
                ++outIndex;
                v1 += gridDim;
            }
        }
        baseVertex += vertsPerFace;
    }

    botw::GuestLocal<std::array<botw::be<u32>, 3>> idxStreamHdr;
    botw::abi::call<void>(kFnInitChunkHeader, idxStreamHdr.ptr()->data(), idxBufObj, 0u);
    botw::GuestLocal<std::array<botw::be<u32>, 3>> idxStreamCopy;
    (*idxStreamCopy)[0] = (*idxStreamHdr)[0];
    (*idxStreamCopy)[1] = (*idxStreamHdr)[1];
    (*idxStreamCopy)[2] = (*idxStreamHdr)[2];
    botw::abi::call<void>(kFnInitIndexStream, offsetGuestPtr(meshNode, 0x194u),
                          idxStreamCopy.ptr()->data(), 4u, outIndex);
    writeU32(offsetGuestPtr(meshNode, 0x198u), 2u);

    u8* attrBinder = offsetGuestPtr(meshNode, 0x1b4u);
    botw::abi::call<void>(kFnAllocVertexAttrSlots, attrBinder, 1u, heap);
    botw::abi::call<void>(kFnBindVertexAttrBuffer, attrBinder, 0u, offsetGuestPtr(meshNode, 0x38u),
                          0u);
    botw::abi::call<void>(kFnFinalizeVertexAttr, attrBinder);
}

inline void invokeDebugLightDraw(u8* item, u8* drawCtx, u8* viewObj, u32 vtblOffset, u32 viewIdx) {
    const u32 fnAddr = readU32(guestPtr(readU32(offsetGuestPtr(item, 0x48u)) + vtblOffset));
    u8* viewSub = readPtr(offsetGuestPtr(viewObj, 0x48u));
    u8* cam = botw::abi::call<u8*>(kFnGetViewCamera, viewObj);
    u8* projMtx = botw::abi::call<u8*>(kFnGetCameraProjMtx, cam);
    botw::abi::call<void>(fnAddr, item, drawCtx, viewSub, projMtx, viewIdx);
}

inline void drawSimpleDebugQueue(u8* self, u8* drawCtx, u8* viewObj, u32 viewIdx, u32 countOffset,
                                 u32 arrOffset) {
    const u32 count = readU32(offsetGuestPtr(self, countOffset));
    u8* cur = readPtr(offsetGuestPtr(self, arrOffset));
    u8* end = offsetGuestPtr(cur, count << 2);
    while (cur != end) {
        u8* item = readPtr(cur);
        if (readU32(offsetGuestPtr(item, 0x40u)) != 0u &&
            (readU32(offsetGuestPtr(item, 0x3cu)) & 1u) != 0u) {
            u8* filter = readPtr(offsetGuestPtr(self, 0xd5cu));
            if (filter == nullptr || filter == item) {
                invokeDebugLightDraw(item, drawCtx, viewObj, 0x24u, viewIdx);
            }
        }
        cur = offsetGuestPtr(cur, 4u);
    }
}

inline void drawFullDebugQueue(u8* self, u8* drawCtx, u8* viewObj, u32 viewIdx, u32 countOffset,
                               u32 arrOffset, u32 meshPassFn) {
    const u32 count = readU32(offsetGuestPtr(self, countOffset));
    u8* cur = readPtr(offsetGuestPtr(self, arrOffset));
    u8* end = offsetGuestPtr(cur, count << 2);
    u32 flags50 = readU32(offsetGuestPtr(self, 0x50u));
    while (cur != end) {
        u8* item = readPtr(cur);
        if (readU32(offsetGuestPtr(item, 0x40u)) != 0u &&
            (readU32(offsetGuestPtr(item, 0x3cu)) & 1u) != 0u) {
            u8* filter = readPtr(offsetGuestPtr(self, 0xd5cu));
            if (filter == nullptr || filter == item) {
                if ((flags50 & (1u << 11)) != 0u) {
                    invokeDebugLightDraw(item, drawCtx, viewObj, 0x24u, viewIdx);
                    flags50 = readU32(offsetGuestPtr(self, 0x50u));
                }
                if ((flags50 & (1u << 12)) != 0u) {
                    invokeDebugLightDraw(item, drawCtx, viewObj, 0x64u, viewIdx);
                    flags50 = readU32(offsetGuestPtr(self, 0x50u));
                }
                if ((flags50 & (1u << 13)) != 0u) {
                    const f32 dist = botw::abi::call<f32>(
                        kFnCalcVec3Dist, offsetGuestPtr(item, 0x84u), offsetGuestPtr(self, 0xd60u));
                    if (dist < readGuestF32(kDebugMeshMaxDistAddr)) {
                        botw::abi::call<void>(meshPassFn, self, drawCtx, item);
                    }
                    flags50 = readU32(offsetGuestPtr(self, 0x50u));
                }
            }
        }
        cur = offsetGuestPtr(cur, 4u);
    }
}

} // namespace detail_033de950_part2
#endif

void initDebugLightMeshes_033d8120(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033de950_part2;
    u8* attr7d4 = offsetGuestPtr(self, 0x7d4u);
    botw::abi::call<void>(kFnAllocVertexAttrSlots, attr7d4, 1u, heap);
    botw::abi::call<void>(kFnBindVertexAttrBuffer, attr7d4, 0u,
                          offsetGuestPtr(readGuestPtr(kPrimitiveShapeMgrAddr), 0xc80u), 0u);
    botw::abi::call<void>(kFnFinalizeVertexAttr, attr7d4);

    const f32 half = readGuestF32(kConstHalfAddr);
    const f32 zero = readGuestF32(kConstZeroAddr);
    const f32 three = readGuestF32(kConstThreeAddr);

    buildSphereWireframeMesh(offsetGuestPtr(self, 0xaf0u), heap, 3u, 0x288u, 0x1b0u,
                             readGuestF32(kConstLowGridScaleAddr), half, zero, three);
    buildSphereWireframeMesh(offsetGuestPtr(self, 0x888u), heap, 31u, 0x10e48u, 0xb430u,
                             readGuestF32(kConstHighGridScaleAddr), half, zero, three);
#else
    (void)self;
    (void)heap;
#endif
}

void drawDebugLights_033dcdec(u8* self, u8* drawCtx, const u8* viewInfo) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033de950_part2;
    if ((readU32(offsetGuestPtr(self, 0x50u)) & 2u) == 0u) {
        return;
    }

    const u32 viewIdx = static_cast<u32>(readU8(viewInfo));
    u8* env = readPtr(offsetGuestPtr(self, 0x48u));
    const u32 slotCount = readU32(offsetGuestPtr(env, 0x98u));
    u8* slotBase = readPtr(offsetGuestPtr(env, 0x9cu));
    u8* slot = viewIdx < slotCount ? offsetGuestPtr(slotBase, viewIdx * 0x244u) : slotBase;
    u8* viewObj = readPtr(offsetGuestPtr(slot, 0x208u));
    if (viewObj == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x80>> renderState;
    u8* rs = renderState.ptr()->data();
    botw::abi::call<void>(kFnInitRenderState, rs);

    const u32 initFlags50 = readU32(offsetGuestPtr(self, 0x50u));
    const u32 depthBit = (((initFlags50 >> 15) & 1u) ^ 1u) << 1;
    writeU32(offsetGuestPtr(rs, 0x04u), (readU32(offsetGuestPtr(rs, 0x04u)) & ~6u) | depthBit);
    writeU32(rs, readU32(rs) & 0xfffffffcu);
    const u32 w108 = (readU32(offsetGuestPtr(rs, 0x6cu)) & 0xfffffff0u) | 0x0fu;
    writeU32(offsetGuestPtr(rs, 0x6cu), w108);
    writeU32(offsetGuestPtr(rs, 0x20u),
             (readU32(offsetGuestPtr(rs, 0x20u)) & 0xe000e000u) | 0x05040504u);
    writeU32(offsetGuestPtr(rs, 0x18u),
             (readU32(offsetGuestPtr(rs, 0x18u)) & ~0x70u) | 0x00000100u);
    botw::abi::call<void>(kFnApplyRenderState, rs, drawCtx);

    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 2)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 20)) != 0u) {
        drawFullDebugQueue(self, drawCtx, viewObj, viewIdx, 0xa4u, 0xacu, kFnDrawMeshPassA);
    }
    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 3)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 21)) != 0u) {
        drawSimpleDebugQueue(self, drawCtx, viewObj, viewIdx, 0x100u, 0x108u);
    }
    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 4)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 22)) != 0u) {
        drawSimpleDebugQueue(self, drawCtx, viewObj, viewIdx, 0x15cu, 0x164u);
    }
    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 5)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 23)) != 0u) {
        drawSimpleDebugQueue(self, drawCtx, viewObj, viewIdx, 0x1b8u, 0x1c0u);
    }
    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 6)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 24)) != 0u) {
        drawSimpleDebugQueue(self, drawCtx, viewObj, viewIdx, 0x214u, 0x21cu);
    }
    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 7)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 25)) != 0u) {
        drawSimpleDebugQueue(self, drawCtx, viewObj, viewIdx, 0x270u, 0x278u);
    }
    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 8)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 26)) != 0u) {
        drawFullDebugQueue(self, drawCtx, viewObj, viewIdx, 0x2ccu, 0x2d4u, kFnDrawMeshPassB);
    }
    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 9)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 27)) != 0u) {
        drawSimpleDebugQueue(self, drawCtx, viewObj, viewIdx, 0x328u, 0x330u);
    }
    if ((readU32(offsetGuestPtr(self, 0x50u)) & (1u << 10)) != 0u &&
        (readU32(offsetGuestPtr(self, 0x4cu)) & (1u << 28)) != 0u) {
        drawSimpleDebugQueue(self, drawCtx, viewObj, viewIdx, 0x384u, 0x38cu);
    }
#else
    (void)self;
    (void)drawCtx;
    (void)viewInfo;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x033d8120, &ksys::initDebugLightMeshes_033d8120);
BOTW_EXPORT(0x033dcdec, &ksys::drawDebugLights_033dcdec);
