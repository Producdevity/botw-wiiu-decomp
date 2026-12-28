#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_033de950 {

constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnInitCriticalSection = 0x030bb49cu;
constexpr u32 kFnLockCriticalSection = 0x030bb668u;
constexpr u32 kFnUnlockCriticalSection = 0x030bb69cu;
constexpr u32 kFnExtractMtxPos = 0x030bedb8u;
constexpr u32 kFnGetCameraProjMtx = 0x030c1008u;
constexpr u32 kFnUpdateQueueItemView = 0x038b5d1cu;
constexpr u32 kFnFlushMemoryRange = 0x03a4d724u;
constexpr u32 kFnInitRenderNodePart = 0x03a4d9f4u;
constexpr u32 kFnInitRenderSubA = 0x03a756f4u;
constexpr u32 kFnInitSubPool4b0A = 0x03a7e38cu;
constexpr u32 kFnInitSubPool4b0B = 0x03a82f34u;
constexpr u32 kFnBeginUniformBlock = 0x03a83cbcu;
constexpr u32 kFnSetUniformBlockMember = 0x03a83f6cu;
constexpr u32 kFnInitBufferBlock = 0x03a840fcu;
constexpr u32 kFnInitRenderSubB = 0x03a84854u;
constexpr u32 kFnInitTailObj = 0x03abd324u;
constexpr u32 kFnGetViewMtx = 0x03ae4aa0u;
constexpr u32 kFnCopyMtx34ToMtx43 = 0x03c6ff74u;
constexpr u32 kFnApproxTan = 0x04210340u;

constexpr u32 kProjRow3Addr = 0x102bcf18u;
constexpr u32 kCamRttiBaseAddr = 0x102bcf60u;
constexpr u32 kRenderNodePart1VtblAddr = 0x102bd0b0u;
constexpr u32 kRenderNodePart0VtblAddr = 0x102bd0f8u;
constexpr u32 kSub6f8BaseVtblAddr = 0x102bd238u;
constexpr u32 kConstHalfAddr = 0x102bd3bcu;
constexpr u32 kConstOneAddr = 0x102bd3c0u;
constexpr u32 kConstZeroAddr = 0x102bd3c8u;
constexpr u32 kLightingMgrVtblAddr = 0x102bd908u;
constexpr u32 kSub6f8VtblAddr = 0x102bd920u;

constexpr u32 kFogGlobalOwnerAddr = 0x1046f428u;
constexpr u32 kCamRttiInitFlagAddr = 0x10485d6cu;
constexpr u32 kCamRttiInfoAddr = 0x10492008u;

constexpr u32 kQueueInitBaseOffset = 0x54u;
constexpr u32 kQueueStride = 0x5cu;
constexpr u32 kNumQueues = 12u;

struct ViewQueryCtx {
    botw::be<u32> viewMtx;
    botw::be<u32> cam;
    botw::be<u32> entry96;
    std::array<botw::be<u32>, 3> viewPos;
    std::array<botw::be<f32>, 16> mvp;
    std::array<botw::be<f32>, 4> frustum;
};
BOTW_CHECK_SIZE(ViewQueryCtx, 0x68);
BOTW_CHECK_OFFSET(ViewQueryCtx, viewPos, 0x0c);
BOTW_CHECK_OFFSET(ViewQueryCtx, mvp, 0x18);
BOTW_CHECK_OFFSET(ViewQueryCtx, frustum, 0x58);

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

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

inline void writePtr(u8* ptr, u8* val) {
    const botw::gptr<u8> encoded(val);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u8 readGuestU8(u32 addr) { return readU8(guestPtr(addr)); }
inline u32 readGuestU32(u32 addr) { return readU32(guestPtr(addr)); }
inline f32 readGuestF32(u32 addr) { return readF32(guestPtr(addr)); }
inline u8* readGuestPtr(u32 addr) { return readPtr(guestPtr(addr)); }

inline void writeGuestU32(u32 addr, u32 val) { writeU32(guestPtr(addr), val); }

inline void copyVec3Raw(u8* dst, const u8* src) {
    writeU32(dst, readU32(src));
    writeU32(offsetGuestPtr(dst, 4u), readU32(offsetGuestPtr(const_cast<u8*>(src), 4u)));
    writeU32(offsetGuestPtr(dst, 8u), readU32(offsetGuestPtr(const_cast<u8*>(src), 8u)));
}

inline f32 addScaledF32(f32 base, f32 dir, f32 scale) {
    volatile f32 prod = dir * scale;
    const f32 roundedProd = prod;
    volatile f32 sum = base + roundedProd;
    return sum;
}

inline void writeScaledOffsetVec3(u8* dst, u32 baseAddr, u32 dirAddr, f32 scale) {
    const f32 bx = readGuestF32(baseAddr);
    const f32 by = readGuestF32(baseAddr + 4u);
    const f32 bz = readGuestF32(baseAddr + 8u);
    const f32 dx = readGuestF32(dirAddr);
    const f32 dy = readGuestF32(dirAddr + 4u);
    const f32 dz = readGuestF32(dirAddr + 8u);
    const f32 outX = addScaledF32(bx, dx, scale);
    const f32 outY = addScaledF32(by, dy, scale);
    const f32 outZ = addScaledF32(bz, dz, scale);
    writeF32(dst, outX);
    writeF32(offsetGuestPtr(dst, 4u), outY);
    writeF32(offsetGuestPtr(dst, 8u), outZ);
}

inline f32 fselNonNeg(f32 value, f32 fallback) { return value >= 0.0f ? value : fallback; }

inline u32 negateF32Bits(u32 bits) { return bits ^ 0x80000000u; }

inline void zeroPair(u8* target) {
    if (target == nullptr) {
        target = botw::abi::call<u8*>(kFnOperatorNew, 8u);
    }
    if (target != nullptr) {
        writeU32(offsetGuestPtr(target, 4u), 0u);
        writeU32(target, 0u);
    }
}

inline void zeroTriple(u8* target) {
    if (target == nullptr) {
        target = botw::abi::call<u8*>(kFnOperatorNew, 12u);
    }
    if (target != nullptr) {
        writeU32(offsetGuestPtr(target, 4u), 0u);
        writeU32(target, 0u);
        writeU32(offsetGuestPtr(target, 8u), 0u);
    }
}

inline void markEffectDirty(u8* effectObj) {
    writeU32(offsetGuestPtr(effectObj, 0x3cu), readU32(offsetGuestPtr(effectObj, 0x3cu)) | 1u);
    writeU16(offsetGuestPtr(effectObj, 0x44u), 0xffffu);
}

inline void mulMatrix3x4By4x4(f32* outMtx, const u8* mat3x4, const u8* mat4x4, const u8* row3Pair) {
    const f32 m00 = readF32(mat3x4);
    const f32 m01 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x04u));
    const f32 m02 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x08u));
    const f32 m03 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x0cu));
    const f32 m10 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x10u));
    const f32 m11 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x14u));
    const f32 m12 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x18u));
    const f32 m13 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x1cu));
    const f32 m20 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x20u));
    const f32 m21 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x24u));
    const f32 m22 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x28u));
    const f32 m23 = readF32(offsetGuestPtr(const_cast<u8*>(mat3x4), 0x2cu));
    const f32 r30 = readF32(row3Pair);
    const f32 r31 = readF32(offsetGuestPtr(const_cast<u8*>(row3Pair), 0x04u));

    for (u32 row = 0u; row < 4u; ++row) {
        const u32 off = row * 16u;
        const f32 p0 = readF32(offsetGuestPtr(const_cast<u8*>(mat4x4), off));
        const f32 p1 = readF32(offsetGuestPtr(const_cast<u8*>(mat4x4), off + 4u));
        const f32 p2 = readF32(offsetGuestPtr(const_cast<u8*>(mat4x4), off + 8u));
        const f32 p3 = readF32(offsetGuestPtr(const_cast<u8*>(mat4x4), off + 12u));

        const u32 outOff = row * 4u;
        const f32 t0x = m00 * p0;
        const f32 t0y = m01 * p0;
        const f32 t1x = std::fmaf(m10, p1, t0x);
        const f32 t1y = std::fmaf(m11, p1, t0y);
        outMtx[outOff] = std::fmaf(m20, p2, t1x);
        outMtx[outOff + 1u] = std::fmaf(m21, p2, t1y);

        const f32 t0z = m02 * p0;
        const f32 t0w = m03 * p0;
        const f32 t1z = std::fmaf(m12, p1, t0z);
        const f32 t1w = std::fmaf(m13, p1, t0w);
        const f32 t2z = std::fmaf(m22, p2, t1z);
        const f32 t2w = std::fmaf(m23, p2, t1w);
        outMtx[outOff + 2u] = std::fmaf(r30, p3, t2z);
        outMtx[outOff + 3u] = std::fmaf(r31, p3, t2w);
    }
}

} // namespace detail_033de950
#endif

u8* constructLightingMgr_033d71a8(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033de950;
    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnOperatorNew, 0x113cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self, kLightingMgrVtblAddr);
    botw::abi::call<void>(kFnInitCriticalSection, offsetGuestPtr(self, 0x04u));

    zeroPair(offsetGuestPtr(self, 0x40u));
    writeU32(offsetGuestPtr(self, 0x48u), 0u);

    u8* maskA = offsetGuestPtr(self, 0x4cu);
    if (maskA == nullptr) {
        maskA = botw::abi::call<u8*>(kFnOperatorNew, 4u);
    }
    if (maskA != nullptr) {
        writeU32(maskA, 0x1ff00000u);
    }

    u8* maskB = offsetGuestPtr(self, 0x50u);
    if (maskB == nullptr) {
        maskB = botw::abi::call<u8*>(kFnOperatorNew, 4u);
    }
    if (maskB != nullptr) {
        writeU32(maskB, 0x00001ffcu);
    }

    for (u32 i = 0u; i < kNumQueues; ++i) {
        u8* queue = offsetGuestPtr(self, kQueueInitBaseOffset + i * kQueueStride);
        if (queue == nullptr) {
            queue = botw::abi::call<u8*>(kFnOperatorNew, kQueueStride);
        }
        if (queue != nullptr) {
            botw::abi::call<void>(kFnInitCriticalSection, queue);
            zeroPair(offsetGuestPtr(queue, 0x3cu));
            zeroTriple(offsetGuestPtr(queue, 0x44u));
            zeroTriple(offsetGuestPtr(queue, 0x50u));
        }
    }

    writeU32(offsetGuestPtr(self, 0x4a4u), 0u);
    zeroPair(offsetGuestPtr(self, 0x4a8u));

    u8* pool4b0 = offsetGuestPtr(self, 0x4b0u);
    if (pool4b0 == nullptr) {
        pool4b0 = botw::abi::call<u8*>(kFnOperatorNew, 0x248u);
    }
    if (pool4b0 != nullptr) {
        botw::abi::call<void>(kFnInitSubPool4b0A, pool4b0);
        botw::abi::call<void>(kFnInitSubPool4b0B, offsetGuestPtr(pool4b0, 0xa0u));
        zeroTriple(offsetGuestPtr(pool4b0, 0x21cu));
        if (offsetGuestPtr(pool4b0, 0x228u) == nullptr) {
            botw::abi::call<u8*>(kFnOperatorNew, 0x10u);
        }
        if (offsetGuestPtr(pool4b0, 0x238u) == nullptr) {
            botw::abi::call<u8*>(kFnOperatorNew, 0x10u);
        }
    }

    u8* sub6f8 = offsetGuestPtr(self, 0x6f8u);
    if (sub6f8 == nullptr) {
        sub6f8 = botw::abi::call<u8*>(kFnOperatorNew, 0x20u);
    }
    if (sub6f8 != nullptr) {
        writeU32(sub6f8, kSub6f8BaseVtblAddr);
        zeroPair(offsetGuestPtr(sub6f8, 0x08u));
        zeroPair(offsetGuestPtr(sub6f8, 0x14u));
        writePtr(offsetGuestPtr(sub6f8, 0x1cu), self);
        writeU32(sub6f8, kSub6f8VtblAddr);
    }

    writeU32(offsetGuestPtr(self, 0x718u), 0u);
    writeU32(offsetGuestPtr(self, 0x71cu), 0u);
    botw::abi::call<void>(kFnInitBufferBlock, offsetGuestPtr(self, 0x720u));
    botw::abi::call<void>(kFnInitBufferBlock, offsetGuestPtr(self, 0x7d4u));

    for (u32 i = 0u; i < 2u; ++i) {
        u8* node = offsetGuestPtr(self, 0x888u + i * 0x268u);
        if (node == nullptr) {
            node = botw::abi::call<u8*>(kFnOperatorNew, 0x268u);
        }
        if (node != nullptr) {
            botw::abi::call<void>(kFnInitRenderNodePart, node);
            writeU32(offsetGuestPtr(node, 0x18u), kRenderNodePart0VtblAddr);
            u8* part1 = offsetGuestPtr(node, 0x1cu);
            if (part1 == nullptr) {
                part1 = botw::abi::call<u8*>(kFnOperatorNew, 0x1cu);
            }
            if (part1 != nullptr) {
                botw::abi::call<void>(kFnInitRenderNodePart, part1);
                writeU32(offsetGuestPtr(part1, 0x18u), kRenderNodePart1VtblAddr);
            }
            botw::abi::call<void>(kFnInitRenderSubB, offsetGuestPtr(node, 0x38u));
            botw::abi::call<void>(kFnInitRenderSubA, offsetGuestPtr(node, 0x194u));
            botw::abi::call<void>(kFnInitBufferBlock, offsetGuestPtr(node, 0x1b4u));
        }
    }

    writeU32(offsetGuestPtr(self, 0xd5cu), 0u);
    writeU32(offsetGuestPtr(self, 0xd58u), 0xffffffffu);
    if (offsetGuestPtr(self, 0xd60u) == nullptr) {
        botw::abi::call<u8*>(kFnOperatorNew, 0x0cu);
    }
    botw::abi::call<void>(kFnInitTailObj, offsetGuestPtr(self, 0xd6cu));
    botw::abi::call<void>(kFnInitTailObj, offsetGuestPtr(self, 0xf54u));
    return self;
#else
    (void)self;
    return nullptr;
#endif
}

void updateViewLightingUniforms_033dba9c(u8* self, u8* viewInfo) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033de950;
    const f32 zero = readGuestF32(kConstZeroAddr);
    const u8 viewIndex = readU8(viewInfo);
    u8* env = readPtr(offsetGuestPtr(self, 0x48u));
    const u32 slotCount = readU32(offsetGuestPtr(env, 0x98u));
    u8* slotBase = readPtr(offsetGuestPtr(env, 0x9cu));
    u8* slot = static_cast<u32>(viewIndex) < slotCount
                   ? offsetGuestPtr(slotBase, static_cast<u32>(viewIndex) * 0x244u)
                   : slotBase;
    u8* viewObj = readPtr(offsetGuestPtr(slot, 0x208u));
    if (viewObj == nullptr) {
        return;
    }

    u8* viewMtx = botw::abi::call<u8*>(kFnGetViewMtx, viewObj);
    u8* cam = readPtr(offsetGuestPtr(viewObj, 0x4cu));
    if (readGuestU32(kCamRttiInitFlagAddr) == 0u) {
        writeGuestU32(kCamRttiInitFlagAddr, 1u);
        writeGuestU32(kCamRttiInfoAddr, kCamRttiBaseAddr);
    }
    if (cam != nullptr) {
        const u32 camVtbl = readU32(offsetGuestPtr(cam, 0x90u));
        const u32 checkFn = readU32(guestPtr(camVtbl + 0x0cu));
        if (botw::abi::call<u32>(checkFn, cam) == 0u) {
            cam = nullptr;
        }
    }
    if (cam == nullptr) {
        return;
    }

    botw::GuestLocal<ViewQueryCtx> queryCtx;
    (*queryCtx).frustum[0] = zero;
    (*queryCtx).frustum[1] = zero;

    botw::abi::call<void>(kFnExtractMtxPos, viewMtx, queryCtx.ptr()->viewPos.data());
    u8* projMtx = botw::abi::call<u8*>(kFnGetCameraProjMtx, cam);

    std::array<f32, 16> mvpHost{};
    mulMatrix3x4By4x4(mvpHost.data(), viewMtx, projMtx, guestPtr(kProjRow3Addr));
    for (u32 i = 0u; i < 16u; ++i) {
        (*queryCtx).mvp[i] = mvpHost[i];
    }

    const f32 half = readGuestF32(kConstHalfAddr);
    const u32 camVtbl = readU32(offsetGuestPtr(cam, 0x90u));
    const f32 fovA = botw::abi::call<f32>(readU32(guestPtr(camVtbl + 0x34u)), cam);
    const f32 tanHalfFovA = botw::abi::call<f32>(kFnApproxTan, fovA * half);
    (*queryCtx).frustum[0] = tanHalfFovA;
    const f32 aspectA = botw::abi::call<f32>(readU32(guestPtr(camVtbl + 0x3cu)), cam);
    const f32 aspectTanA = aspectA * tanHalfFovA;
    (*queryCtx).frustum[1] = aspectTanA;

    const f32 nearPlaneA = readF32(offsetGuestPtr(cam, 0xb0u));
    const f32 farPlaneA = readF32(offsetGuestPtr(cam, 0xb4u));
    const f32 near2A = nearPlaneA + nearPlaneA;
    const f32 far2A = farPlaneA + farPlaneA;
    (*queryCtx).frustum[2] = near2A * aspectTanA;
    (*queryCtx).frustum[3] = far2A * tanHalfFovA;

    u8* entry96 = offsetGuestPtr(readPtr(offsetGuestPtr(viewInfo, 0x0cu)),
                                 static_cast<u32>(readU8(viewInfo)) * 0x31cu + 0x60u);

    (*queryCtx).viewMtx = botw::host_to_guest(viewMtx);
    (*queryCtx).cam = botw::host_to_guest(cam);
    (*queryCtx).entry96 = botw::host_to_guest(entry96);

    if (readU8(viewInfo) == 0u) {
        writeU32(offsetGuestPtr(self, 0xd60u), (*queryCtx).viewPos[0]);
        writeU32(offsetGuestPtr(self, 0xd64u), (*queryCtx).viewPos[1]);
        writeU32(offsetGuestPtr(self, 0xd68u), (*queryCtx).viewPos[2]);

        const u32 queueFlags = readU32(offsetGuestPtr(self, 0x4cu));
        for (u32 q = 0u; q < 9u; ++q) {
            const u32 flagMask = 1u << (20u - q);
            if ((queueFlags & flagMask) == 0u) {
                continue;
            }
            u8* queue = offsetGuestPtr(self, kQueueInitBaseOffset + q * kQueueStride);
            botw::abi::call<void>(kFnLockCriticalSection, queue);
            const u32 count = readU32(offsetGuestPtr(queue, 0x50u));
            u8* itemArr = readPtr(offsetGuestPtr(queue, 0x58u));
            for (u32 i = 0u; i < count; ++i) {
                u8* item = readPtr(offsetGuestPtr(itemArr, i << 2));
                if (readU32(offsetGuestPtr(item, 0x40u)) != 0u &&
                    (readU32(offsetGuestPtr(item, 0x3cu)) & 1u) != 0u) {
                    botw::abi::call<void>(kFnUpdateQueueItemView, item, queryCtx.ptr());
                }
            }
            botw::abi::call<void>(kFnUnlockCriticalSection, queue);
        }
    }

    const u32 curViewIdx = static_cast<u32>(readU8(viewInfo));
    const u32 uboCount = readU32(offsetGuestPtr(self, 0x4a8u));
    u8* uboBase = readPtr(offsetGuestPtr(self, 0x4acu));
    u8* ubo = curViewIdx < uboCount ? offsetGuestPtr(uboBase, curViewIdx * 0x2cu) : uboBase;

    botw::GuestLocal<std::array<botw::be<f32>, 16>> viewMtx43;
    botw::abi::call<void>(kFnCopyMtx34ToMtx43, viewMtx, viewMtx43.ptr()->data());

    const u32 curCamVtbl = readU32(offsetGuestPtr(cam, 0x90u));
    const f32 fovB = botw::abi::call<f32>(readU32(guestPtr(curCamVtbl + 0x34u)), cam);
    const f32 tanHalfFov = botw::abi::call<f32>(kFnApproxTan, fovB * half);
    const f32 aspect = botw::abi::call<f32>(readU32(guestPtr(curCamVtbl + 0x3cu)), cam);

    botw::GuestLocal<std::array<botw::be<f32>, 4>> fogVec;
    (*fogVec)[0] = zero;
    (*fogVec)[1] = zero;
    (*fogVec)[2] = zero;
    (*fogVec)[3] = zero;

    u8* fogOwner = readGuestPtr(kFogGlobalOwnerAddr);
    u8* fogSub = readPtr(offsetGuestPtr(fogOwner, 0x858u));
    if (fogSub != nullptr) {
        const f32 scale = readF32(offsetGuestPtr(fogSub, 0x780u));
        const f32 halfScale = half * scale;
        const f32 invScale = readGuestF32(kConstOneAddr) / scale;
        (*fogVec)[0] = (readF32(offsetGuestPtr(fogSub, 0x7dcu)) - halfScale) * invScale;
        (*fogVec)[1] = (readF32(offsetGuestPtr(fogSub, 0x7e0u)) - halfScale) * invScale;
        (*fogVec)[2] = invScale;
        u32 fogWBits = readU32(offsetGuestPtr(fogSub, 0x788u));
        if ((readU32(offsetGuestPtr(fogSub, 0xe0cu)) & 2u) == 0u) {
            fogWBits = negateF32Bits(fogWBits);
        }
        (*fogVec)[3] = std::bit_cast<f32>(fogWBits);
    }

    botw::abi::call<void>(kFnBeginUniformBlock, ubo, 0u);
    botw::abi::call<void>(kFnSetUniformBlockMember, ubo, readPtr(offsetGuestPtr(ubo, 4u)), 0u,
                          queryCtx.ptr()->mvp.data(), 0u, 4u);
    botw::abi::call<void>(kFnSetUniformBlockMember, ubo, readPtr(offsetGuestPtr(ubo, 4u)), 1u,
                          viewMtx, 0u, 3u);
    botw::abi::call<void>(kFnSetUniformBlockMember, ubo, readPtr(offsetGuestPtr(ubo, 4u)), 2u,
                          viewMtx43.ptr()->data(), 0u, 3u);
    botw::abi::call<void>(kFnSetUniformBlockMember, ubo, readPtr(offsetGuestPtr(ubo, 4u)), 3u,
                          offsetGuestPtr(self, 0x6d8u), 0u, 1u);
    botw::abi::call<void>(kFnSetUniformBlockMember, ubo, readPtr(offsetGuestPtr(ubo, 4u)), 3u,
                          offsetGuestPtr(self, 0x6e8u), 1u, 1u);

    botw::GuestLocal<std::array<botw::be<f32>, 4>> rangeVec;
    const f32 rangeStart = readF32(offsetGuestPtr(entry96, 0xe0u));
    const f32 rangeEnd = readF32(offsetGuestPtr(entry96, 0xe4u));
    (*rangeVec)[0] = rangeStart;
    (*rangeVec)[1] = rangeEnd - rangeStart;
    (*rangeVec)[2] = zero;
    (*rangeVec)[3] = zero;
    botw::abi::call<void>(kFnSetUniformBlockMember, ubo, readPtr(offsetGuestPtr(ubo, 4u)), 4u,
                          rangeVec.ptr()->data(), 0u, 1u);

    const f32 nearPlane = readF32(offsetGuestPtr(cam, 0xb0u));
    const f32 farPlane = readF32(offsetGuestPtr(cam, 0xb4u));
    const f32 near2 = nearPlane + nearPlane;
    const f32 far2 = farPlane + farPlane;
    (*rangeVec)[0] = tanHalfFov * aspect;
    (*rangeVec)[1] = -tanHalfFov;
    (*rangeVec)[2] = (near2 * tanHalfFov) * aspect;
    (*rangeVec)[3] = far2 * tanHalfFov;
    botw::abi::call<void>(kFnSetUniformBlockMember, ubo, readPtr(offsetGuestPtr(ubo, 4u)), 4u,
                          rangeVec.ptr()->data(), 1u, 1u);
    botw::abi::call<void>(kFnSetUniformBlockMember, ubo, readPtr(offsetGuestPtr(ubo, 4u)), 4u,
                          fogVec.ptr()->data(), 2u, 1u);

    const u32 elemBytes = static_cast<u32>(readU8(offsetGuestPtr(ubo, 0x21u)));
    const u32 elemCount = static_cast<u32>(readU16(offsetGuestPtr(ubo, 0x24u)));
    const u32 blockStride = readU32(offsetGuestPtr(ubo, 0x0cu));
    const u32 dataOffset = blockStride * (elemBytes * elemCount);

    botw::GuestLocal<std::array<botw::be<u32>, 3>> flushDesc;
    (*flushDesc)[0] = readU32(offsetGuestPtr(ubo, 0x14u));
    (*flushDesc)[1] = dataOffset + readU32(offsetGuestPtr(ubo, 0x18u));
    (*flushDesc)[2] = readU32(offsetGuestPtr(ubo, 0x1cu));
    botw::abi::call<void>(kFnFlushMemoryRange, flushDesc.ptr()->data(),
                          readU32(offsetGuestPtr(ubo, 0x08u)));
#else
    (void)self;
    (void)viewInfo;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x033d71a8, &ksys::constructLightingMgr_033d71a8);
BOTW_EXPORT(0x033dba9c, &ksys::updateViewLightingUniforms_033dba9c);
